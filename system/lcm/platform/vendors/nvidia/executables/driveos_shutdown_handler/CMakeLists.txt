# Create binary rb-stm-shutdown-driveos
add_executable(rb-stm-shutdown-driveos
    driveos_shutdown_handler.cpp)

target_link_libraries(rb-stm-shutdown-driveos PUBLIC
    log-framework-if
    STM::OS_INFRASTRUCTURE)

#install the binary
install(TARGETS
        rb-stm-shutdown-driveos
        RUNTIME DESTINATION ${INSTALL_PREFIX}/opt/app/rb-stm-shutdown-driveos/bin
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ)
