#!/usr/bin/env python3
"""Genera rc-core/src/rt_strings.rs desde los RT_STRING extraídos del EXE."""
import json, os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.realpath(__file__))))
SRC = os.path.join(ROOT, 'Docs', 'analysis', 'resources', 'rt_string.json')
DST = os.path.join(ROOT, 'rustcommander', 'crates', 'rc-core', 'src', 'rt_strings.rs')

def rust_str(s):
    out = []
    for ch in s:
        o = ord(ch)
        if ch == '\\': out.append('\\\\')
        elif ch == '"': out.append('\\"')
        elif ch == '\n': out.append('\\n')
        elif ch == '\r': out.append('\\r')
        elif ch == '\t': out.append('\\t')
        elif o == 0: out.append('\\0')
        elif o < 32 or 0x7f <= o <= 0x9f: out.append('\\u{%x}' % o)
        else: out.append(ch)
    return '"' + ''.join(out) + '"'

rt = json.load(open(SRC, encoding='utf-8'))
items = sorted(((int(k), v['text']) for k, v in rt.items()), key=lambda p: p[0])
with open(DST, 'w', encoding='utf-8') as f:
    f.write('//! Tabla RT_STRING de TOTALCMD64.EXE (Total Commander 11.51 x64).\n')
    f.write('//! Generada por `Docs/analysis/gen_rt_strings.py`; no editar a mano.\n')
    f.write('//! Fuente: `Docs/analysis/resources/rt_string.json` (86 bloques, %d entradas).\n\n' % len(items))
    f.write('pub const RT_STRINGS: &[(u16, &str)] = &[\n')
    for ident, text in items:
        f.write('    (%d, %s),\n' % (ident, rust_str(text)))
    f.write('];\n\n')
    f.write('''/// Devuelve el texto asociado al ID de recurso RT_STRING.
pub fn text(id: u16) -> Option<&'static str> {
    RT_STRINGS
        .binary_search_by_key(&id, |(key, _)| *key)
        .ok()
        .map(|index| RT_STRINGS[index].1)
}

/// IDs convenientes de la primera pantalla de confirmaciones del original.
pub mod ids {
    pub const ACCESS_DENIED: u16 = 0;
    pub const DELETE_FILE: u16 = 6;
    pub const DELETE_DIR: u16 = 7;
    pub const DELETE_MANY: u16 = 8;
    pub const OVERWRITE: u16 = 12;
    pub const NO_MATCHES: u16 = 17;
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn known_ids_resolve() {
        assert!(text(ids::OVERWRITE).unwrap().contains("Target already exists"));
        assert_eq!(text(0xffff), None);
    }
}
''')
print('Generadas %d entradas en %s' % (len(items), DST))
