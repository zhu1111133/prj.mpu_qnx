.. _chap_3a_Raw_Data_String__616855be:

Raw Data Streaming
==================


Raw Data Streaming Interface
----------------------------

In some cases it is necessary for the application software to be able to process raw binary data streams sent over a communication channel. In a raw binary data stream the data is not typed, and is handled as a continuing sequence of bytes. So serialization of the data is not necessary. This section specifies an interface as part of *ara::com* to support processing of raw binary data streams, as an alternative to SOME/IP.

The interface is statically defined and independent of the underlying network protocol. However, currently the modeling for the Raw Data Streaming Interface only supports TCP/IP sockets as transport layer. Both unicast and multicast socket connections shall be supported. The sockets can use both TCP or UDP as transport protocol. TCP is the natural choice for RawDataStreams since it is a reliable stream oriented protocol. However, UDP shall also be supported when an unreliable connection is acceptable for the application.

The operations of the interface are synchronous. The default behavior is blocking, but a timeout handling shall be implemented to return the call with an error if the operation takes too long. The timeout values are applied as parameters to each operation. See the description for each operation below on how the timeout handling is applied.

The integration of the Raw Data Streaming Interface and Adaptive Applications is done in the deployment phase, by specifying various attributes and parameters for the socket connections that shall be used for the Raw Data Stream, using :ref:`RawDataStreamMapping<ARMetaClass_RawDataStreamMapping>` and :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`. The model and the parameters are described in *TPS_ManifestSpecification* `DOC_TPS_2d_ManifestSpecification`_.

Secure communication can be achieved by applying TLS or IPSec protocols in the middleware. Also access control imposed by the IAM can be applied for Raw Data Streams. All security functions are configurable in the deployment and mapping model of Raw Data Streaming Interface, see *TPS_ManifestSpecification* `DOC_TPS_2d_ManifestSpecification`_.

For safety critical applications wanting to use RawDataStreaming, a safety analysis needs to be done by the application developer, to find relevant communication faults for the stream data. If a protection of data exchange algorithm is needed, such as E2E protection, this will not be provided in the RawDataStream interface, but is to be implemented in the application layer that is using the RawDataStream interface. This is because only raw data with no data type information is transferred over the RawDataStream.

An application can use the Raw Data Streaming API both as a client (connecting to a listening Raw Data Streaming service) or server (waiting for incoming connections from clients).

Figure `Raw Data Stream Logical View.`_ shows the logical view of the usage of RawDataStream instances.

.. _`Raw Data Stream Logical View.`:

.. figure:: img/RawDataStreamsClientServer.png
   
   Raw Data Stream Logical View.
   

.. _chap_3a_Limons__448594e6:

Limitations
^^^^^^^^^^^

The current solution does not support any runtime variance in terms of network topology, such as service discovery functionality, which means that the RawDataStreams has to be configured statically on the same ECU as the application. Dynamic configuration and runtime functionality will be added in future releases if needed.

The multicast support is limited to one-to-many, i.e. a server can send data to multiple clients using multicast, but only receive data from one client, using the unicast address. Also multicast shall only be used with UDP. For TCP connections, only 1-to-1 connections are supported, i.e. multiple clients to one server is not supported.


Use cases
^^^^^^^^^

The RawDataStream interface can be used in the following set-ups:

- Client (connect to) to an external non-AUTOSAR sensor providing raw data on a socket connection.
- Server (wait for a connection from) for an external non-AUTOSAR sensor providing raw data on a socket connection.
- Client or Server for another AUTOSAR external RawDataStream instance.

RawDataStream socket connections can be setup for UDP or TCP, Unicast or Multicast. Currently the use cases in fig `The currently supported use cases for Raw Data Streams, and which artifacts in the Deployment model that shall be used to configure the different use cases`_ are supported.

.. _`The currently supported use cases for Raw Data Streams, and which artifacts in the Deployment model that shall be used to configure the different use cases`:

.. figure:: img/RawDataStream_UseCases.png
   
   The currently supported use cases for Raw Data Streams, and which artifacts in the Deployment model that shall be used to configure the different use cases
   

.. _chap_3a_Raw_Data_String__e371e315:

Raw Data Streaming
------------------

_`fscapi_3a_RawDataStreaming` For the Raw Data Stream C++ API reference, see chapter `Raw Data Stream API`_.

.. stake_req:: Defining a RawDataStream
   :id: STK_CM_10476
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   To open a *RawDataStream* connection a *RawDataStream* instance is created. The constructor creates the necessary socket data structures for *RawDataStream* Communication, using the artifacts specified in the mapped :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>` and :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`.
   
   (`RS_CM_00410`_, `RS_CM_00411`_, `RS_CM_00412`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10476
      
      <Verification criteria text>
   
.. stake_req:: Ethernet endpoint configuration
   :id: STK_CM_99004
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Ethernet socket connections are statically configured in the Deployment model as part of the Service Instance Manifest, and used throughout the connected session for the RawDataStreams communication. The following configuration elements can be specified on the Deployment model of each RawDataStreamClient or RawDataStreamServer instance, identified through the InstanceSpecifier provided to the constructor.
   
   RawDataStreamClient endpoint and credentials configuration elements:
   
   - Local Network Endpoint: :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamLocalEndpointConfig.localCommConnector`_
   - Local UdpPort: :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamLocalEndpointConfig.localUdpPort`_
   - Local TcpPort: :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamLocalEndpointConfig.localTcpPort`_
   - Socket Options: :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamMapping.socketOption`_
   - (D)TLS properties: :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamMapping.tlsSecureComProps`_
   - Remote Unicast Credentials: :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamRemoteServerConfig.unicastCredentials`_ (UDP/TCP)
   - Multicast Credentials: :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamRemoteServerConfig.multicastCredentials`_ (UDP only)

   RawDataStreamServer endpoint and credentials configuration elements:
   
   - Local Network Endpoint: :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`.\ `EthernetRawDataStreamLocalEndpointConfig.localCommConnector`_
   - Local UdpPort: :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`.\ `EthernetRawDataStreamLocalEndpointConfig.localUdpPort`_
   - Local TcpPort: :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`.\ `EthernetRawDataStreamLocalEndpointConfig.localTcpPort`_
   - Socket Options: :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`.\ `EthernetRawDataStreamMapping.socketOption`_
   - (D)TLS properties: :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`.\ `EthernetRawDataStreamMapping.tlsSecureComProps`_
   - Remote Unicast Credentials: :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`.\ `EthernetRawDataStreamRemoteClientConfig.unicastUdpCredentials`_ (UDP only)
   - Multicast Credentials: :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`.\ `EthernetRawDataStreamRemoteClientConfig.multicastCredentials`_ (UDP only)

   For the RawDataStreamClients the following shall apply:
   
   - Remote server credentials for unicast communication must always be defined for the client. The Unicast remote server credentials are configured in :ref:`RawDataStreamEthernetTcpUdpCredentials<ARMetaClass_RawDataStreamEthernetTcpUdpCredentials>` aggregated by the :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>` in the role `EthernetRawDataStreamRemoteServerConfig.unicastCredentials`_.
   - A `RawDataStreamEthernetTcpUdpCredentials.tcpPort`_ and `AbstractRawDataStreamEthernetCredentials.udpPort`_ shall not be defined in the same :ref:`RawDataStreamEthernetTcpUdpCredentials<ARMetaClass_RawDataStreamEthernetTcpUdpCredentials>` element.
   - If a TcpPort is defined in the :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamRemoteServerConfig.unicastCredentials`_, these credentials are used for Connect() calls to establish the connection to the server.
   - This unicast connection shall always be used for WriteData() calls to send data to the server (for both UDP and TCP).
   - If Multicast Credentials are defined for the client, the RawDataStream shall bind and join the multicast address and `AbstractRawDataStreamEthernetCredentials.udpPort`_ given in the MulticastCredentials. The MulticastCredentials is configured in :ref:`RawDataStreamEthernetUdpCredentials<ARMetaClass_RawDataStreamEthernetUdpCredentials>` aggregated by the :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`. This multicast socket connection shall be read from when ReadData() is called.
   - If no MulticastCredentials are defined for the client, the Unicast Remote Credentials shall also be used for ReadData() calls.

   For the RawDataStreamServers the following shall apply:
   
   - If Multicast Credentials is defined for the server, a multicast connection shall be created using the Multicast Credentials which are configured in :ref:`RawDataStreamEthernetUdpCredentials<ARMetaClass_RawDataStreamEthernetUdpCredentials>` aggregated by the :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>` in the role `EthernetRawDataStreamRemoteClientConfig.multicastCredentials`_. Then the data is sent on this multicast socket when WriteData() is called.
   - If Remote Unicast Credentials are defined for the server, a unicast socket shall be created using the Unicast Credentials which are configured in :ref:`RawDataStreamEthernetUdpCredentials<ARMetaClass_RawDataStreamEthernetUdpCredentials>` aggregated by the :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>` in the role `EthernetRawDataStreamRemoteClientConfig.unicastUdpCredentials`_. Then the data is sent on this unicast socket when WriteData() is called.
   - The local credentials defined in :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` shall always be used to create a unicast socket and read data from a client when ReadData() is called on the server side. If no local credentials are defined, reading of data from the server cannot be performed, and an error kStreamNotConnected will be returned.
   - If a `EthernetRawDataStreamLocalEndpointConfig.localTcpPort`_ is defined in :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`, the credentials defined in :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` are used to create, bind, and listen to the socket used for TCP communication when the constructor of RawDataStream is called. Then the server accepts incoming connection requests when WaitForConnection() is called.

   (`RS_CM_00410`_, `RS_CM_00411`_, `RS_CM_00412`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99004
      
      <Verification criteria text>
   
.. stake_req:: Socket Options configuration
   :id: STK_CM_90216
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   For both RawDataStreamClients and RawDataStreamServers a list of socket options can be defined in the attribute `EthernetRawDataStreamMapping.socketOption`_ to be applied to the sockets created for unicast or multicast communication. The options shall be specified as a list of strings. The accepted values are platform specific and shall be documented by the vendor.
   
   (`RS_CM_00410`_, `RS_CM_00411`_, `RS_CM_00412`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90216
      
      <Verification criteria text>
   
An example of `EthernetRawDataStreamMapping.socketOption`_ definition is to provide a series of "option", "value" pairs for POSIX socket level options, e.g.: ["SO_KEEPALIVE", "1", SO_RCVBUF","1024"]

.. stake_req:: TLS properties configuration
   :id: STK_CM_90217
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   For both RawDataStreamClients and RawDataStreamServers (D)TLS properties can be defined in the attributes `EthernetRawDataStreamMapping.tlsSecureComProps`_ to configure usage of TLS to create secure UDP and TCP channels for the RawDataStreams according to the Transport Layer Security protocol. See [:need:`STK_CM_90211`]
   
   (`RS_CM_00410`_, `RS_CM_00411`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_90217
      
      <Verification criteria text>
   
Note: Usage of (D)TLS is restricted to 1:1 socket connections (use case 1 and 2 of figure `The currently supported use cases for Raw Data Streams, and which artifacts in the Deployment model that shall be used to configure the different use cases`_\ ).

The functionality of a *RawDataStream* for Client communication is realized in these four operations: Connect, Shutdown, ReadData and WriteData. A *RawDataStream* for Server Communication is realized in these four operations: WaitForConnection, Shutdown, ReadData and WriteData.

.. stake_req:: Connect stream link
   :id: STK_CM_10477
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Each invocation of the Connect operation for a TCP socket connection shall establish a communication link with a remote server that is listening for socket connections, The socket created in the *RawDataStream* instance shall be used for the connection. For UDP socket connections Connect shall do nothing.
   
   (`RS_CM_00410`_, `RS_CM_00411`_, `RS_CM_00412`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10477
      
      <Verification criteria text>
   
.. stake_req:: Wait for incoming connections
   :id: STK_CM_99005
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Each invocation of the WaitForConnection operation shall wait for and accept incoming requests for establishment of a TCP communication link with a connecting remote client. The socket created and prepared in the RawDataStream instance shall be used for the connection. For UDP socket connections WaitForConnection shall do nothing.
   
   (`RS_CM_00411`_, `RS_CM_00412`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99005
      
      <Verification criteria text>
   
.. stake_req:: Shutdown stream link
   :id: STK_CM_10478
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Each invocation of the Shutdown operation shall destroy the communication link for the stream.
   
   (`RS_CM_00410`_, `RS_CM_00411`_, `RS_CM_00412`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10478
      
      <Verification criteria text>
   
.. stake_req:: Read data from stream
   :id: STK_CM_10479
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Each invocation of the ReadData operation shall request to read a number of bytes from the stream. The read data shall be moved to a buffer returned as result from the function, together with the actual number of bytes transferred.
   
   (`RS_CM_00410`_, `RS_CM_00411`_, `RS_CM_00412`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10479
      
      <Verification criteria text>
   
.. stake_req:: Write data to stream
   :id: STK_CM_10480
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Each invocation of the WriteData operation shall request to write a number of bytes to the stream and send it out on the socket connection. The actual number of bytes transferred shall be returned. It shall be possible to apply a timeout value for the operation. The operation shall write the data to the socket or internal buffer, and then return with the number of bytes written. For efficiency, the Write operation does not wait until data is actually sent on the bus, but the TCP data flow handling shall make sure that data is transmitted and received in the correct order. For UDP connections the order cannot be guaranteed.
   
   (`RS_CM_00410`_, `RS_CM_00411`_, `RS_CM_00412`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_10480
      
      <Verification criteria text>
   
.. stake_req:: Timeout handling
   :id: STK_CM_99006
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   For all Connect, WaitForConnection, Read and Write *RawDataStream* operations a timeout value can be specified via a parameter in runtime. If no timeout parameter is given the operation shall block. If a timeout value is specified, and the operation does not finish within the specified time, an error code *RawErrc::kCommunicationTimeout* shall be returned and the technical state of the *RawDataStream* connection shall be restored to the same as before the call was made.
   
   (`RS_CM_00410`_, `RS_CM_00411`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_99006
      
      <Verification criteria text>
   
