..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Public Interfaces
-----------------

.. pub_if:: dia::roe::ResponseOnEventManager
   :id: PUB_dia_roe_ResponseOnEventManager
   :status: accepted
   :realized_by: SC_dia_coreplugin_roe

   The :cpp:class:`dia::roe::ResponseOnEventManager` Manager will handle ResponseOnEvent schedulers.

.. pub_if:: dia::roe::ResponseOnEventDIDScheduler
   :id: PUB_dia_roe_ResponseOnEventDIDScheduler
   :status: accepted
   :realized_by: SC_dia_coreplugin_roe

   The :cpp:class:`dia::roe::ResponseOnEventDIDScheduler` Scheduler handling :term:`DID` :term:`ROE` events.

.. pub_if:: dia::roe::ServiceHandlerResponseOnEvent
   :id: PUB_dia_roe_ServiceHandlerResponseOnEvent
   :status: accepted
   :realized_by: SC_dia_coreplugin_roe

   The :cpp:class:`dia::roe::ServiceHandlerResponseOnEvent` A generic service handler that can be used to process :term:`ROE` requests.

.. pub_if:: dia::roe::ROECollectionStrategyDID
   :id: PUB_dia_roe_ROECollectionStrategyDID
   :status: accepted
   :realized_by: SC_dia_coreplugin_roe

   The :cpp:class:`dia::roe::ROECollectionStrategyDID` A generic class that the user can use to implement custom DID query logic
