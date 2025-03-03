State machine information structure
------------------------------------

.. code-block:: cpp
    :caption: Representation of an item in the state machine transition request table

    struct TransitionRequestTableItems
    {
        ara::core::String m_stmTriggerEventName;
        ara::core::String m_assumedCurrentState;
        ara::core::String m_nextState;
    };


.. code-block:: cpp
    :caption: A collection of ActionListItems referencing a state machine state

    struct StateMachineActionItemList
    {
        ara::core::Vector<ara::core::String> m_modeDeclarationGroupReferences;   // Function group states and/or SYNC to sync between diffrent ActionListItems
        ara::core::String                    m_affectedState;                   // State machine state reference
        ara::core::String                    m_actionListName;                 // ActionListItems name
    };

.. code-block:: cpp
    :caption: State machine definition

    struct StateMachineInfo
    {
        ara::core::String                              m_stateMachineName;                 // State Machine name
        ara::core::Vector<TransitionRequestTableItems> m_LookupTable;                     // Collection of transition request items
        ara::core::Vector<ara::core::String>           m_stateMachineStateDefinitions;   // Collection of unique states  of the state machine
        ara::core::String                              m_stmStateMachineInitialMode;    // Initial state of the state machine
        ara::core::String                              m_type;                         // State machine type
    };