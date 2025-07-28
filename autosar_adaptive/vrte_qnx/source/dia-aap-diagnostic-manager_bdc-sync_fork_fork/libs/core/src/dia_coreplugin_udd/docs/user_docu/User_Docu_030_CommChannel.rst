..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

CommChannel
===========

Dependencies
------------

.. uml:: ../model/package-udd.plantuml
   :caption: :term:`UDD` Package Diagram


The communication channel base class does not have any dependencies except to the µCore. Therefore the
:term:`UDD` has no dependency to the engine plugin. Concrete plugins will realize concrete communication channels,
e.g. for the DoIP transport layer (indicated by the placeholder package "dia_plugin_custom_tp" in the
package diagram).

Between an engine and its associated concrete communication channel instance of class ukernel::Message are exchanged.
These instances can be populated with additional information (named meta information), to attach information like the
addressing mode (physical or functional) or information that the response shall be suppressed. Within the engine
plugin a MessageBufferUDS instance is created as wrapper around the ukernel::Message instance which is referenced by
other objects within the engine like service handler implementations.

An engine will query for its associated communication channel at the facade of the :term:`UDD` plugin. The engine will only
refer to the abstract udd::CommChannel data type and therefore does not need to know any details about the concrete
communication channel implementation used. In case of a successful query the engine retrieves a pointer to the
concrete communication channel instance and establishes the connection by calling the connect() method of the
communication channel. Within the call of the connect() method callback methods are provided to the communication channel
which are used to forward incoming diagnostic requests or notifications (like connection closed) to the engine.

Static Structure
----------------

.. uml:: ../model/static-structure-commchannel.plantuml
   :caption: Static structure CommChannel


The static structure for a concrete communication channel is given in the class diagram shown above.
It is assumed that the communication channel class has internal methods for receiving :term:`UDS` messages
from an external tester (e.g. :code:`onRxIndication()`), for sending :term:`UDS` responses back to the tester
and for handling acknowledges (e.g. by calling :code:`onTxConfirmation()` in case the response was
successfully sent to the connected bus). These methods are considered to be protected or private and are provided
here only to illustrate how the communication channel interacts with the :term:`UDS` engine in the following
diagrams and source code examples.

The concrete communication channel implementations will create :code:`ukernel::Message` instances containing the UDS
message payloads. Also meta information like the addressing mode (physical or functional) will be attached to the messages
before they are forwarded to the engine using the registered engine callback function.

Startup
-------

.. uml:: ../model/sequence-tplayer-startup.plantuml
   :caption: Startup of TP Layer

All plugins have to support self registration. When a plugin is loaded at application startup time or
at run-time on demand it will register itself at the :code:`PluginManager` of the µCore.

The :code:`PluginManager` will first collect all registrations in a kind of landing zone. Afterwards µCore
will determine the startup sequence of the plugins by resolving their dependencies to each other.

The startup of a plugins includes two major phases: installation and activation. In the installation
phase :code:`PluginManager` will call :code:`install()` on every plugin. In this phase it is assumed that
configuration information is evaluated and objects of the plugin's subsystem will be instantiated.
At this time the plugin is not active, as it is has not established connections to other plugins yet.
For a communication channel instance this means that it is prepared but not able to accept connection
requests from an external tester.

Once the installation phase is completed successfully :code:`PluginManager` will start the activation phase
by calling :code:`activate()` on every plugin. With activation plugins will enter their normal operation mode,
by establishing connections, offering services, registering for required services, etc. During activation
communication channel plugins will query the configuration tree for their associated configuration items. For
every connection an "InstanceIdentifier" string need to be configured which is used to generate a unique
channel identifier by calculating the hash value of the "InstanceIdentifier" string. The same identifier is
used for a concrete engine instance as "InstanceIdentifier" in order to establish the connection.

As for any plugin the startup of the TP layer encapsulated in a concrete :code:`CommChannel` implementation
is performed in these two steps. In case of a :term:`DoIP` communication channel this means that during activation
vehicle announcement messages are broadcasted and afterwards an external tester can establish a connection
and activate a route to a :term:`DoIP` node.


Handling :term:`UDS` Requests/Responses
---------------------------------------

.. uml:: ../model/sequence-tp-message-handling.plantuml
   :caption: :term:`UDS` Message Handling

The following code snippet illustrates how the communication channel can forward
a received :term:`UDS` request to the :term:`UDS` engine. A :code:`Message` object is created, the payload data
is stored in the object and meta
information like the addressing mode (physical or functional) is attached. After the request
message is created and populated with data and it is passed to a chain of custom handlers. Responsibility
of these message handlers is to check
if all conditions are satisfied to start processing or to defer procssing if required. If the message
is not consumed by any message handler in the handler chain it will be forwarded to the UDS engine via a
callback function. The callback functions is registered by the UDS engine when the connection to the TP layer
is established by calling the connect() method at the communication channel interface.

.. code-block:: c++

   void ConcreteCommChannel::onRxIndication ( ..., std::vector<uint8_t> data, ... )
   {
      m_messageRx_sp = std::make_shared<ukernel::Message>(std::make_shared<ukernel::ByteBuffer>(data));
      if ( nullptr != m_messageRx_sp )
      {
         m_messageRx_sp->setProtocol("UDS");
         m_messageRx_sp->setCookie(tCookieType(cookie));
         if ( isFunctionalAdressed() )
         {
            // attach meta information for the addressing mode
            (void) m_messageRx_sp->setPropertyBool("functional_addressed",true);
         }

         // pass message to the chain of custom handlers
         const tDiaResult handleResult = handleMessage(m_messageRx_sp);
         if (DIA_E_NOT_AVAILABLE == handleResult )
         {
            // there was no custom handler installed that prevents processing at this point of time
            ...
            // deliver the message to the UDS server via the registered callback function
            tDiaResult result = m_callbackFunc_onRequest(m_messageRx_sp);
            ...
         }
         ...
      }
      ...
   }

The cookie given in the example above represents an asynchronous continuation token
(ACT). Its purpose is only known to the sender of the message. It is not modified
by the :term:`UDS` engine and is passed back to the communication channel along with the
:term:`UDS` response. It can be used for any purpose within the communication channel.

The following pseudo code snippet demonstrates how the UDS response for a given UDS request is forwarded
from the UDS engine to the communication channel. Responses are passed via a call to the method sendAsync() at
the interface of the communcation channel instance. Parameters passed along with this call are the channelID, the
UDS response message and a callback function used to confirm a successful transmission of the UDS response to the
UDS engine.

.. code-block:: c++

   tDiaResult ConcreteCommChannel::sendAsync( UID /*f_channelUid*/, std::shared_ptr<ukernel::Message> f_msgTx_sp, CbFuncAck f_cbFuncTxAck )
   {
      ...
      // if required attached meta info can be extracted and evaluated
      if( DIA_SUCCESS == f_msgTx_sp->getPropertyUInt64( "<meta_info_name", value ) )
      {
         ...
      }

      // internal message might be used to update the internal state of the communication channel instance
      if( f_msgTx_sp->isInternal() )
      {
         ...
         // generate the confirmation for the UDS engine and forward it using the provided callback function
         (void) f_cbFuncTxAck( nullptr, DIA_SUCCESS );
         ...
      }
      else
      {
         ...
         // store callback function to be used for returning the TX confirmation
         m_cbTxACK = f_cbFuncTxAck;
         ...
         if ( isConnected() )
         {
            sendDiagnosticResponse( f_msgTx_sp->getData()->data(), f_msgTx_sp->getData()->size() );
         }
      }
      ...
      return DIA_SUCCESS;
   }

In the code example shown below a method :code:`onTxConfirmation()` is assumed to be called by
the lower layer of the TP implementation. It is used to confirm to the :term:`UDS` engine that
the response was sent to the tester. The confirmation will be forwarded to the :term:`UDS`
engine by using a callback function provided in the call of method sendAsync(), which is
called to deliver the response for the processed diagnostic request to the TP layer. After
receiving the confirmation the :term:`UDS` engine will finalize processing and will be ready
to receive further requests afterwards.

.. code-block:: c++

   void ConcreteCommChannel::vTxConfirmation( ..., bool bOk )
   {
      ...
      // forward the TX confirmation via the callback function provided in the call to method sendAsync()
      (void) m_callbackFunc_onTxACK((bOk) ? DIA_SUCCESS : DIA_FAILED);
      ...
   }


If the confirmation is not sent to the :term:`UDS` engine a confirmation timer
will elapse inside of the UDS engine in order to finalize processing of the current diagnostic request.

Handling of Tester Disconnection
--------------------------------

.. uml:: ../model/sequence-tp-tester-disconnection.plantuml
   :caption: :term:`UDS` Message Handling

When a connection is closed by an external tester or by the ECU itself after a tester inactivity is
observed the diagnostic session has to fall back into the default session. If the :term:`UDS` engine
stays in a non-default session at that point of time running routines have to be stopped, active
iocontrols have to be reset to their frozen state and active security levels have to be locked again.
This is achieved by sending a notification from the communication channel instance to its connected
UDS engine that the connection is closed or the external was disconnected. The notification is done with
a callback function provided by the UDS engine when the connection is established by calling the method
connect() at the communication channels interface.

.. code-block:: c++

   void ConcreteCommChannel::onTesterDisconnected ( ... )
   {
      // deliver the notification via a callback function registered by the UDS engine
      if ( m_cbNotification )
      {
         ...
         (void) m_cbNotification(udd::udd_IDriver::eNotification::CLIENT_DISCONNECTED);
         ...
      }
   }


P2 Timeout and TesterPresent Handling
-------------------------------------

Currently one concrete communication channel for the :term:`DoIP` transport protocol (ISO 13400) exists which is
used in newer projects based on the new µCore based architecture.

In former projects the transport layer was part of the classic AUTOSAR stack on the µC. The diagnostic
communication was performed via Car Area Network (:term:`CAN`) using the ISO-TP layer and P2 timeout and tester
present handling was done in :term:`DCM` within the classic AUTOSAR stack. For this reason there was no need for
the :term:`UDS` engine running on the µP to handle time critical P2 timeouts or tester present services.

With the support of :term:`DoIP` the µC was no longer involved in the diagnostic communication. As both
variants needed to be supported the P2 timeout and tester present handling in case of :term:`DoIP` was
implemented within the :term:`DoIP` communication channel.


Technical Debt
--------------

1. P2 timeout and tester present handling logically belongs to the :term:`UDS` engine. If the handling is done within a communication channel it means that this code has to be added (and therefore is duplicated) in other custom communication channel implementations as well.
