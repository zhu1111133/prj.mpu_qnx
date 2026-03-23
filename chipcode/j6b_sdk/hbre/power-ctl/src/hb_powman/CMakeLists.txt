
include_directories(
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/
  )

# -------------------------- 编译动态库 libhb_powman.so -------------------------
# 定义动态库源文件
set(POWMANLIB_SOURCES lib/hb_powmanlib.c os/lnx/connect.c)

# 构建动态库
add_library(hb_powman SHARED ${POWMANLIB_SOURCES})

target_include_directories(hb_powman
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include
  )

# 设置库输出名称（确保生成 libhb_powman.so）
set_target_properties(hb_powman PROPERTIES OUTPUT_NAME "hb_powman")

# 设置库版本（可选）
set_target_properties(hb_powman PROPERTIES VERSION 1.0 SOVERSION 1)

# ------------------------ 编译可执行程序 hb_powman_server -----------------------
# 定义可执行程序源文件
set(POWMAN_SERVER_SOURCES server/hb_powman_server.c log.c os/lnx/connect.c)

# 构建可执行程序
add_executable(hb_powman_server ${POWMAN_SERVER_SOURCES})

target_compile_definitions(hb_powman_server PRIVATE PWR_LOG_IDENT="hb_powman_server")

# 可选：如果server依赖其他库，添加链接（示例）
# target_link_libraries(hb_powman_server powerctl hb_powman)

# ------------------------ 编译可执行程序 hb_powman_bridge -----------------------
# 定义可执行程序源文件
set(POWMAN_BRIDGE_SOURCES bridge/hb_powman_bridge.c log.c os/lnx/connect.c)

# 构建可执行程序
add_executable(hb_powman_bridge ${POWMAN_BRIDGE_SOURCES})

target_compile_definitions(hb_powman_bridge PRIVATE PWR_LOG_IDENT="hb_powman_bridge")

# 链接依赖的动态库 libhb_powman.so
target_link_libraries(hb_powman_bridge PRIVATE hb_powman)


# -------------------------- 安装规则-----------------------------------
install(
  TARGETS
    hb_powman hb_powman_server
  RUNTIME
    DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/bin
  LIBRARY
    DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/lib
  PUBLIC_HEADER
    DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/hobot/include
  )

install(
  TARGETS
    hb_powman hb_powman_server
  RUNTIME
    DESTINATION $ENV{OUTPUT_HBROOTFS_DIR}/usr/hobot/bin
  LIBRARY
    DESTINATION $ENV{OUTPUT_HBROOTFS_DIR}/usr/hobot/lib
  PUBLIC_HEADER
    DESTINATION $ENV{OUTPUT_HBROOTFS_DIR}/usr/hobot/include
  )

install(
  TARGETS
    hb_powman_bridge
  RUNTIME
    DESTINATION ${CMAKE_INSTALL_PREFIX}/usr/lib/systemd/system-sleep/
)

install(FILES server/hb_powman_server.service DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/systemd/system)
