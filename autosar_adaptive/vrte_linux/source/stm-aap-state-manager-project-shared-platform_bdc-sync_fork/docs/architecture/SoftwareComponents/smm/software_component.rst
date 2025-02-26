######################
State Machine Manager
######################

.. sw_comp:: StateMachineManager
    :id: SC_STM_SMM
    :status: draft
    :relates_to: DD_SMM_INTERACTION,
                 SC_STM_ECUCFG
   

        This component manages State Machines at the levels FGM, CM and OSM.

        **Detailed Design**

        follow this :ref:`link<smm_detailed_design-reference-label>`


.. des_dec:: StateMachineManager Interactions
    :id: DD_SMM_INTERACTION
    :status: draft   

    The configuration to be supported from AUTOSAR 22-11 and later versions demands a much more generic solution
    towards handling *StateMachines* and state transitions. 

    The *StateMachine* configuration happens in a higher abstraction layer as the *FunctionGroup* configuration.
    Therefore the existing external and internal interactions of the State Manager between sub-components and other
    processes has to be adjusted to handle *StateMachineState* transitions and not only *FunctionGroupState* transitions.

    **Option A**
    
    - to adjust all existing STM Software Components in order to handle both FunctionGroups and StateMachines.
    - e.g. 
        - FGM should also know how to trigger the *FunctionGroupState* requests sequence from an ActionItemList from a specific 
    *StateMachineState*.

    **Option B**

    - create a new Software Component (StateMachineManager), which 
        - knowns how to handle StateMachine's configurations
        - interacts with the needed STM sub-components

    **Decision**

    Option A could break the current well-defined responsibilities from each STM sub-component, since a *StateMachineState* transition
    can interact with *FunctionGroups* but also with other *StateMachines*, which could configure state machines from other STM levels like
    CM and OSM. 

    Option B could offer a mechanism for orchestrating StateMachineState requests by interacting with the existing STM sub-components and 
    handling the life-cycle of each configured *StateMachine*.




Concept
----------

For detailed information about the SMM concept see here: :ref:`link<state_machine_manager_concept>`


Detailed Design
----------------

.. toctree::
    :maxdepth: 1

    ./statemachine_database.rst


