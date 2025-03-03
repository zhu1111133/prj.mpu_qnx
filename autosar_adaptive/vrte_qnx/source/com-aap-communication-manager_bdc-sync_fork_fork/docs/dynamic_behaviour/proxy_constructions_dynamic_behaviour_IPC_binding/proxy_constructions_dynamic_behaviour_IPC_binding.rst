#########################################################################
Dynamic Behaviour of Proxy Construction and Desctruction with IPC Binding
#########################################################################

First, the Runtime is constructed. The runtime initializes the connection to the AraOnPipcDaemon with a static Port. It is possible that a CriticalError is thrown in IpcClient::doRegistration(..), e.g. if the process does not run.
Afterwards, the User can programatically call the construction of a Proxy and findService(). The basic sequence is
1. the User calls Runtime::FindService() with the required InstanceId. Not the InstanceSpecifier.
2. the User calls the constructor of the Proxy with the handle returned by Runtime::FindService()
3. the User uses the constructor by calling proxy::Event::GetNewSamples(). This point is not going to be reached in this chapter, as ara::core::Abort() is called before.
The detailed sequence in code results in the following table. For sequence details, the sequence diagrams in the detailed design chapter are used.

.. list-table:: Basic code walkthrough to construct a Proxy
   :widths: 10 25 25 25
   :header-rows: 1

   * - Class
     - Function call
     - Important details
     - Critical Error possible
   * - Call <MyService>Proxy::FindService()
     - redirects to Runtime::findService(..)
     - This is a static call which returns the handle to construct the Proxy afterwards
     - 
   * - Client
     - Call "handles Runtime::findService(const com::config::RequiredInstance& instance)"
     - Creates a PIPC Datagram which is sent to the AraOnPipcDaemon with the required InstanceIds. Waits for a semaphore which is posted in callback Client::receive(..)
     - Yes, in the send function of the Datagram to the AraOnPipcDaemon
   * - construct <MyService>Proxy(handle)
     - init();
     - calls initComponents(...) for each Service Component (here Event)
     - 
   * - EventSubscriberBase
     - calls User::doRegistration(callbacks)
     - initializes all PIPC layers and sets the transport layers Port
     - Yes, in `Port registerCbk()` if no Port is available
   * - 
     - 
     - 
     - 

Basic code walktrough to destruct a Proxy:

.. list-table:: Basic code walkthrough to destruct a Proxy
   :widths: 10 25 25 25
   :header-rows: 1

   * - Class
     - Function call
     - Important details
     - Critical Error possible
   * - 
     - 
     - 
     - 
   * - 
     - 
     - 
     - 
   * - 
     - 
     - 
     - 
   * - 
     - 
     - 
     - 
   * - 
     - 
     - 
     - 


How does the AraOnPipcDaemon behave if a User Application calls ara::core::Abort during the Proxy Construction or the FindService invocation?

Questions to be answered:
Are all the internal daemon buffers which contribute to the SD for the specific Proxy cleaned up?
Are there any entries left which are not cleaned up?

1. User Application exits with SIGABRT during the Proxy Construction

.. uml:: uml/sigabrt_during_proxy_construction.puml

2. User Application aborts after the Proxy Construction before the FindService invocation

.. uml:: uml/sigabrt_after_proxy_construction.puml

3. User Application abort during the FindService invocation

.. uml:: uml/sigabrt_during_proxy_findService.puml

4. User Application abort after the FindService invocation

.. uml:: uml/sigabrt_after_proxy_findService.puml
