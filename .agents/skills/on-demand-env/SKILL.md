---
name: on-demand-env
description: Install heavy LaTeX (XeLaTeX/minted/CJK fonts/poppler) or geometry Python test dependencies (PyYAML/Shapely) on demand in Linux cloud environments. Use before compiling any .tex file to PDF or running script/geometry.py or template-check/geometry/run.py when those tools are not yet installed.
---

# On-Demand Environment Setup (Cloud Linux)

To keep new cloud sessions starting in < 1 second, heavy dependencies are **not** pre-installed at container boot. Install only what the current task actually needs using the idempotent scripts below (also symlinked into `~/.local/bin/`).

## 1. Compiling LaTeX / PDF (`template-main.tex`, `atcoder-template/`, `TemporaryPrint/`)

Run once when a task needs `xelatex`, `./script/build.sh`, `TemporaryPrint/*/build.sh`, or `pdftoppm`/`pdfinfo`:

```bash
setup-latex-env
# or directly: bash .agents/scripts/install-latex.sh
```

What it installs and configures (idempotent; skips `apt-get` if already present):
- TeX Live (`texlive-xetex`, `texlive-lang-chinese`, `texlive-latex-extra`, `texlive-pictures`, `texlive-fonts-recommended`, `texlive-plain-generic`), `python3-pygments`, `fonts-noto-cjk`, `poppler-utils`.
- Generates `~/.local/share/fonts/KaitiSC.otf` from `FandolKai-Regular.otf` so the repo's `ItalicFont={Kaiti SC}` compiles cleanly on Linux with 0 missing characters.
- Adds a local `~/texmf/tex/latex/minted/minted.sty` compatibility shim for TeX Live 2023 (`minted` v2) so `-output-directory=out` works without modifying any `.tex` file.

After running `setup-latex-env`, build normally:

```bash
./script/build.sh                                   # rebuilds out/template-main.pdf
./script/build.sh TemporaryPrint/dsu/dsu_temporary_print
```

## 2. Geometry Sync & Regression Tests (`script/geometry.py`, `template-check/geometry/run.py`)

Run once when a task touches `sections/13_geometry.tex` or runs geometry tests:

```bash
setup-geometry-deps
# or directly: bash .agents/scripts/install-geometry-deps.sh
```

On Linux without macOS Espanso installed, seed a temporary `.yml` from `archive/` to run the full 23-snippet compile matrix + 1930 Shapely oracle suite:

```bash
cp archive/espanso_geometry_20260920_before_slim.yml.txt /tmp/geom.yml
python3 script/geometry.py --espanso /tmp/geom.yml --write-espanso
python3 template-check/geometry/run.py --espanso /tmp/geom.yml
rm -f /tmp/geom.yml
```

## 3. Standalone C++ Checks (`template-check/`)

`g++`, `clang++`, and `cmake` are pre-installed in the cloud image; no extra setup step is required.
