if(NOT CMAKE_SYSTEM_NAME STREQUAL "QNX")
    message(STATUS "non QNX build: ignore keyinject_app")
    return()
endif()

add_executable(keyinject_app
    main.cpp
)

target_link_libraries(keyinject_app
    PRIVATE
        keyinjection
)

set_target_properties(${keyinject_app} PROPERTIES LINK_FLAGS "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${keyinject_app}.map")
