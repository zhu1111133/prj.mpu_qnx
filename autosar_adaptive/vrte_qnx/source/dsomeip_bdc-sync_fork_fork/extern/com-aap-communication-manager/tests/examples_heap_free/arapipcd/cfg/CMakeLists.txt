# © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation

# Generate the comapi library.
#
# There are two cmake functions available to do this:
# - from the com package: add_vrte_comapi_library
# - from the vrteb package: vrteb_generate_comapi
#
# Below we generate the comapi with the cmake function from the com package.
add_vrte_comapi_library(com_example_arapipcd_comapi
    PROXIES
        "vrte/com/examples/arapipcdexample"
    SKELETONS
        "vrte/com/examples/arapipcdexample"
    ARXMLS
        "ar_21_11/ArapipcdExample_Manifest.hadl"
    GEN_SRC
        "_gen"
)

# Add the comapi to the example's custom target
add_dependencies(com_example_arapipcd com_example_arapipcd_comapi)
