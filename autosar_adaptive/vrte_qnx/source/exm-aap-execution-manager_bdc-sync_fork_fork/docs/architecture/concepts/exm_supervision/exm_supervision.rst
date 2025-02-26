.. _`exm_supervision_concept`:

###################################################################
Supervision concept of the Execution Management
###################################################################

**Sources**

+---------------------------------------------------------------------------------+
| Document                                                                        |
+=================================================================================+
| Specification of Platform Health Management  AUTOSAR AP R21-11                  |
+---------------------------------------------------------------------------------+
| Specification of Manifest  AUTOSAR AP R21-11                                    |
+---------------------------------------------------------------------------------+
| xAAP PHM DocsAsCode link_                                                       |
+---------------------------------------------------------------------------------+

.. _link: https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Safety/phm-daemon/11.0.1/docs/concept/exm_supervision/exm_supervision.html

.. note::
    "Start of Supervision (Alive Supervision/Deadline Supervision/Logical Supervision) in case of processes that are
    started before *Platform Health Management* process (e.g, process corresponding to *Execution Management*) is not
    standardized. It is up to Adaptive Platform Vendor specific decision." PHM specs 21-11.

.. note::
    "It is up to the Adaptive Platform Stack Vendor to define the mechanism how to identify the SupervisionCheckpoint
    (thereby the supervisions AliveSupervision, DeadlineSupervision, and LogicalSupervision) corresponding to the
    *Execution Management*." TPS 21-11.

Based on the previous AUTOSAR remarks, these sections aim to depict the *Supervision* concept for the *Execution Management*
in the xAAP solution.

.. warning::
    Note that these sections will not describe what AUTOSAR already explains about the supervision concept of *PHM* towards
    processes nor its detailed configuration. These sections explain the additional important considerations to be taken for
    both user-configuration and internal *Execution Management* logic.

**********
Concept
**********

**General considerations**

- The *Execution Management* process shall run during all its lifecycle safely, performing all its mandatory functionalities as expected.
- Therefore the *Execution Management* has to be supervised constantly in order to detect in a very early stage any misbehavior.
- The supervision of the *Execution Management* process shall follow the same AUTOSAR approach as any other process, but with few additional constraints and assumptions (see rest of the sections).

**Supervision before PHM is running**

Since the supervision mechanism is orchestrated by the *PHM* process, the logical conclusion is that there cannot be a supervision of the
*Execution Management* before the PHM process starts running.

Even if the PHM cannot supervise the *Execution Management* daemon, the xAAP platform remains in a safe mode since of the following reasons:

- if the *Execution Management* does not manage to start, then nothing will happen. The *Adaptive Machine* will remain fully stopped.
- if the *Execution Management* can start some processes, but cannot start the *PHM* daemon, it is assumed that the *Watchdog* will trigger a restart of the *Adaptive Machine*.

**Supervision after PHM is running**

Once the *PHM* daemon is started there are still several safety cases to be considered.

- The *Execution Management* cannot reach the */FunctionGroups/MachineFG/Startup* due to some failing processes.
    - The *Execution Management* transits to *Unrecoverable State* and notifies PHM. See concept :ref:`here<exm_unrecoverable_state_phm_concept>`.
    - Since the *PHM* daemon is running, the *Watchdog* will be triggered and the *Adaptive Machine* will be restarted.
- Once the *Execution Management* reaches */FunctionGroups/MachineFG/Startup* and the *PHM* reports *kRunning*, the supervision of the processes is done by *PHM*.
    - Any subsequent failed process (except for Execution Management) will cause a *recovery action*
        - via the *StateClient* API towards the *State Management*, or
        - via the *RecoveryHandler* API from the *PHM* towards the *State Management*.
    - The supervision of the *Execution Management* corresponding process is done by *PHM* as well
        - *PHM* shall start *EXM* supervision(s) as soon as *PHM* reports "kRunning".
        - *EXM* starts reporting *CheckPoints* to *PHM* for continuous supervision,

**Sum-up**

The healthy functionality of the *Execution Management* since it is started until the *PHM* daemon overtakes the supervision of
the *Adaptive Machine* is guaranteed due to the previous rationals.

Once the *PHM* daemon reports *kRunning*, the supervision of the *Execution Management* shall be actively started (:need:`SWS_EM_EXT_239961`).

The following sub-chapters will explain the supervision approach of the *Execution Management* in the scope of *Alive*, *Logical* and *Deadline*
supervisions.

Please read as well the counterpart of this concept in the PHM documentation here_ .

.. _here:  https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Safety/phm-daemon/11.0.1/docs/concept/exm_supervision/exm_supervision.html


*****************************
Related extended requirements
*****************************

.. needtable::
    :filter: type == "sw_req" and "exm_supervision" in tags
    :style: table
    :columns: id;content

*************
Supervisions
*************

.. toctree::
    :maxdepth: 1

    exm_alive_supervision_concept.rst
    exm_deadline_supervision_concept.rst
    exm_logical_supervision_concept.rst