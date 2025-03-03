.. _ara_stateclt:

##################################################
Ara State Client (Ara State Client lib)
##################################################

.. sw_comp:: Ara State Client (Ara State Client lib)
   :id: SC_ARA_EXEC_STATE_CLIENT
   :status: accepted

Implements the State Client AUTOSAR public API.
This component allows interaction with Execution Management by a State Management application.
After instantiating this class, a user can call its methods right away.

The implementation in ara::exec::StateClientImpl is hidden from the user behind
a pseudo-implementation in the ara::exec::StateClientR211.cpp file (pseudo-PIMPL design pattern).

.. uml:: diagrams/sw_comp_ara_state_client.puml

**Provided Interface:**
   * :cpp:class:`ara::exec::IStateClient`
   * :cpp:class:`bosch::vrte::exm::IStateClientNotificator`

**Detailed Design:**

   * :cpp:class:`ara::exec::StateClient`
   * :cpp:class:`ara::exec::StateClientNotificator`
   * :cpp:class:`ara::exec::StateClientImpl`

***************************
Design  Decisions
***************************
.. des_dec:: ReportState
   :id: DD_ARA_EXEC_STATE_CLIENT
   :status: accepted
   :relates_to: SC_ARA_EXEC_STATE_CLIENT, SC_EXM_STATE_CLIENT, SC_EXM_UTILS

   The connection to Execution Management is only set up and working if configuration marks the State Management Process as
   authorized to use this API. In other words: configuration needs to assign "StateManager" role to a given Process, otherwise it will not
   be able to communicate with the Execution Manager.

   To avoid heap allocations after kRunning, exm-stateclient-lib uses pre-allocated memory provided by ara::core::pmr::GlobalSafeMemoryPool aliased as ExecStateClientMemoryPool.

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