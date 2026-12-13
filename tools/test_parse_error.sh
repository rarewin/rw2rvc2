#!/bin/bash

set -u

RW2RVC2="${1:-./release/rw2rvc2}"
FAILED=0

check_case() {
	local name="$1"
	local input="$2"
	local expected_substr="$3"
	shift 3

	local stderr_file
	stderr_file=$(mktemp)

	"$RW2RVC2" "$input" > /dev/null 2> "$stderr_file"
	local rc=$?

	if [ "$rc" -eq 0 ]; then
		printf 'test_%s => \e[1;31mNG\e[m: expected non-zero exit code, got 0\n' "$name"
		rm -f "$stderr_file"
		FAILED=1
		return
	fi

	if ! grep -Fq -- "$expected_substr" "$stderr_file"; then
		printf "test_%s => \e[1;31mNG\e[m: expected stderr to contain '%s'\n" "$name" "$expected_substr"
		cat "$stderr_file"
		rm -f "$stderr_file"
		FAILED=1
		return
	fi

	local forbidden
	for forbidden in "$@"; do
		if grep -Fq -- "$forbidden" "$stderr_file"; then
			printf "test_%s => \e[1;31mNG\e[m: stderr unexpectedly contains '%s'\n" "$name" "$forbidden"
			cat "$stderr_file"
			rm -f "$stderr_file"
			FAILED=1
			return
		fi
	done

	printf 'test_%s => \e[1;32mOK\e[m\n' "$name"
	rm -f "$stderr_file"
}

check_case "identifier" \
'int main() {
    return 1 foo;
    int second_line_sentinel = 42;
}' \
"unexpect token: foo at line 2" \
"second_line_sentinel" "foo;"

check_case "decimal" \
'int main() {
    return 1 12345;
    int after_dec_sentinel = 0;
}' \
"unexpect token: 12345 at line 2" \
"after_dec_sentinel" "12345;"

check_case "hex" \
'int main() {
    return 1 0x1a;
    int after_hex_sentinel = 0;
}' \
"unexpect token: 0x1a at line 2" \
"after_hex_sentinel" "0x1a;"

check_case "octal" \
'int main() {
    return 1 077;
    int after_oct_sentinel = 0;
}' \
"unexpect token: 077 at line 2" \
"after_oct_sentinel" "077;"

check_case "multibyte_operator" \
'int main() {
    if += 1;
    int after_op_sentinel = 0;
}' \
"unexpect token: += at line 2" \
"after_op_sentinel"

check_case "keyword" \
'int main() {
    return 1
    return 2;
    int after_kw_sentinel = 0;
}' \
"unexpect token: return at line 3" \
"after_kw_sentinel" "return 2"

check_case "symbol" \
'int main() {
    if }
    int after_sym_sentinel = 0;
}' \
"unexpect token: } at line 2" \
"after_sym_sentinel"

check_case "eof" \
'int main() {
    return 0;' \
"unexpect token: EOF at line"

exit "$FAILED"
