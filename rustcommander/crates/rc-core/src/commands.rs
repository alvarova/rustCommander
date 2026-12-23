//! Comandos internos `cm_*` / `em_*`, según el ancla `0x83a190`.
//!
//! Total Commander expone cientos de comandos; esta primera unidad reconoce los
//! que ya tiene la rebanada vertical y deja el resto como desconocido para que
//! la UI lo muestre en la barra de estado.

#[derive(Clone, Debug, PartialEq, Eq)]
pub enum Command {
    Refresh,
    SwitchPanel,
    SelectNext,
    SelectPrevious,
    SelectAll,
    SelectNone,
    Open,
    Clear,
    Exit,
    Unknown(String),
}

/// Analiza una línea de comandos: acepta `cm_REFRESH`, `cm_Refresh` y variantes
/// con espacios alrededor. Devuelve `None` si la línea está vacía.
pub fn parse(line: &str) -> Option<Command> {
    let raw = line.trim();
    if raw.is_empty() {
        return None;
    }
    let name = raw
        .strip_prefix("cm_")
        .or_else(|| raw.strip_prefix("em_"))
        .unwrap_or(raw);
    let cmd = match name.to_ascii_lowercase().as_str() {
        "refresh" => Command::Refresh,
        "switchpanel" | "switch" => Command::SwitchPanel,
        "selectnext" | "next" => Command::SelectNext,
        "selectprevious" | "previous" => Command::SelectPrevious,
        "selectall" | "all" => Command::SelectAll,
        "selectnone" | "deselectall" => Command::SelectNone,
        "open" | "enter" => Command::Open,
        "clear" => Command::Clear,
        "exit" | "quit" => Command::Exit,
        _ => Command::Unknown(raw.to_owned()),
    };
    Some(cmd)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn parses_known_commands_case_insensitively() {
        assert_eq!(parse(" cm_REFRESH "), Some(Command::Refresh));
        assert_eq!(parse("cm_Exit"), Some(Command::Exit));
        assert_eq!(parse("em_open"), Some(Command::Open));
        assert_eq!(parse("cm_SelectAll"), Some(Command::SelectAll));
        assert_eq!(parse("cm_SelectNone"), Some(Command::SelectNone));
        assert_eq!(parse(""), None);
    }

    #[test]
    fn keeps_unknown_commands_for_diagnostics() {
        assert_eq!(
            parse("cm_NotImplemented"),
            Some(Command::Unknown("cm_NotImplemented".into()))
        );
    }
}
