# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
message(STATUS "########################################################################")
message(STATUS "#          Find Poco Config.cmake Start                               # ")
message(STATUS "########################################################################")

set(POCO_INC_PATH ${PROJ_ROOT}/3rdparty/poco-1.12.4/Foundation/include/)
list(APPEND POCO_INC_PATH ${PROJ_ROOT}/3rdparty/poco-1.12.4/JSON/include/)
list(APPEND POCO_INC_PATH ${PROJ_ROOT}/3rdparty/poco-1.12.4/Net/include/)
list(APPEND POCO_INC_PATH ${PROJ_ROOT}/3rdparty/poco-1.12.4/Util/include/)
list(APPEND POCO_INC_PATH ${PROJ_ROOT}/3rdparty/poco-1.12.4/XML/include/)
list(APPEND POCO_INC_PATH ${PROJ_ROOT}/3rdparty/poco-1.12.4/Zip/include/)

function(link_and_include_poco target)

    message(STATUS "link_and_include_poco ${TARGET_PLATFORMS_OS}")

    set(POCO_LIB_PATH ${PROJ_ROOT}/prebuild/lib/${TARGET_PLATFORMS_OS}/libPoco/)
 
    if(UNIT_TEST)
        set(POCO_LIB_PATH ${PROJ_ROOT}/prebuild/lib/${TARGET_PLATFORMS_OS}/libPoco/)
    endif(UNIT_TEST)

    target_link_directories(${target} PUBLIC ${POCO_LIB_PATH})

    target_include_directories(${target} PUBLIC ${POCO_INC_PATH})

    target_link_libraries(${target} PUBLIC ${POCO_LIB_PATH}/libPocoNet.a)
    target_link_libraries(${target} PUBLIC ${POCO_LIB_PATH}/libPocoZip.a)
    target_link_libraries(${target} PUBLIC ${POCO_LIB_PATH}/libPocoUtil.a)
    target_link_libraries(${target} PUBLIC ${POCO_LIB_PATH}/libPocoXML.a)
    target_link_libraries(${target} PUBLIC ${POCO_LIB_PATH}/libPocoJSON.a)
    target_link_libraries(${target} PUBLIC ${POCO_LIB_PATH}/libPocoFoundation.a)

endfunction()