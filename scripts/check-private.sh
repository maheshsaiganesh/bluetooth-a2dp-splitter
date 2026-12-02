#!/bin/sh
# Look for personal data before publishing: Bluetooth/MAC addresses, IP
# addresses, e-mail addresses and home-folder paths, in the tracked source
# files (default) or in the files given (e.g. built firmware: dist/*).
#   sh scripts/check-private.sh            check the repo
#   sh scripts/check-private.sh dist/*     check built binaries
# Exits 1 and lists the hits if anything looks personal.
cd "$(dirname "$0")/.."
PATTERN='([0-9A-Fa-f]{2}[:-]){5}[0-9A-Fa-f]{2}|\b([0-9]{1,3}\.){3}[0-9]{1,3}\b|[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}|/Users/[^/ ]+|/home/[^/ ]+|[Cc]:\\\\Users\\\\'
# Known-good matches: BTstack's licence contact, placeholder addresses, the
# all-zero address BTstack replaces with the real one, and the placeholder MACs
# in the Pico W radio's own firmware (cyw43-driver NVRAM, in every Pico W build).
ALLOW='contact@bluekitchen-gmbh.com|00:00:00:00:00:00|00:A0:50:b5:59:5e|00:90:4c:c5:12:38|you@example.com|noreply|/home/runner|/Users/you'
if [ $# -eq 0 ]; then
    if git rev-parse --git-dir >/dev/null 2>&1; then
        FILES=$( (git ls-files; git ls-files --others --exclude-standard) | grep -v '^scripts/check-private.sh$')
    else
        FILES=$(find . -type f ! -path './.git/*' ! -path '*/build*' ! -path './dist/*' ! -path './third_party/*' ! -name check-private.sh)
    fi
    HITS=$(echo "$FILES" | tr '\n' '\0' | xargs -0 grep -nIE "$PATTERN" 2>/dev/null | grep -vE "$ALLOW")
else
    HITS=$(for f in "$@"; do strings "$f" | grep -nE "$PATTERN" | grep -vE "$ALLOW" | sed "s|^|$f:|"; done)
fi
if [ -n "$HITS" ]; then
    echo "Possible personal data found - check before publishing:"
    echo "$HITS"
    exit 1
fi
echo "No personal data patterns found."
