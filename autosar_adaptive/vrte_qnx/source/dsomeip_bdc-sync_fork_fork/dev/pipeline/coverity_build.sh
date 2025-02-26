#!/usr/bin/env bash

cov-configure --compiler qcc --comptype qnxcc --template
cov-build --dir ./_coverity --encoding UTF-8 --emit-complementary-info conan build .
cov-analyze --dir ./_coverity --enable-parse-warnings --force --tu-pattern "! file('.*/tests/.*') && ! file('/usr/include/.*') && ! file('.*/_build/.*') && ! file('.*/data/.*')" --coding-standard-config ~/cov-analysis-linux64-2023.3.0/config/coding-standards/autosarcpp14/autosarcpp14-all-deviations.config --coding-standard-config ~/cov-analysis-linux64-2023.3.0/config/coding-standards/cert-cpp/cert-cpp-L1-only.config --coding-standard-config ~/cov-analysis-linux64-2023.3.0/config/coding-standards/cert-c/cert-c-L1-only.config
