#!/bin/bash
MOCKS="mock/mock_types.cpp mock/mock_ethernetbus.cpp mock/mock_DoIP_Connection.cpp mock/mock_DoIP_Server.cpp  mock/mock_DoIP_Protocol.cpp mock/mock_DoIP_Factory.cpp mock/mock_DoIP_Socket.cpp"
TESTS="ut_DoIP_Connection.cpp ut_DoIP_Protocol.cpp ut_ethernetbus.cpp"
#TESTS="ut_ethernetbus.cpp"

CMD="g++ -std=c++11  -I.. -I../.. -fPIC -g -Wall -lpthread -o ut_doip.bin ut_doip.cpp $TESTS $MOCKS -L/usr/src/gmock/gtest -lgtest -lgtest_main -L/usr/src/gmock/ -lgmock -lgmock_main -lpthread"

echo executing:
echo $CMD
`$CMD`
#g++ -std=c++11  -I.. -I../.. -fPIC -g -Wall -lpthread -o ut_doip.bin ut_doip.cpp $TESTS $MOCKS -L/usr/src/gmock/gtest -lgtest -lgtest_main -L/usr/src/gmock/ -lgmock -lgmock_main -lpthread
