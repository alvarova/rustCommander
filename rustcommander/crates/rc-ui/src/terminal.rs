//! Pane de terminal (RC-016): PTY real vía `portable-pty` y parser VT
//! propio acotado a las secuencias comunes de una shell interactiva
//! (cursor, borrado, SGR con colores 16/256/RGB, scroll y pantalla alterna).
//! Fuera de alcance v1: regiones de scroll, caracteres anchos/compatibles
//! (cada `char` ocupa una celda) y persistencia entre sesiones.
use eframe::egui::{Color32, Key, Modifiers};
use portable_pty::{Child, CommandBuilder, MasterPty, PtySize};
use std::collections::VecDeque;
use std::io::{Read, Write};
use std::path::Path;
use std::sync::mpsc::{Receiver, channel};

pub(crate) const TERMINAL_FONT_SIZE: f32 = 13.0;
const MAX_SCROLLBACK: usize = 1000;

#[derive(Clone, Copy, PartialEq, Eq, Default)]
pub struct Style {
    pub fg: Option<Color32>,
    pub bg: Option<Color32>,
    pub bold: bool,
    pub dim: bool,
    pub italic: bool,
    pub underline: bool,
    pub reverse: bool,
}

#[derive(Clone)]
pub struct Cell {
    pub ch: char,
    pub style: Style,
}

impl Default for Cell {
    fn default() -> Self {
        Self {
            ch: ' ',
            style: Style::default(),
        }
    }
}

#[derive(Clone)]
struct Screen {
    grid: Vec<Vec<Cell>>,
    cx: usize,
    cy: usize,
    saved: (usize, usize),
    wrap: bool,
}

impl Screen {
    fn new(cols: usize, rows: usize) -> Self {
        Self {
            grid: vec![vec![Cell::default(); cols]; rows.max(1)],
            cx: 0,
            cy: 0,
            saved: (0, 0),
            wrap: false,
        }
    }

    fn cols(&self) -> usize {
        self.grid.first().map_or(0, Vec::len)
    }

    fn rows(&self) -> usize {
        self.grid.len()
    }

    fn blank_line(&self) -> Vec<Cell> {
        vec![Cell::default(); self.cols()]
    }

    fn resize(&mut self, cols: usize, rows: usize) {
        let cols = cols.max(1);
        let rows = rows.max(1);
        for line in &mut self.grid {
            line.resize(cols, Cell::default());
        }
        while self.grid.len() < rows {
            let blank = vec![Cell::default(); cols];
            self.grid.push(blank);
        }
        self.grid.truncate(rows);
        self.cx = self.cx.min(cols - 1);
        self.cy = self.cy.min(rows - 1);
    }

    fn clear_all(&mut self) {
        let blank = self.blank_line();
        for line in &mut self.grid {
            *line = blank.clone();
        }
        self.cx = 0;
        self.cy = 0;
        self.wrap = false;
    }
}

enum Parse {
    Ground,
    Esc,
    Inter,
    Csi { priv_: bool, params: Vec<u8> },
    Osc,
    OscEsc,
}

pub struct TermView {
    pub lines: Vec<Vec<Cell>>,
    pub cursor: Option<(usize, usize)>,
}

pub struct TermState {
    main: Screen,
    alt: Option<Screen>,
    scrollback: VecDeque<Vec<Cell>>,
    style: Style,
    app_cursor_keys: bool,
    parse: Parse,
    utf8: Vec<u8>,
    view_up: usize,
    master: Box<dyn MasterPty + Send>,
    writer: Box<dyn Write + Send>,
    child: Box<dyn Child + Send + Sync>,
    rx: Receiver<Vec<u8>>,
    exited: bool,
}

impl Drop for TermState {
    fn drop(&mut self) {
        let _ = self.child.kill();
        let _ = self.child.wait();
    }
}

fn color16(i: u8) -> Color32 {
    match i {
        0 => Color32::from_rgb(0, 0, 0),
        1 => Color32::from_rgb(205, 49, 49),
        2 => Color32::from_rgb(13, 188, 121),
        3 => Color32::from_rgb(229, 229, 16),
        4 => Color32::from_rgb(36, 114, 200),
        5 => Color32::from_rgb(188, 63, 188),
        6 => Color32::from_rgb(17, 168, 205),
        7 => Color32::from_rgb(229, 229, 229),
        8 => Color32::from_rgb(127, 127, 127),
        9 => Color32::from_rgb(255, 85, 85),
        10 => Color32::from_rgb(85, 255, 85),
        11 => Color32::from_rgb(255, 255, 85),
        12 => Color32::from_rgb(85, 85, 255),
        13 => Color32::from_rgb(255, 85, 255),
        14 => Color32::from_rgb(85, 255, 255),
        _ => Color32::from_rgb(255, 255, 255),
    }
}

fn color256(n: u8) -> Color32 {
    if n < 16 {
        return color16(n);
    }
    if n >= 232 {
        let v = 8 + 10 * (n - 232);
        return Color32::from_rgb(v, v, v);
    }
    let n = n - 16;
    let levels = [0u8, 95, 135, 175, 215, 255];
    Color32::from_rgb(
        levels[(n / 36) as usize],
        levels[((n / 6) % 6) as usize],
        levels[(n % 6) as usize],
    )
}

impl TermState {
    pub fn spawn(cwd: &Path, cols: u16, rows: u16) -> Result<Self, String> {
        let shell = std::env::var("SHELL")
            .ok()
            .filter(|s| !s.is_empty())
            .unwrap_or_else(|| "/bin/sh".to_owned());
        let mut cmd = CommandBuilder::new(shell);
        cmd.args(["-i"]);
        cmd.cwd(cwd);
        cmd.env("TERM", "xterm-256color");
        let pair = portable_pty::native_pty_system()
            .openpty(PtySize {
                rows,
                cols,
                pixel_width: 0,
                pixel_height: 0,
            })
            .map_err(|e| e.to_string())?;
        let portable_pty::PtyPair { master, slave } = pair;
        let child = slave.spawn_command(cmd).map_err(|e| e.to_string())?;
        drop(slave);
        let writer = master.take_writer().map_err(|e| e.to_string())?;
        let mut reader = master.try_clone_reader().map_err(|e| e.to_string())?;
        let (tx, rx) = channel::<Vec<u8>>();
        std::thread::spawn(move || {
            let mut buf = [0u8; 4096];
            loop {
                match reader.read(&mut buf) {
                    Ok(0) | Err(_) => break,
                    Ok(n) => {
                        if tx.send(buf[..n].to_vec()).is_err() {
                            break;
                        }
                    }
                }
            }
        });
        Ok(Self {
            main: Screen::new(cols as usize, rows as usize),
            alt: None,
            scrollback: VecDeque::new(),
            style: Style::default(),
            app_cursor_keys: false,
            parse: Parse::Ground,
            utf8: Vec::new(),
            view_up: 0,
            master,
            writer,
            child,
            rx,
            exited: false,
        })
    }

    pub fn is_exited(&self) -> bool {
        self.exited
    }

    /// Drena la salida disponible del PTY hacia la pantalla. Devuelve si llegó algo.
    pub fn poll(&mut self) -> bool {
        let mut got = false;
        loop {
            match self.rx.try_recv() {
                Ok(bytes) => {
                    self.feed(&bytes);
                    got = true;
                }
                Err(std::sync::mpsc::TryRecvError::Empty) => break,
                Err(std::sync::mpsc::TryRecvError::Disconnected) => {
                    if !self.exited {
                        self.exited = true;
                        self.feed(b"\r\n[proceso terminado]\r\n");
                        got = true;
                    }
                    break;
                }
            }
        }
        got
    }

    pub fn write_input(&mut self, bytes: &[u8]) {
        let _ = self.writer.write_all(bytes);
        let _ = self.writer.flush();
    }

    pub fn resize(&mut self, cols: usize, rows: usize) {
        let cols = cols.max(1);
        let rows = rows.max(1);
        if self.main.cols() == cols && self.main.rows() == rows {
            return;
        }
        self.main.resize(cols, rows);
        if let Some(alt) = &mut self.alt {
            alt.resize(cols, rows);
        }
        let _ = self.master.resize(PtySize {
            rows: rows as u16,
            cols: cols as u16,
            pixel_width: 0,
            pixel_height: 0,
        });
    }

    /// Desplaza la vista hacia arriba (+, al historial) o abajo (–, al vivo).
    pub fn scroll_view(&mut self, up_lines: i32) {
        if self.alt.is_some() {
            return;
        }
        let max = self.scrollback.len();
        let next = self.view_up as i64 + up_lines as i64;
        self.view_up = next.clamp(0, max as i64) as usize;
    }

    fn active(&self) -> &Screen {
        match &self.alt {
            Some(alt) => alt,
            None => &self.main,
        }
    }

    fn active_mut(&mut self) -> &mut Screen {
        match &mut self.alt {
            Some(alt) => alt,
            None => &mut self.main,
        }
    }

    pub fn cursor_pos(&self) -> (usize, usize) {
        let scr = self.active();
        (scr.cx, scr.cy)
    }

    /// Ventana visible de `visible_rows` filas (historial + pantalla activa).
    pub fn view(&self, visible_rows: usize) -> TermView {
        let visible_rows = visible_rows.max(1);
        if self.alt.is_some() {
            let scr = self.active();
            let cursor = (scr.cy, scr.cx);
            return TermView {
                lines: scr.grid.clone(),
                cursor: Some(cursor),
            };
        }
        let up = self.view_up.min(self.scrollback.len());
        let total = self.scrollback.len() + self.main.rows();
        let start = total.saturating_sub(visible_rows + up);
        let mut lines: Vec<Vec<Cell>> = Vec::with_capacity(visible_rows);
        for i in start..(start + visible_rows).min(total) {
            if i < self.scrollback.len() {
                lines.push(self.scrollback[i].clone());
            } else {
                lines.push(self.main.grid[i - self.scrollback.len()].clone());
            }
        }
        while lines.len() < visible_rows {
            lines.insert(0, vec![Cell::default(); self.main.cols()]);
        }
        let cursor = if up == 0 {
            Some((self.main.cy, self.main.cx))
        } else {
            None
        };
        TermView { lines, cursor }
    }

    #[cfg(test)]
    fn line_text(line: &[Cell]) -> String {
        line.iter()
            .map(|c| c.ch)
            .collect::<String>()
            .trim_end()
            .to_owned()
    }

    #[cfg(test)]
    pub fn grid_text(&self) -> String {
        self.active()
            .grid
            .iter()
            .map(|l| Self::line_text(l))
            .collect::<Vec<_>>()
            .join("\n")
    }

    #[cfg(test)]
    pub fn all_text(&self) -> String {
        if self.alt.is_some() {
            return self.grid_text();
        }
        let mut parts: Vec<String> = self.scrollback.iter().map(|l| Self::line_text(l)).collect();
        parts.extend(self.main.grid.iter().map(|l| Self::line_text(l)));
        parts.join("\n")
    }

    fn linefeed(&mut self) {
        if self.active().cy + 1 < self.active().rows() {
            self.active_mut().cy += 1;
            return;
        }
        let blank = self.active().blank_line();
        let top = self.active_mut().grid.remove(0);
        self.active_mut().grid.push(blank);
        if self.alt.is_none() {
            self.scrollback.push_back(top);
            while self.scrollback.len() > MAX_SCROLLBACK {
                self.scrollback.pop_front();
            }
        }
    }

    fn put_char(&mut self, c: char) {
        if self.active().cols() == 0 {
            return;
        }
        if self.active().wrap {
            self.active_mut().wrap = false;
            self.active_mut().cx = 0;
            self.linefeed();
        }
        let style = self.style;
        let scr = self.active_mut();
        let (cx, cy) = (scr.cx, scr.cy);
        if cy < scr.rows() && cx < scr.cols() {
            scr.grid[cy][cx] = Cell { ch: c, style };
        }
        if cx + 1 >= scr.cols() {
            scr.wrap = true;
        } else {
            scr.cx = cx + 1;
        }
    }

    fn erase_line_range(&mut self, from: usize, to: usize) {
        let scr = self.active_mut();
        let cy = scr.cy.min(scr.rows().saturating_sub(1));
        if cy >= scr.rows() {
            return;
        }
        let to = to.min(scr.cols());
        for cell in &mut scr.grid[cy][from.min(to)..to] {
            *cell = Cell::default();
        }
    }

    fn csi(&mut self, priv_: bool, params: &[u8], final_byte: char) {
        let parsed: Vec<Option<i64>> = if params.is_empty() {
            vec![]
        } else {
            String::from_utf8_lossy(params)
                .split(';')
                .map(|p| {
                    let p = p.split(':').next().unwrap_or("");
                    if p.is_empty() { None } else { p.parse().ok() }
                })
                .collect()
        };
        let n = |i: usize, default: i64| -> usize {
            parsed
                .get(i)
                .copied()
                .flatten()
                .filter(|v| *v > 0)
                .unwrap_or(default) as usize
        };
        let cols = self.active().cols().max(1);
        let rows = self.active().rows().max(1);
        match final_byte {
            'A' | 'B' | 'C' | 'D' | 'E' | 'F' | 'G' | 'H' | 'f' | 'd' | 'e' | '`' => {
                let scr = self.active_mut();
                scr.wrap = false;
                match final_byte {
                    'A' => scr.cy = scr.cy.saturating_sub(n(0, 1)),
                    'B' | 'e' => scr.cy = (scr.cy + n(0, 1)).min(rows - 1),
                    'C' => scr.cx = (scr.cx + n(0, 1)).min(cols - 1),
                    'D' => scr.cx = scr.cx.saturating_sub(n(0, 1)),
                    'E' => {
                        scr.cy = (scr.cy + n(0, 1)).min(rows - 1);
                        scr.cx = 0;
                    }
                    'F' => {
                        scr.cy = scr.cy.saturating_sub(n(0, 1));
                        scr.cx = 0;
                    }
                    'G' | '`' => scr.cx = (n(0, 1) - 1).min(cols - 1),
                    'd' => scr.cy = (n(0, 1) - 1).min(rows - 1),
                    _ => {
                        scr.cy = (n(0, 1) - 1).min(rows - 1);
                        scr.cx = (n(1, 1) - 1).min(cols - 1);
                    }
                }
            }
            'J' => {
                let mode = n(0, 0);
                let scr = self.active_mut();
                match mode {
                    0 => {
                        let (cx, cy) = (scr.cx, scr.cy);
                        let blank = scr.blank_line();
                        for cell in &mut scr.grid[cy][cx..] {
                            *cell = Cell::default();
                        }
                        for line in &mut scr.grid[cy + 1..] {
                            *line = blank.clone();
                        }
                    }
                    1 => {
                        let (cx, cy) = (scr.cx, scr.cy);
                        let blank = scr.blank_line();
                        for line in &mut scr.grid[..cy] {
                            *line = blank.clone();
                        }
                        for cell in &mut scr.grid[cy][..=cx.min(cols - 1)] {
                            *cell = Cell::default();
                        }
                    }
                    _ => scr.clear_all(),
                }
                if mode == 3 {
                    self.scrollback.clear();
                }
            }
            'K' => {
                let mode = n(0, 0);
                let (cols, cx) = (cols, self.active().cx);
                let (from, to) = match mode {
                    1 => (0, cx + 1),
                    2 => (0, cols),
                    _ => (cx, cols),
                };
                self.erase_line_range(from, to);
            }
            'X' => {
                let cx = self.cursor_pos().0;
                self.erase_line_range(cx, (cx + n(0, 1)).min(cols));
            }
            '@' => {
                let scr = self.active_mut();
                let (cx, cy) = (scr.cx, scr.cy);
                let count = n(0, 1);
                let line = &mut scr.grid[cy];
                for _ in 0..count.min(cols - cx) {
                    line.insert(cx, Cell::default());
                }
                line.truncate(cols);
            }
            'P' => {
                let scr = self.active_mut();
                let (cx, cy) = (scr.cx, scr.cy);
                let count = n(0, 1);
                let line = &mut scr.grid[cy];
                for _ in 0..count {
                    if cx < line.len() {
                        line.remove(cx);
                    }
                    line.push(Cell::default());
                }
            }
            'L' => {
                let scr = self.active_mut();
                let cy = scr.cy;
                let blank = scr.blank_line();
                for _ in 0..n(0, 1) {
                    if cy < scr.rows() {
                        scr.grid.insert(cy, blank.clone());
                        scr.grid.truncate(rows);
                    }
                }
            }
            'M' if priv_ => {}
            'M' => {
                let scr = self.active_mut();
                let cy = scr.cy;
                let blank = scr.blank_line();
                for _ in 0..n(0, 1) {
                    if cy < scr.rows() {
                        scr.grid.remove(cy);
                        scr.grid.push(blank.clone());
                    }
                }
            }
            'S' => {
                for _ in 0..n(0, 1) {
                    let scr = self.active_mut();
                    let top = scr.grid.remove(0);
                    let blank = scr.blank_line();
                    scr.grid.push(blank);
                    let _ = top;
                }
            }
            'T' => {
                for _ in 0..n(0, 1) {
                    let scr = self.active_mut();
                    let blank = scr.blank_line();
                    scr.grid.insert(0, blank);
                    scr.grid.truncate(rows);
                }
            }
            's' => {
                let scr = self.active_mut();
                scr.saved = (scr.cx, scr.cy);
            }
            'u' => {
                let scr = self.active_mut();
                let (cx, cy) = scr.saved;
                scr.cx = cx.min(cols - 1);
                scr.cy = cy.min(rows - 1);
                scr.wrap = false;
            }
            'm' if !priv_ => self.sgr(&parsed),
            'h' | 'l' if priv_ => {
                let set = final_byte == 'h';
                self.private_modes(&parsed, set);
            }
            _ => {}
        }
    }

    fn private_modes(&mut self, params: &[Option<i64>], set: bool) {
        for p in params.iter().flatten() {
            match *p {
                1 => self.app_cursor_keys = set,
                47 | 1047 | 1049 => {
                    if set && self.alt.is_none() {
                        let (cols, rows) = (self.main.cols(), self.main.rows());
                        self.alt = Some(Screen::new(cols, rows));
                    } else if !set {
                        self.alt = None;
                    }
                }
                _ => {}
            }
        }
    }

    fn sgr(&mut self, params: &[Option<i64>]) {
        let list: Vec<i64> = if params.is_empty() {
            vec![0]
        } else {
            params.iter().map(|p| p.unwrap_or(0)).collect()
        };
        let mut i = 0;
        while i < list.len() {
            match list[i] {
                0 => self.style = Style::default(),
                1 => self.style.bold = true,
                2 => self.style.dim = true,
                3 => self.style.italic = true,
                4 => self.style.underline = true,
                7 => self.style.reverse = true,
                22 => {
                    self.style.bold = false;
                    self.style.dim = false;
                }
                23 => self.style.italic = false,
                24 => self.style.underline = false,
                27 => self.style.reverse = false,
                30..=37 => self.style.fg = Some(color16((list[i] - 30) as u8)),
                38 | 48 => {
                    let is_fg = list[i] == 38;
                    let color = if i + 1 < list.len() && list[i + 1] == 5 {
                        if i + 2 < list.len() {
                            i += 2;
                            Some(color256(list[i].clamp(0, 255) as u8))
                        } else {
                            None
                        }
                    } else if i + 1 < list.len() && list[i + 1] == 2 {
                        if i + 4 < list.len() {
                            let c = Color32::from_rgb(
                                list[i + 2].clamp(0, 255) as u8,
                                list[i + 3].clamp(0, 255) as u8,
                                list[i + 4].clamp(0, 255) as u8,
                            );
                            i += 4;
                            Some(c)
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    if is_fg {
                        self.style.fg = color;
                    } else {
                        self.style.bg = color;
                    }
                }
                39 => self.style.fg = None,
                40..=47 => self.style.bg = Some(color16((list[i] - 40) as u8)),
                49 => self.style.bg = None,
                90..=97 => self.style.fg = Some(color16((list[i] - 90 + 8) as u8)),
                100..=107 => self.style.bg = Some(color16((list[i] - 100 + 8) as u8)),
                _ => {}
            }
            i += 1;
        }
    }

    fn feed_char(&mut self, c: char) {
        let state = std::mem::replace(&mut self.parse, Parse::Ground);
        match state {
            Parse::Ground => match c {
                '\x1b' => self.parse = Parse::Esc,
                '\r' => {
                    let scr = self.active_mut();
                    scr.cx = 0;
                    scr.wrap = false;
                }
                '\n' | '\x0b' | '\x0c' => {
                    self.active_mut().wrap = false;
                    self.linefeed();
                }
                '\x08' => {
                    let scr = self.active_mut();
                    scr.cx = scr.cx.saturating_sub(1);
                    scr.wrap = false;
                }
                '\t' => {
                    let scr = self.active_mut();
                    let next = (scr.cx / 8 + 1) * 8;
                    scr.cx = next.min(scr.cols().saturating_sub(1));
                    scr.wrap = false;
                }
                c if c >= '\x20' && c != '\x7f' => self.put_char(c),
                _ => {}
            },
            Parse::Esc => match c {
                '[' => {
                    self.parse = Parse::Csi {
                        priv_: false,
                        params: Vec::new(),
                    }
                }
                ']' | 'P' | '_' | '^' => self.parse = Parse::Osc,
                '7' => {
                    let scr = self.active_mut();
                    scr.saved = (scr.cx, scr.cy);
                }
                '8' => {
                    let scr = self.active_mut();
                    let (cx, cy) = scr.saved;
                    scr.cx = cx;
                    scr.cy = cy;
                }
                'D' => self.linefeed(),
                'E' => {
                    self.active_mut().cx = 0;
                    self.linefeed();
                }
                'M' => {
                    let scr = self.active_mut();
                    if scr.cy == 0 {
                        let rows = scr.rows();
                        let blank = scr.blank_line();
                        scr.grid.insert(0, blank);
                        scr.grid.truncate(rows);
                    } else {
                        scr.cy -= 1;
                    }
                }
                'c' => {
                    self.style = Style::default();
                    self.app_cursor_keys = false;
                    self.alt = None;
                    self.active_mut().clear_all();
                }
                '\x1b' => self.parse = Parse::Esc,
                c if ('\x20'..='\x2f').contains(&c) => self.parse = Parse::Inter,
                _ => {}
            },
            Parse::Inter => {
                if let '\x20'..='\x2f' = c {
                    self.parse = Parse::Inter;
                }
            }
            Parse::Csi { priv_, mut params } => {
                if ('\x40'..='\x7e').contains(&c) {
                    let priv_ = priv_ || params.first() == Some(&b'?');
                    self.csi(priv_, &params, c);
                } else if params.is_empty() && c == '?' {
                    self.parse = Parse::Csi {
                        priv_: true,
                        params,
                    };
                } else {
                    params.push(c as u8);
                    self.parse = Parse::Csi { priv_, params };
                }
            }
            Parse::Osc => match c {
                '\x07' => {}
                '\x1b' => self.parse = Parse::OscEsc,
                _ => self.parse = Parse::Osc,
            },
            Parse::OscEsc => match c {
                '\\' => {}
                _ => {
                    self.parse = Parse::Esc;
                    self.feed_char(c);
                }
            },
        }
    }

    pub fn feed(&mut self, bytes: &[u8]) {
        self.utf8.extend_from_slice(bytes);
        loop {
            match std::str::from_utf8(&self.utf8) {
                Ok(s) => {
                    let owned = s.to_owned();
                    self.utf8.clear();
                    for c in owned.chars() {
                        self.feed_char(c);
                    }
                    break;
                }
                Err(e) => {
                    let valid = e.valid_up_to();
                    if valid > 0 {
                        let owned = String::from_utf8_lossy(&self.utf8[..valid]).into_owned();
                        self.utf8.drain(..valid);
                        for c in owned.chars() {
                            self.feed_char(c);
                        }
                        continue;
                    }
                    match e.error_len() {
                        Some(_) => {
                            self.feed_char('\u{fffd}');
                            self.utf8.drain(..1);
                        }
                        None => break,
                    }
                }
            }
        }
    }

    /// Traduce una tecla de egui a los bytes que espera la PTY. Los
    /// caracteres imprimibles llegan aparte como eventos `Text` (con todos
    /// los modificadores, incluida AltGr: `|`/`@` no se duplican aquí).
    pub fn key_bytes(&self, key: Key, m: &Modifiers) -> Option<Vec<u8>> {
        if m.command || m.alt {
            return None;
        }
        if m.ctrl {
            let byte = match key {
                Key::A => Some(1),
                Key::B => Some(2),
                Key::C => Some(3),
                Key::D => Some(4),
                Key::E => Some(5),
                Key::F => Some(6),
                Key::G => Some(7),
                Key::H => Some(8),
                Key::I => Some(9),
                Key::J => Some(10),
                Key::K => Some(11),
                Key::L => Some(12),
                Key::M => Some(13),
                Key::N => Some(14),
                Key::O => Some(15),
                Key::P => Some(16),
                Key::Q => Some(17),
                Key::R => Some(18),
                Key::S => Some(19),
                Key::T => Some(20),
                Key::U => Some(21),
                Key::V => Some(22),
                Key::W => Some(23),
                Key::X => Some(24),
                Key::Y => Some(25),
                Key::Z => Some(26),
                Key::Backspace => Some(0x08),
                Key::Enter => Some(b'\r'),
                _ => None,
            };
            if byte.is_some() {
                return byte.map(|b| vec![b]);
            }
        }
        // Codificación xterm: 1 + shift·1 + alt·2 + ctrl·4.
        let modifier_param = 1 + (m.shift as u8) + ((m.alt as u8) << 1) + ((m.ctrl as u8) << 2);
        // Los parámetros modificados van antes de la letra final.
        let csi_letter = |letter: char| -> Vec<u8> {
            if modifier_param > 1 {
                format!("\x1b[1;{modifier_param}{letter}").into_bytes()
            } else if self.app_cursor_keys {
                format!("\x1bO{letter}").into_bytes()
            } else {
                format!("\x1b[{letter}").into_bytes()
            }
        };
        let tilde = |code: u8| -> Vec<u8> {
            if modifier_param > 1 {
                format!("\x1b[{code};{modifier_param}~").into_bytes()
            } else {
                format!("\x1b[{code}~").into_bytes()
            }
        };
        Some(match key {
            Key::Enter => vec![b'\r'],
            Key::Backspace => vec![0x7f],
            Key::Tab => vec![b'\t'],
            Key::Escape => vec![0x1b],
            Key::ArrowUp => csi_letter('A'),
            Key::ArrowDown => csi_letter('B'),
            Key::ArrowRight => csi_letter('C'),
            Key::ArrowLeft => csi_letter('D'),
            Key::Home => csi_letter('H'),
            Key::End => csi_letter('F'),
            Key::PageUp => tilde(5),
            Key::PageDown => tilde(6),
            Key::Insert => tilde(2),
            Key::Delete => tilde(3),
            Key::F1 => b"\x1bOP".to_vec(),
            Key::F2 => b"\x1bOQ".to_vec(),
            Key::F3 => b"\x1bOR".to_vec(),
            Key::F4 => b"\x1bOS".to_vec(),
            Key::F5 => tilde(15),
            Key::F6 => tilde(17),
            Key::F7 => tilde(18),
            Key::F8 => tilde(19),
            Key::F9 => tilde(20),
            Key::F10 => tilde(21),
            Key::F11 => tilde(23),
            Key::F12 => tilde(24),
            _ => return None,
        })
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn term(cols: usize, rows: usize) -> TermState {
        // Sin PTY: el canal queda abierto y vacío para siempre.
        let pair = portable_pty::native_pty_system()
            .openpty(PtySize {
                rows: rows as u16,
                cols: cols as u16,
                pixel_width: 0,
                pixel_height: 0,
            })
            .unwrap();
        let (_tx, rx) = channel::<Vec<u8>>();
        let writer = pair.master.take_writer().unwrap();
        TermState {
            main: Screen::new(cols, rows),
            alt: None,
            scrollback: VecDeque::new(),
            style: Style::default(),
            app_cursor_keys: false,
            parse: Parse::Ground,
            utf8: Vec::new(),
            view_up: 0,
            master: pair.master,
            writer,
            child: pair
                .slave
                .spawn_command(CommandBuilder::new("/bin/true"))
                .unwrap(),
            rx,
            exited: false,
        }
    }

    #[test]
    fn plain_text_crlf_wrap_and_scroll() {
        let mut t = term(5, 2);
        t.feed(b"abcdefg");
        let lines: Vec<_> = t.grid_text().lines().map(str::to_owned).collect();
        assert_eq!(lines, vec!["abcde", "fg"]);
        t.feed(b"\r\nXY\r\nZ");
        assert!(t.all_text().contains("abcde"), "{}", t.all_text());
        let lines: Vec<_> = t.grid_text().lines().map(str::to_owned).collect();
        assert_eq!(lines, vec!["XY", "Z"]);
        assert_eq!(t.scrollback.len(), 2);
    }

    #[test]
    fn cursor_movement_erase_and_tab() {
        let mut t = term(10, 2);
        t.feed(b"hello\x1b[2DX");
        assert_eq!(t.grid_text().lines().next().unwrap(), "helXo");
        t.feed(b"\x1b[2K");
        assert_eq!(t.grid_text().lines().next().unwrap(), "");
        t.feed(b"a\tb");
        // El cursor quedó en la columna 4 tras el borrado de línea.
        assert_eq!(t.grid_text().lines().next().unwrap(), "    a   b");
    }

    #[test]
    fn sgr_colors_standard_256_and_reset() {
        let mut t = term(10, 1);
        t.feed(b"\x1b[31mR\x1b[38;5;196mB\x1b[0mN");
        let line = &t.main.grid[0];
        assert_eq!(line[0].style.fg, Some(Color32::from_rgb(205, 49, 49)));
        assert_eq!(line[1].style.fg, Some(Color32::from_rgb(255, 0, 0)));
        assert_eq!(line[2].style.fg, None);
    }

    #[test]
    fn alternate_screen_roundtrip() {
        let mut t = term(10, 1);
        t.feed(b"main\x1b[?1049hALT\x1b[?1049l");
        assert_eq!(t.grid_text(), "main");
        assert_eq!(t.cursor_pos(), (4, 0));
    }

    #[test]
    fn key_translation_ctrl_arrows_and_app_mode() {
        let mut t = term(10, 2);
        assert_eq!(t.key_bytes(Key::C, &Modifiers::CTRL), Some(vec![3]));
        assert_eq!(t.key_bytes(Key::Enter, &Modifiers::NONE), Some(vec![b'\r']));
        assert_eq!(
            t.key_bytes(Key::ArrowUp, &Modifiers::NONE),
            Some(b"\x1b[A".to_vec())
        );
        assert_eq!(
            t.key_bytes(Key::ArrowUp, &Modifiers::CTRL),
            Some(b"\x1b[1;5A".to_vec())
        );
        t.feed(b"\x1b[?1h");
        assert_eq!(
            t.key_bytes(Key::ArrowDown, &Modifiers::NONE),
            Some(b"\x1bOB".to_vec())
        );
        assert_eq!(t.key_bytes(Key::A, &Modifiers::NONE), None);
    }

    #[test]
    fn key_translation_altgr_combos_yield_no_bytes() {
        // AltGr llega como Alt+Ctrl en Linux: el carácter (`@`, `|`, …) lo
        // aporta el evento `Text` del backend, no la traducción de tecla.
        let t = term(10, 2);
        let altgr = Modifiers {
            alt: true,
            ctrl: true,
            ..Modifiers::NONE
        };
        assert_eq!(t.key_bytes(Key::Num2, &altgr), None);
        assert_eq!(t.key_bytes(Key::Num1, &altgr), None);
        assert_eq!(t.key_bytes(Key::A, &altgr), None);
    }
}
