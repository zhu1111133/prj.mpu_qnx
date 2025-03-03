####################
someip_config_reader
####################

.. sw_comp:: someip_config_reader
    :id: SC_COM_SIPGW_CONFIG_READER
    :status: accepted
 
    Component used by SOME/IP gateway to collect the service configurations.
    Configuration is read in from flatcfg config files.

    Detailed Design: :doc:`../../detailed_design/someip/config_reader/detailed_design`

****************
Design Decisions
****************


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_SIPGW_CONFIG_READER" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_SIPGW_CONFIG_READER" in tests
   :style: table
   :columns: id;status
