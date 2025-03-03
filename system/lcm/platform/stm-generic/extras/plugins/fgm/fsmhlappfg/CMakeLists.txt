# Generate FSM
generate_state_machine(
    NAME            fsmhlappfg
    FSM             fsmhlappfg.fsm
)

# Build plugin
add_plugin(
    TARGET          rb-sm-plugin-fgm-hlappfg
    TYPE            MODULE
    SOURCES         fsmhlappfgimpl.cpp
                    fsmhlappfgimpl.hpp
                    fsmhlappfgplugin.cpp
                    fsmhlappfgplugin.hpp
    LIBRARIES       fsmhlappfg

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)