# @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

# Generate the comapi library.
#
# There are two cmake functions available to do this:
# - from the com package: add_vrte_comapi_library
# - from the vrteb package: vrteb_generate_comapi
#
# Below we generate the comapi with the cmake function from the com package.
add_vrte_comapi_library(com_example_ipc_comapi
    PROXIES
        "vrte/com/examples/ipcexample"
    SKELETONS
        "vrte/com/examples/ipcexample"
    ARXMLS
        "ar_21_11/IpcExample_ApplicationDesign.arxml"
    GEN_SRC
        "_gen"
)

# Add the comapi to the example's custom target
add_dependencies(com_example_ipc com_example_ipc_comapi)
