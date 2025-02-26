############
binding_pipc
############

.. sw_comp:: binding_pipc
    :id: SC_COM_BINDING_PIPC
    :status: accepted
 
    COM binding for pipc for IPC transport with publish-subscribe and RPC communication patterns.

    Detailed Design: :doc:`../../detailed_design/binding_pipc/detailed_design`.

****************
Design Decisions
****************

Requirement :need:`SWS_CM_EXT_10608` specify that an event receiver shall not interfere or block other event receivers or the event sender.
Design Decision :need:`DD_COM_IPC_SLOW_EVENT_RECEIVERS` addresses this aspect.

.. des_dec:: Discard Samples for Slow or Unresponsive Communication Partners.
    :id: DD_COM_IPC_SLOW_EVENT_RECEIVERS
    :status: accepted
    :relates_to: SC_COM_BINDING_PIPC

    | **Question:**

    | How to prevent the slow event receiver from blocking the other event receivers or the event sender?
    | At the time of the DD question, the following design was implemented:
    | Each event receiver has a buffer for receiving events, its size is specified using `maxSampleCount` during subscription. This buffer keeps the events stored till they are handled by the event receiver.
    | A provider has its own buffer for storing events till they are handled by all event receivers.
    | This can result in a problem, that when an event receiver is slow/blocked and doesn't handle the event in a specific time, the event publisher will not be able to send new events because the provider queue might be full. 
    | If events should be sent to other event receivers as well, the slow event receiver might block the event sender from sending new events to other receivers.

    | **Option 1:** 
    
    | Silently discard a sample if the buffer of a slow/blocked event is already full.
    | In this implementation option, if an event receiver's buffer is already full, and it is not handling Events sent by the provider, the events will still be send to other receivers, but it will
    | not be received by that slow/blocked receiver, and will be simply discarded.
    | Disadvantages:

    - Slow event receiver might lose some events if it doesn't handle events in time.
    - If all event receivers are relatively slower than the publisher's sending frequency, events might be discarded without noticing resulting in application misbehavior, it has to be taken care of during design 
      that the  `maxSampleCount` for event receivers is set appropriately.
    
    | **Decision:**

    | It is better that only the slow event receiver losses events, rather than having a blocked event sender or blocking other communication partners.
    | If the following parameters are considered carefully during app design, Then a slow event receiver will not affect the provider or other communication partners:

    - The number of samples an event receiver can hold at a specific time before they are handled `maxSampleCount`.
    - The number of samples an event sender can keep for other events till they are handled `maxslotsperpublisher`.
    - The frequency of the publisher in sending events.


As the handling of remote procedure calls is handled differently then the AUTOSAR methods in COM, the following design decision is made to handle the errors that occur during the processing of requests.

.. des_dec:: Handling of application errors and other errors when processing request
    :id: DD_COM_METHOD_ERROR_HANDLING
    :status: accepted
    :relates_to: SC_COM_BINDING

    | **Question:**

    | Different errors can occur when sending requests. How can it be ensured that an error is transported to a client of a method during the processing of requests?

    | **Decision:**
    
    | There are different possibilities to get an error during the execution of a method:

    1. An application error is returned from the executed method.
    2. An error occurs during the processing of the request in PIPC or COM on Client side before the method call is sent.
    3. An error occurs during the processing of the request in PIPC or COM on Server side.
    4. A method request or reply has to be invalidated because the communication partner went offline. 

    | In all three cases the handling of the error is different. 
    | In case of Point 1, the application error has to be returned to the client of the method. This is a normal use-case and no error path. The application error is returned in the reply of the method.
    | In case of Point 2, a non user-defined, COM error code is set and returned to the client immediately.
    | In case of Point 3, the error is returned to the client. The handling is not done equally to the application errors. The error is set by either COM or PIPC and returned to the client of the method. 
    | On client side, the methods reply validity field is set to false, then PIPC can process the sample in a way that the onPipcReplyReceived function contains an empty sample pointer. 
    | Therewith the property of smart pointer is used, that an empty smart pointer object return false if checked. Therewith an error is set for the future of the method reply in COM on client side.
    | In case of Point 4, the pending request or pending reply has to be invalidated. This can be done with the same mechanism as in Point 2.  

    | **Rationale:**
    
    | With the decided design, COM is able to forward an future with a value or error according to what PIPC provides to the callbacks or other functions. 
    | This is the intended behavior and a clean separation of the different error types is achieved.

Since heap-usage has been limited, a new invariant has been introduced in PIPC to restrict the number of method calls that can be handled, which imposes a limitation on the COM user as well.

.. des_dec:: Method Queue Invariant
    :id: DD_COM_METHOD_QUEUE_INVARIANT
    :status: accepted
    :relates_to: SC_COM_BINDING

    | **Question:**

    | How can COM enforce a limitation on the number of method calls that can be stored in the method queue in order for it to use a fixed-size container and avoid heap-usage?

    | **Decision:**
    
    | The method calls are stored in the method queue of the skeleton. The maximum number of method calls that can be stored at once is PIPC_MAX_PENDING_RPC_REQUESTS.
    | If a client disconnects and the method queue is full, further method calls would be discarded untill the hanging ones are removed. The removal part is handled by PIPC mechanisms.

    | **Rationale:**
    
    | By ensuring that no heap memory is allocated, the container of the method queue must not exceed its limit. In order to do this, method calls should be restricted to the value of PIPC_MAX_PENDING_RPC_REQUESTS.
    | Further method calls can be performed as each queued method call is completed.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_BINDING_PIPC" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_BINDING_PIPC" in tests
   :style: table
   :columns: id;status
