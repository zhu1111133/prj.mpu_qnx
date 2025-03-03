#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

#******************************************************************************
#* @brief       internal makefile, used for faster development
#*              without project enviroment overhead
#*
#* @swcomponent qnx_driver_measurement
#*******************************************************************************/

SHLIB = json_parser.so
DEBUG = json_parser
TEST = json_parser_test

MAKE_FILE = Makefile

QNX_HOME = $(HOME)/qnx700
QNX_HOST=$(QNX_HOME)/host/linux/x86_64
QNX_TARGET_X86_64=$(QNX_HOME)/target/qnx7
QNX_TARGET_AARCH64=$(QNX_HOME)/target/qnx7

SRC = ../source/bosch/vrte/json
INC = ../include

INCLUDE = -I. -I $(SRC) -I$(INC)

HEADER = $(SRC)/json_parser.h $(SRC)/json_memory.h $(SRC)/json_parser_whitespace.h $(SRC)/json_parser_number.h $(SRC)/json_parser_string.h $(SRC)/json_parser_keywords.h \
	$(SRC)/json_parser_value.h $(SRC)/json_parser_array.h $(SRC)/json_parser_base.h $(SRC)/json_parser_object.h $(SRC)/json_parser_factory.h \
	$(INC)/json_storer_interface.h $(INC)/json_parser_interface.h json_storer_printonly.h $(INC)/json_input_interface.h $(INC)/json_input_istream.h $(INC)/json_types.h

SOURCES = $(SRC)/json_parser.cpp $(SRC)/json_parser_whitespace.cpp $(SRC)/json_parser_number.cpp $(SRC)/json_parser_string.cpp $(SRC)/json_parser_keywords.cpp \
	$(SRC)/json_parser_value.cpp $(SRC)/json_parser_array.cpp $(SRC)/json_parser_base.cpp $(SRC)/json_parser_object.cpp $(SRC)/json_parser_factory.cpp

all:	$(SHLIB) $(DEBUG) $(TEST)


$(SHLIB): $(SOURCES) $(HEADER) $(MAKE_FILE)
	QNX_HOST=$(QNX_HOST) QNX_TARGET=$(QNX_TARGET_AARCH64) $(QNX_HOST)/usr/bin/q++ -Vgcc_ntoaarch64le \
			-fpic -shared -O2 -std=c++11 -Wall $(INCLUDE) $(SOURCES) -o $(SHLIB)
	$(QNX_HOST)/usr/bin/ntoaarch64-strip $(SHLIB)

$(DEBUG): $(SOURCES) $(HEADER) ./main.cpp $(MAKE_FILE)
	QNX_HOST=$(QNX_HOST) QNX_TARGET=$(QNX_TARGET_X86_64) $(QNX_HOST)/usr/bin/q++ -Vgcc_ntox86_64 \
			-O0 -g -Wpedantic -Wall $(SOURCES) $(INCLUDE) ./main.cpp -o $(DEBUG)

$(TEST): $(SOURCES) $(HEADER) ./main.cpp $(MAKE_FILE)
	g++ -std=c++11 -O2 -g -Wpedantic -Wall $(SOURCES) $(INCLUDE) ./main.cpp -o $(TEST)

go:	$(TEST)
	./$(TEST)

clean:
	rm -rf $(SHLIB) $(DEBUG) callgrind.out.* html latex

debug: $(DEBUG)
	cgdb -d /opt/tooling/qnx/qnx700_ga/host/linux/x86_64/usr/bin/ntox86_64-gdb $(DEBUG) -- -x debug_script.gdb
