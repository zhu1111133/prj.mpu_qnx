# Load the debug and release variables
get_filename_component(_DIR "${CMAKE_CURRENT_LIST_FILE}" PATH)
file(GLOB DATA_FILES "${_DIR}/googletest_baremetal-*-data.cmake")

foreach(f ${DATA_FILES})
    include(${f})
endforeach()

# Create the targets for all the components
foreach(_COMPONENT ${googletest_baremetal_COMPONENT_NAMES} )
    if(NOT TARGET ${_COMPONENT})
        add_library(${_COMPONENT} INTERFACE IMPORTED)
        message(${googletest_baremetal_MESSAGE_MODE} "Conan: Component target declared '${_COMPONENT}'")
    endif()
endforeach()

if(NOT TARGET googletest_baremetal::googletest_baremetal)
    add_library(googletest_baremetal::googletest_baremetal INTERFACE IMPORTED)
    message(${googletest_baremetal_MESSAGE_MODE} "Conan: Target declared 'googletest_baremetal::googletest_baremetal'")
endif()
# Load the debug and release library finders
get_filename_component(_DIR "${CMAKE_CURRENT_LIST_FILE}" PATH)
file(GLOB CONFIG_FILES "${_DIR}/googletest_baremetal-Target-*.cmake")

foreach(f ${CONFIG_FILES})
    include(${f})
endforeach()