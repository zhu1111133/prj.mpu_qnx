##########################
 State Client
##########################

.. sw_comp::  State Client
    :id: SC_EXM_STATE_CLIENT
    :status: accepted

    **Detailed Design**: :cpp:class:`bosch::vrte::exm::StateClient`

***************************
Design Decisions
***************************

.. des_dec:: State Client
    :id: DD_EXM_STATE_CLIENT
    :status: accepted
    :relates_to: SC_EXM_STATE_CLIENT, SC_EXM_FGCLT

    Provides the XAAP flavour of the state client. Function Group Client (:need:`SC_EXM_FGCLT`) is instantiated globally. 
    This component refers to that global implementation (pseudo-pimpl).

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_STATE_CLIENT" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_STATE_CLIENT" in tests
    :style: table
    :columns: id;status
   