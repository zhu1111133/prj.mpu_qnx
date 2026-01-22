add_executable(keyinject_app
    main.cpp
)

target_link_libraries(keyinject_app
    PRIVATE
        keyinjection
)
