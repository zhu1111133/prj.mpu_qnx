#!/bin/bash

# Thin wrapper to run the main Sphinx generation script
# located under tools/docs.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

"${REPO_ROOT}/tools/docs/generate_sphinx_doc.sh" "$@"
