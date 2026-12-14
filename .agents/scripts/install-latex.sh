#!/usr/bin/env bash
# On-demand Linux installer for the XeLaTeX + minted + CJK toolchain used by this repo.
# Idempotent and safe to run multiple times.
set -euo pipefail

if [[ "$(uname -s)" != "Linux" ]]; then
  echo "setup-latex-env is intended for Linux cloud environments; skipping on $(uname -s)."
  exit 0
fi

SUDO=""
if [[ "$(id -u)" -ne 0 ]]; then
  SUDO="sudo"
fi

needs_apt=0
for cmd in xelatex pygmentize pdftoppm kpsewhich; do
  command -v "$cmd" >/dev/null 2>&1 || { needs_apt=1; break; }
done

if [[ "$needs_apt" -eq 0 ]]; then
  for texfile in ulem.sty minted.sty xeCJK.sty xeCJKfntef.sty forest.sty tcolorbox.sty FandolKai-Regular.otf; do
    kpsewhich "$texfile" >/dev/null 2>&1 || { needs_apt=1; break; }
  done
fi

if [[ "$needs_apt" -eq 1 ]]; then
  echo "==> Installing TeX Live, Pygments, CJK fonts, and poppler-utils..."
  $SUDO apt-get update -qq
  $SUDO DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
    texlive-xetex \
    texlive-lang-chinese \
    texlive-latex-extra \
    texlive-pictures \
    texlive-fonts-recommended \
    texlive-plain-generic \
    python3-pygments \
    fonts-noto-cjk \
    poppler-utils
fi

# 1) Provide "Kaiti SC" (macOS italic CJK font referenced in all .tex preambles)
#    by cloning FandolKai-Regular.otf with its OpenType name table set to "Kaiti SC".
#    XeTeX resolves fonts by embedded OpenType name table rather than fontconfig aliases.
KAITI_DST="$HOME/.local/share/fonts/KaitiSC.otf"
if [[ ! -f "$KAITI_DST" ]]; then
  FANDOL_KAI="$(kpsewhich FandolKai-Regular.otf)"
  echo "==> Generating local Kaiti SC font alias from $FANDOL_KAI..."
  python3 - "$FANDOL_KAI" "$KAITI_DST" <<'PY'
import pathlib, struct, sys

src = pathlib.Path(sys.argv[1])
dst = pathlib.Path(sys.argv[2])
dst.parent.mkdir(parents=True, exist_ok=True)
data = bytearray(src.read_bytes())

sfnt_ver, num_tables = struct.unpack_from('>4sH', data, 0)
tables = {}
for i in range(num_tables):
    off = 12 + i * 16
    tag, _, toff, tlen = struct.unpack_from('>4sIII', data, off)
    tables[tag] = data[toff:toff + tlen]

entries = [
    (1, 'Kaiti SC'),
    (2, 'Regular'),
    (3, 'KaitiSC-Alias'),
    (4, 'Kaiti SC'),
    (5, 'Version 1.0'),
    (6, 'KaitiSC-Regular'),
    (16, 'Kaiti SC'),
    (17, 'Regular'),
]
records = []
str_buf = bytearray()
for pid, eid, lang, enc in [(1, 0, 0, 'ascii'), (3, 1, 0x0409, 'utf-16-be')]:
    for nid, val in entries:
        b = val.encode(enc)
        records.append((pid, eid, lang, nid, len(b), len(str_buf)))
        str_buf.extend(b)
records.sort()
hdr = struct.pack('>HHH', 0, len(records), 6 + 12 * len(records))
rec_bytes = b''.join(struct.pack('>HHHHHH', *r) for r in records)
tables[b'name'] = bytes(hdr + rec_bytes + str_buf)

tags = sorted(tables.keys())
n = len(tags)
entry_sel = n.bit_length() - 1
search_range = (1 << entry_sel) * 16
range_shift = n * 16 - search_range
out = bytearray(struct.pack('>4sHHHH', sfnt_ver, n, search_range, entry_sel, range_shift))
dir_off = len(out)
out.extend(b'\x00' * (16 * n))

def checksum(b):
    pad = (-len(b)) % 4
    b2 = b + b'\x00' * pad
    vals = struct.unpack(f'>{len(b2) // 4}I', b2)
    return sum(vals) & 0xFFFFFFFF

head_off = None
for idx, tag in enumerate(tags):
    tdata = tables[tag]
    if tag == b'head':
        tdata = bytearray(tdata)
        struct.pack_into('>I', tdata, 8, 0)
        head_off = len(out)
        tdata = bytes(tdata)
    toff = len(out)
    tlen = len(tdata)
    csum = checksum(tdata)
    struct.pack_into('>4sIII', out, dir_off + idx * 16, tag, csum, toff, tlen)
    out.extend(tdata)
    if tlen % 4:
        out.extend(b'\x00' * (4 - tlen % 4))

adj = (0xB1B0AFBA - checksum(bytes(out))) & 0xFFFFFFFF
struct.pack_into('>I', out, head_off + 8, adj)
dst.write_bytes(out)
PY
  fc-cache -f "$HOME/.local/share/fonts"
fi

# 2) Compatibility patch for TeX Live 2023 minted v2 with `-output-directory=out`:
#    TeX Live 2025/2026 minted v3 auto-detects -output-directory; minted v2 requires
#    explicit `outputdir=out` unless patched in TEXMFHOME.
SYS_MINTED="$(kpsewhich --all minted.sty | grep -v "^$HOME/texmf/" | head -1 || true)"
LOCAL_MINTED="$HOME/texmf/tex/latex/minted/minted.sty"
if [[ -n "$SYS_MINTED" ]] && grep -qF '\let\minted@outputdir\@empty' "$SYS_MINTED"; then
  mkdir -p "$(dirname "$LOCAL_MINTED")"
  cp "$SYS_MINTED" "$LOCAL_MINTED"
  python3 - "$LOCAL_MINTED" <<'PY'
import pathlib, sys
p = pathlib.Path(sys.argv[1])
s = p.read_text()
old = r'\let\minted@outputdir\@empty'
new = old + '\n' + r'\IfFileExists{out/\jobname.log}{\def\minted@outputdir{out/}}{}'
if new not in s:
    p.write_text(s.replace(old, new, 1))
PY
fi

echo "==> LaTeX environment ready:"
xelatex --version | head -1
pygmentize -V
fc-list "Kaiti SC" | head -1
