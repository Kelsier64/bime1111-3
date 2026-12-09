#!/bin/sh
# End-to-end smoke test: builds ./main and drives one scripted kiosk session.
# Fails if the program does not exit cleanly or an expected message is missing.
# Run from anywhere: sh tools/smoke.sh
cd "$(dirname "$0")/.." || exit 1
make -s main || exit 1
# On Windows (MSYS2) the program is main.exe; a Linux build may leave ./main beside it.
program=./main
[ "$OS" = "Windows_NT" ] && program=./main.exe

out=$(printf '%s\n' "open 107" "a1x2 B1 #no cilantro, extra soup A9" "A3" "C2*100" "u" "pay" "b" \
    "sort rating" "open 999" "open 101" "b" "q" | "$program" --no-clear) || { echo "smoke: main failed"; exit 1; }

status=0
expect() {
    if ! printf '%s\n' "$out" | grep -qF -- "$1"; then
        echo "smoke: missing: $1"
        status=1
    fi
}
expect "Added: "
expect "Braised pork rice x2"
expect "note: no cilantro, extra soup"
expect "Error: No item A9."
expect "is sold out"
expect "Quantity must be a number 1-99: 'C2*100'"
expect "Removed the last item."
expect "Order #001 placed: 2 items, \$70."
expect "Sort: Rating descending"
expect "ID not found."
expect "This restaurant has no menu yet"
expect "Bye!"

# Every table row must be exactly kInnerWidth + 2 = 62 terminal columns.
# wc -L counts display columns with the system's own width table (UTF-8 locale).
wrong=$(printf '%s\n' "$out" | grep '^|' | while IFS= read -r row; do
    width=$(printf '%s' "$row" | LC_ALL=C.UTF-8 wc -L)
    [ "$width" = 62 ] || echo "$width columns: $row"
done)
if [ -n "$wrong" ]; then
    echo "smoke: table rows that are not 62 columns wide:"
    echo "$wrong"
    status=1
fi

[ $status -eq 0 ] && echo "smoke: OK"
exit $status
