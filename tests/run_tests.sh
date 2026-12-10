#!/bin/bash
##
## EPITECH PROJECT, 2026
## antman
## File description:
## Round trip and error handling tests
##

ROOT=$(cd "$(dirname "$0")/.." && pwd)
ANTMAN=$ROOT/antman/antman
GIANTMAN=$ROOT/giantman/giantman
WORK=$(mktemp -d)
FAILED=0

trap 'rm -rf "$WORK"' EXIT
make -s -C "$ROOT" > /dev/null || exit 1

check() {
    if [ "$1" -ne 0 ]; then
        echo "KO  $2"
        FAILED=$((FAILED + 1))
    fi
}

type_of() {
    case "$1" in
        *.txt) echo 1 ;;
        *.html) echo 2 ;;
        *.ppm) echo 3 ;;
        *) echo 1 ;;
    esac
}

roundtrip() {
    "$ANTMAN" "$1" "$2" > "$WORK/packed" \
        && "$GIANTMAN" "$WORK/packed" "$2" > "$WORK/unpacked" \
        && cmp -s "$1" "$WORK/unpacked"
    check $? "round trip $(basename "$1") (type $2)"
    printf "%-24s type %d  %8d -> %8d bytes\n" "$(basename "$1")" "$2" \
        "$(wc -c < "$1")" "$(wc -c < "$WORK/packed")"
}

: > "$WORK/empty"
head -c 50000 /dev/urandom > "$WORK/random.bin"
head -c 300000 "$ANTMAN" > "$WORK/binary.bin"
for file in "$ROOT"/tests/files/* "$WORK/empty" "$WORK/random.bin" \
    "$WORK/binary.bin"; do
    roundtrip "$file" "$(type_of "$file")"
    roundtrip "$file" 3
done

"$ANTMAN" > /dev/null 2>&1; [ $? -eq 84 ]; check $? "no argument"
"$ANTMAN" "$WORK/missing" 1 > /dev/null 2>&1; [ $? -eq 84 ]
check $? "missing file"
"$ANTMAN" "$WORK" 1 > /dev/null 2>&1; [ $? -eq 84 ]; check $? "directory"
"$ANTMAN" "$WORK/empty" 7 > /dev/null 2>&1; [ $? -eq 84 ]; check $? "bad type"
printf '\007garbage' > "$WORK/garbage"
"$GIANTMAN" "$WORK/garbage" 1 > /dev/null 2>&1; [ $? -eq 84 ]
check $? "corrupted input"
chmod 400 "$WORK/random.bin"
roundtrip "$WORK/random.bin" 1

if [ "$FAILED" -eq 0 ]; then
    echo "All tests passed"
fi
exit "$FAILED"
