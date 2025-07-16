session
#######

The Session component contains common functionalities, which Service Components of PIPC build upon.
It provides implementations for the session layers of Service Providers & Users as well as the definition of a ProviderId.
The ProviderId is a General Purpose UUID used to unmistakenly identify a given Provider.
It consists of 16 Byte Data and 1 Byte context, which serves as a namespace.

A Session Provider can manage sessions with a multitude of Users. Connection requests of the Users are checked for a matching ProviderId 
to make sure that both Service Components are negotiating about the same service. Upon successful connection
the User is assigned a Session Id, which it includes in subsequent messages to authenticate itself.


Message Protocol
****************

The following messages are available in the session layer.

.. list-table:: User Messages
   :header-rows: 1

   * - Name
     - Context
     - Contents
   * - ConnectionRequest
     - Request the Provider to establish a session
     - The Provider's ID
   * - DisconnectNotification
     - Inform the Provider that the User has disconnected
     - N/A

.. list-table:: Provider Messages
   :header-rows: 1

   * - Name
     - Context
     - Contents
   * - ConnectionAcknowledge
     - Confirmation of a ConnectionRequest
     - The User's SessionId
   * - ConnectionDeny
     - Decline of a ConnectionRequest
     - N/A


Classes
*******

.. uml:: SessionClasses.puml


Sequence Diagrams
*****************

State diagrams of the Provider & User Classes:

.. list-table:: 

    * - .. uml:: ProviderStates.puml
      - .. uml:: UserStates.puml


The next diagram shows an example of a typical connection sequence, including IAM.
The session layer provides an IAM hook on the Provider side, the User's
UID can be identified through the PIMP socket it's sending its connection request through.

.. uml:: SecureConnections.puml


Note that for full IAM coverage, even in a dynamic setup with Service Discovery doing IAM for the Discovery part such a check is required.
IAM at Service Discovery would effectively deny users from getting address information of providers they don't have access permissions for.
However, users can still try to connect to providers by trial and error, without asking the daemon for permission.
If the provider uses zero-copy messaging, they wouldn't get access to the related segment, but they could still connect to the provider. If the provider
doesn't use zero-copy messaging, the users would be able to fully bypass IAM.

More information about IAM is available in :doc:`../../architecture/architecture`.


API (doxygen)
=============

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1session.html>`_.
