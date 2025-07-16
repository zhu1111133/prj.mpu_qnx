###
s2s
###

.. sw_comp:: s2s
    :id: SC_COM_S2S
    :status: accepted

    Utilities to support signal-to-service and service-to-signal serialization for events.
    
    Detailed Design: :doc:`../../detailed_design/s2s/detailed_design`

****************
Design Decisions
****************

.. des_dec:: One combined vs. two separate gateways
    :id: DD_S2S_GATEWAY
    :status: accepted
    :relates_to: SC_COM_S2S
    
    **Question:**

    Do we need a separate GW for signal-based communciation,
    or do we combine the functionality in the existing SOME/IP gateway.

    **Decision:**

    One combined gateway
    
    **Rationale:**
    
    There's a requirement to allow packet reception on a single port/socket for both normal and SOME/IP serialized packets.
    Moreover, same code/infrastructure can be used.


.. des_dec:: Data format in shared memory (aka format of IPC)
    :id: DD_S2S_DATA_FORMAT
    :status: accepted
    :relates_to: SC_COM_S2S

    **Question:**

    Which data format is transported between application library and gateway?

    **Decision:**

    Fully packed PDU (incl. E2E) without message header.
    
    **Rationale:**
    
    This is the current baseline, but in future it may even be the full PDU (or multiple PDUs) including the message header.


.. des_dec:: Multiple signal to one event mapping and transmissionTriggers
    :id: DD_S2S_MULTI_SIGNAL_TRIGGERS
    :status: accepted
    :relates_to: SC_COM_S2S

    **Question:**

    Do we support packing multiples signals in one event,
    and do we support transmission triggers?
    (See Figure 11.13 in TPS_Manifest)

    **Decision:**

    Transmission triggers and multiple signals for one event are not supported.
    
    **Rationale:**
    
    Feature will require

    - caches somewhere in a Proxy to store partial event data before a trigger
    - cross-links between events to ensure data of an incoming PDU is distributed to all related events

    Current conclusion is that the value of this functionality is small compared to its complexity and thus,
    it will not be considered in the first iteration.

**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_S2S" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_S2S" in tests
   :style: table
   :columns: id;status
