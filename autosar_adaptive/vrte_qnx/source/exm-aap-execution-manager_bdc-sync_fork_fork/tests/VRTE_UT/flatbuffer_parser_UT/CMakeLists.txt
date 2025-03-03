include(vrteb_fs_cli)

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
    main.cpp
    FlatBufferParser_UT.cpp
    ${EM_APPL}/deliverables/src/config_loader/src/FlatBufferParser.cpp
    ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp
)

include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg
)

include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/flatbuffer_parser_UT
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/deliverables/src/config_loader/inc
    ${CMAKE_SOURCE_DIR}/deliverables/src/utils/inc
)

target_link_libraries(${THIS_TEST_NAME}
    PRIVATE EXM::UTILS
    PRIVATE EXM::TEST_COMMON
    PRIVATE EXM::TEST_SUPPORT
    PRIVATE EXM::TEST_FCT_REPLACEMENT
)