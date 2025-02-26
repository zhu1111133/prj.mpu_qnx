
# Local find module file to use CTC from a local build
# HINTS:
# - The codecoverage package needs to be available where the VRTE puts it:
#   /home/$ENV{USER}/.conan/data/codecoverage/1.0.5/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31
# - License server must be given via ENV variable LM_LICENSE_FILE

set(CODECOVERAGE_DIR /home/$ENV{USER}/.conan/data/codecoverage/1.0.5/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31)

if (NOT EXISTS ${CODECOVERAGE_DIR})
    message(FATAL_ERROR "Expected to find codecoverage package in ${CODECOVERAGE_DIR}, but it's not there.")
endif()

if ("$ENV{LM_LICENSE_FILE}" STREQUAL "")
    message(FATAL_ERROR "ENV var LM_LICENSE_FILE must be set when CTC coverage is active.")
endif()

set(CTC_TOOL_DIR ${CODECOVERAGE_DIR}/ctctool)
set(CTC_CFG_DIR ${CODECOVERAGE_DIR}/ctc-cfg)

# Set variables needed for the vrteb scripts
set(CTCHOME ${CTC_TOOL_DIR}/lib/ctc)
set(ENV{CTCHOME} ${CTCHOME})
set(CTC ${CTC_TOOL_DIR}/bin/ctc)
set(ENV{CTC} ${CTC})
# Used as destination for the ALL.sym, will be in _build/tests
set(ENV{VRTEB_CURRENT_BUILD_DIR} ${CMAKE_CURRENT_BINARY_DIR})

# Set CTC_INI to the file which the pipeline uses
# HINT: We have to provide the CTC server path additionally to make this work
set(CTC_INI ${CTC_CFG_DIR}/cloud/ctc.ini)

set(CTC_HOTA_FOLDER ${CTC_TOOL_DIR}/lib/ctc/hota)
file(GLOB CTC_HOTA_SRCS "${CTC_HOTA_FOLDER}/*.c" "${CTC_HOTA_FOLDER}/*.h")
add_library(ctchota SHARED "${CTC_HOTA_SRCS}")
target_include_directories(ctchota PUBLIC ${CTC_TOOL_DIR}/include)
get_target_property(LIB_INCLUDES ctchota INCLUDE_DIRECTORIES)
