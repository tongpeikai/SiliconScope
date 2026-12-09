#!/usr/bin/env bash
set -euo pipefail; cd "$(dirname "$0")/.."; mkdir -p reports/generated; ./build/siliconscope > reports/generated/demo.txt; test -s reports/generated/benchmarks.csv
