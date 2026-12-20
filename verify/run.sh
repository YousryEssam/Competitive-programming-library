#!/usr/bin/env bash
# Build every snippet and run the verification suite.
#
#   bash verify/run.sh              # compile check + all tests
#   bash verify/run.sh --no-compile # only the tests (faster while iterating)
#
# Exit status is 0 only when every snippet compiles and every test passes.
set -uo pipefail

cd "$(dirname "$0")/.."

CXX=${CXX:-g++}
STD=${STD:--std=c++17}
BIN=$(mktemp -d)
trap 'rm -rf "$BIN"' EXIT
status=0

if [ "${1:-}" != "--no-compile" ]; then
	echo "== compile check: every .cpp must build"
	while IFS= read -r -d '' f; do
		if ! "$CXX" "$STD" -Wall -Wextra -Werror=return-type -fsyntax-only "$f"; then
			echo "COMPILE FAIL: $f"
			status=1
		fi
	done < <(find . -name '*.cpp' -not -path './verify/*' -print0)
	[ "$status" -eq 0 ] && echo "compile check: ok"
	echo
fi

echo "== verification suite"
for t in verify/test_*.cpp; do
	name=$(basename "$t" .cpp)
	if ! "$CXX" "$STD" -O2 -Wall -Wextra -o "$BIN/$name" "$t"; then
		echo "BUILD FAIL: $t"
		status=1
		continue
	fi
	if ! timeout 120 "$BIN/$name"; then
		echo "TEST FAIL: $t"
		status=1
	fi
done

echo
if [ "$status" -eq 0 ]; then echo "all checks passed"; else echo "some checks failed"; fi
exit "$status"
