

###################### SOME/IP Domain Gateway ######################

add_executable(someip_domain_gateway
    Runtime.cpp
    Gateway.cpp
    main.cpp
)

target_include_directories (someip_domain_gateway
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(someip_domain_gateway
    com-someip
    secoc-lib
    exm-executionclient-lib
    com_internal_shared
    com_secoc_comapi
    gateway_config
    someip_log
)

# Install the gateway
install(
    TARGETS someip_domain_gateway
    DESTINATION rb-com/bin
    COMPONENT lib.runtime
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)
