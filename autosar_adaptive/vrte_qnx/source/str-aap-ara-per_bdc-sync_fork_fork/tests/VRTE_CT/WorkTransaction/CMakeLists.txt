# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ct(
    NAME
        WorkTransaction
    SRC
        WorkTransaction.cpp
        ${PROJECT_SOURCE_DIR}/source/utils/file_system_helper.cpp
        ${PROJECT_SOURCE_DIR}/source/utils/work_transaction.cpp
    )
