.. test_spec:: Verify that any changes we make doesn't break other FC's DSLS
   :id: TS_BINARY_DSLS
   :status: accepted
   :tests:
   :satisfied_by: TR_BINARY_DSLS

   **Test Design**

      The following usage scenario template has been identified:

      - Scenario {FC}: Flatc successfully compiles {FC}.fbs file generated from {FC}.ecucfgdsl file with vrte extensions enabled.

      A new scenario will be generated with this template for each FC's .ecucfgdsl file obtained from STUDIO tool.

      Used methods to determine the test content:

      - Scenario testing


   **Test Details**

      - Test Preparation: Obtain available FCs' .ecucfgdsl files from STUDIO tool

        This "scenario" handles the preparation that is identical for all other scenarios.

        #. Download STUDIO tool via conan

           **Description**

              Download latest version of ``vrte_fs_processor_cli`` via Conan.

           **Expected Result**

              Latest version of ``vrte_fs_processor_cli`` is available in local Conan cache.

        #. Find all FCs' DSL files

           **Description**

              Search for all files match relative path from ``vrte_fs_processor_cli``'s root directory in local Conan
              cache:

              ``plugins/com.bosch.vrte.adaptive.ecucfg.dsls_*/dsls/*.ecucfgdsl``

           **Expected Result**

              Possibly empty list of {FC}.ecucfgdsl file paths now available to use in other scenarios.


      - Scenario {FC}: Flatc successfully compiles {FC}.fbs file generated from {FC}.ecucfgdsl file with vrte extensions enabled.

        #. Prepare test environment

           **Description**

              Execute scenario "Test Preparation" if not already executed.

           **Expected Result**

              Scenario was executed successfully.

        #. Convert DSL file to FBS file

           **Description**

              Use ``vrte_fs`` to convert ``{FC}.ecucfgdsl`` file to ``{FC.fbs}`` file.

           **Expected Result**

              File ``{FC.fbs}`` is created with no warnings or errors.

        #. Use flatc to generate header file from FBS file

           **Description**

              Call ``flatc --vrte-extension --cpp {FC}.fbs``.

           **Expected Result**

              Command terminates with exit code ``0`` and no warnings or errors.


   **Test Execution**

      #. **Description**

            Prepare test cases as described above.

            Execute ``run_on_host.sh`` to collect the test results through ``run.py`` script.

         **Expected Result**

            File ``BtDSLs.xml`` was created and contains no error reports (``testsuites [...] errors="0"``)
