project(crypto_daemon LANGUAGES CXX)

message(STATUS "${PROJECT_NAME}: compiled with c++${CMAKE_CXX_STANDARD}")

add_subdirectory(svc)
add_subdirectory(exe)
