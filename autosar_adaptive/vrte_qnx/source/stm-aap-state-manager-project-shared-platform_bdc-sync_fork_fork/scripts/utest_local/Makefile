#run 'make googletest_install' first before compiling unit tests

UNIT = sotastrategies
 
# set "UNIT_CPP" to $(UNIT) or different name, if UT name != CPP name

UNIT_CPP = $(UNIT)
#UNIT_CPP = tracer
 
# add addtional files to compile here
 
#ADDITIONAL_FILES = ../../src/bosch/vrte/stm/fgm/functiongroupproject.cpp

MAKE_INCLUDES = /tmp/Makefile.includes 
all:	remove_includes
	make -f $(MAKEFILE) rebuild


.PHONY remove_includes:
		rm -f $(MAKE_INCLUDES)  

rebuild:	$(UNIT_CPP).cpp.coverage

GOOGLETEST_ROOT = /usr/src/googletest

MOCKPATH = ../../tests/VRTE_UT/mocks

MAKEFILE = Makefile

GCOV = gcov 

-include $(MAKE_INCLUDES)

$(MAKE_INCLUDES): read_include.py ../../_build/qnx/conanbuildinfo.txt ../../_build/qnx/conaninfo.txt
	./read_include.py >$@

SRC = ../../source

UT_DIR = ../../tests/VRTE_UT

INCLUDE = -I ../../libs/common/include -I ../../libs/common/src -I $(UT_DIR)/mocks/local \
    -I$(GOOGLETEST_ROOT)/googletest/include -I$(GOOGLETEST_ROOT)/googletest -I../_dep_QNX_x86_64/include/ar-20-11 \
	-I$(GOOGLETEST_ROOT)/googlemock/include -I../source -I$(MOCKPATH) -I../../tests/VRTE_UT -I. -I$(SRC)  -I../../src -I../../include \
        -I../.. -I../../_build/qnx/_build/_gen/events -I../../_ct_tools/stm-generic-lib/include/stm-generic \
	-I ../../_build/qnx/_build/studioartifacts/dsls/flatcfg_flatc -I../../extras/plugins $(CONAN_INCLUDES) \
	-I../../extras/plugins/external_interfaces/function_groups/triggerinoutgeneric \
	-I../../libs/eh/include \
	-I../../libs/fgm/include \
	-I../../libs/common/include \
	-I../../libs/cm/include \
	-I../../libs/nm/include \
	-I../../libs/sh/include \
	-I../../libs/smm/include 
        

LIB =  -L$(GOOGLETEST_ROOT)/build/lib -lgmock -lgtest -lpthread -ldl

CPPFLAGS = -DCM_ACTIVATED -Wunused-variable -Wextra  -Wuninitialized -Wstrict-aliasing -Wcast-align -O0 -g -std=c++14 -fprofile-arcs -ftest-coverage


$(UNIT)_UT:  $(UT_DIR)/$(UNIT)_UT/$(UNIT)_UT.cpp $(MOCKS) $(MAKEFILE)
	g++ $(CPPFLAGS)  $(INCLUDE) -o $@ $< $(ADDITIONAL_FILES) $(UT_DIR)/main.cpp $(LIB)

$(UNIT_CPP).cpp.coverage: $(UNIT)_UT
	./$<
	@$(GCOV) $< >/dev/null
	@rm -rf html
	@geninfo --exclude '*conan*' \
		--exclude '*googletest*' \
		--exclude '*main.cpp' \
		--exclude '*/include/*' \
		--exclude '*VRTE_UT*' \
		. ../.. -o /tmp/coverage.info >/dev/null
	@#genhtml /tmp/coverage.info -o html
	@if test -f "$(UNIT_CPP).cpp.gcov"; then mv $(UNIT_CPP).cpp.gcov $@ ; fi
	@if test -f "$(UNIT_CPP).hpp.gcov"; then mv $(UNIT_CPP).hpp.gcov $(UNIT_CPP).hpp.coverage ; fi
	@rm *.gc*

run:	$(UNIT)_UT
	./$<

clean:
	rm -rf *_UT *.h.coverage *.hpp.coverage *.cpp.coverage *.gc* test html

googletest_install:
	sudo apt install libgtest-dev libgmock-dev lcov -y
