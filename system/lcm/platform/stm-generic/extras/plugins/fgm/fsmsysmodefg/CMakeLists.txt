# Generate FSM
generate_state_machine(
    NAME            fsmsysmodefg
    FSM             fsmsysmodefg.fsm
)

# Build plugin
add_plugin(
    TARGET          rb-sm-plugin-fgm-sysmodefg
    TYPE            MODULE
    SOURCES         fsmsysmodefgimpl.cpp
                    fsmsysmodefgimpl.hpp
                    fsmsysmodefgplugin.cpp
                    fsmsysmodefgplugin.hpp
    LIBRARIES       fsmsysmodefg

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)