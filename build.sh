#!/usr/bin/env bash
set -euo pipefail

# Builds the university management system to WebAssembly (dist/) for GitHub Pages.

ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT"

if ! command -v em++ >/dev/null 2>&1; then
  if [ -f "$ROOT/emsdk/emsdk_env.sh" ]; then
    # shellcheck disable=SC1091
    source "$ROOT/emsdk/emsdk_env.sh" >/dev/null
  else
    echo "em++ not found. Install emsdk first: https://emscripten.org/docs/getting_started/downloads.html" >&2
    exit 1
  fi
fi

# xterm-pty Emscripten bridge library
if [ ! -f emscripten-pty.js ]; then
  curl -fsSL -o emscripten-pty.js https://unpkg.com/xterm-pty/emscripten-pty.js
fi

rm -rf dist
mkdir -p dist

em++ Group30.cpp \
  program/program.cpp subject/subject.cpp lecturer/lecturer.cpp \
  faculty/faculty.cpp student/student.cpp utils/utils.cpp \
  -O2 \
  -sASYNCIFY \
  -sFORCE_FILESYSTEM \
  --js-library=emscripten-pty.js \
  -o dist/Group30.mjs

cp web/index.html dist/

echo "Build complete: dist/"
