#!/usr/bin/env bash
# Genera compile_commands.json a partir del Makefile (para clangd / editores),
# sin depender de herramientas externas como `bear`: se apoya en `make -Bn`
# para capturar las invocaciones reales de compilacion de cada .cpp.
set -euo pipefail
cd "$(dirname "$0")"

tmpfile="$(mktemp)"
trap 'rm -f "$tmpfile"' EXIT

make -Bn > "$tmpfile"

python3 - "$tmpfile" "$(pwd)" <<'PYEOF'
import json
import re
import sys

log_path, project_dir = sys.argv[1], sys.argv[2]
entries = []

with open(log_path) as f:
    for line in f:
        line = line.strip()
        if not line.startswith("clang++") or " -c " not in line:
            continue
        match = re.search(r"-c (\S+) -o (\S+)", line)
        if not match:
            continue
        src_file = match.group(1)
        entries.append({
            "directory": project_dir,
            "command": line,
            "file": src_file,
        })

with open("compile_commands.json", "w") as f:
    json.dump(entries, f, indent=2)

print(f"compile_commands.json generado con {len(entries)} entradas")
PYEOF
