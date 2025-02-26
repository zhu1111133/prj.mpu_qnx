.. _configuration-reference-label:

*************
Configuration
*************

-------------------------------------------------
FlatCfg configuration based on Google flatbuffers
-------------------------------------------------

In xAAP the configuration of each function cluster is following the **FlatCfg** approach which bases on the open-source project of `FlatBuffers <https://flatbuffers.dev>`_.

The **FlatCfg** toolchain gets ARXML and ECUCFGDSL files as input and generates BIN files along with a related HEADER file to access the serialized data from the productive code.

The toolchain also creates and uses the intermediate formats of FBS and JSON files which will be explained in one of the later chapters.

.. list-table:: Formats used and created by the FlatCfg toolchain
   :widths: auto
   :header-rows: 0

   * - ARXML
     - ->
     - JSON
     - 
     - 
   * - ECUCFGDSL
     - ->
     - FBS
     - ->
     - H
   * - JSON + FBS
     - ->
     - BIN
     - 
     - 

The ARXML files contain the **data** to be serialized while the ECUCFGDSL files contain the **structure** along with the **transformation** rules to transfer the data elements into the placeholders of the structure.

Please find the documentation of *FlatCfg* with direct links to the most important chapters :

   - `FlatCfg / Introduction <https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-EcuConfiguration/flatcfg-lib/latest/docs/product_doc/product_doc.html#introduction>`_
   - `FlatCfg / Usage <https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-EcuConfiguration/flatcfg-lib/latest/docs/user_docs/integration_manual.html#usage>`_

.. _centralized_arxml_configuration-reference-label:

-------------------------------------------------------
Centralized ARXML configuration and BIN file generation
-------------------------------------------------------

There is a `configuration-generator <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?version=GT4.1.9>`_ repository which generates the BIN files for all function clusters and deploys them in the **flatcfg-configuration** package (including the BIN file of the STM).

To be able to generate the BIN files the *configuration-generator* centrally maintains the ARXML based configuration files of **all** function clusters and reads the individual ECUCFGDSL files from their deployed Conan package.

To allow other function clusters to access the ARXML based configuration files the *configuration-generator* repository deploys them via the **MachineManifest** package (example for version 4.2.6) where the ARXML files are located in the subfolder `/share/arxml_integration <https://platformara.jfrog.io/ui/repos/tree/General/vrte-rbdn-conan-snapshots-local/vrte-ci/MachineManifest/4.2.6/stable/c42c320afe513a5f68d26ee848b4286a/package/1301e71e96470252852d5b06030e8f592943de4a/e9397fb5bce61840c853c4409ddd2e97/conan_package.tgz/share/arxml_integration>`_.

Below you can find the locations of the STM specific **\*.bin** files which are part of the `flatcfg-configuration <https://platformara.jfrog.io/ui/repos/tree/General/vrte-rbdn-conan-snapshots-local/vrte-ci/flatcfg-configuration/4.2.4/stable/20a2daf1148cdda6e58aae25844d7507/package/1ccb9a670d6ef5d3d387421fe37ee4d21846680b/d1dc50d2bab007fa08d90a120080e11c/conan_package.tgz/stm-project/etc/ecu-cfg>`_ package (example for version 4.2.4).

   .. code::

      /stm-project/etc/ecu-cfg

         libaradiag_rb_stm__prp_class1_SWCL_flatcfg.bin
         log_rb_stm__prp_class1_SWCL_flatcfg.bin
         phm_rb_stm__prp_class1_SWCL_flatcfg.bin
         stm__prp_class1_SWCL_flatcfg.bin
         str_rb_stm__prp_class1_SWCL_flatcfg.bin

The file **stm__prp_class1_SWCL_flatcfg.bin** contains the STM specific configuration items which are loaded during the startup of the STM (see chapter :ref:`Load STM specific BIN file in productive code<load_stm_bin_file-reference-label>`).

The other files which start with the names of other function clusters (e.g. **<FC>** = log, phm, etc.) and have the term **rb_stm** in it's name are not loaded by the STM.

These **<FC>_rb_stm__prp_class1_SWCL_flatcfg.bin** files contain configurations which are specific to the **rb_stm** process but loaded and used by other function clusters.

.. _stm_specific_arxml_configuration_items-reference-label:

--------------------------------------
STM specific ARXML configuration items
--------------------------------------

As mentioned in the previous chapter the *configuration-generator* repository centrally maintains the ARXML files of **all** function clusters (including the STM specific ARXML files) which can be found at `this <https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator?version=GT4.1.9&path=/configuration/class1_qemu_qnx_ar-21-11>`_ location.

As described in chapter :ref:`Two staged FlatCfg code generation toolchain<two_staged_flatcfg_generation-reference-label>` the STM specific ARXML configuration items are transformed into a JSON file before the FlatCfg BIN file is finally generated.

The JSON files which are generated from the ARXML have a short lifetime as they are just used as intermediate transformation step (ARXML to JSON) before the resulting BIN file is generated.

To get an impression which ARXML configuration items find their way into the BIN file a look into the resulting **stm__prp_class1_SWCL_flatcfg.json** file (which contains the **DATA** taken from the ARXML files) can help.

The *stm__prp_class1_SWCL_flatcfg.json* file (among the JSON files from other function clusters) can be found in the `_gen <https://platformara.jfrog.io/ui/repos/tree/General/vrte-rbdn-conan-snapshots-local/vrte-ci/flatcfg-configuration/4.2.4/stable/20a2daf1148cdda6e58aae25844d7507/package/1ccb9a670d6ef5d3d387421fe37ee4d21846680b/d1dc50d2bab007fa08d90a120080e11c/conan_package.tgz/_gen/prp_class1_swcl>`_ folder of the *flatcfg-configuration* package (example version 4.2.4).

The `stm__prp_class1_SWCL_flatcfg.json <https://platformara.jfrog.io/ui/repos/tree/ViewSource/vrte-rbdn-conan-snapshots-local/vrte-ci/flatcfg-configuration/4.2.4/stable/20a2daf1148cdda6e58aae25844d7507/package/1ccb9a670d6ef5d3d387421fe37ee4d21846680b/d1dc50d2bab007fa08d90a120080e11c/conan_package.tgz/_gen/prp_class1_swcl/stm__prp_class1_SWCL_flatcfg.json>`_ file (*flatcfg-configuration* package example version 4.2.4) contains these STM top level configurations.

* Machine
* FunctionGroup
* StateMachine
* AliveSupervision
* DltLogSink
* NmConfig
* Notifications for StateMachines and FunctionGroups

.. note::
   For each camel-case style based **node** defined in `STM.ecucfgdsl <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT11.3.0&path=/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl>`_ you can find a related ARXML tag in uppercase style with single words separated by a hyphen "-" character.

   .. list-table:: Examples
      :widths: auto
      :header-rows: 1

      * - DSL node
        - ARXML tag
      * - GenericModuleInstantiation
        - GENERIC-MODULE-INSTANTIATION
      * - NmHandleToFunctionGroupStateMapping
        - NM-HANDLE-TO-FUNCTION-GROUP-STATE-MAPPING

   Knowing this can help to figure out from which ARXML file/tag a DSL container of this node is filled with configuration items.

   Finding the related ARXML file can be done by searching the ARXML tag (e.g. grep -r GENERIC-MODULE-INSTANTIATION) inside the `/share/arxml_integration <https://platformara.jfrog.io/ui/repos/tree/General/vrte-rbdn-conan-snapshots-local/vrte-ci/MachineManifest/4.2.6/stable/c42c320afe513a5f68d26ee848b4286a/package/1301e71e96470252852d5b06030e8f592943de4a/e9397fb5bce61840c853c4409ddd2e97/conan_package.tgz/share/arxml_integration>`_ folder of the **MachineManifest** package in your local Conan cache.

Below you can find the **complete** list of **all** STM specific ARXML files and elements which are used to set the data items of the above shown top level configurations.

Each of the following configurations show :

   - the **ARXML** elements
   - the related **DSL nodes**
   - the related **JSON container**
   - the related **load method** within the *CConfigManagerProject* class

.. toctree::
    :maxdepth: 2
    
    ./configuration/GENERIC-MODULE-INSTANTIATION.rst
    ./configuration/CLAIMED-FUNCTION-GROUP-REFS.rst
    ./configuration/MODE-DECLARATION-GROUP.rst
    ./configuration/ALIVE-SUPERVISION.rst
    ./configuration/DLT-LOG-SINK.rst
    ./configuration/NM-INSTANTIATION.rst
    ./configuration/NM-CONFIG.rst
    ../../architecture/Concepts/StateMachine/statemachine_config.rst

---------------------------------------------
Deployment of the STM specific ECUCFGDSL file
---------------------------------------------

The *FlatCfg* toolchain comes with an own schema definition language of ECUCFGDSL which is used to define the data schemas of the generated BIN files.

The STM specific data schema is defined in the `STM.ecucfgdsl <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT11.3.0&path=/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl>`_ file which is deployed to the folder `src/stm-project/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl <https://platformara.jfrog.io/ui/repos/tree/General/vrte-rbdn-conan-snapshots-local/vrte-ci/stm-project-daemon/9.0.0/stable/5236e2aaa39a7b38ef1815662198123a/package/df6147ce376c3178dc3831d5dbb0d01bb6b392fa/064823d9a764ab8f166a0c0a95c01302/conan_package.tgz/src/stm-project/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl>`_ of the **stm-project-daemon** Conan package.

The deployed **STM.ecucfgdsl** file is used by the **configuration-generator** repository which generates the BIN file of the STM which is in turn deployed via the **flatcfg-configuration** package.

.. _two_staged_flatcfg_generation-reference-label:

--------------------------------------------
Two staged FlatCfg code generation toolchain
--------------------------------------------

The *FlatCfg* toolchain is running the **vrte_fs** and **flatc** tools to generate the binary representation of the configuration in the form of **BIN** files along with their related **H** file to access the serialized data from the productive code.

The *vrte_fs* is executed in the **first stage** of the toolchain as it generates the input parameters for the **second stage** when the *flatc* is executed.

For each of the tools the following table shows the command line options along with the data formats which are passed as input as well as the created output.

.. list-table:: Command line options and parameters of the "vrte_fs" and "flatc" tool
   :widths: auto
   :header-rows: 1

   * - Tool
     - Option
     - Input
     - Output
   * - vrte_fs
     - flatbuffers
     - ARXML + ECUCFGDSL
     - JSON + FBS
   * - flatc
     - -c
     - FBS
     - H
   * - flatc
     - -b
     - FBS + JSON
     - BIN

**FBS file**

   The **F**\ lat\ **B**\ uffer\ **S**\ chema file defines the **STRUCTURE** or schema of the data.
   
   It specifies the fields, their types, and any nested data structures.
   
   The FBS file does not contain actual data; it is solely used for generating code and understanding the structure of the data. 

**JSON file**

   The JSON file represents the instances of the defined structures which contain the **DATA** taken from the ARXML files.

   The JSON file uses JSON syntax to represent the values of each field in the data structure.

-------------------------------------------------
STM specific FlatCfg generation during build time
-------------------------------------------------

During build time the STM specific **H** file must be generated to be able to access the serialized data of the STM specific **BIN** file from the productive code.

The triggers for the *FlatCfg* based code generation during the build of the STM are encapsulated in this `CMakeLists.txt <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/studioartifacts/dsls/CMakeLists.txt>`_ file.

From this *CMakeLists.txt* file the *FlatCfg* code generators are called with the `STM.ecucfgdsl <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/studioartifacts/dsls/ar-21-11/STM.ecucfgdsl>`_  file as parameter to create the following FBS and H files.

.. list-table:: STM specific FBS and H files generated by the *FlatCfg* toolchain
   :widths: auto
   :header-rows: 1

   * - Generated file
     - Folder
   * - stm_flatcfg.fbs
     - _build/studioartefacts/dsls/flatcfg_vrtefs
   * - stm_flatcfg_generated.h
     - _build/studioartefacts/dsls/flatcfg_flatc

.. _load_stm_bin_file-reference-label:

-----------------------------------------------------
Load and use STM specific BIN file in productive code
-----------------------------------------------------

To make use of it's configuration items the productive code of a function cluster must load it's **\*.bin** file during the startup while using the matching **\*.h** file to access the serialized data.

The loading of the STM specific configuration file **stm__prp_class1_SWCL_flatcfg.bin** is done in the source file `configmanagerproject.cpp <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp>`_  via a call of flatcfg::FlatCfg::load().

The STM code can easily interact with the serialized data of the loaded configuration by using the generated header file **stm_flatcfg_generated.h** as overlay for the data access.

After loading the STM configuration into the local data structures of the **CConfigManagerProject** class the configuration items can be accessed via getter methods of the classes public interface.

--------------------------------
Automated DSL verification tests
--------------------------------

The STM runs a CI pipeline **stm-project-dsl** which is triggered when branches are created or updated in the **stm-aap-state-manager-project-shared-platform** repository.

The CI pipeline *stm-project-dsl* in turn performs the **DSL verification tests** of the STM which are triggered via a sequence of commands of this `azure-pipelines-dsls-tests.yml <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/azure-pipelines-dsls-tests.yml>`_ file.

These are the commands the above YML file automatically executes to perform the DSL verification tests of the STM.

   .. code::

      > source ~/venv/bin/activate
      > conan install tests/studioartifacts/conanfile.txt --update
      > source ./activate.sh
      > python3 -u tests/studioartifacts/dsls/test_dsl_stm.py

What are the **DSL verification tests** doing and what do they check?

   - Perform a run of the *vrte_fs* tool with option "flatbuffers" and "-d" for the coverage analysis
   - For the *vrte_fs* call the *STM.ecucfgdsl* and a set self-maintained **AP_Addon4<FC>.arxml** files which are taken as input
   - Do a coverage analysis of the *STM.ecucfgdsl* for the **structure** and the **transform** section

     - Check which fields of the *structure* are filled with data from the ARXML files (structure coverage)
     - Check how many lines of the *transform* operations are executed (transform coverage)
   - Compare the current results of the DSL verification tests with a copy of the previous ones

The DSL verification tests are passed when `...`

   - the *vrte_fs* run with option *flatbuffers* doesn't throw any error
   - the results of the current tests match with the previous ones

---------------------------------------------------------------
Manual DSL verification tests after a changed STM configuration
---------------------------------------------------------------

The modification of the **STM.ecucfgdsl** file often comes with changes in the **transform** section to parse the ARXML files for **new** data items and to transfer these values into the STM configuration.

When the *transform* section of the *STM.ecucfgdsl* file is changed in a way that the ARXML files are parsed for **newly introduced** data items then these data items must be added to one of the **AP_Addon4<FC>.arxml** files.

.. note::
   Be aware that the ARXML files which are used for the DSL verification tests are **not** the official ones from the :ref:`MachineManifest<centralized_arxml_configuration-reference-label>` package.

   Instead of that the DSL verification tests use a local re-implementation of this ARXML topology with only those data items which are of interest for the STM.

   The local re-implementation of the official ARXML topology is located in the folder `test_project <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/tests/studioartifacts/dsls/test_project>`_ which contains numerous **AP_Addon4<FC>.arxml** files.
   
   These *AP_Addon4<FC>.arxml* files contain the data items of other function clusters the STM uses in its configuration.

After a modification of the **STM.ecucfgdsl** and eventual modifications of one of the **AP_Addon4<FC>.arxml** files the following steps of the **manual DSL verification tests** should be performed to ensure a successful execution of the **automated DSL verification tests** after these changes are pushed to the git repository.

**Step 1 / Bugfix runs of the manual DSL verification tests**

   .. code::

      > source ~/venv/bin/activate
      > conan install tests/studioartifacts/conanfile.txt --update
      > source ./activate.sh
      > python3 -u tests/studioartifacts/dsls/test_dsl_stm.py

   The initial run of **test_dsl_stm.py** will always fail after a modification of the **STM.ecucfgdsl** and eventual modifications of one of the **AP_Addon4<FC>.arxml** files because the results of the current tests doesn't match with the expected results which belong to the tests from before the modifications.

   If the DSL verification tests are failing because of errors reported by the **vrte_fs** processor then you should fix these errors in the *STM.ecucfgdsl* or *AP_Addon4<FC>.arxml* files and repeat step 1.

   If the DSL verification tests are only failing because of differences in the **STM_report.txt** file like this `...`

   .. code::

      ERROR ** difference in file _studioartifacts/stm/STM_report.txt
      ERROR ** > line AliveSupervision                            1         0    100.00%
      ERROR ** < line AliveSupervision                            2         0    100.00%

   `...` then you can continue with the next step.

**Step 2 / Let the current results of the DSL verification tests become the expected ones**

   .. code::

      > cp -r ./_studioartifacts/stm ./tests/studioartifacts/dsls/expected_results

   The above copy command copies these files :

     - STM_coverage.json
     - STM_report.txt
     - stm.log
     - stm_flatcfg.fbs
     - softwarecluster1/STM__SoftwareCluster1_data.txt
     - softwarecluster1/stm__SoftwareCluster1_flatcfg.json

**Step 3 / Release run of the manual DSL verification tests**

   .. code::

      > python3 -u tests/studioartifacts/dsls/test_dsl_stm.py

   After executing the copy command from the previous step a final run of *test_dsl_stm.py* should be performed to verify that the current results are matching the expected results.

   This **release** run of the DSL verification tests should pass with success to proof the correctness of the changes in the *STM.ecucfgdsl* file.

   Although this might not be the case at the moment the file `STM_report.txt <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?version=GT9.0.0&path=/tests/studioartifacts/dsls/expected_results/STM_report.txt>`_ should show 100% for the **structure coverage** as well as for the **transform coverage**.

-----------------------------------------------
Special STM configuration used for binary tests
-----------------------------------------------

For the execution of the STM binary tests under the :ref:`QEMU based test environment<qemu_based_test_environment-reference-label>` there is **special STM configuration** created and used.

.. note::
   TO BE CONTINUED

----

Click :ref:`here<runtime_control-reference-label>` to continue with the next chapter **Runtime control**.
