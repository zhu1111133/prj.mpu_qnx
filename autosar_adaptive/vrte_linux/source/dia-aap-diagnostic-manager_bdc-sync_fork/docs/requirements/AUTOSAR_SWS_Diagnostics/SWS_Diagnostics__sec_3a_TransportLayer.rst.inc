UDS Transport Layer
===================

Since there exist standardized as well as OEM specific `UDS`_ Transport Layers, the `DM`_ supports a standardized C++
API (called *Transport Protocol API*\ ), where different kinds of `UDS`_ Transport Layers can be connected. Currently
the Adaptive Platform only provides a detailed description of Ethernet-based network technologies, which mandates
support of `DoIP`_ `DOC_ISO_2d_13400`_. It is very likely, that upcoming releases of the `DM`_ will also detail CAN,
CAN-FD, FR, ... networks. The *Transport Protocol API* allows for extensions of `DM`_ towards not-yet-detailed and
proprietary `UDS`_ Transport Protocols.

.. sw_req:: Indication of UDS message reception
   :id: SWS_DM_00342
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   *UDS Transport Protocol* implementation shall call
   `SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_ on its
   `ara::diag::uds_transport::UdsTransportProtocolMgr`_ reference ((see [:need:`SWS_DM_00330`])), as soon as it has at
   least the following information of an incoming `UDS`_ request available:
   
   - UDS `source address`_ of the request.
   - UDS `target address`_ of the request.
   - Type of the UDS target address (physical or functional)
   - Size of the entire UDS message starting from SID
   - If the `UDS`_ payload is larger than 1 byte, at least two bytes are received and shall be forwarded in the parameter
     :ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.payloadInfo<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.payloadInfo>`
     

   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00342
      
      Verify if
      1) ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage() is called as soon as the information of source / target address, type of the target address and size of the entire UDS message is available
   
The `UDS`_ Transport Protocol (TP) implementation can optionally provide the so far received `UDS`_ message content in
:ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.payloadInfo<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.payloadInfo>`.
It is up to the TP implementation to decide how much of the so far received data is provided. It is recommended to
provide at least the first two bytes of the received message. The `DM`_ is then able to detect a functional received
tester present (UDS bypass logic) and accept this message, even the `DM`_ is currently processing a physical request.
If the TP does not provide any data in
:ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.payloadInfo<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.payloadInfo>`,
the `DM`_ will not be able to detect the functional TP and will reject the message reception in
`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_ (see also [:need:`SWS_DM_00386`]).
This might or might not result to failures on the TP. E.g. `DoIP`_ provides 'Not Acknowledge' (NACK) codes in that
case, while CAN (Controller Area Network) does not have any TP failures.


Support of proprietary UDS Transport Layer
------------------------------------------

The UDS Transport Protocol API is formally described in section `C++ UDS Transportlayer API Interfaces`_. This section
describes the required interaction of the components using this API. Each (proprietary) *UDS Transport Protocol*
implementation subclasses the abstract class `ara::diag::uds_transport::UdsTransportProtocolHandler`_, which shall be
provided by `DM`_ according to [:need:`SWS_DM_00315`].


Initialization, Starting and Stopping of a proprietary UDS TransportLayer
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Lifecycle management of an UDS Transport Protocol implementation
   :id: SWS_DM_00329
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The lifecycle of an *UDS Transport Protocol* implementation shall be managed by the `DM`_ in the following order:
   
   - Creation of the *UDS Transport Protocol* implementation by calling its constructor
     `SWS_DM_09015.ara::diag::uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler`_.
   - Initializing of the *UDS Transport Protocol* implementation by calling
     `SWS_DM_00319.ara::diag::uds_transport::UdsTransportProtocolHandler::Initialize`_.
   - Starting of the *UDS Transport Protocol* implementation by calling
     `SWS_DM_00322.ara::diag::uds_transport::UdsTransportProtocolHandler::Start`_.
   - Stopping of the *UDS Transport Protocol* implementation by calling
     `SWS_DM_00323.ara::diag::uds_transport::UdsTransportProtocolHandler::Stop`_.

   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00329
      
      Verify if
      1) the lifecycle management of the UDS TP is handled properly
   
.. sw_req:: Construction of an UDS Transport Protocol implementation
   :id: SWS_DM_00330
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The `DM`_ shall call the specific constructor of the *UDS Transport Protocol* implementation, where the argument
   :ref:`SWS_DM_09015.ara::diag::uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler.handlerId<ARCppParam_SWS_DM_09015.ara::diag::uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler.handlerId>`
   is unique among all by `DM`_ instantiated *UDS Transport Protocol* implementations and the argument
   :ref:`SWS_DM_09015.ara::diag::uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler.transportProtocolMgr<ARCppParam_SWS_DM_09015.ara::diag::uds_transport::UdsTransportProtocolHandler::UdsTransportProtocolHandler.transportProtocolMgr>`
   is set to the reference of the instance of `ara::diag::uds_transport::UdsTransportProtocolMgr`_ provided by `DM`_.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00330
      
      Verify if
      1) the construction of the UDS TP is handled properly
   
.. sw_req:: Initialization of an UDS Transport Protocol implementation
   :id: SWS_DM_00331
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The `DM`_ shall call the `SWS_DM_00319.ara::diag::uds_transport::UdsTransportProtocolHandler::Initialize`_ method of
   the *UDS Transport Protocol* implementation during startup/initialization phase, before reporting
   *ApplicationState.kRunning* to the execution management.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00331
      
      Verify if
      1) the initialization of the UDS TP is handled properly
   
.. sw_req:: Starting of an UDS Transport Protocol implementation
   :id: SWS_DM_00332
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The `DM`_ shall call the `SWS_DM_00322.ara::diag::uds_transport::UdsTransportProtocolHandler::Start`_ method of the
   *UDS Transport Protocol* implementation during startup/initialization phase, before reporting
   *ApplicationState.kRunning* to the execution management and after call to
   `SWS_DM_00319.ara::diag::uds_transport::UdsTransportProtocolHandler::Initialize`_ has returned.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00332
      
      Verify if
      1) the starting of the UDS TP is handled properly
   
.. sw_req:: Stopping of an UDS Transport Protocol implementation
   :id: SWS_DM_00333
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The `DM`_ shall call the `SWS_DM_00323.ara::diag::uds_transport::UdsTransportProtocolHandler::Stop`_ method of each
   *UDS Transport Protocol* implementation it has started, if it is switching to state *ApplicationState.kTerminating*.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00333
      
      Verify if
      1) the stopping of the UDS TP is handled properly
   
.. sw_req:: Waiting for Stop confirmation
   :id: SWS_DM_00340
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   After having called `SWS_DM_00323.ara::diag::uds_transport::UdsTransportProtocolHandler::Stop`_ method of any *UDS
   Transport Protocol* implementation, it shall wait for the corresponding
   `SWS_DM_00314.ara::diag::uds_transport::UdsTransportProtocolMgr::HandlerStopped`_ callback with the related
   :ref:`SWS_DM_00314.ara::diag::uds_transport::UdsTransportProtocolMgr::HandlerStopped.handlerId<ARCppParam_SWS_DM_00314.ara::diag::uds_transport::UdsTransportProtocolMgr::HandlerStopped.handlerId>`,
   before it finally terminates the process.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00340
      
      Verify if
      1) there is a waiting for the HandlerStopped callback, after the Stop method is called
   

UDS message reception on a proprietary UDS TransportLayer
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Channel identification in Indication
   :id: SWS_DM_00347
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   *UDS Transport Protocol* implementation shall determine a distinct identifier to identify the network specific channel
   over which the UDS request has been received, which can be later used to deliver the UDS response to the source of the
   UDS request.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00347
      
      Verify if
      1) a channel identifier is given in the indication call
   
Note: A diagnostic client has basically two address parts which together serve for its unique identification:

- The UDS `source address`_ (\ `SA`_\ ) in the clients/testers request which represent a technology/transport layer
  independent part.
- The technology/transport layer specific/dependent network endpoint source address, from which the request from the
  client originates. In Ethernet-based networks this typically is an IP-address/port number pair, while in CAN networks
  it is the CAN identifier of the CAN-TP message used by the client. In UDS on CAN (ISO ISO-15765-2\
  `DOC_ISO_2d_15765_2d_2`_\ ) contrary to `DoIP`_, the SA is not explicitly transmitted, but directly deduced from the
  CAN identifier of the CAN-TP message. That means on CAN we do not have two separate address parts, only the network
  endpoint source address part is used for identification.

The side effect of this is that from the viewpoint of Diagnostic Server, which supports parallel Diagnostic Clients, it
is a perfectly valid scenario that two Diagnostic Clients with the same UDS `SA`_ can be active in parallel if they
originate from different/distinguishable network endpoints.

.. sw_req:: Acceptance of UDS message reception
   :id: SWS_DM_00385
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the `DM`_ is able to process the indicated request,
   `SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_ shall return a *std::pair* with
   `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult`_ set to
   `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOk`_ and a
   `ara::diag::uds_transport::UdsMessagePtr`_, which owns a valid `ara::diag::uds_transport::UdsMessage`_ object, with a
   capacity of so many bytes, the `DM`_ wants to process of the indicated request. The minimum size of the
   `ara::diag::uds_transport::UdsMessage`_ object shall be one byte.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00385
      
      Verify if
      1) in case of acceptance of the message reception by the DM an OK is returned and also the Rx Buffer object is provided
   
Note: For details about *std::pair* see [:need:`SWS_DM_00309`].

.. sw_req:: Properties of returned UdsMessage
   :id: SWS_DM_00392
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the `DM`_ accepted the UDS message reception, the returned `ara::diag::uds_transport::UdsMessage`_ owned by
   `ara::diag::uds_transport::UdsMessagePtr`_ shall return a `ara::diag::uds_transport::ByteVector`_ from
   `SWS_DM_00300.ara::diag::uds_transport::UdsMessage::GetPayload`_, which shall be empty (i.e. *empty()* returns true,
   *size()* returns 0).
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00392
      
      Verify if
      1) in case of acceptance of the message reception by the DM the provided Rx Buffer object is empty
   
Note: In the normal case, where *DM* accepts the complete UDS request for processing, it will provide a *std::pair*
with `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult`_ set to
`ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOk`_ and a
`ara::diag::uds_transport::UdsMessagePtr`_, which owns a valid `ara::diag::uds_transport::UdsMessage`_ object, with the
capacity equal (or greater) to parameter
:ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.size<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.size>`
indicated by the *UDS Transport Protocol* implementation. There are use cases (typically for negative responses), where
the `DM`_ does NOT need the entire UDS request message data to generate the UDS response and therefore might return a
`ara::diag::uds_transport::UdsMessagePtr`_, which owns a valid `ara::diag::uds_transport::UdsMessage`_ object, with a
capacity smaller than the indicated parameter
:ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.size<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.size>`.
E.g. this is useful e.g. in the case, where `DM`_ is busy and wants to ignore/reject a second parallel request. For
declining a second request WITH sending a negative response according to [:need:`SWS_DM_00049`], the DM would return an
`ara::diag::uds_transport::UdsMessagePtr`_ with only enough capacity to be able to construct a valid negative response.

.. sw_req:: Ignoring UDS message reception because DM is busy
   :id: SWS_DM_00386
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the `Transport Protocol Manager`_ is calling
   `SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_ and the `DM`_ is busy due to the
   active processing of a service from the same Tester Present conversation and the Tester Present request is not a
   functional request with the optional provided
   :ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.payloadInfo<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.payloadInfo>`
   '0x3E 0x80', the `DM`_ shall return a *std::pair* with
   `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult`_ set to
   `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOccupied`_ and a
   `ara::diag::uds_transport::UdsMessagePtr`_ equal to ``nullptr`` .
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00386
      
      Verify if
      1) in case the DM is busy an IndicationOccupied is returned and the Rx Buffer object is set to NullPtr
   
Functional *TesterPresents* (compare [:need:`SWS_DM_00126`]) with *suppressPosRspMsgIndicationBit* = TRUE are
exceptional requests in `UDS`_ and valid at any point in time. Therefore the `DM`_ allows to check for functional
received *TesterPresent* request in the
`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_. For handling of the functional
*TesterPresent*, see chapter `Service 0x3E -- TesterPresent`_.

Note: For details about *std::pair* see [:need:`SWS_DM_00309`].

Note: For declining/ignoring a second request without sending a negative response according to [:need:`SWS_DM_00290`],
the `DM`_ would choose this behavior.

.. sw_req:: Ignoring UDS message reception because DM has no (memory) ressources
   :id: SWS_DM_00387
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the `DM`_ is not able to process the indicated UDS request, because it has not enough (memory) resources to hold the
   indicated UDS request, it shall return a *std::pair* with
   `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult`_ set to
   `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOverflow`_ and a
   `ara::diag::uds_transport::UdsMessagePtr`_ equal to *UdsMessagePtr(nullptr)*.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00387
      
      Verify if
      1) in case the DM has no memory ressources an IndicationOverflow is returned and the Rx Buffer object is set to NullPtr
   
Note: For details about *std::pair* see [:need:`SWS_DM_00309`].

Note: There might exist *UDS Transport Protocol* implementations, which make NO distinction between
[:need:`SWS_DM_00386`] and [:need:`SWS_DM_00387`]. I.e. regardless, whether the `DM`_ returns a
`ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOverflow`_ or
`ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOccupied`_, the behavior on transport
layer level is the same. But, for instance, a CanTP *UDS Transport Protocol* implementation, would explicitly react on
a `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOverflow`_ with sending a *FC.OFLW*
on CanTP level to the UDS request sender.

.. sw_req:: Ignoring UDS message reception because of unknown target address
   :id: SWS_DM_00487
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the `DM`_ is not able to process the indicated UDS request, because the indicated target address is unknown to
   `DM`_, it shall return a *std::pair* with `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult`_ set to
   `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationUnknownTargetAddress`_ and a
   `ara::diag::uds_transport::UdsMessagePtr`_ equal to *UdsMessagePtr(nullptr)*.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00487
      
      Verify if
      1) in case the UDS message reception is on an unknown target address an IndicationUnknownTargetAddress is returned and the Rx Buffer object is set to NullPtr
   
Note: For details about *std::pair* see [:need:`SWS_DM_00309`].

.. sw_req:: Filling provided UdsMessage
   :id: SWS_DM_00388
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the `DM`_ returned `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOk`_ from the
   `SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_, the *UDS Transport Protocol*
   implementation shall fill the `ara::diag::uds_transport::UdsMessage`_ owned by
   `ara::diag::uds_transport::UdsMessagePtr`_ from the received `UDS`_ request starting from `SID`_ up to either
   `ara::diag::uds_transport::UdsMessage`_ full capacity or up to the entire received `UDS`_ request message, whatever
   happens first.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00388
      
      Verify if
      1) in case the DM has returned an IndicationResult OK, the TP fills the UDS message object with the content of the received UDS request
   
.. sw_req:: Forwarding of UDS message
   :id: SWS_DM_00345
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the *UDS Transport Protocol* implementation has filled the payload of the returned
   `ara::diag::uds_transport::UdsMessagePtr`_, it shall call
   `SWS_DM_00311.ara::diag::uds_transport::UdsTransportProtocolMgr::HandleMessage`_ on its
   `ara::diag::uds_transport::UdsTransportProtocolMgr`_ reference ((see [:need:`SWS_DM_00330`]) with the returned
   `ara::diag::uds_transport::UdsMessagePtr`_ as argument.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00345
      
      Verify if
      1) when the TP has filled the UDS message object, the API HandleMessage() is called
   
.. sw_req:: Skipping Forwarding of UDS message
   :id: SWS_DM_00389
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the `DM`_ returned a `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult`_ NOT equal to
   `ara::diag::uds_transport::UdsTransportProtocolMgr::IndicationResult.kIndicationOk`_ from the
   `SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_, the *UDS Transport Protocol*
   implementation shall NOT call `SWS_DM_00311.ara::diag::uds_transport::UdsTransportProtocolMgr::HandleMessage`_.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00389
      
      Verify if
      1) in case the DM not accepted the Indication, the API HandleMessage() is not called
   
.. sw_req:: Aborting of UDS message
   :id: SWS_DM_00346
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If the *UDS Transport Protocol* implementation has already called
   `SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_ (see [:need:`SWS_DM_00342`]), but is
   not willing to call `SWS_DM_00311.ara::diag::uds_transport::UdsTransportProtocolMgr::HandleMessage`_ (maybe due to
   errors receiving the entire/remaining UDS request), it shall notify `DM`_ by calling
   `SWS_DM_00310.ara::diag::uds_transport::UdsTransportProtocolMgr::NotifyMessageFailure`_ on its
   `ara::diag::uds_transport::UdsTransportProtocolMgr`_ reference ((see [:need:`SWS_DM_00330`]) with the returned
   `ara::diag::uds_transport::UdsMessagePtr`_ as argument.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00346
      
      Verify if
      1) in case of errors receiving the entire / remaining UDS request, the TP is calling NotifyMessageFailure() after IndicateMessage() was given
   

UDS message transmission on a proprietary UDS TransportLayer
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: Transmission of UDS response message
   :id: SWS_DM_00348
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   `DM`_ shall send a diagnostic response UDS message to the same *UDS Transport Protocol* implementation, where it has
   received the UDS request message (see [:need:`SWS_DM_00345`]) by calling the
   `SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit`_ method of the *UDS Transport Protocol*
   implementation.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00348
      
      Verify if
      1) the DM sends the diagnostic response on the same TP implementation, where the request was received
   
.. sw_req:: Reuse channel identifier of Indication
   :id: SWS_DM_00349
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   `DM`_ shall set the argument
   :ref:`SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit.channelId<ARCppParam_SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit.channelId>`
   in the `SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit`_ call to the same value as in the
   Indication of the corresponding UDS request message (see [:need:`SWS_DM_00347`]).
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00349
      
      Verify if
      1) the DM uses the same channel identifier for the transmit as received in the indication() of the request
   
.. sw_req:: Confirmation of UDS message transmission
   :id: SWS_DM_00350
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   When the *UDS Transport Protocol* implementation has a final feedback of the network layer, whether the UDS message
   triggered for transmission (see [:need:`SWS_DM_00348`]) could be sent on the network or not, it shall notify `DM`_ by
   calling `SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation`_ ((see
   [:need:`SWS_DM_00330`]) setting the
   :ref:`SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation.message<ARCppParam_SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation.message>`
   argument to the
   :ref:`SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit.message<ARCppParam_SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit.message>`
   parameter of the `SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit`_ call
   ([:need:`SWS_DM_00348`]).
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00350
      
      Verify if
      1) the transmit confirmation is given in case of UDS message transmission
   
.. sw_req:: Confirmation Result
   :id: SWS_DM_00351
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   When the the network layer was able to send the UDS response message to the network, the
   :ref:`SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation.result<ARCppParam_SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation.result>`
   argument in the `SWS_DM_00312.ara::diag::uds_transport::UdsTransportProtocolMgr::TransmitConfirmation`_ shall be set to
   `ara::diag::uds_transport::UdsTransportProtocolMgr::TransmissionResult.kTransmitOk`_, otherwise to
   `ara::diag::uds_transport::UdsTransportProtocolMgr::TransmissionResult.kTransmitFailed`_.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00351
      
      Verify if
      1) in case the transmission was possible, the TP sets the Transmit confirmation result to OK, otherwise to Failed
   

Channel Notifications
^^^^^^^^^^^^^^^^^^^^^

Each incoming UDS request message is assigned an exact *UDS Transport Protocol* implementation specific *Channel*. With
the normal request/reply paradigm in diagnostics, the UDS response message is sent out at the same *Channel*, from
which the UDS request has been received. Therefore the *Channel* identifier is given to the `DM`_ in
`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage`_ in the form of parameter
:ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.globalChannelId<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.globalChannelId>`.
The `Channel`_ part from this parameter is then used in the corresponding response in
`SWS_DM_00327.ara::diag::uds_transport::UdsTransportProtocolHandler::Transmit`_.

There are use cases, where a diagnostic request might be answered deferred after the restart of the `DM`_. The UDS
service for ECU reset is a candidate for such a requirement. The upcoming requirements shall cover this use case.

.. sw_req:: Requesting Notification of a channel reestablishment
   :id: SWS_DM_00356
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The `DM`_ shall call the `SWS_DM_00326.ara::diag::uds_transport::UdsTransportProtocolHandler::NotifyReestablishment`_
   method of a *UDS Transport Protocol* implementation, with the parameter
   :ref:`SWS_DM_00326.ara::diag::uds_transport::UdsTransportProtocolHandler::NotifyReestablishment.channelId<ARCppParam_SWS_DM_00326.ara::diag::uds_transport::UdsTransportProtocolHandler::NotifyReestablishment.channelId>`
   set to the identifier of the `Channel`_, where it needs a re-establishment notification.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00356
      
      Verify if
      1) NotifyReestablishment() is called in case of re-establishment (e.g. after ECU reset)
   
.. sw_req:: Validity/lifetime of a Notification Request
   :id: SWS_DM_00357
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   A notification request registered at a *UDS Transport Protocol* implementation according to [:need:`SWS_DM_00356`] is
   valid only for the next call to `SWS_DM_00322.ara::diag::uds_transport::UdsTransportProtocolHandler::Start`_ until the
   following call to `SWS_DM_00323.ara::diag::uds_transport::UdsTransportProtocolHandler::Stop`_ of this *UDS Transport
   Protocol* implementation.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00357
      
      Verify if
      1) the notification request is only after the Start() and before the Stop()
   
.. sw_req:: Notification of a channel reestablishment
   :id: SWS_DM_00358
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   *UDS Transport Protocol* implementation shall call
   `SWS_DM_00313.ara::diag::uds_transport::UdsTransportProtocolMgr::ChannelReestablished`_ on its
   *UdsTransportProtocolMgr* reference ((see [:need:`SWS_DM_00330`]) setting the
   :ref:`SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.globalChannelId<ARCppParam_SWS_DM_00309.ara::diag::uds_transport::UdsTransportProtocolMgr::IndicateMessage.globalChannelId>`
   argument to the tuple consisting of its own *handlerIdent* and the *ChannelID* it has received in
   *NotifyReestablishment* (see [:need:`SWS_DM_00356`]) once, in case it detects, that the underlying network `Channel`_
   represented by *ChannelID* is getting available again.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00358
      
      Verify if
      1) the notification of channel reestablishment is handled properly
   
.. sw_req:: Persistent Storage of Notification Request
   :id: SWS_DM_00359
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   *UDS Transport Protocol* implementation shall store the notification request (see [:need:`SWS_DM_00356`]) persistently,
   to be able to fulfill the notification even after a `DM`_ restart.
   
   (`RS_Diag_04168`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00359
      
      Verify if
      1) the notification request is stored persistently
   

.. _sec_3a_DoIP:

DoIP
----

.. sw_req:: DoIP Support
   :id: SWS_DM_00005
   :status: rejected
   :reject_reason: replaced with ISO 13400-2 requirements
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall implement/provide a UDS Transport Layer implementation on Ethernet compliant with ISO-13400\
   `DOC_ISO_2d_13400`_, also called `DoIP`_.
   
   (`SRS_Eth_00083`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00005
      
      not relevant as rejected
   
.. sw_req:: DoIP Version
   :id: SWS_DM_00475
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_doip, SC_dia_vrte_dmconfig
   
   The `DM`_ shall support the following version of the `DoIP`_ ISO 13400-2 specification: 2020.
   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00475
      
      Verify if
      1) DM supports the following version of the DoIP ISO 13400-2 specification: 2019.

      2) that Communication channel can be established and able to connect to the port 13400
   
Note: According to the ISO 13400-2\ `DOC_ISO_2d_13400_2d_2`_ specification, the DoIP entity shall support protocol
version = 0xFF in the vehicle identification request message.

.. sw_req:: Supported DoIP message types
   :id: SWS_DM_00449
   :status: rejected
   :reject_reason: replaced with ISO 13400-2 requirements
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ shall support the DoIP message types listed in Table `table_3a_supportedDoIpMessageTypes`_.
   
   (`SRS_Eth_00026`_, `SRS_Eth_00080`_, `SRS_Eth_00082`_, `SRS_Eth_00083`_, `SRS_Eth_00084`_, `SRS_Eth_00027`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00449
      
      not relevant as rejected
   

.. _table_3a_supportedDoIpMessageTypes:
   
   +------------------------+----------------------------------------------------------------------+
   | **Payload type value** | **Payload type Name**                                                |
   +========================+======================================================================+
   | 0x0000                 | Generic DoIP header negative acknowledge                             |
   +------------------------+----------------------------------------------------------------------+
   | 0x0001                 | Vehicle identification                                               |
   +------------------------+----------------------------------------------------------------------+
   | 0x0002                 | Vehicle identification request message with EID                      |
   +------------------------+----------------------------------------------------------------------+
   | 0x0003                 | Vehicle identification request message with VIN                      |
   +------------------------+----------------------------------------------------------------------+
   | 0x0004                 | Vehicle announcement message/vehicle identification response message |
   +------------------------+----------------------------------------------------------------------+
   | 0x0005                 | Routing activation request                                           |
   +------------------------+----------------------------------------------------------------------+
   | 0x0006                 | Routing activation response                                          |
   +------------------------+----------------------------------------------------------------------+
   | 0x0007                 | Alive check request                                                  |
   +------------------------+----------------------------------------------------------------------+
   | 0x0008                 | Alive check response                                                 |
   +------------------------+----------------------------------------------------------------------+
   | 0x4001                 | DoIP entity status request                                           |
   +------------------------+----------------------------------------------------------------------+
   | 0x4002                 | DoIP entity status response                                          |
   +------------------------+----------------------------------------------------------------------+
   | 0x4003                 | Diagnostic power mode information request                            |
   +------------------------+----------------------------------------------------------------------+
   | 0x4004                 | Diagnostic power mode information response                           |
   +------------------------+----------------------------------------------------------------------+
   | 0x8001                 | Diagnostic message                                                   |
   +------------------------+----------------------------------------------------------------------+
   | 0x8002                 | Diagnostic message positive acknowledgement                          |
   +------------------------+----------------------------------------------------------------------+
   | 0x8003                 | Diagnostic message negative acknowledgement                          |
   +------------------------+----------------------------------------------------------------------+

.. sw_req:: Providing the VIN in DoIP protocol messages
   :id: SWS_DM_00855
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrte_dmconfig

   `DM`_ shall retrieve the `VIN`_ required in some DoIP messages by reading the data from the DID with
   :ref:`DiagnosticDataIdentifier<ARMetaClass_DiagnosticDataIdentifier>`.\ `DiagnosticDataIdentifier.representsVin`_ set
   to TRUE.
   
   (`SRS_Eth_00026`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00855
      
      Verify if
      1) DM reads the VIN properly from the application for operation of DoIP protocol
   
.. sw_req:: Providing the PowerMode in DoIP protocol messages
   :id: SWS_DM_00814
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   If the `DM`_ needs to know the `PowerMode`_ to be able to react or answer on any DoIP message, it shall obtain it by
   calling the method `SWS_DM_00734.ara::diag::DoIPPowerMode::GetDoIPPowerMode`_.
   
   (`SRS_Eth_00026`_, `SRS_Eth_00080`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00814
      
      Verify if
      1) the DM obtains the PowerMode properly from the according port interface
   
.. sw_req:: Providing the GID in DoIP protocol messages
   :id: SWS_DM_00813
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
 
   If the `DM`_ needs to know the `GID`_ and the status of the `GID`_ to be able to react or answer on any DoIP message,
   it shall obtain it by calling the method `SWS_DM_00724.ara::diag::DoIPGroupIdentification::GetGidStatus`_.
   
   (`SRS_Eth_00026`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00813
      
      Verify if
      1) the DM obtains the GID properly from the according port interface
   
.. sw_req:: When to send Vehicle announcement messages on interfaces without activation line control
   :id: SWS_DM_00815
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ gets notified, when to send out vehicle announcement messages on a network interface without activation line
   control (\ `DoIpNetworkConfiguration.isActivationLineDependent`_ == FALSE) by a call to method
   `SWS_DM_00822.ara::diag::DoIPTriggerVehicleAnnouncement::TriggerVehicleAnnouncement`_, which `DM`_ has to provide. The
   method call contains the network interface identified via `DoIpNetworkConfiguration.networkInterfaceId`_ on which the
   announcement shall be sent.
   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00815
      
      Verify if
      1) the DM gets notified when to send out the vehicle announcement messages in case the network interface is without activation line control
   
.. sw_req:: Notification of activation line status change on activation line controlled network interfaces
   :id: SWS_DM_00816
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   The `DM`_ gets notified, when the activation line status changes for activation line controlled network interfaces (\
   `DoIpNetworkConfiguration.isActivationLineDependent`_ == TRUE) via software components providing an instance of
   :ref:`DiagnosticDoIPActivationLineInterface<ARMetaClass_DiagnosticDoIPActivationLineInterface>`. The `DM`_ shall
   identify for which network interface an instance of
   :ref:`DiagnosticDoIPActivationLineInterface<ARMetaClass_DiagnosticDoIPActivationLineInterface>` is providing the
   activation line status via call to method `SWS_DM_00833.ara::diag::DoIPActivationLine::GetNetworkInterfaceId`_.
   Whenever the status of the activation line of the related network interface changes, the application calls
   `SWS_DM_00834.ara::diag::DoIPActivationLine::UpdateActivationLineState`_.
   
   (`RS_Diag_04242`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00816
      
      Verify if
      1) the DM gets notified on activation line status change in case the network interface is with activation line control
   
The `DM`_ needs to instantiate a singleton of `ara::diag::DoIPTriggerVehicleAnnouncement`_ only. The
`SWS_DM_00822.ara::diag::DoIPTriggerVehicleAnnouncement::TriggerVehicleAnnouncement`_ method gets the according
:ref:`SWS_DM_00822.ara::diag::DoIPTriggerVehicleAnnouncement::TriggerVehicleAnnouncement.networkInterfaceId<ARCppParam_SWS_DM_00822.ara::diag::DoIPTriggerVehicleAnnouncement::TriggerVehicleAnnouncement.networkInterfaceId>`
passed, to which the `DoIP`_ Vehicle Announcement Message (see [:need:`SWS_DM_00449`]) shall be sent. Different `AA`_
monitoring the `DoIP`_ Activation Line will inform the `DM`_ about an Activation Line toggle on its monitoring
`DoIpNetworkConfiguration.networkInterfaceId`_.

.. _`Example Sequence Diagram for Activation Line and Vehicle Announcement API use case`:

.. figure:: img/activation_line_vehicle_announcement_sequence.png
   
   Example Sequence Diagram for Activation Line and Vehicle Announcement API use case
   

Dispatching of UDS Requests
---------------------------

The `Transport Protocol Manager`_ has to dispatch the UDS-messages between the `Transport Protocol Handler`_ and the
`Diagnostic Server instance`_. To do this the `Transport Protocol Manager`_ uses the following information as provided
by the `Transport Protocol Handler`_ indication function on received UDS requests:

- Target Address
- Target Address Type (phys / func)

In transmit direction the `Transport Protocol Manager`_ provides the UDS message from the Diagnostic Server and calls
the Transmit method from the `Transport Protocol Handler`_.

.. sw_req:: Dispatching physical Request
   :id: SWS_DM_00390
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_doip
   
   `DM`_ shall dispatch each UDS physical request to the `Diagnostic Server instance`_ responsible for the
   :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>` with SoftwareCluster.diagnosticAddress matching the TargetAddress
   of the received UDS request and `SoftwareClusterDiagnosticAddress.addressSemantics`_ set to
   `SoftwareClusterDiagnosticAddressSemanticsEnum.physicalAddress`_.
   
   (`RS_Diag_04216`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00390
      
      Verify that

      Each UDS physical request is dispatched by DM to all Diagnostic server instances of those SoftwareClusters with SoftwareCluster.diagnosticAddress as same as TargetAddress of the received UDS request with SoftwareClusterDiagnosticAddress.addressSemantics set as SoftwareClusterDiagnosticAddressSemanticsEnum.physicalAddress
   
.. sw_req:: Dispatching functional Request
   :id: SWS_DM_00391
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_doip
   
   `DM`_ shall dispatch each UDS functional request to all `Diagnostic Server instance`_ responsible for those
   :ref:`SoftwareCluster<ARMetaClass_SoftwareCluster>`\ s with a SoftwareCluster.diagnosticAddress matching the
   TargetAddress of the received UDS request and `SoftwareClusterDiagnosticAddress.addressSemantics`_ set to
   `SoftwareClusterDiagnosticAddressSemanticsEnum.functionalAddress`_.
   
   (`RS_Diag_04216`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_DM_00391
      
      Verify that

      Each UDS functional request is dispatched by DM to all Diagnostic server instances of those SoftwareClusters with SoftwareCluster.diagnosticAddress as same as TargetAddress of the received UDS request with SoftwareClusterDiagnosticAddress.addressSemantics set as SoftwareClusterDiagnosticAddressSemanticsEnum.functionalAddress
   
