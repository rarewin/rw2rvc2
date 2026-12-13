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

	timeout 5 "$RW2RVC2" "$input" > /dev/null 2> "$stderr_file"
	local rc=$?

	if [ "$rc" -eq 124 ]; then
		printf 'test_%s => \e[1;31mNG\e[m: timed out\n' "$name"
		rm -f "$stderr_file"
		FAILED=1
		return
	fi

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

check_ok_case() {
	local name="$1"
	local input="$2"

	local stderr_file
	stderr_file=$(mktemp)

	timeout 5 "$RW2RVC2" "$input" > /dev/null 2> "$stderr_file"
	local rc=$?

	if [ "$rc" -eq 124 ]; then
		printf 'test_%s => \e[1;31mNG\e[m: timed out\n' "$name"
		rm -f "$stderr_file"
		FAILED=1
		return
	fi

	if [ "$rc" -ne 0 ]; then
		printf 'test_%s => \e[1;31mNG\e[m: expected exit code 0, got %d\n' "$name" "$rc"
		cat "$stderr_file"
		rm -f "$stderr_file"
		FAILED=1
		return
	fi

	printf 'test_%s => \e[1;32mOK\e[m\n' "$name"
	rm -f "$stderr_file"
}

check_error_case "duplicate_uninitialized" \
	'int a; int a; int main() { return 0; }' \
	"redefinition of global variable: a"

check_error_case "duplicate_initialized" \
	'int a = 1; int a = 2; int main() { return a; }' \
	"redefinition of global variable: a"

check_error_case "duplicate_comma_decl" \
	'int a, a; int main() { return 0; }' \
	"redefinition of global variable: a"

check_error_case "duplicate_across_func_param" \
	'int a; int f(int a) { return a; } int a; int main() { return f(1) + a; }' \
	"redefinition of global variable: a"

check_ok_case "same_name_as_func_param" \
	'int f(int a) { return a; } int a; int main() { return f(1) + a; }'

check_ok_case "distinct_comma_decl" \
	'int a, b; int main() { return a + b; }'

exit "$FAILED"
