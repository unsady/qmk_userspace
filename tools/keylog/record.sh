#!/bin/sh
# Appends key events from the Ferris console to a daily log outside the repo.
# Run in a spare terminal; reconnects when the keyboard is replugged.
set -eu

dir="${FERRIS_KEYLOG_DIR:-$HOME/.local/share/ferris-keylog}"
mkdir -p "$dir"
echo "Logging to $dir" >&2

while true; do
    qmk console 2>/dev/null | while IFS= read -r line; do
        case "$line" in
            *"kl "*) echo "kl ${line#*kl }" >> "$dir/$(date +%F).log" ;;
        esac
    done
    sleep 2
done
