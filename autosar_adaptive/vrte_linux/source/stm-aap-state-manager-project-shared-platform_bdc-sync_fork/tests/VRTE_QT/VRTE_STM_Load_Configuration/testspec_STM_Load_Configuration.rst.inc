.. test_spec:: load_non_default_configuration_values
   :id: TS_BINARY_LOAD_CONFIGURATION_NON_DEFAULT
   :status: accepted
   :tests: SB_EXE_RB-STM, 
           SWS_SM_EXT_00043
   

   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **TEST 001 LOAD VALUES FROM THE CONFIGURATION FILE TO CONFIGURE STM SPECIFIC CONFIGURATION PARAMETERS**                                              |
   +======================================================================================================================================================+
   | **ACTOR:** STM                                                                                                                                       |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** STM starts the system correctly                                                                                                        |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. System is started.                                                                                                                                |
   | #. Configuration manager reads the information from the flatcfg bin file                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. NONE                                                                                                                                              |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

  . test_spec:: load_default_configuration_values
   :id: TS_BINARY_LOAD_CONFIGURATION_DEFAULT
   :status: accepted
   :tests: SB_EXE_RB-STM, 
           SWS_SM_EXT_00043
   

   =========
   Test case
   =========
   
    +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **TEST 002 USE THE DEFAULT VALUES TO CONFIGURE STM SPECIFIC CONFIGURATION PARAMETERS**                                                               |
   +======================================================================================================================================================+
   | **ACTOR:** STM                                                                                                                                       |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** STM starts the system correctly                                                                                                        |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. System is started.                                                                                                                                |
   | #. Replace the original flagcfg bin file by testing flagcfg bin which does NOT configures STM specific configuration parameters                      |
   | #. Restart system                                                                                                                                    |
   | #. System is restarted                                                                                                                               |
   | #. Configuration manager reads the information from the new flatcfg bin file                                                                         |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. NONE                                                                                                                                              |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_Load_Configuration_QT_PRP**

        .. literalinclude:: /tests/VRTE_QT/testspec_STM_Load_Configuration.rst

        User could create the STM flagcfg binary file without STM specific configuration parameters by removing all items <SD GID=""></SD> of the item <SDG GID="STM"></SDG> in the below file

        - For QNX variant:   ``tests/VRTE_QT/config/VRTEonQNX/arxml_class1_qemu_qnx_ar-21-11/MachineManifest/prp_type1_MachineManifest.arxml``

        - For Linux variant: ``tests/VRTE_QT/config/VRTEonLinux/arxml_class1_qemu_linux_ar-21-11/MachineManifest/prp_type1_MachineManifest.arxml``

        Generate the flagcfg binary files by executing command:

        - For QNX variant:   ``./tests/VRTE_QT/scripts/do_generate_flatcfg.sh VRTEonQNX``

        - For Linux variant: ``./tests/VRTE_QT/scripts/do_generate_flatcfg.sh VRTEonLinux``

        Copy the generated flatcfg binary file to testing configuration folder:

        - For QNX variant:   ``cp _qt_flatcfg/_gen_bin/stm-project/etc/ecu-cfg/stm__prp_class1_SWCL_flatcfg.bin tests/VRTE_QT/VRTE_STM_Load_Configuration/config/VRTEonQNX/stm__prp_class1_SWCL_flatcfg_no_config_parameters.bin``

        - For Linux variant: ``cp _qt_flatcfg/_gen_bin/stm-project/etc/ecu-cfg/stm__prp_class1_SWCL_flatcfg.bin tests/VRTE_QT/VRTE_STM_Load_Configuration/config/VRTEonLinux/stm__prp_class1_SWCL_flatcfg_no_config_parameters.bin``

   ==============
   Test execution
   ==============

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_Load_Configuration/STM_Load_Configuration.py

