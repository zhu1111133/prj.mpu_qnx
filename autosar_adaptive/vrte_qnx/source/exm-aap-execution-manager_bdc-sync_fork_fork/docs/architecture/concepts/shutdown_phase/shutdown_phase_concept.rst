.. _`exm_shutdown_phase_concept`:

#############################
EXM Shutdown phase concept
#############################

**************
Introduction
**************

The purpose of this document is to describe the current logic when terminating the EXM Daemon.

********
Concept
********

Whenever a posix process receives a catchable termination signal, e.g. SIGTERM, the process can catch it,
and decide, whether to start termination or reject the request.

In terms of the Execution Management, terminating the EXM Daemon can bring serious consequences to the Adaptive Machine
if the termination happens uncontrolled.

The termination handling for the Execution Management is based on :need:`SWS_EM_EXT_175215` and :need:`SWS_EM_EXT_175217`, which logic
is depicts as follows:

.. uml:: ../../diagrams/activity_diagrams/shutdown_phase/exm_shutdown_logic.puml

This could be a simplified example of an Adaptive Machine termiantation:

.. uml:: ../../diagrams/sequence-diagrams/shutdown_phase/adaptive_machine_shutdown.puml
