#!/bin/sh
# Checks the product code against the course rules (section 8 of the grading rules):
# a violation scores zero, so run this before every submission: `make check`.
# It is a grep, so it can miss things; it does not replace reading the rules.
cd "$(dirname "$0")/.." || exit 1
status=0
product="include lib tools/cli"

# Prints the matches of an extended regex in the product code, then fails with
# the message if there were any. Matches are judged by output, not grep's exit code.
fail_on() {
    matches=$(grep -rnE "$1" $product 2>/dev/null)
    if [ -n "$matches" ]; then
        echo "$matches"
        echo "check_rules: FAIL - $2"
        status=1
    fi
}

fail_on '#[[:space:]]*include[[:space:]]*<(unistd|windows|winsock|winsock2|termios|conio|fcntl|dirent|io|process|pthread|sys/[a-z_]+)\.h>' \
    "OS API header (above)"
fail_on 'std::system|(^|[^A-Za-z_:.])system[[:space:]]*\(|popen|exec[lv]p?[[:space:]]*\(' \
    "runs an external program (above)"
fail_on '__attribute__|__builtin|__declspec|(^|[^A-Za-z_])asm[[:space:]]*\(|__asm|#[[:space:]]*pragma' \
    "compiler extension (above)"
fail_on '<(sys/socket|netinet/[a-z]+|arpa/inet|netdb)\.h>|socket[[:space:]]*\(|curl' \
    "network code (above)"
fail_on 'gtest' \
    "gtest used in product code; it is allowed in tests/ only (above)"

# Non-ASCII characters in source files can break builds on Windows code pages.
nonascii=$(LC_ALL=C grep -rl '[^	 -~]' include lib tools tests --include='*.h' --include='*.cpp' 2>/dev/null)
if [ -n "$nonascii" ]; then
    echo "check_rules: WARNING - non-ASCII characters in source files:"
    echo "$nonascii"
fi

[ $status -eq 0 ] && echo "check_rules: OK"
exit $status
