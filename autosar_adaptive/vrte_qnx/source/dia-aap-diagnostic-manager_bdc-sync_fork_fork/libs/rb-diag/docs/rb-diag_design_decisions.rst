..
   @copyright (c) 2023-2024 ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding freedom from interference requirements.

.. des_dec:: No dynamic memory allocation in safety context
   :id: DD_freedom_interference_memory
   :status: accepted
   :relates_to: SC_rb_diag_eventmanagement, SC_rb_diag_udsservices, SC_rb_diag_common

   Design and implementation of Diagnostic Management (DM) will not use dynamic memory allocation when executing in the safety context via the next steps :

   1. All APIs used by DM that are marked safe for use in a safety context will be checked to ensure they do not perform dynamic memory allocation.
   2. The safety context will be entered by an Adaptive Application only after initialization via ara::core::Init() and reporting kRunning to the EXM. (this ensures that any dynamic memory allocation needed has been performed before entering the safety context).
   3. Memory required by DM will be calculated at initialization (worst-case scenario), to ensure that at runtime will not be additional dynamic memory allocation.
   4. The implementation will be verified by testing the APIs in a safety context and confirming that no dynamic memory allocation occurs during this process.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Limitation of stack size in safety context
   :id: DD_freedom_interference_stack
   :status: accepted
   :relates_to: SC_rb_diag_eventmanagement, SC_rb_diag_udsservices, SC_rb_diag_common

   The design and implementation of the Diagnostic Management (DM) will ensure that the stack size allocated does not exceed the predefined limit when executing in the safety context via the next steps:

   1. All APIs marked safe for use in a safety context and used by DM will be checked to ensure they respect the predefined stack limit. If any such API is found to exceed the stack limit, alternatives that fit will be considered.
   2. The safety context will be entered by an Adaptive Application only after initialization via ara::core::Init() and reporting kRunning to the EXM (this ensures any initialization stack allocation happens before entering the safety context).
   3. DM's design will be optimized for stack usage to avoid unnecessary stack allocations, to achieve this will be used memory-efficient data structures and methods.
   4. Stack size management tools will be utilized during the development process to help monitor and control stack usage during runtime.
   5. The implementation will be verified by running the APIs in a safety context with potentially large data and confirming that the predefined stack limit is not exceeded.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: No thread creation in safety context
   :id: DD_freedom_interference_thread
   :status: accepted
   :relates_to: SC_rb_diag_eventmanagement, SC_rb_diag_udsservices, SC_rb_diag_common

   The design and implementation of Diagnostic Management (DM) will ensure that no new threads are created when executing in the safety context:

   1. All APIs marked safe for use in a safety context and used by DM will be checked to ensure they do not perform thread creation.
   2. The safety context will be entered by an Adaptive Application only after initialization of the Adaptive Middleware via ara::core::Init() and reporting kRunning to the EXM. ( this ensures any necessary threads are created before entering the safety context )
   3. DM's design will use a predefined set of threads created prior to entering the safety context. This approach will help have control over the number of threads in execution and prevent creation of new ones in the safety context.
   4. The implementation will be verified by running the APIs in a safety context and confirming that no new threads are created during this process.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

