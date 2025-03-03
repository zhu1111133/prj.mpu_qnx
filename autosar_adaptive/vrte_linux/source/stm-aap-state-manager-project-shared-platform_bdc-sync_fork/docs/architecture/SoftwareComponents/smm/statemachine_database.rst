State machine information structure
------------------------------------

.. code-block:: cpp
    :caption: Representation of an item in the state machine transition request table

    typedef uint32_t TriggerValue;
    typedef ara::core::String StateMachineState;

    struct TransitionRequestTableItems
    {
        TriggerValue      m_trasitionRequest;
        StateMachineState m_currentState;
        StateMachineState m_nextState;
    };


.. code-block:: cpp
    :caption: A collection of ActionListItems referencing a state machine state

    struct ActionList
    {
        ara::core::Vector<ara::core::String> m_actionListItems;   // Function group states and/or SYNC to sync between diffrent ActionListItems
        StateMachineState                    m_affectedState;    // State machine state reference
    };

.. code-block:: cpp
    :caption: State machine definition

    struct StateMachineInfo
    {
        ara::core::Vector<TransitionRequestTableItems> m_LookupTable;                     // Collection of transition request items
        ara::core::Set<StateMachineState>              m_stateMachineStateDefinitions    // Collection of unique states  of the state machine
        StateMachineState                              m_initialMode;                   // Initial state of the state machine
        ara::core::String                              m_type;                         // State machine type
        ara::core::Map<ara::core::String, ActionList>  m_actionItemLists;             // Action list items
    };