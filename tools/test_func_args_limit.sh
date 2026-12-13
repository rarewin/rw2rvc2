#!/bin/bash

set -u

RW2RVC2="${1:-./release/rw2rvc2}"
FAILED=0

check_error_case() {
	local name="$1"
	local input="$2"
	local expected_substr="$3"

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

	printf 'test_%s => \e[1;32mOK\e[m\n' "$name"
	rm -f "$stderr_file"
}

check_error_case "func_def_9_params" \
'int f(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9) { return p9; }' \
"too many parameters"

check_error_case "func_def_16_params" \
'int f(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11, int p12, int p13, int p14, int p15, int p16) { return p16; }' \
"too many parameters"

check_error_case "func_call_9_args" \
'int main() { return f(1, 2, 3, 4, 5, 6, 7, 8, 9); }' \
"too many arguments"

check_error_case "func_call_16_args" \
'int main() { return f(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16); }' \
"too many arguments"

exit "$FAILED"
