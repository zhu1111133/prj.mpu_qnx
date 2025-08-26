..
   @copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


Diagnostic Management Daemon
============================

.. sw_comp:: rb_dm
   :id: SC_rb_dm
   :status: accepted

   The component rb_dm is responsible with the initialization of the AUTOSAR core and setting up of MicroCore and ProtoFactory.


Design Decisions
----------------

.. des_dec:: single core usage
   :id: DD_rb_dm_01
   :status: accepted
   :relates_to: SC_rb_dm

   rb-dm can only run on single core, the first task is to set the CPU affinity mask accordingly.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: rb_dm instantiates MicroCore and ProtoFactory
   :id: DD_rb_dm_02
   :status: accepted
   :relates_to: SC_rb_dm

   rb_dm uses dependency injection to create the instance of MicroCore that uses ProtoFactory as the interface to instantiate all the configurations (TPLayer and FlatCfg), adapters (VrteTraceAdapter), plugins (DCM, DEM, DMConfig etc), engines and service handlers.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.
