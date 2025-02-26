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

   - Stop Aracom Communication
   - Store list of Function Group names as 'update-fgs'
   - Send FG FSMs to OFF
   - Stop and Unload FSM and ExtIF plugins

3. **Verify Update**

   - Reparse ECU cfg
   - Reload Plugins
   - Start Aracom Communication
   - Re-Start ExtIF Plugins
   - Store list of Function Group names as 'verify-fgs'
   - Reload Function Groups
   - Send FSM Plugins to VERIFY

4. **Prepare Rollback**

   - Stop Aracom Communication
   - Send FGM FSMs to OFF
   - Store list of Function Group names as 'rollback-fgs'
   - Stop and Unload FSM and ExtIF plugins

5. Stop Update

   - Send FGM FSMs of [verify-fgs] to their default states

6. Reset Machine (not during a dynamic SOTA update session expected)

   - Request MachineFG;Restart
   - The adaptive machine should be restarted


====================
Example Use Cases
====================

Update of one Software Cluster
-------------------------------

- Request Update Session
- Prepare Update [FG1, FG2, FG3]
- Verify Update [FG1, FG3, FG4]  // FG2 removed, FG4 added
- Stop Update  // [FG1, FG3, FG4] continue running

Update of two Software Clusters
-------------------------------

- Request Update Session
- Prepare Update [FG1, FG2, FG3]
- Prepare Update [FG4, FG5, FG6]
- <-actual changes to the disk are made->
- Verify Update [FG1, FG2, FG3]
- Verify Update [FG4, FG5, FG6]
- Stop Update   // [FG1, FG2, FG3, FG4, FG5, FG6] continue running

Update of one Software Cluster: Verify fails
--------------------------------------------

- Request Update Session
- Prepare Update [FG1, FG2, FG3]
- Verify Update [FG1, FG3, FG4]
- Rollback Update [FG1, FG3, FG4]
- Verify Update [FG1, FG2, FG3]
- Stop Update  // [FG1, FG2, FG3] continue running

Adding a Software Cluster
-------------------------------

- Request Update Session
- <-New SW cluster containing FG1, FG2, FG3 deployed->
- Verify Update [FG1, FG2, FG3]
- Stop Update  // [FG1, FG2, FG3] continue running

Adding a Software Cluster: Verify Fails
---------------------------------------

- Request Update Session
- Verify Update [FG1, FG2, FG3]
- Rollback Update [FG1, FG2, FG3]
- Stop Update

Removing a Software Cluster
-------------------------------

- Request Update Session
- Prepare Update [FG1, FG2, FG3]
- Stop Update

Removing a Software Cluster: Prepare Fails
------------------------------------------

- Request Update Session
- Prepare Update [FG1, FG2, FG3]
- Rollback Update [FG1, FG2, FG3]
- Verify Update [FG1, FG2, FG3]
- Stop Update  // [FG1, FG2, FG3] continue running

Update of one Software Cluster: Unexpected reset during Request Update Session
-------------------------------------------------------------------------------

- Request Update Session
- Prepare Update [FG1, FG2, FG3]
- Verify Update [FG1, FG2, FG3]
- Stop Update

=======================================
STM expectations about Update Sessions
=======================================

1. We expect that changes to the file system are only
   made between last PREPARE UPDATE and first VERIFY UPDATE or
   between last PREPARE ROLLBACK and first VERIFY UPDATE.
2. The list of function groups provided by PREPARE and VERIFY
   contains the complete list of function groups of that
   software cluster.
3. As soon as something goes wrong, the only next event that can be
   sent by UCM is PREPARE ROLLBACK.
   (STM could have a redundant check in order to reject any other UCM event)
4. When a function group was updated it should be part of the list
   in VERIFY UPDATE.
5. After a PREPARE ROLLBACK a VERIFY UPDATE is called by UCM.

======================
Sequence Diagrams
======================

States
------

.. uml:: states.puml

Request Update Session
----------------------

.. uml:: 01_Start_Update.puml

Prepare Update
--------------

.. uml:: 02_Prepare_Update.puml

Verify Update
-------------

.. uml:: 03_Verify_Update.puml

Prepare Rollback
----------------

.. uml:: 04_Prepare_Rollback.puml

Reset Machine
----------------

.. uml:: 07_Reset_Machine.puml

Stop Update
-----------

.. uml:: 05_Stop_Update.puml

System Startup
--------------

.. uml:: 06_System_Startup.puml
