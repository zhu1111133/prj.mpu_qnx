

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
    com_iam
    gateway_config
    someip_log
)

add_dependencies(someip_domain_gateway gateway_comclient_flatbuff)

# Install the gateway
install(
    TARGETS someip_domain_gateway
    DESTINATION rb-com/bin
    COMPONENT daemon.runtime
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)

# Install the gateway com client flatbuffer
install(
    FILES ${CMAKE_BINARY_DIR}/source/secoc/_gen/flatcfg/com_sipgateway/comclient_com_sipgateway__SWCL_1_flatcfg.bin
    DESTINATION rb-com/bin/flatcfg
    COMPONENT daemon.runtime
)

# Add the someip_domain_gateway to the deliverable binaries
add_dependencies(SW_BIN someip_domain_gateway)
