.. _`exm_unrecoverable_state_phm_concept`:

###################################################################
Process State Client API as support for EXM unrecoverable state
###################################################################

Based on the AUTOSAR specifications the Execution Management can change to the *unrecoverable state* whenever critical errors occur.
Critical errors are those, where no recovery procedure can be preformed.

Some, but not all, examples for *unrecoverable state* are:

- State Management not responding (e.g. response to *SetState* not possible)
- Handling of OS-signals no more working (e.g. SIGKILL not responding)
- EXM configuration not loadable (e.g. during an update session the reloading of the ARXML configuration is no more working)
- etc.

**********
Concept
**********

Once the unrecoverable state is reached, the notification of this critical state will be done via the ProcessStateClient towards the PHM daemon.

Advantages:

- The ProcessStateClient already traces the state of processes. In this case, the EXM daemon is in *unrecoverable state*.
- The ProcessStateClient has very few dependencies (no ara::com needed), so that if something goes wrong in the platform, the shared memory between the EXM and the PHM may still work.
- The ProcessStateClient is a direct communication between EXM and PHM. No other process has access to it.
- There are well defined error codes via ara::core::Result and they are easy to communicate to PHM.

The *unrecoverable state* can occur since transiting to the */FunctionGroups/MachineFG/Startup* or at any time during runtime on the *Adaptive Machine*.
Therefore, the PHM daemon should be notified via the :cpp:class:`exm::psc::IProcessDataBaseClient` and the :cpp:class:`exm::psc::IProcessStateClient` as well.

The following diagrams depicts several examples on how the *unrecoverable state* occurs and how PHM gets notified.

.. uml:: ../../diagrams/sequence-diagrams/exm_phm_api/unrecoverable_state_occurences.puml


*********************
Related requirements
*********************

.. needtable::
    :filter: type == "sw_req" and "unrecoverable_state" in tags
    :style: table
    :columns: id;content

*************
API concept
*************

No new API is needed for this concept. The existing API covers via *ProcessStateClientErrc* error codes the *unrecoverable state* cases.

An *unrecoverable state* will cause that PHM forces a restart of the *Adaptive Machine*.

Different error codes (*ProcessStateClientErrc*) are design to cover specific scenarios, so that PHM can inform the reason of the restart based on them.
This reason can also be used when calling the watchdog's API. Please see the PHM documentation for more information about this topic.

Once the unrecoverable state is detected, the APIs from the ProcessStateClient are blocked and only returning the error codes based on the
critical error, which caused the unrecoverable state.

.. warning::
    With this concept, PHM will know about the unrecoverable error from EXM only during the "next" polling of the ProcessStateClient data.

    This is due to the fact, that the ProcessStateClient API is not design to work with active notifications sent by EXM, but rather with
    storing data in shared memory and PHM polling it.

    The PHM has a high polling frequency, so that the latency between the unrecoverable error detected by EXM and the polling of the error
    code by PHM remains small.

.. uml:: ../../diagrams/sequence-diagrams/exm_phm_api/unrecoverable_state_blocked_api.puml