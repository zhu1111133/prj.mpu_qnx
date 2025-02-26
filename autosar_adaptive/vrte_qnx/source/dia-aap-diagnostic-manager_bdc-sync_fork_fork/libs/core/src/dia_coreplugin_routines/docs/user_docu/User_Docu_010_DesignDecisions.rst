..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Add routine manager
   :id: DD_dia_coreplugin_routines_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_routines

   To be able to handle different routines we need a manager to start/stop or apply other operations
   to all registered routines. Additionally, we have added a FSM for steps like timeout handling,
   resetting and more.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Execute a shell command
   :id: DD_dia_coreplugin_routines_02
   :status: accepted
   :relates_to: SC_dia_coreplugin_routines

   A routine shall be able to execute a shell program with a given set of parameters.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Execute a system command
   :id: DD_dia_coreplugin_routines_03
   :status: accepted
   :relates_to: SC_dia_coreplugin_routines

   A routine shall be able to execute a system program with a given set of parameters.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Generic service for routine control added
   :id: DD_dia_coreplugin_routines_04
   :status: accepted
   :relates_to: SC_dia_coreplugin_routines

   A generic service handler for execution of added routines is provided.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Handling of vOnSessionChanged in dia::routines::RoutineControlManager by deriving it from dia::engine::ISessionListenerImpl
   :id: DD_dia_coreplugin_routines_05
   :status: accepted
   :relates_to: SC_dia_coreplugin_routines

   :cpp:class:`dia::routines::RoutineControlManager` is used to handle vOnSessionChanged because it is closely connected to :cpp:class:`dia::routines::RoutineControlManagerFsm`
   and therefore can stop the routines asynchronously via the possibilities of the state machine.
   There was no alternative, because stopping a routine might happen after the session change is reported to the client
   and cannot be handled synchronously for every routine.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.
