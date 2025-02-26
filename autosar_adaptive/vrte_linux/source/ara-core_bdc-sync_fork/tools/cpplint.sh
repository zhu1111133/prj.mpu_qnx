#!/bin/sh

find_cpp () {
    set -eu

    find . \
        -type f \
        -regex ".*\.\(c\|h\|cpp\|hpp\)" \
        -not -path "./_*" \
        -not -path "./.*/*" \
        -print
}

export CPPLINT_VERBOSITY=4

# Please add a reason to each deviation
CPPLINT_FILTER="-build/c++11"  # This forbids certain headers as google has their own impls
CPPLINT_FILTER="$CPPLINT_FILTER,-whitespace/indent" # The indentation rules do not make sense with tab=4spaces (google 2spaces)
CPPLINT_FILTER="$CPPLINT_FILTER,-build/include_subdir" # Our folder structure has headers without directory (should maybe change)
CPPLINT_FILTER="$CPPLINT_FILTER,-build/namespaces" # This filter allows the usage of namespace using-directives
export CPPLINT_FILTER

CPPLINT_FUN="cpplint --filter=${CPPLINT_FILTER} --verbose=${CPPLINT_VERBOSITY} --linelength=120 --quiet"

lint_cpplint () {
    find_cpp | egrep './include/.*h' | \
        xargs $CPPLINT_FUN --root=include
    find_cpp | egrep './src/' | \
        xargs $CPPLINT_FUN --root=src
    find_cpp | egrep './tests/common/.*h' | \
        xargs $CPPLINT_FUN --root=tests/common
    find_cpp | egrep './tests/VRTE_BT/' | \
        xargs $CPPLINT_FUN --root=tests/VRTE_BT
    find_cpp | egrep './tests/VRTE_SCT/' | \
        xargs $CPPLINT_FUN --root=tests/VRTE_SCT
    find_cpp | egrep './tests/VRTE_UT/' | \
        xargs $CPPLINT_FUN --root=tests/VRTE_UT
}

check_deps () {
    which cpplint > /dev/null || ( echo "ERROR: cpplint not found. Install with: pip3 install cpplint" && exit )
}

check_deps
lint_cpplint
