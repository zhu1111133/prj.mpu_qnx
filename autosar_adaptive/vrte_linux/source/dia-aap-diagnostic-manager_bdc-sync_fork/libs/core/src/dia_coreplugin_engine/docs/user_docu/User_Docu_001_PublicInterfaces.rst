..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Public Interfaces
-----------------

.. pub_if:: dia::engine::Conversation
    :id: PUB_dia_engine_Conversation
    :status: accepted
    :realized_by: SC_dia_coreplugin_engine

    The :cpp:class:`dia::engine::Conversation` Class for managing a diagnostic conversation

.. pub_if:: dia::engine::ConversationManager
    :id: PUB_dia_engine_ConversationManager
    :status: accepted
    :realized_by: SC_dia_coreplugin_engine

    The :cpp:class:`dia::engine::ConversationManager` Class for managing a diagnostic conversation priority

.. pub_if:: dia::engine::DiagSessionUds
    :id: PUB_dia_engine_DiagSessionUds
    :status: accepted
    :realized_by: SC_dia_coreplugin_engine

    The :cpp:class:`dia::engine::DiagSessionUds` Class for the diagnostic session of the UDS protocol

.. pub_if:: dia::engine::DiagSession
    :id: PUB_dia_engine_DiagSession
    :status: accepted
    :realized_by: SC_dia_coreplugin_engine

    The :cpp:class:`dia::engine::DiagSession` Virtual base class for the diagnostic session

.. pub_if:: dia::engine::ServiceHandlerGenericIdentRead
    :id: PUB_dia_engine_ServiceHandlerGenericIdentRead
    :status: accepted
    :realized_by: SC_dia_coreplugin_engine

    The :cpp:class:`dia::engine::ServiceHandlerGenericIdentRead` A generic service handler that can be used to process identification requests that require to retrieve a single property from the ConfigManager.

.. pub_if:: dia::engine::ServiceHandlerGenericIdentWrite
    :id: PUB_dia_engine_ServiceHandlerGenericIdentWrite
    :status: accepted
    :realized_by: SC_dia_coreplugin_engine

    The :cpp:class:`dia::engine::ServiceHandlerGenericIdentWrite` A generic service handler that can be used to process write requests for the ConfigManager.

.. pub_if:: dia::engine::ServiceHandlerGenericSessionControl
    :id: PUB_dia_engine_ServiceHandlerGenericSessionControl
    :status: accepted
    :realized_by: SC_dia_coreplugin_engine

    The :cpp:class:`dia::engine::ServiceHandlerGenericSessionControl` A generic service handler that can be used to process session control.

.. pub_if:: dia::engine::ServiceHandlerGetActiveDiagnosticSession
    :id: PUB_dia_engine_ServiceHandlerGetActiveDiagnosticSession
    :status: accepted
    :realized_by: SC_dia_coreplugin_engine

    The :cpp:class:`dia::engine::ServiceHandlerGetActiveDiagnosticSession` A generic service handler that can be used to get Active Diagnostic Session.

.. pub_if:: dia::engine::ServiceHandlerTesterPresent
    :id: PUB_dia_engine_ServiceHandlerTesterPresent
    :status: accepted
    :realized_by: SC_dia_coreplugin_engine

    The :cpp:class:`dia::engine::ServiceHandlerTesterPresent` A generic service handler that can be used to process Tester Present.
