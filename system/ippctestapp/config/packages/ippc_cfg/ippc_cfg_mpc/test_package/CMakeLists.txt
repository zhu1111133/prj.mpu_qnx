cmake_minimum_required(VERSION 3.21)
project(pkgtest)

find_package(ippc_cfg_mpc CONFIG REQUIRED)

add_executable(pkgtest
    main.c
)

target_link_libraries(
    pkgtest
    PRIVATE
        ippc::ippc_cfg_mpc
)
