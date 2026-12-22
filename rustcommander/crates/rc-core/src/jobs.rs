//! Ejecución en segundo plano de planes de operaciones, con progreso y
//! cancelación cooperativa. Sin dependencias externas: `std::thread`, `mpsc` y
//! `AtomicBool`. Ver [ADR-0003](../../../Docs/decisions/0003-async-ops.md).

use crate::ops::{PlannedAction, execute_one};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::{Arc, mpsc};
use std::thread::{self, JoinHandle};

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum JobStatus {
    Running,
    Completed,
    Cancelled,
}

#[derive(Clone, Debug)]
pub struct JobProgress {
    pub done: usize,
    pub total: usize,
    /// Descripción de la acción en curso o última ejecutada.
    pub current: Option<String>,
    pub errors: Vec<String>,
    pub status: JobStatus,
}

impl JobProgress {
    fn new(total: usize) -> Self {
        Self {
            done: 0,
            total,
            current: None,
            errors: Vec::new(),
            status: JobStatus::Running,
        }
    }
}

/// Ejecuta el plan en orden, emitiendo progreso antes y después de cada acción.
/// La cancelación se comprueba antes de cada acción: no interrumpe una E/S ya
/// iniciada y no revierte las acciones completadas.
pub fn run_plan(
    actions: &[PlannedAction],
    allow_overwrite: bool,
    cancel: &AtomicBool,
    mut on_progress: impl FnMut(JobProgress),
) -> JobProgress {
    let mut progress = JobProgress::new(actions.len());
    for action in actions {
        if cancel.load(Ordering::Relaxed) {
            progress.status = JobStatus::Cancelled;
            on_progress(progress.clone());
            return progress;
        }
        progress.current = Some(format!(
            "{}: {}",
            action.kind.label(),
            action.from.display()
        ));
        on_progress(progress.clone());
        if let Err(error) = execute_one(action, allow_overwrite) {
            progress.errors.push(error);
        }
        progress.done += 1;
        on_progress(progress.clone());
    }
    progress.status = JobStatus::Completed;
    on_progress(progress.clone());
    progress
}

#[derive(Clone, Debug)]
pub enum JobEvent {
    Progress(JobProgress),
    Finished(JobProgress),
}

/// Identificador de un job en ejecución o terminado sin recolectar.
pub struct JobHandle {
    cancel: Arc<AtomicBool>,
    events: mpsc::Receiver<JobEvent>,
    worker: Option<JoinHandle<()>>,
    latest: JobProgress,
    finished: bool,
}

impl JobHandle {
    /// Solicita cancelación cooperativa antes de la siguiente acción.
    pub fn cancel(&self) {
        self.cancel.store(true, Ordering::Relaxed);
    }

    /// Drena los eventos disponibles sin bloquear el hilo llamador.
    pub fn poll(&mut self) -> Vec<JobEvent> {
        let mut events = Vec::new();
        while let Ok(event) = self.events.try_recv() {
            match &event {
                JobEvent::Progress(p) => self.latest = p.clone(),
                JobEvent::Finished(p) => {
                    self.latest = p.clone();
                    self.finished = true;
                }
            }
            events.push(event);
        }
        events
    }

    pub fn progress(&self) -> &JobProgress {
        &self.latest
    }

    pub fn is_finished(&self) -> bool {
        self.finished
    }

    /// Recolecta el hilo de trabajo cuando ya terminó.
    pub fn join(&mut self) {
        if let Some(handle) = self.worker.take() {
            let _ = handle.join();
        }
    }
}

/// Lanza `run_plan` en un hilo dedicado y devuelve un manejador no bloqueante.
pub fn spawn(actions: Vec<PlannedAction>, allow_overwrite: bool) -> JobHandle {
    let cancel = Arc::new(AtomicBool::new(false));
    let (sender, events) = mpsc::channel();
    let cancel_worker = Arc::clone(&cancel);
    let total = actions.len();
    let worker = thread::spawn(move || {
        let final_progress = run_plan(&actions, allow_overwrite, &cancel_worker, |progress| {
            let event = JobEvent::Progress(progress);
            if sender.send(event).is_err() {
                // La UI desapareció: detenemos el plan en el siguiente límite.
                cancel_worker.store(true, Ordering::Relaxed);
            }
        });
        let _ = sender.send(JobEvent::Finished(final_progress));
    });
    JobHandle {
        cancel,
        events,
        worker: Some(worker),
        latest: JobProgress::new(total),
        finished: false,
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::ops::{ActionKind, Operation, OperationKind, plan};
    use std::fs;
    use std::path::PathBuf;
    use std::time::{Duration, Instant};

    fn scratch(tag: &str) -> PathBuf {
        let dir = std::env::temp_dir().join(format!(
            "rc-jobs-{tag}-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        fs::create_dir_all(&dir).unwrap();
        dir
    }

    #[test]
    fn run_plan_reports_each_action_and_completes() {
        let dir = scratch("progress");
        let src = dir.join("src");
        let dst = dir.join("dst");
        fs::create_dir(&src).unwrap();
        fs::create_dir(&dst).unwrap();
        for name in ["a.txt", "b.txt", "c.txt"] {
            fs::write(src.join(name), name).unwrap();
        }
        let actions = plan(&Operation {
            kind: OperationKind::Copy,
            sources: vec![src],
            destination: dst.clone(),
        })
        .unwrap();
        let mut snapshots = Vec::new();
        let result = run_plan(&actions, false, &AtomicBool::new(false), |p| {
            snapshots.push(p);
        });
        assert_eq!(result.status, JobStatus::Completed);
        assert_eq!(result.done, actions.len());
        assert_eq!(result.total, actions.len());
        assert!(result.errors.is_empty());
        assert!(snapshots.len() >= actions.len() * 2);
        assert_eq!(fs::read_to_string(dst.join("src/c.txt")).unwrap(), "c.txt");
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn run_plan_collects_errors_and_keeps_going() {
        let dir = scratch("errors");
        let src = dir.join("src");
        let dst = dir.join("dst");
        fs::create_dir(&src).unwrap();
        fs::create_dir(&dst).unwrap();
        fs::write(src.join("a.txt"), "nuevo").unwrap();
        fs::write(&dst, "").ok();
        let actions = vec![
            PlannedAction {
                kind: ActionKind::CopyFile,
                from: src.join("a.txt"),
                to: dst.join("a.txt"),
                overwrite: false,
            },
            PlannedAction {
                kind: ActionKind::CopyFile,
                from: dir.join("inexistente.txt"),
                to: dst.join("b.txt"),
                overwrite: false,
            },
        ];
        let result = run_plan(&actions, false, &AtomicBool::new(false), |_| {});
        assert_eq!(result.status, JobStatus::Completed);
        assert_eq!(result.done, 2);
        assert_eq!(result.errors.len(), 1);
        assert_eq!(fs::read_to_string(dst.join("a.txt")).unwrap(), "nuevo");
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn cancel_stops_before_next_action() {
        let dir = scratch("cancel");
        let src = dir.join("src.txt");
        fs::write(&src, "x").unwrap();
        let actions: Vec<PlannedAction> = (0..5)
            .map(|i| PlannedAction {
                kind: ActionKind::CopyFile,
                from: src.clone(),
                to: dir.join(format!("copia-{i}.txt")),
                overwrite: false,
            })
            .collect();
        let cancel = AtomicBool::new(false);
        let result = run_plan(&actions, false, &cancel, |progress| {
            if progress.done == 1 {
                cancel.store(true, Ordering::Relaxed);
            }
        });
        assert_eq!(result.status, JobStatus::Cancelled);
        assert_eq!(result.done, 1);
        assert!(dir.join("copia-0.txt").exists());
        assert!(!dir.join("copia-1.txt").exists());
        fs::remove_dir_all(dir).ok();
    }

    #[test]
    fn spawn_delivers_progress_and_finished_events() {
        let dir = scratch("spawn");
        let src = dir.join("src.txt");
        let dst = dir.join("dst.txt");
        fs::write(&src, "datos").unwrap();
        let actions = vec![PlannedAction {
            kind: ActionKind::CopyFile,
            from: src,
            to: dst.clone(),
            overwrite: false,
        }];
        let mut handle = spawn(actions, false);
        let deadline = Instant::now() + Duration::from_secs(5);
        while !handle.is_finished() && Instant::now() < deadline {
            handle.poll();
            thread::yield_now();
        }
        handle.join();
        let progress = handle.progress();
        assert_eq!(progress.status, JobStatus::Completed);
        assert_eq!(progress.done, 1);
        assert!(progress.errors.is_empty());
        assert_eq!(fs::read_to_string(dst).unwrap(), "datos");
        fs::remove_dir_all(dir).ok();
    }
}
