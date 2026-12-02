#!/usr/bin/env bash
# Triage AFL crashes into reproducible, deduplicated report directories.
set -euo pipefail

crash_dir=${1:?usage: $0 AFL_CRASH_DIRECTORY [REPORT_DIRECTORY]}
report_dir=${2:-reports}
target=${TARGET:-./msp-afl-asan}
timeout_s=${TIMEOUT:-5}
mkdir -p "$report_dir"

if [[ ! -x "$target" ]]; then
    echo "Target '$target' is not executable. Run 'make asan' or set TARGET." >&2
    exit 2
fi
target_abs=$(cd "$(dirname "$target")" && pwd)/$(basename "$target")
shopt -s nullglob
inputs=("$crash_dir"/id:*)
if ((${#inputs[@]} == 0)); then
    echo "No AFL crash files in $crash_dir" >&2
    exit 0
fi

for input in "${inputs[@]}"; do
    log=$(mktemp)
    set +e
    if command -v timeout >/dev/null 2>&1; then
        timeout "$timeout_s" "$target" < "$input" >"$log.out" 2>"$log"
    else
        perl -e 'alarm shift; exec @ARGV' "$timeout_s" "$target" < "$input" >"$log.out" 2>"$log"
    fi
    exit_code=$?
    set -e
    if (( exit_code == 0 )); then
        rm -f "$log" "$log.out"
        continue
    fi
    signature=$(sed -E -e 's/0x[0-9a-f]+/ADDR/g' -e 's/:[0-9]+/:LINE/g' "$log" | rg -m 12 'ERROR:|SUMMARY:|#[0-9]+|runtime error:|Assertion failed:' | shasum -a 256 | awk '{print $1}' || true)
    signature=${signature:-exit-$exit_code}
    out="$report_dir/$signature"
    [[ -e "$out" ]] && { rm -f "$log" "$log.out"; continue; }
    mkdir -p "$out"
    cp "$input" "$out/reproducer.bin"
    mv "$log" "$out/stderr.txt"
    mv "$log.out" "$out/stdout.txt"
    {
        echo '# MSP parser fuzz finding'
        echo
        echo "- AFL input: $(basename "$input")"
        echo "- Exit status: $exit_code"
        echo
        echo '## Reproduce'
        echo
        echo '```sh'
        echo 'make asan'
        echo "$target_abs < reproducer.bin"
        echo '```'
    } > "$out/REPORT.md"
done
