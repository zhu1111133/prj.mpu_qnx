#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# Common Abort test builder utility function
function(func BT_NAME)
    add_executable(${BT_NAME}
            ${BT_NAME}.cpp
        )

    target_link_libraries(${BT_NAME} PRIVATE
            ara::core
            GTest::Main
            ${GMOCK}
        )

	install(TARGETS ${BT_NAME}
			RUNTIME DESTINATION share/test/VRTE_BT/${package_name}
			COMPONENT BT
		)

    Add_Sanitizer_Options(${BT_NAME})

	add_dependencies(build_BT ${BT_NAME})

    add_test(${BT_NAME} ${BT_NAME} "--gtest_output=xml:${BT_RESULT_DIR}/${BT_NAME}.xml")
endfunction()

# ====================== AbortOperation_BT ======================
func(AbortOperation_BT)

# ================= AbortOperationMultiThread_BT ================
func(AbortOperationMultiThread_BT)

# =============== AbortOperationWithoutHandler_BT ===============
func(AbortOperationWithoutHandler_BT)

# ==================== AbortSignalIsRaised_BT ===================
func(AbortSignalIsRaised_BT)
