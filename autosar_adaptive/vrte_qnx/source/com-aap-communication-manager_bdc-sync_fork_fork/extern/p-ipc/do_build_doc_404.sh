#!/usr/bin/env bash

### make sure you login on the desired tenant
rm -fr _doc
rm -rf vrte-docs-conf/
conan install vrte-docs-conf/1.0.0@vrte-ci/tools
conan install docs_as_code_theme/1.1.1@vrte-ci/tools

docker run --rm -it -v $(pwd)/vrte-docs-conf:/conf -v $(pwd):/sphinxneeds densovrte.azurecr.io/vrte-build-images/sphinxneeds:latest "./do_build_doc_local.sh"
