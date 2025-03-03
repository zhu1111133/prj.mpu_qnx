#######
FlatCfg
#######

.. sw_comp:: SW component FlatCfg
   :id: SC_FLATCFG
   :status: new
   
   Contains the functionality for FlatCfg.
   
   **Detailed Design**: :doc:`detailed_design`
   

****************
Design Decisions
****************
   
.. des_dec:: Path to configuration files is provided by environment variable
   :id: DD_FLATCFG_ENV_VAR_CONFIG_PATH
   :status: accepted
   :relates_to: SC_FLATCFG

   The path to the configuration is read from an environment variable instead of hard-coding it 
   into the flatcfg-library.
   This allows the applications to change the path without much effort.


.. des_dec:: Handling of config filename errors
   :id: DD_FLATCFG_CFG_NAME_ERRORS
   :status: accepted
   :relates_to: SC_FLATCFG

   The format of a filename is specified in _`VRTE_SWS_FLATCFG_00005`.
   
   As filtering the files directly when read from the filesystem is limited, 
   only the "basic" format can be used. Files not matching that filter will not 
   raise an error.

   Filtering for process name and SWCluster is done on the prefiltered list.
   If now illegal names are found, these will raise an error.

   Reasoning: 
   
      Loading the file list uses glob() which itself uses wildcard patterns.
      These do not provide the means to filter dynamic character groups.

      Lateron regexes are used to do the filtering, which have much more power 
      and thus can detect errors better.


.. Here shall be the design decisions that affect the whole FlatCfg

   
**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_FLATCFG" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_FLATCFG" in tests
   :style: table
   :columns: id;status
   
