# Generate FSM
generate_state_machine(
    NAME            fsmplatformfg
    FSM             fsmplatformfg.fsm
)

# Build plugin
add_plugin(
    TARGET          rb-sm-plugin-fgm-platformfg
    TYPE            MODULE
    SOURCES         fsmplatformfgimpl.cpp
                    fsmplatformfgplugin.cpp
    LIBRARIES       fsmplatformfg

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
