#!/bin/bash
set -eu

CC="${CC:-gcc}"
CFLAGS="${CFLAGS:--Wall -Wextra -Werror -std=gnu11}"
BIN="$(mktemp /tmp/test_vector_push.XXXXXX)"
trap 'rm -f "${BIN}"' EXIT

${CC} ${CFLAGS} -Isrc tools/test_vector_push.c src/display.c -o "${BIN}"
"${BIN}"
