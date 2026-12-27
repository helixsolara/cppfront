#!/usr/bin/env bash
# Added by the helixsolara/cppfront fork: run Dafny on the verification tests
# and compare what cppfront -verify says with the kept results.
#
#   ./run-verify-tests.sh <cppfront> [-u]
#
# Dafny is found as cppfront finds it (CPPFRONT_DAFNY or PATH). Without it
# the tests are skipped, with exit code 77. -u rewrites the kept results.

if [[ $# -lt 1 ]]; then
    echo "usage: $0 <cppfront> [-u]" >&2
    exit 2
fi
cppfront=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
update=$2
if [[ ! -x $cppfront ]]; then
    echo "no cppfront at $1" >&2
    exit 2
fi
cd "$(dirname "$0")" || exit 2

dafny=${CPPFRONT_DAFNY:-dafny}
if ! "$dafny" --version 2>/dev/null | grep -q "^4\.11\.0+"; then
    echo "SKIPPED: Dafny 4.11.0 not found"
    exit 77
fi

expected=test-results/dafny-4.11.0
mkdir -p "$expected"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

failed=0
for test in pure2-verify-*.cpp2; do
    name=${test%.cpp2}
    # Run beside a copy, so that nothing is written among the tests
    cp "$test" "$work/"
    (cd "$work" && "$cppfront" -p -include-std -verify "$test" 2>&1; echo "exit $?") \
        | tr -d '\r' > "$work/$name.output"
    if [[ $update == "-u" ]]; then
        cp "$work/$name.output" "$expected/$name.output"
    fi
    if diff -u --strip-trailing-cr "$expected/$name.output" "$work/$name.output"; then
        echo "passed: $name"
    else
        echo "FAILED: $name"
        failed=1
    fi
done
exit $failed
