# Superficie funcional — TOTALCMD64.EXE (etapa 2)

> Archivo histórico: conserva rutas y afirmaciones de su etapa original.
> Consultar el [estado actual](../project/STATUS.md) y la [migración](../development/DOCUMENTATION.md).

Fecha: 2026-12-21
Sujeto: `referencia/TOTALCMD64.EXE` (SHA-256 `cfb4e7f0…cfd56a`), Total Commander 11.51 x64.
Entradas: `analysis/rizin/*.json`, recursos PE leídos con `rizin iRj`, `analysis/extract_surface.py`.

## Resumen

Se recuperaron los recursos de UI y se construyó un mapa *texto de UI → funciones*.
El hallazgo estructural más importante es que **los seis formularios RCDATA están
escritos con Lazarus/LCL** (`LCLVersion 0.9.27`), no con Delphi VCL: aparecen
`TMyLabel`, `TMyListBox`, `TMyComboBox`, `TMySpeedButton`, `TResolutionFix`,
`TPage` y `TExtendedNotebook`. El ejecutable es Delphi/Borland por el linker,
pero incorpora código/forms LCL. Esto condiciona el port: habrá que reproducir
comportamiento LCL (anclas `akTop/akLeft/akRight`, `ChildSizing`, `ModalResult`),
no solo VCL.

## 1. Manifiesto (`RT_MANIFEST #1`)

Extraído a `analysis/resources/manifest.xml`.

| Campo | Valor |
|---|---|
| `assemblyIdentity` | `Ghisler.Totalcmd64.exe`, versión `5.1.0.0`, `amd64` |
| `requestedExecutionLevel` | `asInvoker`, `uiAccess=false` |
| `dpiAware` | `true` (por proceso, no por monitor) |
| `supportedOS` | Vista, Win7, Win8, Win8.1, Win10/11 (GUIDs `{e2011457…}` … `{8e0f7a12…}`) |
| Dependencia | `Microsoft.Windows.Common-Controls` v6.0.0.0, `publicKeyToken=6595b64144ccf1df` |

No pide privilegios de administrador; el port puede mantener el mismo manifiesto.

## 2. RT_STRING

86 bloques `RT_STRING` → IDs `0..1375`; **1070 entradas no vacías**.
Artefacto: `analysis/resources/rt_string.json` (`id`, `block`, `index`, `text`).

Temas detectados (ejemplos literales):

| IDs | Tema |
|---|---|
| 0–15 | Confirmaciones de archivos: `Do you really want to delete the selected file %s?`, `&Overwrite;&All;&Skip;&Cancel`, `Target already exists:\r%s…` |
| 16–25 | Selección y búsqueda: `Specify file type, e.g. *.txt, or RegEx with leading '<'…`, `No matches found!`, `Expand selection` |
| variables | Errores de red/FTP, mensajes de plugin, filtros (`*.tab`, `.lng`, `.mnu`) y cadenas de comando (`cm_`, `em_`) |

Los IDs son estables y constituyen el contrato de texto más conveniente para el
port: conviene mantener la numeración y cargar desde un archivo de idioma.

## 3. Formularios DFM (RCDATA)

Artefactos: `analysis/resources/dfm/*.dfm` (crudos), `forms.json` (árbol parseado),
`forms_summary.json` (clases, eventos, captions).

| Formulario | Clases / controles | Eventos clave | Captions |
|---|---|---|---|
| `TCalendarPopupForm` | `TCalendarPopupForm`, `TCalendar` | `FormCreate`, `FormClose`, `FormDeactivate`, `CalendarDblClick`, `CalendarKeyDown` | `CalendarPopupForm` |
| `TDupeSelForm` | `TMyLabel`×7, `TMyComboBox`×8, `TButton`×11, `TTabSheet`×2, `TMyCheckBox`×3, `TMyListBox` | (parseo parcial) | `Select duplicate files`, `Select by &name/extension:`, `Select by date/&time:`, `Select by file si&ze:`, `Select folders by &pattern:` |
| `TFindDialogForm` | `TLabel`, `TEdit`, `TButton`×3, `TCheckBox`×3, `TRadioGroup` | `FormCreate`, `EditFindChange` | `Find`, `Text to find`, `Find more`, `Whole words only`, `Case sensitive`, `Direction`, `Search entire file`, `Help` |
| `THistoryForm` | `THistoryForm` | (parseo parcial) | `PathSelForm` |
| `TPluginSelForm` | `TMyLabel`, `TMyListBox`×2, `TPluginSelForm` | `FormClose`, `FormCloseQuery`, `FormCreate`, `Panel1Resize`, `categorylistClick/DrawItem`, `identifierlistClick/DblClick/DrawItem/KeyDown/MouseDown/MouseUp` | `Choose plugin property`, `&Plugins:`, `&Properties:` |
| `TReplaceDialogForm` | `TLabel`×2, `TEdit`×2, `TButton`×5, `TCheckBox`×3, `TRadioGroup` | (sin eventos en DFM) | `Replace text`, `Text to find`, `Replace with`, `Find more`, `Replace`, `Replace all`, `Whole words only`, `Case sensitive` |

El parser implementa `TReader` (`TValueType`, `shortstr`, `vaInt8/16/32`,
`vaIdent`, `vaSet`, `vaCollection`, `vaWString`, prefijo Lazarus `0xF1`).
Cuatro de seis formularios se consumen al 100 %; `TDupeSelForm` y
`TPluginSelForm` quedan parciales por propiedades binarias/custom que se
registran como `errors` en `forms_summary.json` (no afectan a los captions).

## 4. Plantillas de diálogo

Artefacto: `analysis/resources/dialogs.json` (crudos en `dialogs/`).

| Recurso | Formato | Título | Controles |
|---|---|---|---|
| `DOWNDLG` | `DLGTEMPLATEEX` | `Total Commander` | 11: `-`, `msctls_progress32`, `0%`, `Pause`, `Foreground`, `Speed limit`, `k/s` |
| `DOWNDLGLIST1` / `DOWNDLGLIST1W` | `DLGTEMPLATEEX` | `Total Commander` | 10: barra de progreso, `0%`, `+`, `-`, `&Pause`, `Speed limit` |
| `DOWNDLGLIST2` / `DOWNDLGLIST2W` | `DLGTEMPLATEEX` | `Total Commander` | 12: dos barras de progreso, `0%`, `+`, `-` … (`DOWNDLGLIST2` queda truncado por 4 bytes al final del recurso) |
| `LAZ_PIC_DIALOG_TEMPLATE` | `DLGTEMPLATE` | (vacío) | plantilla LCL de 300×145 |
| `WAITBACKGNDDLG2` | `DLGTEMPLATE` | (vacío) | `Click on Close when the temporary file can be deleted!`, `Close`, `F2 Background` |

Son diálogos de descarga/progreso: no definen la ventana principal, pero dan
el vocabulario y la estructura de los controles de Transferencia/FTP.

## 5. Mapa UI → funciones

`analysis/rizin/string_refs.json` asocia cada función con el *texto* de los
strings que referencia. Se invirtió a
`analysis/resources/string_to_funcs.json` (3658 textos con una o más funciones),
y se enriquecieron 3128 strings UTF-16/UTF-8 de `.data`/`.rsrc` en
`ui_strings.json`: **1548 quedaron con al menos una función asociada**.

Ejemplos por tema: `ftp://`, `ftps://`, `ftpes://` (37 cadenas FTP), `FINDFIRST`,
`FINDNEXT`, `Find text:`, `Search text too long!`, `LOADSEARCH`, `OPENBARMENU `,
`INITMENUPOPUP `, `[DirMenu]`, `Internal (no plugins)`, `*.* | pluginst.inf`,
`bytes/s`, `kbytes/s`, `Error setting the following attribute:\r`.

## 6. RTTI

566 nombres de clase `T*` en el inventario de strings. Los más frecuentes:
`TResolutionFix` (70), `TPage` (31), `TMyRadioButton` (30), `TImage` (19),
`TPanel` (16), `TMySpeedButton` (11), `TEdit` (9), `TTimer` (8),
`TExtendedNotebook` (6), `TOwnerdrawPanel` (6), `TDLG2FILEACTIONMIN`,
`TVERSIONINFODLG`, `TBUTTONCHANGEDLG`, `TONEBUTTONCHANGEDLG`.
Sirven como nombres de clases para el port y confirman el componente LCL.

## 7. Nombres tentativos de anclas

| Dirección | Nombre propuesto | Evidencia (strings referenciados) |
|---|---|---|
| `0x404030` | `InitApplication` / `WinMain` | `11.51`, `DpiPerScreen`, `FontQuality`, `TApplication`, `ghisler.default`, `INSTALLDRIVER` |
| `0xa102a0` | `SslOpenSslBinding` | `BIO_new`, `BIO_read`, `EVP_sha256`, `OPENSSL_sk_num`, `CRYPTO_set_locking_callback` |
| `0xa95bf0` | `FtpControlConnection` | `HTTP/1.1`, `AUTH SSL`, `AUTH TLS`, `ACCT`, `ANONYMOUS`, `password...` |
| `0x955670` | `ThemePainter` | `OpenThemeData`, `DrawThemeBackground`, `BeginBufferedPaint` |
| `0xad3990` | `TxtToHtmlConverter` | `<!--`, `</body>`, `<style`, `<blockquote` |
| `0x83a190` | `CommandAndAliasParser` | `cm_`, `em_`, `%p%n`, `APPENDTABS`, `.mnu`, `.tab` |
| `0x87a980` | `TiffDecoder` | `SamplesPerPixel`, `BitsPerSample`, `FillOrder`, mensajes CMYK |
| `0x78a380` | `FileSystemPluginApi` | `FsFindFirst`, `FsExecuteFile`, `FsExtractCustomIcon`, `FsSetCryptCallback` |
| `0xa5ae30` | `TokenizerRtfText` | `ANYBUT`, `ANYDIGIT`, `BOLML`, `EOLML`, `BOUND` |
| `0x638bc0` | `FileTypeAssociations` | `*.bmp *.jpg *.jpeg *.png *.gif`, `*.mp2 *.mp3 *.mp4 *.mkv`, `*.avi *.wav` |
| `0x527bc0` | `WindowsVersionDetector` | `1607, Anniversary 2016`, `1909, Fall 2019`, `%d.%d (Build %d)` |
| `0xaa9b10` | `WinsockBinding` | `WSAStartup`, `getaddrinfo`, `accept`, `bind`, `closesocket` |
| `0x8533d0` | `VariantSupport` | `Variant` |

## 8. Límites y siguiente etapa

- `string_refs.json` solo guarda el texto referenciado, no la dirección exacta,
  por lo que un mismo texto compartido es ambiguo; el mapa es orientativo.
- Ghidra headless (JDK 25) está inicializado para producir pseudocódigo de
  estas anclas: `analysis/ghidra/decompiled_anchors.c` y
  `analysis/ghidra/ghidra_functions.csv`.
- Siguiente hito: **rebanada vertical** arranque (`entry0 → 0x419860 → 0x404030`)
  → ventana principal → panel de archivos, contrastando pseudocódigo Ghidra con
  el grafo de rizin; después sí construir el workspace RustCommander.
