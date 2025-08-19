# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# default target executed when no arguments are given to make
default_target: all
.PHONY : default_target


#=============================================================================
# User-customisable variables
#

CONANFILE := conanfile.py

CMAKE_GENERATOR := Ninja

#PRP_VARIANT := prp_class1_linux_qemu_x86
#PRP_DOMAIN := VRTEonLinux

PRP_VARIANT := prp_class1_qnx_qemu_x86
PRP_DOMAIN := VRTEonQNX

PRP := $(PRP_VARIANT)_$(PRP_DOMAIN)

SYS_PROFILE_VERSION="^2.0.0"
DOC_DOCKER_VERSION="2.2.0"

COVERAGE_THRESHOLD := 80


#=============================================================================
# Target rules for common targets
#
# Note: each stage is separate, i.e. running install will not ensure build has been run
#

help:
	@echo "The following are some of the valid targets for this Makefile."
	@echo "All targets below (except 'all' and 'clean') have a clean/<tgt> counterpart."
	@echo "Targets in () are not supported directly, but their clean/<tgt> counterpart is."
	@echo "-------------------------------------------------------------------------------"
	@echo "... all (default -> build)"
	@echo "... clean"
	@echo "... build"
	@echo "... .. build/install/variants     : install 'system_variants_profile' conan package"
	@echo "... .. build/install/conanfile    : install local '$(CONANFILE)' conan file"
	@echo "... .. build/conanfile            : build local '$(CONANFILE)' conan file"
	@echo "... install"
	@echo "... .. install/python/venv        : create python venv and install requirements"
	@echo "... .. install/bt                 : create binary test QEMU image"
	@echo "... .. install/ct                 : create software component test QEMU image"
	@echo "... .. install/ut                 : create unit test QEMU image"
	@echo "... test"
	@echo "... .. test/bt                    : run binary tests and check results"
	@echo "... .. test/ct                    : run software component tests and check results"
	@echo "... .. test/ut                    : run unit tests and check results"
	@echo "... .. test/coverage              : generate html unit test coverage report"
	@echo "... dsls"
	@echo "... .. dsls/test                  : (default) run DSL tests and check results (default)"
	@echo "... .. dsls/update                : update expected DSL test results by running DSL tests"
	@echo "... (dry)"
	@echo "... .. dry/bt                     : start binary test QEMU image without running tests"
	@echo "... .. dry/ct                     : start software component test QEMU image without running tests"
	@echo "... .. dry/ut                     : start unit test QEMU image without running tests"
	@echo "... ssh                           : launch interactive shell connected to QEMU image"
	@echo "... sftp                          : launch interactive sftp shell connected to QEMU image"
	@echo "... docs"
	@echo "... .. docs/basic                 : (default) build html docs without doxygen"
	@echo "... .. docs/full                  : build html docs with doxygen"
	@echo "NOT IMPLEMENTED:"
	@echo "... sca"
	@echo "... .. sca/configure/basic        : (default) configure SCA with basic ruleset"
	@echo "... .. sca/configure/extended     : configure SCA with extended ruleset"
	@echo "... .. sca/analyze                : run SCA analysis with last configured ruleset"

.PHONY: help

all: build ;
.PHONY: all

clean: clean/build clean/install clean/test clean/dsls clean/dry clean/ssh clean/sftp clean/docs;
.PHONY: clean

build: build/conanfile ;
.PHONY: build

clean/build: clean/build/install/variants ;
.PHONY: clean/build

install: install/bt install/ct install/ut ;
.PHONY: install

clean/install: clean/install/python/venv ;
.PHONY: clean/install

test: test/bt test/ct test/ut test/coverage ;
.PHONY: test

clean/test: clean/test/bt clean/test/ct clean/test/ut clean/test/coverage ;
.PHONY: clean/test

dsls: dsls/test
.PHONY: dsls

clean/dsls: clean/dsls/test clean/dsls/update
.PHONY: clean/dsls

dry:
	@echo "ERROR: dry-running all tests is not supported; choose dry/bt, dry/ct, or dry/ut."
.PHONY: dry

clean/dry: clean/dry/bt clean/dry/ct clean/dry/ut ;
.PHONY: clean/dry

docs: docs/basic ;
.PHONY: docs/basic

clean/docs: clean/docs/basic clean/docs/full ;
.PHONY: clean/docs


#=============================================================================
# Target rules for installing variant profiles
#
# PHONY targets:
# --------------
# build/install/variants
# clean/build/install/variants
#

# generated files
OUTPUT_build/install/variants := \
    _sys_variants/$(PRP).quality \
    deploy_manifest.txt

# generated files and directories
CLEAN_build/install/variants := \
    _sys_variants/              \
    $(OUTPUT_build/install/variants)

# cached targets
$(OUTPUT_build/install/variants):
	@conan install "system_variant_profiles/[$(SYS_PROFILE_VERSION),include_prerelease=True]@vrte-ci/stable" -u
.PRECIOUS: $(OUTPUT_build/install/variants)

# phony target
build/install/variants: $(OUTPUT_build/install/variants) ;
.PHONY: build/install/variants

# clean self and dependents
clean/build/install/variants: clean/build/install/conanfile
	@rm -rf $(CLEAN_build/install/variants)
.PHONY: clean/build/install/variants


#=============================================================================
# Target rules for installing $(CONANFILE) with $(PRP) profile
#
# PHONY targets:
# --------------
# build/install/conanfile
# clean/build/install/conanfile
#

# generated files
OUTPUT_build/install/conanfile := \
    activate.ps1                  \
    activate.sh                   \
    conanbuildinfo.cmake          \
    conanbuildinfo.txt            \
    conaninfo.txt                 \
    deactivate.ps1                \
    deactivate.sh                 \
    environment.ps1.env           \
    environment.sh.env            \
    graph_info.json               \
    variant-options.cmake         \
    _tools/process/docs-conf/vrteconf.py  # added so that building docs runs this automatically

# generated files and directories
CLEAN_build/install/conanfile := \
    conan.lock                   \
    _tools/                      \
    docs_as_code_theme/          \
    vrte-docs-conf/              \
    $(OUTPUT_build/install/conanfile)

# cached targets
# don't depend on $(CONANFILE) because running this clears the build directory
# the two directories that get removed are logged as obsolete, and we don't need them
# vrteconf.py is touched because by default it has messed up last modified time which causes make to keep rebuilding it
$(OUTPUT_build/install/conanfile): _sys_variants/$(PRP).quality _sys_variants/$(PRP).doc
	@conan install $(CONANFILE) -u -pr:b=default -pr:h ./_sys_variants/$(PRP).quality -pr:h ./_sys_variants/$(PRP).doc
	@rm -rf ./vrte-docs-conf ./docs_as_code_theme
	@touch _tools/process/docs-conf/vrteconf.py
.PRECIOUS: $(OUTPUT_build/install/conanfile)

# phony target
build/install/conanfile: $(OUTPUT_build/install/conanfile) ;
.PHONY: build/install/conanfile

# clean self and dependents
clean/build/install/conanfile: clean/build/conanfile
	@rm -rf $(CLEAN_build/install/conanfile)
.PHONY: clean/build/install/conanfile


#=============================================================================
# Target rules for building $(CONANFILE)
#
# PHONY targets:
# --------------
# build/conanfile
# clean/build/conanfile
#

# generated files not listed; known to CMake

# generated files and directories
CLEAN_build/conanfile := \
    _bin/                \
    _build/

# no cached targets; cached by CMake

# phony target
build/conanfile: $(CONANFILE) $(OUTPUT_build/install/conanfile)
	@rm -rf _bin
	@export CONAN_CMAKE_GENERATOR=$(CMAKE_GENERATOR) && export CMAKE_EXPORT_COMPILE_COMMANDS=ON && conan build $(CONANFILE)
.PHONY: build/conanfile

# clean self (no dependents)
clean/build/conanfile:
	@rm -rf $(CLEAN_build/conanfile)
.PHONY: clean/build/conanfile


#=============================================================================
# Target rules for creating python venv and installing required packages
#
# PHONY targets:
# --------------
# install/python/venv
# clean/install/python/venv
#

# generated files
OUTPUT_install/python/venv := \
    env/bin/activate

# generated files and directories
CLEAN_install/python/venv := \
    env/                     \
    $(OUTPUT_install/python/venv)

# cached targets
$(OUTPUT_install/python/venv): requirements-dev.txt requirements.txt
	@python3 -m venv ./env --system-site-packages
	@. ./env/bin/activate && pip3 install --requirement ./requirements-dev.txt
.PRECIOUS: $(OUTPUT_install/python/venv)

# phony target
install/python/venv: $(OUTPUT_install/python/venv) ;
.PHONY: install/python/venv

# clean self and dependents
clean/install/python/venv: clean/install/bt clean/install/ct clean/install/ut
	@rm -rf $(CLEAN_install/python/venv)
.PHONY: clean/install/python/venv


#=============================================================================
# Target rules for creating binary test QEMU images
#
# PHONY targets:
# --------------
# install/bt
# clean/install/bt
#

# generated files not listed; no cached targets

# generated files and directories
CLEAN_install/bt := \
    logs/           \
    _tmp/           \
    _tools/         \
    _bt/            \
    _bt_fs_extra/   \
    _bt_image/

# no cached targets; test images are always out of date

# phony target
install/bt: tests/VRTE_BT/scripts/bt_setup.py _sys_variants/$(PRP).quality $(OUTPUT_install/python/venv)
	@. ./env/bin/activate && python3 tests/VRTE_BT/scripts/bt_setup.py -v $(PRP_VARIANT) -d $(PRP_DOMAIN) -p ./_sys_variants
.PHONY: install/bt

# clean self (no dependents)
clean/install/bt:
	@rm -rf $(CLEAN_install/bt)
.PHONY: clean/install/bt


#=============================================================================
# Target rules for creating software component test QEMU images
#
# PHONY targets:
# --------------
# install/ct
# clean/install/ct
#

# generated files not listed; no cached targets

# generated files and directories
CLEAN_install/ct := \
    logs/            \
    _tmp/            \
    _tools/          \
    _ct/             \
    _ct_fs_extra/    \
    _ct_image/

# no cached targets; test images are always out of date

# phony target
install/ct: tests/VRTE_CT/scripts/ct_setup.py _sys_variants/$(PRP).quality $(OUTPUT_install/python/venv)
	@. ./env/bin/activate &&  python3 tests/VRTE_CT/scripts/ct_setup.py -v $(PRP_VARIANT) -d $(PRP_DOMAIN) -p ./_sys_variants
.PHONY: install/ct

# clean self (no dependents)
clean/install/ct:
	@rm -rf $(CLEAN_install/ct)
.PHONY: clean/install/ct


#=============================================================================
# Target rules for creating unit test QEMU images
#
# PHONY targets:
# --------------
# install/ut
# clean/install/ut
#

# generated files not listed; no cached targets

# generated files and directories
CLEAN_install/ut := \
    logs/           \
    _tmp/           \
    _tools/         \
    _ut/            \
    _ut_fs_extra/   \
    _ut_image/

# no cached targets; test images are always out of date

# phony target
install/ut: tests/VRTE_UT/scripts/ut_setup.py _sys_variants/$(PRP).quality $(OUTPUT_install/python/venv)
	@. ./env/bin/activate && python3 tests/VRTE_UT/scripts/ut_setup.py -v $(PRP_VARIANT) -d $(PRP_DOMAIN) -p ./_sys_variants
.PHONY: install/ut

# clean self (no dependents)
clean/install/ut:
	@rm -rf $(CLEAN_install/ut)
.PHONY: clean/install/ut


#=============================================================================
# Target rules for running binary tests
#
# PHONY targets:
# --------------
# test/bt
# clean/test/bt
#

# generated files not listed; no cache targets

# generated files and directories
CLEAN_test/bt := \
    _bt/_test_reports/bt_logs/

# no cached targets; test runs are always out of date

# phony target
test/bt: env/bin/activate _bt/bt_run.py devtools/check_test_results.sh
	@rm -rf $(CLEAN_test/bt)
	@. ./env/bin/activate && cd _bt && python3 bt_run.py wait
	@cd _bt && ../devtools/check_test_results.sh bt
	@mkdir -p _test_reports/_bt_reports && find _bt/_test_reports/bt_reports -name "*.xml" -exec cp {} _test_reports/_bt_reports/ \;
.PHONY: test/bt

# clean self (no dependents)
clean/test/bt:
	@rm -rf $(CLEAN_test/bt)
	@rmdir --ignore-fail-on-non-empty ./_bt/_test_reports 2> /dev/null || true
	@rmdir --ignore-fail-on-non-empty _test_reports/_bt_reports 2> /dev/null || true
.PHONY: clean/test/bt


#=============================================================================
# Target rules for running software component tests
#
# PHONY targets:
# --------------
# test/ct
# clean/test/ct
#

# generated files not listed; no cache targets

# generated files and directories
CLEAN_test/ct := \
    _ct/_test_reports/ct_logs/

# no cached targets; test runs are always out of date

# phony target
test/ct: env/bin/activate _ct/ct_run.py devtools/check_test_results.sh
	@rm -rf $(CLEAN_test/ct)
	@. ./env/bin/activate && cd _ct && python3 ct_run.py 
	@cd _ct && ../devtools/check_test_results.sh ct
	@mkdir -p _test_reports/_ct_reports && find _ct/_test_reports/ut_reports -name "*.xml" -exec cp {} _test_reports/_ct_reports/ \;
.PHONY: test/ct

# clean self (no dependents)
clean/test/ct:
	@rm -rf $(CLEAN_test/ct)
	@rmdir --ignore-fail-on-non-empty ./_ct/_test_reports 2> /dev/null || true
	@rmdir --ignore-fail-on-non-empty _test_reports/_ct_reports 2> /dev/null || true
.PHONY: clean/test/ct


#=============================================================================
# Target rules for running unit tests
#
# PHONY targets:
# --------------
# test/ut
# clean/test/ut
#

# generated files
OUTPUT_test/ut := \
    _ut/_test_reports/ut_logs/MON.txt

# generated files and directories
CLEAN_test/ut :=               \
    _ut/_test_reports/ut_logs/ \
    $(OUTPUT_test/ut)

# cached targets
$(OUTPUT_test/ut): env/bin/activate _ut/ut_run.py devtools/check_test_results.sh
	@. ./env/bin/activate && cd _ut && python3 ut_run.py
	@cd _ut && ../devtools/check_test_results.sh ut
	@mkdir -p _test_reports/_ut_reports && find _ut/_test_reports/ut_reports -name "*.xml" -exec cp {} _test_reports/_ut_reports/ \;
	@mkdir -p _ut/_test_reports/ut_logs && find _ut/_test_reports/ut_reports/ -name "MON.txt" -exec cat > _ut/_test_reports/ut_logs/MON.txt {} + 
.PRECIOUS: $(OUTPUT_test/ut)

# phony target
test/ut: $(OUTPUT_test/ut) ;
.PHONY: test/ut

# clean self (no dependents)
clean/test/ut:
	@rm -rf $(CLEAN_test/ut)
	@rmdir --ignore-fail-on-non-empty ./_ut/_test_reports 2> /dev/null || true
	@rmdir --ignore-fail-on-non-empty _test_reports/_ut_reports 2> /dev/null || true
.PHONY: clean/test/ut


#=============================================================================
# Target rules for generating unit test code coverage html
#
# PHONY targets:
# --------------
# test/coverage
# clean/test/coverage
#

# generated files not listed; no cache targets

# generated files and directories
CLEAN_test/coverage := \
    _ut/_test_reports/ut_coverage/

# no cached targets; test coverage reports are always out of date

# phony target
test/coverage: activate.sh _build/ALL.sym $(OUTPUT_test/ut)
	@. ./activate.sh && cd ./_ut/_test_reports/ut_logs && ctc2dat -i MON.txt -o MON.dat -s
	@. ./activate.sh && cd ./_ut/_test_reports/ut_logs && ctcpost -fd ../../../_build/ALL.sym MON.dat -nf "*/VRTE_UT/*" -nf "*test*/include/*" -p - | ctc2html -t $(COVERAGE_THRESHOLD) -nsb -o ../ut_coverage
	@echo "Code coverage for UTs can be found in file: $$PWD/_ut/_test_reports/ut_coverage/index.html"
.PHONY: test/coverage

# clean self (no dependents)
clean/test/coverage:
	@rm -rf $(CLEAN_test/coverage)
	@rmdir --ignore-fail-on-non-empty ./_ut/_test_reports/ut_coverage 2> /dev/null || true
.PHONY: clean/test/coverage


#=============================================================================
# Target rules for running DSL tests and checking results
#
# PHONY targets:
# --------------
# dsls/test
# clean/dsls/test
#

# generated files not listed; no cache targets

# generated files and directories
CLEAN_dsls/test := \
    _studioartifacts/

# no cached targets; test runs are always out of date

# phony target
dsls/test: activate.sh tests/studioartifacts/dsls/test_dsl_str.py
	@rm -rf $(CLEAN_dsls/test)
	@. ./activate.sh && python3 tests/studioartifacts/dsls/test_dsl_str.py
.PHONY: dsls/test

# clean self (no dependents)
clean/dsls/test:
	@rm -rf $(CLEAN_dsls/test)
.PHONY: clean/dsls/test


#=============================================================================
# Target rules for updating DSL test results by running DSL tests
#
# PHONY targets:
# --------------
# dsls/update
# clean/dsls/update
#

# generated files not listed; no cache targets

# generated files and directories not listed; replaces existing files

# no cached targets; updates are always run

# phony target
dsls/update: activate.sh tests/studioartifacts/dsls/test_dsl_str.py
	@. ./activate.sh && python3 tests/studioartifacts/dsls/test_dsl_str.py -o
.PHONY: dsls/update

# clean self (no dependents)
clean/dsls/update: ;
.PHONY: clean/dsls/update


#=============================================================================
# Target rules for starting QEMU binary test image without running tests
#
# PHONY targets:
# --------------
# dry/bt
# clean/dry/bt
#

# generated files not listed; no cache targets

# generated files and directories not listed; nothing to clean

# no cached targets; dry runs are always out of date

# phony target
dry/bt: env/bin/activate _bt/bt_run.py
	@. ./env/bin/activate && cd _bt && python3 bt_run.py --dry-run
.PHONY: dry/bt

# clean self (no dependents)
clean/dry/bt: ;
.PHONY: clean/dry/bt


#===================================================================================
# Target rules for starting QEMU software component test image without running tests
#
# PHONY targets:
# --------------
# dry/ct
# clean/dry/ct
#

# generated files not listed; no cache targets

# generated files and directories not listed; nothing to clean

# no cached targets; dry runs are always out of date

# phony target
dry/ct: env/bin/activate _ct/ct_run.py
	@. ./env/bin/activate && cd _ct && python3 ct_run.py --dry-run
.PHONY: dry/ct

# clean self (no dependents)
clean/dry/ct: ;
.PHONY: clean/dry/ct


#=============================================================================
# Target rules for starting QEMU unit test image without running tests
#
# PHONY targets:
# --------------
# dry/ut
# clean/dry/ut
#

# generated files not listed; no cache targets

# generated files and directories not listed; nothing to clean

# no cached targets; dry runs are always out of date

# phony target
dry/ut: env/bin/activate _ut/ut_run.py
	@. ./env/bin/activate && cd _ut && python3 ut_run.py --dry-run
.PHONY: dry/ut

# clean self (no dependents)
clean/dry/ut: ;
.PHONY: clean/dry/ut


#=============================================================================
# Target rules for launching interactive shell connected to QEMU image
#
# PHONY targets:
# --------------
# ssh
# clean/ssh
#

# generated files not listed; no cache targets

# generated files and directories not listed; nothing to clean

# no cached targets; ssh is always out of date

# phony target
ssh:
	@sshpass -p "root" ssh -o StrictHostKeyChecking=no -p 2210 root@localhost
.PHONY: ssh

# clean self (no dependents)
clean/ssh: ;
.PHONY: clean/ssh


#=============================================================================
# Target rules for launching interactive sftp shell connected to QEMU image
#
# PHONY targets:
# --------------
# sftp
# clean/sftp
#

# generated files not listed; no cache targets

# generated files and directories not listed; nothing to clean

# no cached targets; sftp is always out of date

# phony target
sftp:
	@sshpass -p "root" sftp -o StrictHostKeyChecking=no -P 2210 root@localhost
.PHONY: sftp

# clean self (no dependents)
clean/sftp: ;
.PHONY: clean/sftp


#=============================================================================
# Target rules for building HTML docs without Doxygen
#
# PHONY targets:
# --------------
# docs/basic
# clean/docs/basic
#

# generated files not listed; no cache targets

# generated files and directories
CLEAN_docs/basic := \
    _doc/           \
    _images/

# no cached targets; sphinx and doxygen (might) do the caching for us

# phony target
docs/basic: ./build_doc.sh ./_tools/process/docs-conf/vrteconf.py
	@docker run -it --rm -v ${PWD}:/sphinxneeds -v ${PWD}/_tools/process/docs-conf:/conf cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:$(DOC_DOCKER_VERSION) /sphinxneeds/build_doc.sh --skip-doxygen
.PHONY: docs/basic

# clean self (no dependents)
clean/docs/basic: ;
	@rm -rf $(CLEAN_docs/basic)
.PHONY: clean/docs/basic


#=============================================================================
# Target rules for building HTML docs with Doxygen
#
# PHONY targets:
# --------------
# docs/full
# clean/docs/full
#

# generated files not listed; no cache targets

# generated files and directories
CLEAN_docs/full := \
    _doc/          \
    _images/

# no cached targets; sphinx and doxygen (might) do the caching for us

# phony target
docs/full: ./build_doc.sh ./_tools/process/docs-conf/vrteconf.py
	@docker run -it --rm -v ${PWD}:/sphinxneeds -v ${PWD}/_tools/process/docs-conf:/conf cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:$(DOC_DOCKER_VERSION) /sphinxneeds/build_doc.sh
.PHONY: docs/full

# clean self (no dependents)
clean/docs/full: ;
	@rm -rf $(CLEAN_docs/full)
.PHONY: clean/docs/full

