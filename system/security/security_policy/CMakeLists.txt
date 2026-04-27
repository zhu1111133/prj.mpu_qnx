cmake_minimum_required(VERSION 3.12)
project(security_policy_customer)

# Resolve customer variant from environment
set(CUSTOMER_VARIANT "$ENV{RB_CUSTOMER_NAME}")
message(STATUS "Security policy - customer: ${CUSTOMER_VARIANT}")
if(CUSTOMER_VARIANT STREQUAL "")
    message(WARNING "Unknown customer variant, defaulting to ppj_fvg4")
    set(CUSTOMER_VARIANT "ppj_fvg4")
endif()

set(CUSTOMER_POLICY_SRC "${ROOT_PROJECT_PATH}/customers/${CUSTOMER_VARIANT}/security/security_policy/policy_customer")
set(SYSTEM_POLICY_DST  "${ROOT_PROJECT_PATH}/system/security/policy/policy_customer")

if(EXISTS "${CUSTOMER_POLICY_SRC}")
    message(STATUS "Copying policy_customer from: ${CUSTOMER_POLICY_SRC}")
    add_custom_target(
        copy_policy_customer ALL
        COMMAND ${CMAKE_COMMAND} -E copy
            ${CUSTOMER_POLICY_SRC}
            ${SYSTEM_POLICY_DST}
        COMMENT "Copying policy_customer from ${CUSTOMER_VARIANT} to system security_policy"
    )
else()
    message(WARNING "policy_customer not found for '${CUSTOMER_VARIANT}' at ${CUSTOMER_POLICY_SRC}, skipping")
endif()
