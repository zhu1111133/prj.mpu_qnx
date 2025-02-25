# Generate FSM
generate_state_machine(
    NAME            fsmmachinefg
    FSM             fsmmachinefg.fsm
)

# Build plugin
add_plugin(
    TARGET          rb-sm-plugin-fgm-machinefg
    TYPE            MODULE
    SOURCES         fsmmachinefgimpl.cpp
                    fsmmachinefgplugin.cpp
    LIBRARIES       fsmmachinefg

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
