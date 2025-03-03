#  load testing cmake interface library
include(${CMAKE_CURRENT_SOURCE_DIR}/testing.cmake)

add_subdirectory(evmDispacther_UT)
add_subdirectory(evmIncHandler_UT)
add_subdirectory(evmDebounce_UT)
# add_subdirectory(faultLightHandler_UT)
add_subdirectory(eventHandler_UT)
add_subdirectory(eventHandlerforAsw_UT)
add_subdirectory(fidHandler_UT)
add_subdirectory(shadowModeHandler_UT)
#add_subdirectory(remoteDtcReport_UT)
