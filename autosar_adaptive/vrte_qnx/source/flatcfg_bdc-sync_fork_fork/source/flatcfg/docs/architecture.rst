#######
FlatCfg
#######

.. sw_comp:: SW component FlatCfg
   :id: SC_FLATCFG
   :status: accepted
   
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


.. des_dec:: Integrity Checking
   :id: DD_FLATCFG_INTEGRITY_CHECK
   :status: accepted
   :relates_to: SC_FLATCFG

   The file loaded by ``FlatCfg::load(...)`` shall have a checksum data block appended to it.

   The format shall be as follows:
   ``<flatcfg_data: uint8_t[]><checksum_buf: uint8_t[]><checksum_len: uint16_t><checksum_id: uint16_t>``

   The fields ``checksum_id`` and ``checksum_len`` shall be stored in network byte order (RFC-1700 defines this to be
   big endian).

   The checksum IDs shall be available in the ``<flatbuffers/vrte.h>`` header in the enum ``flatbuffers::vrte::ChecksumId``.

   The check shall always be done, and when performing the check it shall be assumed that the file matches the above
   format. If the file is not large enough to match the format, or if the ``checksum_id`` value is not recognised, the
   check shall fail.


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
   
