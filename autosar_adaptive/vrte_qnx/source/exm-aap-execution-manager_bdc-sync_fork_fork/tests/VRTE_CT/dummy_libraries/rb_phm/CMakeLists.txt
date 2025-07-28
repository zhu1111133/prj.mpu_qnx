message(STATUS "Building the dummy phm library")

add_library(dummy-rb-phm SHARED
    src/SupervisedEntityImplWrapper.cpp
)

set_target_properties(dummy-rb-phm PROPERTIES OUTPUT_NAME "rb-phm")

target_link_libraries(dummy-rb-phm
    ${core-types_LIBRARIES}
)

target_include_directories(dummy-rb-phm BEFORE
    PRIVATE 
    ./inc/
)

add_dependencies(install_CT
    dummy-rb-phm
)

install (TARGETS dummy-rb-phm
         DESTINATION lib
         COMPONENT VRTE_CT
         PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)
