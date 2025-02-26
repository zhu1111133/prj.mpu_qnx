#
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
find_package(GTest 1.11 REQUIRED CONFIG)

# ctchotalib for codecoverage.
if(${do_Coverage} STREQUAL "ctc")
    find_package(Coverage)
endif()
include(cmake/Helpers.cmake)

# Workaround for manual inclusion of libsomeip directories in UTs
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/../../libsomeip/include/com-someip")
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/../../libsomeip/include/com-someip/internal")
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/../../libsomeip/common/include")

add_subdirectory("ApplicationGateway_UT")
add_subdirectory("SomeIpMapHandler_UT")
add_subdirectory("ConfigValidator_UT")
add_subdirectory("ConfigReader_UT")
add_subdirectory("ConfigStorer_UT")
add_subdirectory("JsonStore_UT")
add_subdirectory("ConfigManager_UT")
add_subdirectory("MessageImpl_UT")
add_subdirectory("SomeIpUtility_UT")
add_subdirectory("ThreadPool_UT")
add_subdirectory("ThreadImpl_UT")
add_subdirectory("MessageComponentImpl_UT")
add_subdirectory("MessageSDImpl_UT")
add_subdirectory("VectorConverterImpl_UT")
add_subdirectory("EntryImpl_UT")
add_subdirectory("ServiceEntryImpl_UT")
add_subdirectory("EventgroupEntryImpl_UT")  
add_subdirectory("AccumulationHandler_UT")
add_subdirectory("ProtocolHandler_UT")
add_subdirectory("TcpCommunicator_UT")
add_subdirectory("TcpHandler_UT")
add_subdirectory("TpHandler_UT")
add_subdirectory("UdpCommunicator_UT")
add_subdirectory("UdpHandler_UT")
add_subdirectory("SDMapHandler_UT")
add_subdirectory("OptionImpl_UT")
add_subdirectory("IpOptionImpl_UT")
add_subdirectory("RuntimeApplication_UT")
add_subdirectory("SDValidator_UT")
add_subdirectory("RuntimeManager_UT")
add_subdirectory("SomeIpHandler_UT")
add_subdirectory("SomeIpValidator_UT")
add_subdirectory("PrimitiveTypes_UT")
add_subdirectory("SDDefines_UT")
add_subdirectory("SomeIpMapTypes_UT")
add_subdirectory("LogManager_UT")
add_subdirectory("RxFindService_UT")
add_subdirectory("RxOfferService_UT")
add_subdirectory("RxSubscribe_UT")
add_subdirectory("TxFindService_UT")
add_subdirectory("TxOfferService_UT")
add_subdirectory("TxSubscribe_UT")
add_subdirectory("LocalGateway_UT")
add_subdirectory("SDRuntime_UT")
add_subdirectory("SDMessageFactory_UT")
add_subdirectory("SDManager_UT")
add_subdirectory("TimerManager_UT")
add_subdirectory("TimerThreadImpl_UT")
add_subdirectory("TimerThreadPool_UT")

if(CMAKE_SYSTEM_NAME MATCHES QNX)
install(FILES ../../_build/lib/liballochook_ut.so DESTINATION share/tests/VRTE_UT/lib COMPONENT COM_TEST_UT OPTIONAL)
endif(CMAKE_SYSTEM_NAME MATCHES QNX)
# !WORKAROUND!
# ctchota library is currently not fetched as a prebuild conan package (which should be the case).
# The library is required to collect code coverage information while running the unit tests.
# Ideally it shall be available for all variants but this is not the case.
# Install is required as from the build job only the _bin folder is forwarded to the unit test job.
# Alternatively the unit test could be build in the unit test job.
install(FILES ../../_build/lib/libctchota.so DESTINATION share/tests/VRTE_UT/lib COMPONENT COM_TEST_UT OPTIONAL)
install(FILES ../../_build/ALL.sym DESTINATION share/tests/VRTE_UT/coverage COMPONENT COM_TEST_UT OPTIONAL)
