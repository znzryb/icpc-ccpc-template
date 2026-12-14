#!/usr/bin/env bash
# Lightweight cloud environment bootstrap (<1s).
# Heavy toolchains (TeX Live, Python geometry test deps) are installed on demand
# via setup-latex-env / setup-geometry-deps so new sessions start immediately.
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"

# Non-interactive shells source ~/.bashrc via BASH_ENV; remove any early-return guard.
if [[ -f "$HOME/.bashrc" ]]; then
  sed -i '/case \$- in/,/esac/d' "$HOME/.bashrc" 2>/dev/null || true
fi

mkdir -p "$HOME/.local/bin"

PATH_LINE='export PATH="$HOME/.local/bin:$PATH"'
touch "$HOME/.bashrc"
grep -qxF "$PATH_LINE" "$HOME/.bashrc" || echo "$PATH_LINE" >> "$HOME/.bashrc"

chmod +x \
  "$REPO_ROOT/.agents/scripts/install-latex.sh" \
  "$REPO_ROOT/.agents/scripts/install-geometry-deps.sh"

ln -sfn "$REPO_ROOT/.agents/scripts/install-latex.sh" "$HOME/.local/bin/setup-latex-env"
ln -sfn "$REPO_ROOT/.agents/scripts/install-geometry-deps.sh" "$HOME/.local/bin/setup-geometry-deps"

echo "Bootstrap complete. On-demand installers linked in ~/.local/bin:"
echo "  - setup-latex-env      (XeLaTeX + minted + CJK fonts + poppler-utils)"
echo "  - setup-geometry-deps  (PyYAML + Shapely for geometry verification)"
