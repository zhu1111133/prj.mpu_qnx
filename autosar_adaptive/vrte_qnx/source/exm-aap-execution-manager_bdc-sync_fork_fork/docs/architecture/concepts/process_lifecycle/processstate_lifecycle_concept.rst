.. _process_state_lifecycle_concept:

###############################
ProcessState lifecycle concept
###############################

The following diagram show how the states of a process are traced by the Execution Management daemon,
as well as when they are notified to the Platform Health Management (in case of safety relevant processes).

.. note::
    Note that several Software Component interactions are not part of the diagram, since the purpose of it is
    to show the storing of the ProcessState changes of a process and its notifications to PHM.

.. uml:: ../../diagrams/sequence-diagrams/process_lifecycle/process_state.puml