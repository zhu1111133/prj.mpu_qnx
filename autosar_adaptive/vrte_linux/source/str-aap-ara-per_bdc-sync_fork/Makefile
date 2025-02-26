# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# default target executed when no arguments are given to make
default_target: all
.PHONY : default_target


#=============================================================================
# User-customisable variables
#

CONANFILE := conanfile.py

PRP_VARIANT := prp_class1_qnx_qemu_x86
PRP_DOMAIN := VRTEonQNX
PRP_TYPE := quality

PRP := $(PRP_VARIANT)_$(PRP_DOMAIN).$(PRP_TYPE)

COVERAGE_THRESHOLD := 80


#=============================================================================
# Target rules for common targets
#
# Note: each stage is separate, i.e. running install will not ensure build has been run
#

help:
	@echo "The following are some of the valid targets for this Makefile."
	@echo "All targets below (except 'all' and 'clean') have a clean/<tgt> counterpart."
	@echo "----------------------------------------------------------------------------"
	@echo "... all (default)"
	@echo "... clean"
	@echo "... build"
	@echo "... .. build/install/variants     : install 'system_variants_profile' conan package"
	@echo "... .. build/install/conanfile    : install local '$(CONANFILE)' conan file"
	@echo "... .. build/conanfile            : build local '$(CONANFILE)' conan file"
	@echo "... install"
	@echo "... .. install/python/venv        : create python venv and install requirements"
	@echo "... .. install/bt                 : create binary test QEMU image"
	@echo "... .. install/sct                : create software component test QEMU image"
	@echo "... .. install/ut                 : create unit test QEMU image"
	@echo "... test"
	@echo "... .. test/bt                    : run binary tests and check results"
	@echo "... .. test/sct                   : run software component tests and check results"
	@echo "... .. test/ut                    : run unit tests and check results"
	@echo "... .. test/coverage              : generate html unit test coverage report"
.PHONY: help

all: build ;
.PHONY: all

clean: clean/build clean/install clean/test ;
.PHONY: clean

build: build/conanfile ;
.PHONY: build

clean/build: clean/build/install/variants ;
.PHONY: clean/build

install: install/bt install/sct install/ut ;
.PHONY: install

clean/install: clean/install/python/venv ;
.PHONY: clean/install

test: test/bt test/sct test/ut test/coverage;
.PHONY: test

clean/test: clean/test/bt clean/test/sct clean/test/ut clean/test/coverage;
.PHONY: clean/test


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
    _sys_variants/$(PRP)         \
    deploy_manifest.txt

# generated files and directories
CLEAN_build/install/variants := \
    _sys_variants/              \
    $(OUTPUT_build/install/variants)

# cached targets
$(OUTPUT_build/install/variants) &:
	@conan install "system_variant_profiles/[^2.0.0,include_prerelease=True]@vrte-ci/stable" -u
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
    variant-options.cmake

# generated files and directories
CLEAN_build/install/conanfile := \
    conan.lock                   \
    $(OUTPUT_build/install/conanfile)

# cached targets
# don't depend on $(CONANFILE) because running this clears the build directory
$(OUTPUT_build/install/conanfile) &: _sys_variants/$(PRP)
	@conan install $(CONANFILE) -u -pr:b=default -pr:h ./_sys_variants/$(PRP)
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
	@export CONAN_CMAKE_GENERATOR=Ninja && export CMAKE_EXPORT_COMPILE_COMMANDS=ON && conan build $(CONANFILE)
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
    env/bin/activate          \
    env/bin/deactivate

# generated files and directories
CLEAN_install/python/venv := \
    env/                     \
    $(OUTPUT_install/python/venv)

# cached targets
$(OUTPUT_install/python/venv) &: requirements-dev.txt
	@python3 -m venv ./env --system-site-packages
	@. ./env/bin/activate; pip3 install --requirement ./requirements-dev.txt
.PRECIOUS: $(OUTPUT_install/python/venv)

# phony target
install/python/venv: $(OUTPUT_install/python/venv) ;
.PHONY: install/python/venv

# clean self and dependents
clean/install/python/venv: clean/install/bt clean/install/sct clean/install/ut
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
install/bt: tests/scripts/setup.py _sys_variants/$(PRP) $(OUTPUT_install/python/venv)
	@. ./env/bin/activate; python3 ./tests/scripts/setup.py -p ./_sys_variants -d $(PRP_DOMAIN) -v $(PRP_VARIANT) -t bt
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
# install/sct
# clean/install/sct
#

# generated files not listed; no cached targets

# generated files and directories
CLEAN_install/sct := \
    logs/            \
    _tmp/            \
    _tools/          \
    _ct/             \
    _ct_fs_extra/    \
    _ct_image/

# no cached targets; test images are always out of date

# phony target
install/sct: tests/scripts/setup.py _sys_variants/$(PRP) $(OUTPUT_install/python/venv)
	@. ./env/bin/activate; python3 ./tests/scripts/setup.py -p ./_sys_variants -d $(PRP_DOMAIN) -v $(PRP_VARIANT) -t sct
.PHONY: install/sct

# clean self (no dependents)
clean/install/sct:
	@rm -rf $(CLEAN_install/sct)
.PHONY: clean/install/sct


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
install/ut: tests/scripts/setup.py _sys_variants/$(PRP) $(OUTPUT_install/python/venv)
	@. ./env/bin/activate; python3 ./tests/scripts/setup.py -p ./_sys_variants -d $(PRP_DOMAIN) -v $(PRP_VARIANT) -t ut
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
    _test_reports/_bt_reports/

# no cached targets; test runs are always out of date

# phony target
test/bt: env/bin/activate _bt/run.py devtools/check_test_results.sh
	@rm -rf $(CLEAN_test/bt)
	@. ./env/bin/activate; cd _bt; python3 run.py
	@cd _bt; ../devtools/check_test_results.sh bt
.PHONY: test/bt

# clean self (no dependents)
clean/test/bt:
	@rm -rf $(CLEAN_test/bt)
	@rmdir --ignore-fail-on-non-empty ./_test_reports 2> /dev/null || true
.PHONY: clean/test/bt


#=============================================================================
# Target rules for running software component tests
#
# PHONY targets:
# --------------
# test/sct
# clean/test/sct
#

# generated files not listed; no cache targets

# generated files and directories
CLEAN_test/sct := \
    _test_reports/_ct_reports/

# no cached targets; test runs are always out of date

# phony target
test/sct: env/bin/activate _ct/run.py devtools/check_test_results.sh
	@rm -rf $(CLEAN_test/sct)
	@. ./env/bin/activate; cd _ct; python3 run.py
	@cd _ct; ../devtools/check_test_results.sh ct
.PHONY: test/sct

# clean self (no dependents)
clean/test/sct:
	@rm -rf $(CLEAN_test/sct)
	@rmdir --ignore-fail-on-non-empty ./_test_reports 2> /dev/null || true
.PHONY: clean/test/sct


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
    _test_reports/_ut_reports/MON.txt

# generated files and directories
CLEAN_test/ut :=               \
    _test_reports/_ut_reports/ \
    $(OUTPUT_test/ut)

# cached targets
$(OUTPUT_test/ut) &: env/bin/activate _ut/run.py devtools/check_test_results.sh
	@. ./env/bin/activate; cd _ut; python3 run.py
	@cd _ut; ../devtools/check_test_results.sh ut
.PRECIOUS: $(OUTPUT_test/ut)

# phony target
test/ut: $(OUTPUT_test/ut) ;
.PHONY: test/ut

# clean self (no dependents)
clean/test/ut:
	@rm -rf $(CLEAN_test/ut)
	@rmdir --ignore-fail-on-non-empty ./_test_reports 2> /dev/null || true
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
    _test_reports/_ut_coverage/

# no cached targets; test coverage reports are always out of date

# phony target
test/coverage: activate.sh _build/ALL.sym $(OUTPUT_test/ut)
	@. ./activate.sh; cd ./_test_reports/_ut_reports; ctc2dat -i MON.txt -o MON.dat -s
	@. ./activate.sh; cd ./_test_reports/_ut_reports; ctcpost -fd ../../_build/ALL.sym MON.dat -nf "*/VRTE_UT/*" -nf "*test*/include/*" -p - | ctc2html -t $(COVERAGE_THRESHOLD) -nsb -o ../_ut_coverage
	@echo "Code coverage for UTs can be found in file: $$PWD/_test_reports/_ut_coverage/index.html"
.PHONY: test/coverage

# clean self (no dependents)
clean/test/coverage:
	@rm -rf $(CLEAN_test/coverage)
	@rmdir --ignore-fail-on-non-empty ./_test_reports 2> /dev/null || true
.PHONY: clean/test/coverage
