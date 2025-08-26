.. test_spec:: Check that compiler can parse and generate extension symbols as specified
   :id: TS_BINARY_EXT_FC_INFO
   :status: accepted
   :tests: SWS_FLATBUFFERS_EXT_00001, SWS_FLATBUFFERS_EXT_00014, SWS_FLATBUFFERS_EXT_00015
   :satisfied_by: TR_BINARY_EXT_FC_INFO

   **Test Design**

      This test checks that the compiler can use ``--vrte-extension`` flag to enable VRTE extensions, and
      that it can parse VRTE extensions from schema input and generate correct output with said symbols.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Only schema compiled with VRTE extensions enabled defines VRTE extension macro.
      - Scenario 2: Extension class holding FcInfo only available from schema compiled with VRTE extensions enabled.
      - Scenario 3: FcInfo class (a.k.a. T) publicly derives from FcBase<T>.
      - Scenario 4: FcInfo values match values from schema.
      - Scenario 5: FcInfo type is nothrow default constructible.

      Usage methods to determine the test content:

      - Requirement based testing
      - Interface testing
      - Scenario testing


   **Test Details**

      - Test Preparation: Generate header files from flatbuffer schema

        This "scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              =================== ======================= =========================== ==================
              Input Filename      Required Content        Output Filename             Extensions Enabled
              =================== ======================= =========================== ==================
              schema/enabled.fbs  // ENABLED version 4.5  schema/enabled_generated.h  Yes
              schema/disabled.fbs // DISABLED version 2.3 schema/disabled_generated.h No
              =================== ======================= =========================== ==================

              Each input file shall exist and have at minimum the required content, plus any other content required to
              compile successfully (such as an empty root type).

              The file will be passed to the ``flatc`` compiler with the ``--cpp`` flag, as well as the ``vrte-extension``
              flag if extensions are enabled.

           **Expected Result**

              Header file with name matching ``Output Filename`` is generated successfully with no diagnostic warnings
              from ``flatc``.


      - Scenario 1: Only schema compiled with VRTE extensions enabled defines VRTE extension macro.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Check macro for enabled schema

           **Description**

             Check if macro FLATBUFFERS_VRTE_ENABLED is defined, and its value.

           **Expected Result**

              Macro FLATBUFFERS_VRTE_ENABLED is defined to the value ``1``.

        #. Check macro for disabled schema

           **Description**

              Check if macro FLATBUFFERS_VRTE_DISABLED is defined, and its value.

           **Expected Result**

              Macro FLATBUFFERS_VRTE_DISABLED is not defined.


      - Scenario 2: Extension class holding FcInfo only available from schema compiled with VRTE extensions enabled.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Check class with FcInfo for enabled schema

           **Description**

              Check if the class ``::flatbuffers::vrte::ENABLED`` is defined

           **Expected Result**

              Class is defined.

        #. Check class with FcInfo for disabled schema

           **Description**

              Check if the class ``::flatbuffers::vrte::DISABLED`` is defined

           **Expected Result**

              Class is not defined.


      - Scenario 3: FcInfo class (a.k.a. T) publicly derives from FcBase<T>.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Check public base class for FcInfo from enabled schema

           **Description**

              Check if the class ``::flatbuffers::vrte::ENABLED`` publicly derives from
              ``::flatbuffers::vrte::FcBase<::flatbuffers::vrte::ENABLED>`` using a combination of
              ``std::is_base_of`` and ``std::is_convertible``.

           **Expected Result**

              Class ``ENABLED`` publicly derives from ``FcBase<ENABLED>``.


      - Scenario 4: FcInfo values match values from schema.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Compare generated values against expected values

           **Description**

              Check the following functions provide the expected values:

              ============================================ =========
              Function Name                                Result
              ============================================ =========
              ::flatbuffers::vrte::ENABLED::versionMajor() 4
              ::flatbuffers::vrte::ENABLED::versionMinor() 5
              ::flatbuffers::vrte::ENABLED::name()         "ENABLED"
              ============================================ =========

           **Expected Result**

              Function results match as described in the table.


      - Scenario 5: FcInfo type is nothrow default constructible.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Check that FcInfo type is nothrow default constructible

           **Description**

              Check ``std::is_nothrow_default_constructible<::flatbuffers::vrte::ENABLED>::value``.

           **Expected Result**

              Value is ``true``.


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtExtFcInfo`` and execute ``run.sh``.

         **Expected Result**

            - Output ``Execution of binary './BtExtFcInfo' with filter '*' was successful``
            - File ``BtExtFcInfo.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtExtFcInfo_stdout.log`` was created and contains the lines ``[  PASSED  ] 5 tests.``