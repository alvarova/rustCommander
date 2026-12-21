#!/usr/bin/env python3
"""Etapa 2: superficie funcional de TOTALCMD64.EXE.

Extrae recursos PE (RT_STRING, DFM/RCDATA, RT_DIALOG, manifiesto) y construye
un indice de strings UTF-16 con sus referencias desde el call graph de rizin.
No modifica el binario; solo escribe artefactos en Docs/analysis/resources/.
"""
import json, os, struct, collections, re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.realpath(__file__))))
EXE = os.path.join(ROOT, 'referencia', 'TOTALCMD64.EXE')
OUT = os.path.join(ROOT, 'Docs', 'analysis', 'resources')
RZ = os.path.join(ROOT, 'Docs', 'analysis', 'rizin')
os.makedirs(OUT, exist_ok=True)

data = open(EXE, 'rb').read()
res = json.load(open('/tmp/opencode/resources.json')) if os.path.exists('/tmp/opencode/resources.json') else None
if res is None:
    raise SystemExit('Falta /tmp/opencode/resources.json (iRj)')

# ---------------------------------------------------------------- RT_STRING
rt = {}
for e in res:
    if e['type'] != 'STRING':
        continue
    block = int(e['name'])
    buf = data[e['paddr']:e['paddr']+e['size']]
    off = 0
    for i in range(16):
        if off + 2 > len(buf):
            break
        n = struct.unpack_from('<H', buf, off)[0]; off += 2
        if n == 0:
            continue
        txt = buf[off:off+n*2].decode('utf-16-le', 'replace'); off += n*2
        rt[str((block-1)*16 + i)] = {'id': (block-1)*16+i, 'block': block, 'index': i, 'text': txt}
json.dump(rt, open(os.path.join(OUT, 'rt_string.json'), 'w'), ensure_ascii=False, indent=1)
print('RT_STRING entries:', len(rt))

# ---------------------------------------------------------------- DFM (TReader)
class DFMReader:
    def __init__(self, b):
        self.b = b; self.p = 0; self.errors = []
    def u8(self):
        if self.p >= len(self.b): raise EOFError('u8')
        v = self.b[self.p]; self.p += 1; return v
    def i8(self):
        v = self.u8(); return v - 256 if v > 127 else v
    def u16(self):
        v = self.u8() | (self.u8() << 8); return v
    def i16(self):
        v = self.u16(); return v - 65536 if v > 32767 else v
    def u32(self):
        return self.u8() | (self.u8()<<8) | (self.u8()<<16) | (self.u8()<<24)
    def i32(self):
        v = self.u32(); return v - (1<<32) if v > 0x7fffffff else v
    def i64(self):
        v = 0
        for k in range(8): v |= self.u8() << (8*k)
        return v - (1<<64) if v > 0x7fffffffffffffff else v
    def shortstr(self):
        n = self.u8()
        raw = bytes(self.u8() for _ in range(n))
        try: return raw.decode('utf-8')
        except UnicodeDecodeError: return raw.decode('latin-1')
    def longstr(self, wide=False):
        n = self.u32()
        if wide:
            raw = bytes(self.u8() for _ in range(n*2))
            return raw.decode('utf-16-le', 'replace')
        raw = bytes(self.u8() for _ in range(n))
        try: return raw.decode('utf-8')
        except UnicodeDecodeError: return raw.decode('latin-1')
    def value(self):
        t = self.u8()
        if t == 0: return None                      # vaNull
        if t == 1:                                  # vaList
            out = []
            while self.p < len(self.b):
                v = self.value()
                if v is None: break
                out.append(v)
            return out
        if t == 2: return self.i8()                 # vaInt8
        if t == 3: return self.i16()                # vaInt16
        if t == 4: return self.i32()                # vaInt32
        if t == 5:                                  # vaExtended
            v = bytes(self.u8() for _ in range(10)); return {'extended': v.hex()}
        if t == 6: return self.shortstr()           # vaString
        if t == 7: return self.shortstr()           # vaIdent
        if t == 8: return False                     # vaFalse
        if t == 9: return True                      # vaTrue
        if t == 10:                                 # vaBinary
            n = self.u32(); b = bytes(self.u8() for _ in range(n))
            return {'binary_len': n, 'head': b[:24].hex()}
        if t == 11:                                 # vaSet
            s = []
            while True:
                x = self.shortstr()
                if not x: break
                s.append(x)
            return s
        if t == 12: return self.longstr()           # vaLString (bytes/utf8)
        if t == 13: return None                     # vaNil
        if t == 14:                                 # vaCollection
            items = []
            while self.p < len(self.b) and self.b[self.p] == 1:
                self.u8()  # vaList marker
                props = {}
                while True:
                    pn = self.shortstr()
                    if not pn: break
                    props[pn] = self.value()
                self.u8()  # end of item list (vaNull)
                items.append(props)
            self.u8()  # end of collection
            return items
        if t == 15: return struct.unpack('<f', bytes(self.u8() for _ in range(4)))[0]
        if t == 16: return self.i64() / 10000.0
        if t == 17: return struct.unpack('<d', bytes(self.u8() for _ in range(8)))[0]
        if t == 18: return self.longstr(wide=True)  # vaWString
        if t == 19: return self.i64()               # vaInt64
        if t == 20: return self.longstr()           # vaUTF8String
        if t == 21: return struct.unpack('<d', bytes(self.u8() for _ in range(8)))[0]
        self.errors.append('unknown value type 0x%02x @ %d' % (t, self.p-1))
        return '<unknown:0x%02x>' % t
    def obj(self, depth=0):
        first = self.u8()
        if first == 0: return None          # vaNull: fin de lista
        flags = None; childpos = None
        if first == 2:                      # vaInt8 + flags
            flags = self.u8()
            if flags & 0x01:
                childpos = self.value()
            cls = self.shortstr()
        elif first == 1:                    # raro: vaList
            cls = self.shortstr()
        elif first >= 0xf0:                 # prefijo Lazarus 0xF1 (flags en alto)
            flags = first & 0xf0
            cls = self.shortstr()
        else:                               # longitud directa
            self.p -= 1
            cls = self.shortstr()
        name = self.shortstr()
        o = {'class': cls, 'name': name, 'depth': depth, 'props': {}, 'children': []}
        if childpos is not None: o['childpos'] = childpos
        if flags is not None: o['flags'] = flags
        while True:
            pn = self.shortstr()
            if not pn: break
            try:
                o['props'][pn] = self.value()
            except Exception as ex:
                self.errors.append('prop %s: %s' % (pn, ex)); break
        while True:
            try:
                ch = self.obj(depth+1)
            except Exception as ex:
                self.errors.append('child: %s' % ex); break
            if ch is None: break
            o['children'].append(ch)
        return o

forms = {}
form_stats = {}
for e in res:
    if e['type'] != 'RCDATA':
        continue
    b = data[e['paddr']:e['paddr']+e['size']]
    r = DFMReader(b)
    try:
        assert bytes(b[:4]) == b'TPF0'
        r.p = 4
        tree = r.obj()
    except Exception as ex:
        print('DFM parse error', e['name'], ex)
        tree = None
    forms[e['name']] = tree
    classes = collections.Counter()
    events = []
    captions = []
    def walk(o):
        if not o: return
        classes[o['class']] += 1
        for k, v in o['props'].items():
            if k.startswith('On') and isinstance(v, str):
                events.append((o['name'], k, v))
            if k == 'Caption' and isinstance(v, str):
                captions.append(v)
        for c in o['children']: walk(c)
    walk(tree)
    form_stats[e['name']] = {'classes': dict(classes), 'events': events,
                             'captions': captions, 'errors': r.errors,
                             'bytes_consumed': r.p, 'size': len(b)}
json.dump(forms, open(os.path.join(OUT, 'forms.json'), 'w'), ensure_ascii=False, indent=1)
json.dump(form_stats, open(os.path.join(OUT, 'forms_summary.json'), 'w'), ensure_ascii=False, indent=1)
print('DFM forms parsed:', len(forms))

# ---------------------------------------------------------------- DIALOG templates
def read_word(b, p):
    return struct.unpack_from('<H', b, p)[0], p+2
def read_dword(b, p):
    return struct.unpack_from('<I', b, p)[0], p+4
def descriptor(b, p):
    v, p = read_word(b, p)
    if v == 0: return '', p
    if v == 0xffff:
        atom, p = read_word(b, p)
        return '#%d' % atom, p
    chars = [chr(v)]
    while True:
        v, p = read_word(b, p)
        if v == 0: break
        chars.append(chr(v))
    return ''.join(chars), p

dialogs = {}
for e in res:
    if e['type'] != 'DIALOG': continue
    b = data[e['paddr']:e['paddr']+e['size']]
    p = 0
    try:
        ver, pv = read_word(b, p); sig, ps = read_word(b, pv)
        extended = (ver == 1 and sig == 0xffff)   # DLGTEMPLATEEX
        p = ps
        if extended:
            helpid, p = read_dword(b, p)
            ex, p = read_dword(b, p)
            style, p = read_dword(b, p)
        else:
            style, p = read_dword(b, 0); ex, p = read_dword(b, p)
        cdit, p = read_word(b, p)
        x, p = read_word(b, p); y, p = read_word(b, p)
        cx, p = read_word(b, p); cy, p = read_word(b, p)
        menu, p = read_word(b, p); wcls, p = read_word(b, p)
        title, p = descriptor(b, p)
        ptsize = None; typeface = None
        if style & 0x40 or style & 0x80:
            ptsize, p = read_word(b, p)
            if extended and (style & 0x80):   # DS_SHELLFONT: peso + itálica + charset
                weight, p = read_word(b, p)
                italic = b[p]; charset = b[p+1]; p += 2
            typeface, p = descriptor(b, p)
        items = []
        for i in range(cdit):
            p = (p + 3) & ~3
            if extended:
                ihelp, p = read_dword(b, p)
                iex, p = read_dword(b, p)
                istyle, p = read_dword(b, p)
            else:
                istyle, p = read_dword(b, p); iex, p = read_dword(b, p)
            ix, p = read_word(b, p); iy, p = read_word(b, p)
            icx, p = read_word(b, p); icy, p = read_word(b, p)
            if extended:
                cid, p = read_dword(b, p)
            else:
                cid, p = read_word(b, p)
            icls, p = descriptor(b, p); ititle, p = descriptor(b, p)
            extra, p = read_word(b, p); p += extra
            items.append({'id': cid, 'class': icls, 'text': ititle,
                          'style': hex(istyle), 'rect': [ix, iy, icx, icy]})
        dialogs[e['name']] = {'format': 'DLGTEMPLATEEX' if extended else 'DLGTEMPLATE',
                              'style': hex(style), 'title': title, 'rect': [x, y, cx, cy],
                              'font': [ptsize, typeface], 'items': items}
    except Exception as ex:
        dialogs[e['name']] = {'error': str(ex)}
json.dump(dialogs, open(os.path.join(OUT, 'dialogs.json'), 'w'), ensure_ascii=False, indent=1)
print('Dialogs parsed:', len(dialogs))

# ---------------------------------------------------------------- UI strings + xrefs
strings = json.load(open(os.path.join(RZ, 'strings.json')))
srefs = json.load(open(os.path.join(RZ, 'string_refs.json')))
# string_refs.json mapea funcion -> LISTA DE TEXTO DE STRINGS referenciadas.
text_to_funcs = collections.defaultdict(list)
for fn, refs in srefs.items():
    for t in refs:
        if isinstance(t, str) and t not in text_to_funcs[t]:
            text_to_funcs[t].append(fn)
json.dump(text_to_funcs, open(os.path.join(OUT, 'string_to_funcs.json'), 'w'),
          ensure_ascii=False, indent=1)
print('strings con funciones asociadas:', len(text_to_funcs))

ui = [s for s in strings if s.get('type') in ('utf16le', 'utf8')
      and s.get('section') in ('.data', '.rsrc')]
for s in ui:
    s['funcs'] = text_to_funcs.get(s.get('string', ''), [])[:12]
json.dump(ui, open(os.path.join(OUT, 'ui_strings.json'), 'w'), ensure_ascii=False, indent=1)
print('UTF16/UTF8 strings indexed:', len(ui),
      'with xrefs:', sum(1 for s in ui if s['funcs']))
