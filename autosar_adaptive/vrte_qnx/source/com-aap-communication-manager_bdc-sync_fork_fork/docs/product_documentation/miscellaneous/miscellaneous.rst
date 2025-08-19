#############
Miscellaneous
#############

.. toctree::
   :maxdepth: 1
   :caption: Miscellaneous Documents

   pipc_migration.rst


**************************
Frequently Asked Questions
**************************

How do I configure a service to use IPC?
  A service can use IPC in 2 ways:
|  - implicitly, by not configuring a SOME/IP service interface deployment for the service. In this case no IPC-specific configuration is needed.
|  - explicitly, by configuring an IPC deployment for the service, see :ref:`IPC_DEPLOYMENT_ROLLOUT`.
Can I use true zero-copy IPC?
  Not yet! IPC communication is currently always serialized and hence copied.
Are Events & Method Calls processed in the same order they are sent?
  The specification only guarantees for samples of a single Event to be received in the same order they are sent, further guarantees are not specified.
  So if a Skeleton sends sample S1E1 and then sample S2E1 of Event E1, the reception order in a related Proxy is guaranteed to be S1E1->S2E1.
  However, the following situation is a valid scenario:
  If the Skeleton sends samples S1E1 of Event E1 and then S1E2 of Event E2, then the Proxy might receive those events in the order S1E2->S1E1.
  Keep in mind that even if the reception of events were sequential, due to multi-threading an order reversal could still be perceived:
  Let the reception order of the last example in fact be S1E1->S1E2. If an Event Receive Handler is configured for both Events in a separate thread
  for each of these Events, the operating system's scheduling might lead to an order reversal of the invocation of those Event Receive Handlers.
  For Methods note that even sequential Method Calls could be processed and returned in reverse order, especially in case the method call processing mode is set to kEvent.
Can I use custom allocators for my data types, which I use in Methods or Events?
  Custom allocators are not usable for types, which are used with COM interfaces. This is also still a discussion topic in the AUTOSAR consortium.
