#!/usr/bin/env bash
set -euo pipefail; cd "$(dirname "$0")/.."; mkdir -p reports/generated; ./build/siliconscope | tee reports/generated/demo.txt
