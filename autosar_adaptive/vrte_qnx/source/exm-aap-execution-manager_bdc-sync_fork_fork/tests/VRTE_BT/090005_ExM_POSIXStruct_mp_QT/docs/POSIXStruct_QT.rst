090005_ExM_POSIXStruct_mp_QT
====================================

.. test_spec:: 090005_ExM_POSIXStruct_mp_QT
   :id: TS_BT_posixstruct_mp
   :status: accepted
   :tests: SWS_EM_EXT_100150, SWS_EM_EXT_100169
   :tags: test_req_based

    This test shall verify the implementations of the enum class definition in the ProcessStateClientErrc.hpp and the structure definition in the PosixProcess.hpp  against the corresponding software specifications.

    **Test Environment**
        The script `bt_setup.py` is used to build the binary tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls script `bt_run.py` to handle test execution.
        The build artifacts are the test executables and various dynamic and static libraries and generated files from ARXML.
        The target image for the Binary tests downloads the required libraries from the conan packages.

    **Test Preparation**
        The Binary Tests are run via the script `bt_run.py`. The tests are built and copied over to the QEMU machine.
        Each test is run sequentially due to various system calls which may impair results if run parallel. The test script opens a SSH connection to the QEMU machine and runs the test executable.
        The script collects the manner in which the test finishes, and its output. It finishes by creating the reports which will be available as artifacts and used for documentation.

    **Selected Test Case Elicitation Methods**
       - Requirements-based Test Definition

    **Pre-conditions**

        **Configuration**
          - None

        **Business logic for applications**

          - Each requirement is verified by one or more tests, depending on the complexity of the implementation

                - Requirement SWS_EM_EXT_100150: Testing that ProcessStateClientErrc is an enumaration class.
                - Requirement SWS_EM_EXT_100169: Testing that PosixProcess is a structure.


    **Test Case Design**

        Test the enum class definition of the ProcessStateClientErrc enum class and the structure definition of the PosixProcess structure using GTest and metaprogramming features.
        Verify the following:
            - Syntax
            - Exception safety

    **Test Steps**

        1. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc is an enum class.

            **Expected Result:**

                * ProcessStateClientErrc is an enum class.

        2. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc has the underlying type of 'ara::core::ErrorDomain::CodeType'.

            **Expected Result:**

                * ProcessStateClientErrc has the underlying type of 'ara::core::ErrorDomain::CodeType'.


        3. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kGeneralError with a value of 1.

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kGeneralError with a value of 1.

        4. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kCommunicationError with a value of 2.

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kCommunicationError with a value of 2.

        5. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kPosixProcessOverflow with a value of 4.

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kPosixProcessOverflow with a value of 4.

        6. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kNoOsInteraction with a value of 5.

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kNoOsInteraction with a value of 5.

        7. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kNoStateManagement with a value of 6.

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kNoStateManagement with a value of 6.

        8. Testing SWS_EM_EXT_100150: Check if the ProcessStateClientErrc contains the entry kNoExmConfiguration with a value of 7.

            **Expected Result:**

                * ProcessStateClientErrc contains the entry kNoExmConfiguration with a value of 7.

        9. Testing SWS_EM_EXT_100169: Check if the PosixProcess is a struct.

            **Expected Result:**

                * PosixProcess is a struct.

        10. Testing SWS_EM_EXT_100169: Check if the PosixProcess struct has a field 'id' of type 'int16_t'.

            **Expected Result:**

                * PosixProcess struct has a field 'id' of type 'int16_t'.

        11. Testing SWS_EM_EXT_100169: Check if the PosixProcess struct has a field 'processStateId' of type 'exm::apl::State'.

            **Expected Result:**

                * PosixProcess struct has a field 'processStateId' of type 'exm::apl::State'.

        12. Testing SWS_EM_EXT_100169: Check if the PosixProcess struct has a field 'funcGroupStateId' of type 'int16_t'.

            **Expected Result:**

                * PosixProcess struct has a field 'funcGroupStateId' of type 'int16_t'.

        13. Testing SWS_EM_EXT_100169: Check if the PosixProcess struct has a field 'systemClockTimestamp' of type 'timespec'.

            **Expected Result:**

                * PosixProcess struct has a field 'systemClockTimestamp' of type 'timespec'.

    **Post-conditions**

        - Terminate any running process related to this QT.


.. test-file:: 090005_ExM_POSIXStruct_mp_QT_report.xml
    :file: _bt/_test_reports/bt_logs/090005_ExM_POSIXStruct_mp_QT_report.xml
    :id: BT_090005_ExM_POSIXStruct_mp_QT
    :auto_suites:
    :auto_cases: