.. _`exm_alive_supervision_concept`:

**************************************************
Alive Supervision of the Execution Management
**************************************************

This section aims to depict the *Alive Supervision* concept for the *Execution Management* in the xAAP solution.

.. warning::
    Note that this section will not describe what AUTOSAR already explains about the *Alive Supervision* concept of *PHM* towards
    processes. This section only explains the additional considerations to be taken for both user-configuration and internal
    *Execution Management* logic.

Concept
**********

**General considerations**

- The *Execution Management* has to be supervised constantly in the scope of the *Alive Supervision*.
- The supervision is assumed to be started once the *PHM* daemon is running (see :need:`SWS_EM_EXT_239961`), until the *PHM* deamon is terminated (due to *MachineFG::Shutdown* or *MachineFG::Restart*).
- The *Alive Supervision* of the *Execution Management* follows the same AUTOSAR approach as any other process, **with some additional constraints** (see below sections).

**Challenges**

- Most of the *Execution Management* implementation is **event driven**. This means, there are few places in the code, which are periodically executed.
- The *Execution Management* performs its main functionalities only **on demand**, when e.g. the *StateManagement* requests a *FunctionGroupState* transition.
    - here several processes may be started, terminated, timeouts tracing their starts and termination are created, ProcessState reports to *PHM* are done, etc.
- If there is no transition request the *Execution Management* has nothing to process, besides few activities like: be aware if a running processes *unexpected* terminates, get a configuration-reloading request from *UCM*, etc.
- The *PHM* daemon has to know that the *Execution Management* daemon is still running, even if most of the time is "not performing any activity" and is "just waiting that something happens".

**Supervised EXM section**

- In order to fulfill the requirements of the *Alive Supervision*, the *Execution Management* has to send periodically a *Checkpoint* to *PHM*.
- This can be achieved in the *EXM* code sections where **routines** are processed periodically.
- There is one global *TimeoutServer* instance (declared in the ''main.cpp'') which is created/cancelled/joined during the creation/cancellation/joining of the *ExecutionManagerBase* (:need:`SC_EXM_BASE`).
    - this means that the *TimeoutServer* thread runs periodically during all the *Execution Management* lifecycle.
    - the *TimeoutServer* is capable to handle a pool of timeouts, which are requested and used by the other software components, e.g.
        - the timeout needed for tracing the */FunctionGroups/MachineFG/Startup* transition during the *startup* phase.
- The other *TimeoutServer* instance is created during every request received by the *EM_FgClient* thread from the *StateClient* API, and it is cancelled/joined during *EM_FgClient* destruction, or if any errors occur during *EM_FgClient* initialization.
- The *TimeoutServer* routine evaluates all *running* timeouts (e.g. process startup or termination) in a periodic manner based on a defined *POLLING_TIME*, or on demand, in case one timeout elapses or is cancelled.


.. note::
    As sum-up:

    - Introducing the *Alive Supervision* in the *TimeoutServer* routine is possible, wanted and necessary.
    - Periodic *Checkpoints* shall be sent from the *TimeoutServer* routine independently if there are or not *FunctionGroup* state transitions or any other activity ongoing.


TimeoutServer alive supervision concept
***************************************

.. warning::
    Even if the *Alive Supervision* configuration is done at ARXML level, the implementation of the *Checkpoints* at code level have
    to be fully compliant to the configuration.

    Therefore the configuration at ARXML level has to be kept in all projects, and the respective code implementation shall be hard-coded.

The *xAAP PHM* daemon expects the following behavior for the *Alive Supervision* coming from the *Execution Management*:

+--------------------------+------------------------------+--------------------------------------------------------------------------------------------------------+
| Parameter                | Value                        | Comment                                                                                                |
+==========================+==============================+========================================================================================================+
| Alive Supervision cycle  | 1 second                     | *PHM* expects some Checkpoints coming from *EXM* each second                                           |
+--------------------------+------------------------------+--------------------------------------------------------------------------------------------------------+
| expectedAliveIndications | 2                            | Latest each 500 ms a Checkpoint shall be sent to *PHM*                                                 |
+--------------------------+------------------------------+--------------------------------------------------------------------------------------------------------+
| min margin               | 1                            | At least 1 Checkpoint shall arrive to *PHM* each second                                                |
+--------------------------+------------------------------+--------------------------------------------------------------------------------------------------------+
| max margin               | 4294967295 (INF, 0xFFFFFFFF) | There is no maximal number of Checkpoint each second                                                   |
+--------------------------+------------------------------+--------------------------------------------------------------------------------------------------------+
| tolerance                | 0                            | Each second, at least 1 and max 4294967295 Checkpoints shall arrived to PHM, otherwise PHM will react. |
+--------------------------+------------------------------+--------------------------------------------------------------------------------------------------------+

The ''routine()'' from the :cpp:class:`exm::utils::TimeoutServer` is performed in a while-loop with a maximum waiting interval
defined by ''uint32_t PollingTime''. Please refer to :need:`SWS_EM_EXT_239964`, :need:`SWS_EM_EXT_239965` and :need:`SWS_EM_EXT_239966`.


Configuration at ARXML
***********************

**Execution Management as SupervisedEntity**

.. note::
    "If the *SupervisionCheckpoint* represents the supervision of the *Execution Management* process, it will not be possible to
    configure ''SupervisionCheckpoint.process'' (**unless there is a dummy configuration of Execution Management process**) as the
    process for *Execution Management* is not a *modeled Process*." TPS 21-11.

- :download:`./arxml/exm_ExecutionManifest.arxml`
- :download:`./arxml/exm_SupervicedEntity.arxml`

**Software Cluster and MachineManifest configuration**

- :download:`./arxml/swCluster_FuncGroup_Confgi.arxml`

**PHM configuration related to the Execution Management**

- :download:`./arxml/phm_Contribution_Config.arxml`

.. note::
    Even if the *Execution Management* process is not part of any *FunctionGroup*, in order that *PHM* is capable to supervise it
    via a *SupervisionMode*, *Execution Management* and *STM* processes have to be related to the same *MachineFG* *FunctionGroup*
    and same *SupervisionMode* from same *GlobalSupervision*.


Configuration at cpp
**********************

.. note::
    Please note that due to :need:`SWS_EM_EXT_239961`, the communication between *EXM* and *PHM* is ready only after *PHM* is fully initialized.
    The *Supervised Entity* of an AUTOSAR process is created at initialization time. But the *EXM* is initialized before the *PHM* process
    is started.
    Therefore the implementation of the *Alive Supervision* should consider to avoid dynamic memory allocation as much as possible.

    See also :ref:`PHM limitations<https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Safety/phm-daemon/11.0.1/docs/concept/exm_supervision/exm_supervision.html#limitations>`.

    The :need:`SC_EXM_SES_REPORTER` shall support for the IPC communication between the *Execution Management* and the *PHM*.

.. uml:: ../../diagrams/sequence-diagrams/exm_supervision/exm_alive_supervision.puml




