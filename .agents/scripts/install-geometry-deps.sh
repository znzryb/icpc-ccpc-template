#!/usr/bin/env bash
# On-demand installer for Python dependencies used by script/geometry.py and
# template-check/geometry/run.py (PyYAML + Shapely).
set -euo pipefail

if ! python3 -c "import yaml, shapely" >/dev/null 2>&1; then
  echo "==> Installing PyYAML and Shapely..."
  python3 -m pip install --quiet pyyaml shapely
fi

python3 -c "import yaml, shapely; print(f'Geometry Python deps ready: PyYAML {yaml.__version__}, Shapely {shapely.__version__}')"
