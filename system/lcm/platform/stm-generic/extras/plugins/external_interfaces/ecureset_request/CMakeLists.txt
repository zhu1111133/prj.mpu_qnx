add_plugin(
    TARGET          rb-sm-plugin-if-ecureset-request
    TYPE            SHARED
    SOURCES         ecuresetrequestimpl.cpp
                    ecuresetrequestplugin.cpp
    LIBRARIES       dia-diagnostic-manager::rb-diag

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
