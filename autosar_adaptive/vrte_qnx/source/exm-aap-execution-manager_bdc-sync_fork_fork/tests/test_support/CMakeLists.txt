add_library (test_support
    test_support.cpp)

add_library (EXM::TEST_SUPPORT ALIAS test_support)

target_include_directories(test_support PUBLIC ./)