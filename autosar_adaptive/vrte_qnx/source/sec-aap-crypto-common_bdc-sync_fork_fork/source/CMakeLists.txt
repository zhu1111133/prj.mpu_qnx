if (ENABLE_API)
    add_subdirectory(crypto_api)
endif()

if (ENABLE_DAEMON)
    add_subdirectory(crypto_daemon)
endif()

add_subdirectory(crypto_ipc)
add_subdirectory(importfmt)
