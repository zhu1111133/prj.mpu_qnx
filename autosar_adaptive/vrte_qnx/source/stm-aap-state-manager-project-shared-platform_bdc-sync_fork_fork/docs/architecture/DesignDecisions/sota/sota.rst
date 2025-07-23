.. _sota-sequences-reference-label:
************************************
UpdateRequest / SOTA
************************************

============
Overview
============

SOTA on STM side consists of five commands that can be received from the UCM. 
Note: the ResetMachine would mean, it is no more a dynamic SOTA update.

1. **Request Update Session**

   - Check that the STM is in a state where an update is possible.

2. **Prepare Update**

   - Send *ImpactedByUpdate* StateMachines in the StateMachineState marked as PrepareUpdate
   - Send *ImpactedByUpdate* StateMachines to OFF
   - Stop *ImpactedByUpdate* StateMachines service interfaces

3. **Verify Update**

   - Reparse ECU cfg
   - Start *ImpactedByUpdate* StateMachines in the StateMachineState marked as VERIFY
   - Enable only notification service interfaces from the *ImpactedByUpdate* StateMachines

4. **Prepare Rollback**

   - Send *ImpactedByUpdate* StateMachines in the StateMachineState marked as PrepareRollback
   - Send *ImpactedByUpdate* StateMachines to OFF
   - Stop *ImpactedByUpdate* StateMachines service interfaces

5. **Stop Update Session**

   - Send Controller in the StateMachineState marked as AfterUpdate

6. Reset Machine (not during a dynamic SOTA update session expected)

   - Send Controller in the StateMachineState marked as RestartState
   - The adaptive machine should be restarted
   - Send Controller in the StateMachineState marked as ContinueUpdate
   - Enable only notification service interfaces from the *ImpactedByUpdate* StateMachines


====================
Example Use Cases
====================

Update of one Software Cluster
-------------------------------

- Request Update Session
- Prepare Update [FG1, FG2, FG3] // Agent1 "ImpactedByUpdate"
- Verify Update [FG1, FG3, FG4]  // FG2 removed, FG4 added, updated Agent1
- Stop Update                    // [FG1, FG3, FG4] continue running

Update of two Software Clusters
-------------------------------

- Request Update Session
- Prepare Update [FG1, FG2, FG3]    // Agent1 "ImpactedByUpdate"
- Prepare Update [FG4, FG5, FG6]    // Agent2 "ImpactedByUpdate"
- <-actual changes to the disk are made->
- Verify Update [FG1, FG2, FG3]     // Agent1 "ImpactedByUpdate"
- Verify Update [FG4, FG5, FG6]     // Agent2 "ImpactedByUpdate"
- Stop Update                       // [FG1, FG2, FG3, FG4, FG5, FG6] continue running, Agent1 and Agent2 updated.

Update of one Software Cluster: Verify fails
--------------------------------------------

- Request Update Session
- Prepare Update [FG1, FG2, FG3]    // Agent1 "ImpactedByUpdate"
- Verify Update [FG1, FG3, FG4]
- Rollback Update [FG1, FG3, FG4]
- Verify Update [FG1, FG2, FG3]
- Stop Update                       // [FG1, FG2, FG3] continue running, Agent1 not updated

Adding a Software Cluster
-------------------------------

- Request Update Session
- <-New SW cluster containing FG1, FG2, FG3 deployed->   // Agent1 added
- Verify Update [FG1, FG2, FG3]              // Agent1 "ImpactedByUpdate"
- Stop Update                                // [FG1, FG2, FG3] continue running, Agent1 installed and running

Adding a Software Cluster: Verify Fails
---------------------------------------

- Request Update Session
- <-New SW cluster containing FG1, FG2, FG3 deployed->   // Agent1 added
- Verify Update [FG1, FG2, FG3]                          // Agent1 fails verify
- Rollback Update [FG1, FG2, FG3]                        // stopping Agent1
- <-SW cluster containing FG1, FG2, FG3 removed->        // Agent1 removed
- Stop Update                                            // no Agent1 present in target

Removing a Software Cluster
-------------------------------

- Request Update Session                           // Agent1 running
- Prepare Update [FG1, FG2, FG3]                   // Agent1 stopped
- <-SW cluster containing FG1, FG2, FG3 removed->  // Agent1 removed
- Verify Update                                    // reloading configuration (removing Agent1)
- Stop Update                                      // no Agent1 present in target

Update of one Software Cluster: Unexpected reset during Request Update Session
-------------------------------------------------------------------------------

- Request Update Session            // persisted update_session=true
- adaptive machine restart 
- persisted update_session=true
- Prepare Update [FG1, FG2, FG3]    // Agent1 stopped 
- <-actual changes to the disk are made->
- Verify Update [FG1, FG2, FG3]     // Agent1 updated 
- Stop Update                       // Agent1 running 

=======================================
STM expectations about Update Sessions
=======================================

1. We expect that changes to the file system are only
   made before the call to VERIFY UPDATE.
2. The list of function groups provided by PREPARE, VERIFY and ROLLBACK
   contains the complete list of function groups of that
   software cluster.
3. As soon as something goes wrong, the only next event that can be
   sent by UCM is PREPARE ROLLBACK.
   (STM could have a redundant check in order to reject any other UCM event)
4. After a PREPARE ROLLBACK a VERIFY UPDATE is called by UCM.

======================
Sequence Diagrams
======================

States
------

.. uml:: states.puml

Request Update Session
----------------------

.. uml:: ../../Concepts/StateMachine/diagrams/sequence/ucm_startupdatesession.puml

Prepare Update / Prepare Rollback
---------------------------------

.. uml:: ../../Concepts/StateMachine/diagrams/sequence/ucm_prepareupdate_preparerollback_part1.puml

.. uml:: ../../Concepts/StateMachine/diagrams/sequence/ucm_prepareupdate_preparerollback_part2.puml

Verify Update
-------------

.. uml:: ../../Concepts/StateMachine/diagrams/sequence/ucm_verifyupdate_part1.puml

.. uml:: ../../Concepts/StateMachine/diagrams/sequence/ucm_verifyupdate_part2.puml


Reset Machine
----------------

.. uml:: ../../Concepts/StateMachine/diagrams/sequence/ucm_resetmachine.puml

Stop Update
-----------

.. uml:: ../../Concepts/StateMachine/diagrams/sequence/ucm_stopupdatesession.puml

System Startup
--------------

.. uml:: 06_System_Startup.puml
