cmake_minimum_required(VERSION 3.12)
project(security_qtdPubKey)

set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc")

# Resolve customer variant from environment
set(CUSTOMER_VARIANT "$ENV{RB_CUSTOMER_NAME}")
message(STATUS "QTD key install - customer: ${CUSTOMER_VARIANT}")
if(CUSTOMER_VARIANT STREQUAL "")
    message(WARNING "Unknow customer variant")
    set(CUSTOMER_VARIANT "ppj_fvg4")  # Default to ppj_fvg4
endif()

set(QTD_PUB_KEY_SRC "${ROOT_PROJECT_PATH}/customers/${CUSTOMER_VARIANT}/keys/qtd_pub_key")

if(EXISTS "${QTD_PUB_KEY_SRC}")
    message(STATUS "Installing qtd_pub_key from: ${QTD_PUB_KEY_SRC}")
    add_custom_target(
        install_qtd_pub_key ALL
        COMMAND ${CMAKE_COMMAND} -E copy  ${QTD_PUB_KEY_SRC}/ec_public_key_kms.pem ${QNX_INSTALL_PATH}/qtd_pub_key/ec_public_key_kms.pem
        COMMENT "Installing qtd_pub_key for ${CUSTOMER_VARIANT} to ${QNX_INSTALL_PATH}/qtd_pub_key"
    )
else()
    message(WARNING "qtd_pub_key not found for customer '${CUSTOMER_VARIANT}' at ${QTD_PUB_KEY_SRC}, skipping key installation")
endif()
