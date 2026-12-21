//! Puente con `rust-anything`.
//!
//! `rust-anything` no analiza PE nativos, así que no puede verificar el EXE de
//! Total Commander directamente. Este crate ejecuta sus comandos sobre el port
//! Rust y guarda cada resultado como evidencia en `Docs/analysis/verification/`.

use std::env;
use std::fs;
use std::path::{Path, PathBuf};
use std::process::Command;
use std::time::{SystemTime, UNIX_EPOCH};

fn workspace_root() -> PathBuf {
    Path::new(env!("CARGO_MANIFEST_DIR"))
        .parent()
        .and_then(Path::parent)
        .expect("rc-verify debe vivir en rustcommander/crates/rc-verify")
        .to_path_buf()
}

fn find_rust_anything() -> PathBuf {
    if let Ok(path) = env::var("RUST_ANYTHING") {
        return PathBuf::from(path);
    }
    let candidate = dirs_home().join(".local/bin/rust-anything");
    if candidate.is_file() {
        return candidate;
    }
    PathBuf::from("rust-anything")
}

fn dirs_home() -> PathBuf {
    env::var_os("HOME").map(PathBuf::from).unwrap_or_default()
}

fn main() {
    let args: Vec<String> = env::args().skip(1).collect();
    let preset = args.first().map(String::as_str).unwrap_or("doctor");
    let (label, tail): (String, Vec<String>) = match preset {
        "doctor" => ("doctor".into(), vec!["doctor".into()]),
        "spec" | "spec-check" => ("spec-check".into(), vec!["spec".into(), "check".into()]),
        "map" => ("map".into(), vec!["map".into()]),
        "explain" => ("explain".into(), vec!["explain".into()]),
        _ => (preset.to_string(), args.clone()),
    };

    let tool = find_rust_anything();
    let root = workspace_root();
    let output = Command::new(&tool).args(&tail).current_dir(&root).output();

    let output = match output {
        Ok(o) => o,
        Err(e) => {
            eprintln!("No se pudo ejecutar {}: {}", tool.display(), e);
            std::process::exit(2);
        }
    };

    let mut report = format!(
        "# rust-anything: {label}\n\nComando: `{} {}`\n\n",
        tool.display(),
        tail.join(" ")
    );
    report.push_str("## stdout\n\n");
    report.push_str(&String::from_utf8_lossy(&output.stdout));
    report.push_str("\n## stderr\n\n");
    report.push_str(&String::from_utf8_lossy(&output.stderr));
    print!("{report}");

    let stamp = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_secs())
        .unwrap_or(0);
    let dir = root.join("../Docs/analysis/verification");
    if let Err(e) = fs::create_dir_all(&dir) {
        eprintln!("No se pudo crear {}: {}", dir.display(), e);
    } else {
        let file = dir.join(format!("{label}-{stamp}.md"));
        if let Err(e) = fs::write(&file, report) {
            eprintln!("No se pudo escribir {}: {}", file.display(), e);
        } else {
            println!("Evidencia: {}", file.display());
        }
    }

    if !output.status.success() {
        std::process::exit(output.status.code().unwrap_or(1));
    }
}
