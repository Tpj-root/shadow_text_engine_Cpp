#!/usr/bin/env bash
set -euo pipefail
cmake -S . -B build
cmake --build build -j"$(nproc)"
echo
echo "Testing .... "
sleep 3
clear
cd build && ./shadow_text_engine

