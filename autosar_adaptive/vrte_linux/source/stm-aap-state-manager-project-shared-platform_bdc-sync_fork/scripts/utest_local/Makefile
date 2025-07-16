#run 'make googletest_install' first before compiling unit tests

UNIT = phmrecoveryaction
 
# add addtional files to compile here
 
ADDITIONAL_FILES = #../../src/bosch/vrte/stm/fgm/functiongroupproject.cpp

MAKE_INCLUDES = /tmp/Makefile.includes 
all:	remove_includes
	make -f $(MAKEFILE) rebuild


.PHONY remove_includes:
		rm -f $(MAKE_INCLUDES)  

rebuild:	$(UNIT).cpp.coverage

GOOGLETEST_ROOT = /usr/src/googletest

MOCKPATH = ../../tests/VRTE_UT/mocks

MAKEFILE = Makefile

GCOV = gcov #-b

-include $(MAKE_INCLUDES)

$(MAKE_INCLUDES): read_include.py ../../conanbuildinfo.txt ../../conaninfo.txt
	./read_include.py >$@

SRC = ../../source

UT_DIR = ../../tests/VRTE_UT

INCLUDE = -I $(UT_DIR)/mocks/local \
    -I$(GOOGLETEST_ROOT)/googletest/include -I$(GOOGLETEST_ROOT)/googletest -I../_dep_QNX_x86_64/include/ar-20-11\
	-I$(GOOGLETEST_ROOT)/googlemock/include -I../source -I$(MOCKPATH) -I. -I$(SRC)  -I../../src -I../../include \
        -I../.. -I../../_build/_gen/events -I../../_ct_tools/stm-generic-lib/include/stm-generic

LIB =  -L$(GOOGLETEST_ROOT)/build/lib -lgmock -lgtest -lpthread -ldl

CPPFLAGS = -Wunused-variable -Wextra  -Wuninitialized -Wstrict-aliasing -Wcast-align -Werror -O0 -g -std=c++14 -fprofile-arcs -ftest-coverage


$(UNIT)_UT:  $(UT_DIR)/$(UNIT)_UT/$(UNIT)_UT.cpp $(MOCKS) $(MAKEFILE)
	g++ $(CPPFLAGS)  $(CONAN_INCLUDES) $(INCLUDE) -o $@ $< $(ADDITIONAL_FILES) $(UT_DIR)/main.cpp $(LIB)

$(UNIT).cpp.coverage: $(UNIT)_UT
	./$<
	$(GCOV) $<
	rm -rf html
	geninfo --exclude '*conan*' \
		--exclude '*googletest*' \
		--exclude '*main.cpp' \
		--exclude '*/include/*' \
		--exclude '*VRTE_UT*' \
		. ../.. -o /tmp/coverage.info
	genhtml /tmp/coverage.info -o html
	mv $(UNIT).cpp.gcov $@
	if test -f "$(UNIT).hpp.gcov"; then mv $(UNIT).hpp.gcov $(UNIT).hpp.coverage ; fi
	rm *.gc*

run:	$(UNIT)_UT
	./$<

clean:
	rm -rf *_UT *.h.coverage *.hpp.coverage *.cpp.coverage *.gc* test html

googletest_install:
	sudo apt install googletest -y && \
	cd /usr/src/googletest && \
	sudo rm -rf build && \
	sudo mkdir build && \
	cd build && \
	sudo cmake .. && \
	sudo make 
	sudo apt install lcov -y
