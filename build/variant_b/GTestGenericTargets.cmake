# Load the debug and release variables
get_filename_component(_DIR "${CMAKE_CURRENT_LIST_FILE}" PATH)
file(GLOB DATA_FILES "${_DIR}/GTestGeneric-*-data.cmake")

foreach(f ${DATA_FILES})
    include(${f})
endforeach()

# Create the targets for all the components
foreach(_COMPONENT ${sofa_quality_COMPONENT_NAMES} )
    if(NOT TARGET ${_COMPONENT})
        add_library(${_COMPONENT} INTERFACE IMPORTED)
        message(${GTestGeneric_MESSAGE_MODE} "Conan: Component target declared '${_COMPONENT}'")
    endif()
endforeach()

if(NOT TARGET sofa_quality::sofa_quality)
    add_library(sofa_quality::sofa_quality INTERFACE IMPORTED)
    message(${GTestGeneric_MESSAGE_MODE} "Conan: Target declared 'sofa_quality::sofa_quality'")
endif()
# Load the debug and release library finders
get_filename_component(_DIR "${CMAKE_CURRENT_LIST_FILE}" PATH)
file(GLOB CONFIG_FILES "${_DIR}/GTestGeneric-Target-*.cmake")

foreach(f ${CONFIG_FILES})
    include(${f})
endforeach()