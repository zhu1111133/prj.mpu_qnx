
add_library(lcm_client
    src/LcmClient.cpp
    src/LcmClientCb.cpp)

target_link_libraries(lcm_client
    PUBLIC
        PRD::UTILS PRD::LOG PRD::FDBUS)

target_include_directories(lcm_client PUBLIC  
    ./inc)

if (USE_COM_MODE STREQUAL "FDBUS")
    # -Wno-undef for protobuffers auto-generated code
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} \
        -Wno-undef \
        -Wno-useless-cast \
        -Wno-conversion \
        -Wno-deprecated-declarations")

    set(IDL_GEN_ROOT ${CMAKE_INSTALL_PREFIX}/usr/share)
    set(PROTO_FILES ${IDL_GEN_ROOT}/idl-gen/com.bosch.cm.housekeeping.susdif.pb.cc)
    
    target_sources(lcm_client
        PRIVATE
            src/protobuf_client/fdbus/FdbusSusdClient.cpp
            src/protobuf_client/PBClient.cpp
            src/protobuf_client/fdbus/Factory.cpp
            ${PROTO_FILES})

    target_link_libraries(lcm_client
        PRIVATE
            protobuf)

    target_include_directories(lcm_client PUBLIC ${IDL_GEN_ROOT}/idl-gen)
elseif (USE_COM_MODE STREQUAL "SIGNAL")
    target_sources(lcm_client PRIVATE
        src/signal_client/SignalClient.cpp
        src/signal_client/ara_com/ShutdownPrepareListener.cpp
        src/signal_client/ara_com/Factory.cpp)
    
    # ARA::COM
    find_package(com-communication-manager)

    set(ARXML_FILES
        ${LOCAL_ARXML_DIR}/Cmp_LcmClient.arxml
        $ENV{RB_CFG_PATH}/interfaces/stm-aap-state-manager-triggerout_osmstate.arxml)
    ### generate C++ src files from ARXML files
    include(vrteb_fs_cli)
    set(proxy_lib_name_osmstate svi_osmstate_proxy_lib)
    vrteb_generate_comapi(
        SERVICE
            ara.sm.triggerout_osmstate
        OUTDIR
            ${CMAKE_CURRENT_BINARY_DIR}/gen
        PROXY_LIB
            ${proxy_lib_name_osmstate}
        ARXML
            ${ARXML_FILES})

    target_link_libraries(lcm_client
        PRIVATE
            ${proxy_lib_name_osmstate})

    target_include_directories(lcm_client
        PUBLIC
            src/signal_client)

else ()
    message(FATAL_ERROR "Invalid com mode USE_COM_MODE: ${USE_COM_MODE}")
endif ()

add_library(PRD::LCM_CLIENT ALIAS lcm_client)
