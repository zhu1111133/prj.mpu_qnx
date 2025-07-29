End-to-end communication protection for Fields
==============================================

This section specifies E2E protection for *field*\ s. For details of *field*\ s see `DOC_PRS_2d_SOMEIPProtocol`_. A *field* is a data object that can be accessed by a getter and/or setter method. In addition update notifications may be provided to subscribers, whenever the value of the *field* gets updated. The principle of *field*\ s is already specified. This section specifies the E2E protection for *field*\ s. The E2E protection for *method*\ s *Get* and *Set* follows the E2E protection for *Method*\ s (chapter `End-to-end communication protection for Methods`_\ ). The specifications [:need:`STK_CM_10460`] and [:need:`STK_CM_90485`] define the parameters for E2E protection of the methods *Get()* and *Set()*. The limitations of chapter :ref:`Limitations<chap_3a_E2EForMethodsLimitations>` are applicable.

The E2E protection for *Update* follows the E2E protection for *event*\ s (chapter `End-to-end communication protection for Events`_\ ). The specifications [:need:`STK_CM_90402`] and [:need:`STK_CM_90433`] define the parameters for E2E protection of the update event. The limitations of chapter :ref:`Limitations<chap_3a_E2EForEventsLimitations>` are applicable.

E2E results *OK* and *OK_SOME_LOST* are successful results. E2E results *ERROR*, *REPEATED*, *WRONGSEQUENCE*, *NOTAVAILABLE* and *NONEWDATA* are considered error results.

There are E2E profiles 4m, 7m, 8m or 44m for the protection of methods (\ *Get*, *Set*\ ). Also the other E2E profiles can be used for the protection of *method*\ s. But in this case some parameters of SOME/IP are not protected.


Send a GET message
------------------

The client application calls the *Get()* function at *ara::com* without arguments. A *future* for this method call is created by *ara::com*. Data of method *Get()* are serialized.

The E2E serialization follows the specification of [:need:`STK_CM_90458`] with the following exception: The result is a list without parameters because a *Get()* method has no IN or INOUT parameters.

The parameters *dataID*, *sourceID*, *messageType* and *messageResult* for *E2E_XXmProtect* method are passed as described in chapter `E2E protection of the payload`_.

After E2E protection the non E2E protected part is added to the message as described in [:need:`STK_CM_10464`].

Figure `Send a GET Message`_ shows the message flow of sending a *Get()* method. The figure does not list all details of E2E protection, e.g. functions of CRC library are omitted in this figure.

.. _`Send a GET Message`:

.. figure:: img/AR_docdiagram_DOC_Send_a_GET_Message.png
   
   Send a GET Message
   

Receive a GET message
---------------------

The message is received by the Publisher application. The Publisher application is a server application.

The E2E check of the received message follows the specification of chapter `E2E checking the service method request (Server)`_.

The type of the message to be sent back to the client is *RESPONSE* or *ERROR*. That depends on the result of the E2E check. If the E2E check fails, then the *Return Code* of the *ERROR* message is initialized with an E2E error code (See [PRS_SOMEIP_00191]).

Figure `Receive a GET Message`_ shows the reception of a GET message. The E2E protected part of the serialized header is checked for E2E errors. If the incoming message was received with an E2E error, then the Publisher is informed through the E2E error handler (see chapter :ref:`E2E error notification<chap_3a_E2Emethodrequestservererrornotification>`\ ). In this case no value is retrieved from Publisher.

If the incoming message is received without E2E error, the GetHandler of the Publisher application is called.

Independent of the result of the E2E check a response message is sent to the client (caller of the *Get*\ () function). The message sent back to the client has message type type *RESPONSE* and return code either (\ *OK*\ ) or (\ *ERROR*\ ).

This response message is E2E protected the same way as the *Get()* message as described in chapters `Serializing the E2E error response payload`_, `Serializing the response payload`_ and `E2E protection of the response payload`_.

.. _`Receive a GET Message`:

.. figure:: img/AR_docdiagram_DOC_Receive_a_GET_Message.png
   
   Receive a GET Message
   

Receive a response to a GET message
-----------------------------------

The reception of an E2E protected response message is described in chapter `E2E checking the service method response (Client)`_.

If the message is received with an E2E error, then the E2E Errorhandler of the client is called. The *future* of the *Get()* function is set to ready state with an error code. That is described in chapter `E2E checking the service method response (Client)`_.

The received message is of type *RESPONSE* or *ERROR* (see [PRS_SOMEIP_00055]). Type *ERROR* indicates that an E2E error occurred at the server site. If a message of type *ERROR* is received with *Return Code* of E2E error (indicating that the Publisher received the *Get* request with an E2E error) then the *E2E Errorhandler* of the Client Application is called. The *future* of the *Get()* function is set to ready state with an error code.

It is up to the Client application how to react to a call of its Errorhandler.

If the *RESPONSE* message is received without E2E errors then the *future* is updated with the received value of the Publishers field. The *future* becomes ready and the Client application can use this value.

If a *RESPONSE* message to an outgoing *Get* message does not arrive at all, then the client application is not informed if the value was retrieved from the remote application. The *future* of *Field.Get()* is not updated to state ready. In this case the client application can send the *Get* message again to the remote application to retrieve the value, or initiate its own error handling. A timeout supervision (chapter `Timeout supervision`_\ ) may unlock the *future*. Figure `Receive response to a GET Message`_ shows reception of a message from the server.

.. _`Receive response to a GET Message`:

.. figure:: img/AR_docdiagram_DOC_Receive_response_to_a_GET_Message.png
   
   Receive response to a GET Message
   

Send a SET message
------------------

The E2E serialization follows the specification of [:need:`STK_CM_90458`]. Only one parameter is serialized: The parameter to be set at the publisher application.

The parameters *dataID*, *sourceID*, *messageType* and *messageResult* for *E2E_XXmProtect* method are passed as described in chapter `E2E protection of the payload`_.

After E2E protection the non E2E protected part is added to message as described in specification [:need:`STK_CM_10464`].

Figure `Send a SET Message`_ shows the message flow of sending a *Set()* method. The figure does not list all details of E2E protection, e.g. functions of libraries E2ELib and CrcLib are omitted in this figure.

The client application calls the *Set()* function at *ara::com* with one argument (the value that shall overwrite the field's value).

.. _`Send a SET Message`:

.. figure:: img/AR_docdiagram_DOC_Send_a_SET_Message.png
   
   Send a SET Message
   

Receive a SET message
---------------------

The message is received by the Publisher application. The Publisher application is a server application.

The E2E check of the received message follows the specification of chapter `E2E checking the service method request (Server)`_.

If the incoming message is received without E2E error the SetHandler of the Publisher application is called. The SetHandler returns the value to be written to the Publisher's field. The returned value may be identical to the parameter of the *SET* message (successful update). But there is also the possibility that an update could not be performed completely. If the parameter of the *SET* message is out of range then the field may be left unchanged or the field is updated by a value inside the field's range. The type of the response message is *RESPONSE*.

If the incoming message is received with an E2E error, then the Publisher is informed through the E2E error handler (see chapter :ref:`E2E error notification<chap_3a_E2Emethodrequestservererrornotification>`\ ). In this case The SetHandler of the Publisher is not called. The type of the response message is *ERROR*. If the *E2E_Check* fails the *Return Code* of the *ERROR* message is initialized with an E2E error code (See [PRS_SOMEIP_00191]).

The type of the message to be sent back to the client is *RESPONSE* or *ERROR*. That depends on the result of the E2E check.

The message to be returned (type *ERROR* or *RESPONSE*\ ) is serialized, E2E protected and sent back to the client.

This response message is E2E protected the same way as the *Get()* message as described in chapters `Serializing the E2E error response payload`_, `Serializing the response payload`_ and `E2E protection of the response payload`_.

Figure `Receive a SET Message`_ shows the reception of a *SET* message. The E2E protected part of the serialized header is checked for E2E errors. If the incoming message was received with an E2E error, then the Publisher is informed through the E2E error handler. The Publisher's field is not updated and no value is retrieved from Publisher's field.

.. _`Receive a SET Message`:

.. figure:: img/AR_docdiagram_DOC_Receive_a_SET_Message.png
   
   Receive a SET Message
   

Receive a response to a SET message
-----------------------------------

The reception of an E2E protected response message is described in chapter `E2E checking the service method response (Client)`_.

If the message is received with an E2E error, then the Errorhandler of the client is called. The future of the *Set()* function is set to ready state with an error code ().That is described in chapter :ref:`E2E error notification<chap_3a_E2Emethodresponseclienterrornotification>`.

The received message is of type *RESPONSE* or *ERROR* (see [PRS_SOMEIP_00055]). Type *ERROR* indicates that an E2E error occurred at the server site. If a message of type *ERROR* is received with *Return Code* of E2E error (indicating that the Publisher received the *Set* request with an E2E error) then the Errorhandler of the Client Application is called. The *future* of the *Set()* function is set to ready state with an error code.

It is up to the Client application how to react to a call of its Errorhandler.

If the *RESPONSE* message is received without E2E errors then the *future* is updated with the received value of Publisher's field. The *future* becomes ready and the Client application can use this value.

If a *RESPONSE* message to an outgoing *Set* message does not arrive at all then the client application is not informed about the value which is set at the remote application. The *future* of *Field.Set()* is not updated to state ready. In this case the client application can send the *Set* message again to the remote application in order to set the intended value and receive the set value or initiate its own error handling. A timeout supervision (chapter `Timeout supervision`_\ ) can unlock the *future*.

Figure `Receive response to a SET Message`_ shows reception of a response. This message is of type *RESPONSE* or *ERROR* (see [PRS_SOMEIP_00055]) and similar to the reception of a response to a *GET* message.

.. _`Receive response to a SET Message`:

.. figure:: img/AR_docdiagram_DOC_Receive_response_to_a_SET_Message.png
   
   Receive response to a SET Message
   

Send an UPDATE message
----------------------

The application triggers the sending of update messages to subscribers. The update of a field's value by a SetHandler() is a reason to trigger update messages.

An update of a subscriber is an event. The E2E protection of an update is described in chapter `Publisher`_. The update message is sent to every subscriber to the publisher's field.

Figure `Send an UPDATE Message`_ shows sending of field update messages.

.. _`Send an UPDATE Message`:

.. figure:: img/AR_docdiagram_DOC_Send_an_Update_Message.png
   
   Send an UPDATE Message
   

Receive an UPDATE message
-------------------------

The loop over samples indicates that more than one update messages are collected and evaluated by E2E state machine. In the case of E2E fields this is rather a theoretical option. Usually the number of received update messages is zero or one.

The reception of E2E protected fields is described in chapter `Subscriber - GetNewSamples`_.

The reception of E2E protected fields follows the principle of E2E protected events (see figure `E2E Subscriber`_ in chapter `End-to-end communication protection for Events`_\ ). This reception of E2E protected fields demands periodic communication.

If one or more update messages are received the E2E state machine provides one of the following results: *OK*, *ERROR*, *REPEATED*, *NONEWDATA*, *WRONGSEQUENCE* (See [PRS_E2E_00597]). Only result *OK* indicates that the received value is valid.

Figure `Receive an UPDATE Message`_ shows reception of a field update message.

.. _`Receive an UPDATE Message`:

.. figure:: img/AR_docdiagram_DOC_Receive_an_Update_Message.png
   
   Receive an UPDATE Message
   
