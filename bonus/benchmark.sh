#!/bin/bash
##
## EPITECH PROJECT, 2026
## antman
## File description:
## Compares antman with gzip, bzip2 and xz on a folder of files
##

ROOT=$(cd "$(dirname "$0")/.." && pwd)
WORK=$(mktemp -d)

trap 'rm -rf "$WORK"' EXIT
if [ $# -ne 1 ] || [ ! -d "$1" ]; then
    echo "USAGE: $0 <folder>"
    exit 84
fi
make -s -C "$ROOT" > /dev/null || exit 84

percent() {
    awk -v part="$1" -v total="$2" 'BEGIN { printf "%6.2f%%", 100 * part / total }'
}

printf "%-26s %10s %10s %8s %8s %8s %8s\n" file size antman ratio \
    gzip bzip2 xz
for file in "$1"/*; do
    case "$file" in
        *.html) type=2 ;;
        *.ppm) type=3 ;;
        *) type=1 ;;
    esac
    size=$(wc -c < "$file")
    [ "$size" -eq 0 ] && continue
    "$ROOT/antman/antman" "$file" "$type" > "$WORK/packed"
    "$ROOT/giantman/giantman" "$WORK/packed" "$type" > "$WORK/unpacked"
    cmp -s "$file" "$WORK/unpacked" || echo "MISMATCH: $file"
    packed=$(wc -c < "$WORK/packed")
    printf "%-26s %10d %10d %8s %8s %8s %8s\n" "$(basename "$file")" \
        "$size" "$packed" "$(percent "$packed" "$size")" \
        "$(percent "$(gzip -9c "$file" | wc -c)" "$size")" \
        "$(percent "$(bzip2 -9c "$file" | wc -c)" "$size")" \
        "$(percent "$(xz -9c "$file" | wc -c)" "$size")"
done
