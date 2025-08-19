OBJ_DIR:=obj
BIN_DIR:=bin
OUTPUTBIN:=ut.bin

.SUFFIXES:

CXX=g++
CFLAGS=-std=c++11 -g -Wall -DUNIT_TEST -DDOIP_USE_FACTORY
INCLUDE_DIRS=-I .. -I../.. -I/usr/include
EXTRA_CFLAGS=$(INCLUDE_DIRS)


MOCKS_SRC:=ut_doip.cpp ut_utils.cpp ut_basicSetup.cpp mock/mock_types.cpp mock/mock_ethernetbus.cpp mock/mock_DoIP_Channel.cpp mock/mock_DoIP_Connection.cpp mock/mock_DoIP_Server.cpp  mock/mock_DoIP_Protocol.cpp mock/mock_DoIP_Factory.cpp mock/mock_DoIP_Socket.cpp
TESTS_SRC:=ut_DoIP_Connection.cpp ut_DoIP_Protocol.cpp ut_ethernetbus.cpp

SUT_SRC:=../DoIP_Connection.cpp ../DoIP_Protocol.cpp ../../doipcommon/DoIP_Types.h
COMMON_SRC:= $(MOCKS_SRC) $(TESTS_SRC)


LINK_DIRS=-L/usr/src/gmock/gtest  -L/usr/src/gmock/
#LINK_LIBS=-lgtest -lgtest_main  -lgmock -lgmock_main -lpthread
LINK_LIBS=-lgtest   -lgmock  -lpthread
LFLAGS= $(LINK_DIRS) $(LINK_LIBS)

VPATH= . $(dir $(COMMON_SRC)) $(OBJ_DIR)


COMMON_OBJS := $(patsubst %.cpp, $(OBJ_DIR)/%.o, $(notdir $(COMMON_SRC)))
COMMON_DEPS := $(COMMON_OBJS:.o=.d)

-include $(COMMON_DEPS)

$(OBJ_DIR)/%.d : %.cpp makefile
#	@echo M at $@ ...
#	@echo M smaller $< ...
#	@echo M at $@ ...
#	@echo COMMON_OBJS $(COMMON_OBJS)
#	@echo COMMON_DEPS $(COMMON_DEPS)
	$(CXX) $(CFLAGS) $(EXTRA_CFLAGS) -MM -MT"$@" -M $<  > $(@:.o=.d) 

$(OBJ_DIR)/%.o : %.cpp makefile $(OBJ_DIR)/%.d
#	@echo creating $@ ...
#	@echo CFLAGS $(CFLAGS) ...
#	@echo smaller $< ...
#	@echo at $@ ...
#	@echo COMMON_OBJS $(COMMON_OBJS)
#	@echo COMMON_DEPS $(COMMON_DEPS)
	$(CXX) $(CFLAGS) $(EXTRA_CFLAGS) -c $< -o $@ 

# This will make the cbsdk shared library
$(BIN_DIR)/$(OUTPUTBIN): $(COMMON_OBJS) $(COMMON_DEPS)
	@echo building output ...
	$(CXX) -o $(BIN_DIR)/$(OUTPUTBIN) $(COMMON_OBJS) $(LFLAGS)
