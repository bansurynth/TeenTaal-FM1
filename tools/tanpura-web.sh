#!/bin/bash
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
make -C "$ROOT" build-host/tanpura_web_render build-host/tanpura_ref
exec python3 "$ROOT/tools/tanpura-web/server.py"
