
# Workaround for duplicate symbols, because we link against the lib we provide externally
# TODO: Remove this once we have link against a shared lib of pipc
add_link_options(LINKER:--allow-multiple-definition)

# Set install folder for component tests
set(INSTALL_FOLDER_BASE "share/tests/CTs") 

# Custom target, which builds all CTs
add_custom_target(CTs)

add_subdirectory(ara_com_CT)
add_subdirectory(ByteOrder_CT)
add_subdirectory(CfgMapping_CT)
add_subdirectory(ConfigReader_CT)
add_subdirectory(E2E_CT)
add_subdirectory(GeneratorNaming_CT)
add_subdirectory(Proxy_CT)
add_subdirectory(S2S_CT)
add_subdirectory(sd_CT)
add_subdirectory(Serialization_Deserialization_CT)
add_subdirectory(Skeleton_CT)
