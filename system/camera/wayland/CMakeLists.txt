set(xdg_shell_protocol ${WAYLAND_PROTOCOLS_OUT_DIR}/xdg-shell-protocol.c)
add_library(xdg_common STATIC ${xdg_shell_protocol})

find_package(PkgConfig REQUIRED)
pkg_check_modules(WAYLAND_SCANNER REQUIRED wayland-scanner)
pkg_get_variable(WAYLAND_SCANNER_EXEC wayland-scanner wayland_scanner)
pkg_check_modules(WAYLAND_PROTOCOLS REQUIRED wayland-protocols)
pkg_get_variable(WAYLAND_PROTOCOLS_DIR wayland-protocols pkgdatadir)

add_custom_target(wayland_generated_files
    COMMAND ${WAYLAND_SCANNER_EXEC} client-header
    ${WAYLAND_PROTOCOLS_DIR}/stable/xdg-shell/xdg-shell.xml
    ${WAYLAND_PROTOCOLS_OUT_DIR}/xdg-shell-client-protocol.h

    COMMAND ${WAYLAND_SCANNER_EXEC} private-code
    ${WAYLAND_PROTOCOLS_DIR}/stable/xdg-shell/xdg-shell.xml
    ${WAYLAND_PROTOCOLS_OUT_DIR}/xdg-shell-protocol.c
    BYPRODUCTS xdg-shell-client-protocol.h xdg-shell-protocol.c)

add_dependencies(xdg_common wayland_generated_files)