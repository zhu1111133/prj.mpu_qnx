=====================
Detailed Limitations
=====================

This section provides information on known limitations based on the following points:

- Upper and Lower limit in C++ code (#define or constexpr).
- Restriction depending on code:

   - number of process (done)
   - characters (Path, Name, Arguments)
   - depth (ARXML, Path)
   - value range of ADMIN DATA
   - data structure (bit fields / size)

---------------------------------------------------------
Upper and lower limit in C++ code (#define and constexpr)
---------------------------------------------------------

JSON parser memory limit is 102400 bytes
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Status: known
- Detailed Description: Set in config_reader::Parse.
- Problem Context: Same as limitation.
- Impact: This can block use-cases with large configurations (e.g. hundreds of services/clients).
- Possible Workarounds: Not available. Migration to DSL/flatcfg could address this.
- Fix planned for:  Not planned.

JSON parser maximum input levels is 16
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Status: known
- Detailed Description: Set in config_reader::Parse.
- Problem Context: Same as limitation.
- Impact: No impact foreseen.
- Possible Workarounds: Not available. Migration to DSL/flatcfg could address this.
- Fix planned for: Not planned.

Maximum value for the depth of Parser states is 32
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Status: known
- Detailed Description: Set in JsonStore::push_state.
- Problem Context: Same as limitation.
- Impact: No impact foreseen.
- Possible Workarounds: Not available. Migration to DSL/flatcfg could address this.
- Fix planned for: Not planned.

Maximum allowable delay time in seconds is 4294967.295
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Status: known
- Detailed Description: Set in config_storer::get_time_value.
- Problem Context: When user trying to configure the following parameters:
  
  - offerCyclicDelay,
  - initialDelayMaxValue,
  - initialDelayMinValue,
  - initialRepetitionsBaseDelay,
  - maxValue (RequestResponseDelay),
  - minValue (RequestResponseDelay),
  - separationTime,
  - udpCollectionBufferTimeout,
  - subscribeEventgroupRetryDelay,
  - sd_collection_timeout

- Impact: A higher configured value leads to the out of range error.
- Possible Workarounds: Not available. Migration to DSL/flatcfg could address this.
- Fix planned for: Not planned.

------------------------------------
Other restrictions depending on code
------------------------------------

Characters (Path, Name, Arguments)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

No such limitation was identified.


Depth (ARXML, Path)
^^^^^^^^^^^^^^^^^^^^^^

These limitations should be covered by the tool.


Value range of AdminData parameters
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

| The value range of AdminData parameters can be found in the arxml file ``someip_json_parameter_list``, column M, which can be downloaded from here: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_wiki/wikis/VRTE-Communication.wiki/5696/Configurations.             
| Limitations related to the value range of these parameters are described below: 

**The minimum value for udp_maximum_receive_buffer_size is 1 MB**

- ID: (No ID)
- Status: known
- Detailed Description: Set in config_storer::add_received_tp_value.
- Problem Context: When user trying to configure udp_maximum_receive_buffer_size parameter.
- Impact: The value cannot be lower than 1 MB.
- Possible Workarounds: Please set a value between 1 and 4294967295.
- Fix planned for: Not planned.


Data structure (bit fields / size)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

No such limitation was identified.

