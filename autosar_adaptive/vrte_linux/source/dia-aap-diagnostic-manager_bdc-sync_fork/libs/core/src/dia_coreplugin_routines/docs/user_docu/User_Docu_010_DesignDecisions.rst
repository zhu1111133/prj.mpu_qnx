..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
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

.. des_dec:: Execute a shell command
   :id: DD_dia_coreplugin_routines_02
   :status: accepted
   :relates_to: SC_dia_coreplugin_routines

   A routine shall be able to execute a shell program with a given set of parameters.

.. des_dec:: Execute a system command
   :id: DD_dia_coreplugin_routines_03
   :status: accepted
   :relates_to: SC_dia_coreplugin_routines

   A routine shall be able to execute a system program with a given set of parameters.

.. des_dec:: Generic service for routine control added
   :id: DD_dia_coreplugin_routines_04
   :status: accepted
   :relates_to: SC_dia_coreplugin_routines

   A generic service handler for execution of added routines is provided.
