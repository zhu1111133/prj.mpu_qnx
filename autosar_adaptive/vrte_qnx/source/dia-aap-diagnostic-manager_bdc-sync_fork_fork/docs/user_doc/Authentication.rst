..
   @copyright 2023-2024 ETAS GmbH. All rights reserved.

Authentication
==============

This section explains the usage and configuration of UDS Service $29 Authentication. This service is used by the diagnostic testers (diagnostic clients) to identify
themselves against the diagnostic server to gain access to secured diagnostic services. The verification in xAAP is done using the PKI certificate exchange
procedure using the asymmetric cryptography.
The services are secured using the authentication roles, normally defined by OEMs and/or suppliers. The authentication roles are encoded into a client certificate.
The diagnostic server provides services to exchange the client certificate with diagnostic server and verify the proof of ownership. The diagnostic client gets
access to a service secured with an authentication role after the certificate verification is successful.

In xAAP, the certificate parsing and verification is realized by an adaptive application. The application implements the diagnostic interfaces as explained in :ref:`authentication_interfaces`
as well as other interfaces (for e.g. ara::crypto).

In the following sections, the configuration of authentication roles, assignment of roles to services and the authentication checks performed by the diagnostic
server are briefly explained.

Configuration of Diagnostic Manager for Secured Services
--------------------------------------------------------

The diagnostic services are secured using the authentication roles. The roles are configured in DEXT. The configured roles are assigned to diagnostic services
such as WriteDataByIdentifier, RoutineControl, etc. using the DiagnosticAccessPermission.

The configuration is parsed by diagnostic manager and a "Role and Rights" matrix is created to perform the authentication checks at runtime.

Configuration of Authentication Role
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The authentication roles are configured in DEXT using the DEXT editor. The roles are represented as a data string and are assigned a "bitPosition". Diagnostic
manager in xAAP supports bit positions up to 64. The rationale behind the "bitPosition" is to store all the configured authentication roles in a variable in
bitwise fashion wherein each bit represents a particular authentication role. A diagnostic client is then assigned one or multiple roles from this list. This
means that the client also has bitwise encoded roles. These encoded roles are used by diagnostic manager to perform authentication checks for secured services.
One example of such configuration is as follows:

.. _tbl:authentication_bit_roles:

.. list-table:: **Authentication roles bit encoding**
   :widths: 100 100 200
   :header-rows: 1

   * - Role
     - Bit Position
     - Encoded Role
   * - Developer
     - 7
     - 0x80 (0b1000'0000)
   * - Production
     - 6
     - 0x40 (0b0100'0000)
   * - AfterSales
     - 5
     - 0x20 (0b0010'0000)

Configuration of Access Permission Level
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The configured authentication role is referred by a DiagnosticAccessPermission element in DEXT. A DiagnosticAccessPermission element can refer to multiple
authentication roles.

Assignment of Access Permission Level to Service Instances
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Each DiagnosticServiceInstance refers to a DiagnosticAccessPermission element where the authentication roles as well as required session and security level is
configured. Diagnostic manager resolves this relation and extracts the list of authentication roles in which the service is allowed to be executed.

Roles and Rights Matrix
~~~~~~~~~~~~~~~~~~~~~~~

Diagnostic manager creates a matrix of required roles (bitwise encoded) for each secured service. Once a diagnostic client is successfully authenticated,
it receives also bitwise encoded roles. On reception of a secured service from the diagnostic client, the Diagnostic manager performs a bitwise AND-ing of the
required roles (derived from configuration) for the service and acquired roles (assigned after authentication) of the client. If the result is true, then the
service is processed further otherwise diagnostic manager rejects the request and sends an NRC $34 (authentication required).
An example of the matrix is shown below:


.. _tbl:authentication_roles_and_rights_matrix:

.. list-table:: **Service configuration**
   :widths: 40 20 20 20
   :header-rows: 1

   * -
     - Developer
     - Production
     - AfterSales
   * - Service
     -
     -
     -
   * - 2E F190
     - 0
     - 1
     - 0
   * - 38
     - 1
     - 1
     - 1
   * - 31 01 FF02
     - 1
     - 0
     - 0


.. _tbl:authentication_roles_by_client:

.. list-table:: **Acquired roles by client**
   :widths: 40 20 20 20
   :header-rows: 1

   * -
     - Developer
     - Production
     - AfterSales
   * - Acquired Roles
     - 0
     - 1
     - 1

In the above matrix, the client has acquired the "Production" and "AfterSales" roles.
Therefore, the WriteDataByIdentifier service ($2E F190) as well as RequestFileTransfer service ($38) can be executed by the client.
The RoutineControl service ($31 01 FF02) will be rejected by diagnostic manager as the required roles are not available for the client.

Dynamic Access List
~~~~~~~~~~~~~~~~~~~

The Dynamic Access List is a list of patterns that are matched against the requests from the client.
If a request matches a pattern in the list, the client is granted access to the service.
This allows an authenticated client to access services which it cannot access with its current authenticated role(s).
If a client's authentication status is revoked or the client is re-authenticated, its Dynamic Access List is cleared.

Below table illustrates a dynamic access list with patterns of fixed size between 1 and 4 bytes.

.. _tbl:authentication_dynamic_access_list_patterns:

.. list-table:: **Dynamic Access List**
   :widths: 30
   :header-rows: 1

   * - Pattern
   * - 11
   * - 22 0F DE
   * - 34
   * - 31 01 12 34

Incoming requests are matched against the patterns in the list. A match occurs if all the bytes in a pattern matches completely with a request. Some examples are shown in the table below:

.. _tbl:authentication_dynamic_access_list_pattern_matching:

.. list-table:: **Dynamic Access List Pattern Matching**
   :widths: 5 5
   :header-rows: 1

   * - Request
     - Match
   * - 0x1101
     - match (will match pattern 11)
   * - 0x34
     - match (will match pattern 34)
   * - 0x220FDE
     - match (will match pattern 22 0F DE)
   * - 0x31021234
     - not matched


.. _authentication_interfaces:

Authentication of a Diagnostic Client (Tester)
----------------------------------------------

A Diagnostic client is allowed to access a secured diagnostic service after it has successfully authenticated itself with the diagnostic server. The authentication
is done using a unidirectional or a bidirectional certificate exchange. In unidirectional certificate exchange only the client authenticates against the server.
In bidirectional verification the server as well as client authenticate themselves against one another. The authentication roles are assigned by the server to the
client after a successful authentication. The authentication roles to be assigned to a client are encoded in the client certificate itself.

In xAAP an adaptive application implements the logic to parse and verify certificate, create server challenge, etc. These logics can be implemented
using the ara::crypto APIs. The diagnostic manager receives the authentication service request and forwards it to the external application using diagnostic
interfaces. Following diagnostic interfaces are defined to perform authentication related operations:

.. list-table:: Diagnostic Interfaces for Authentication
   :widths: 20 20 20 40
   :header-rows: 1

   * - Interface
     - Port Prototype
     - ara::diag C++ API
     - Description
   * - DiagnosticAuthenticationInterface
     - Provided Port
     - :cpp:class:`ara::diag::Authentication`
     - This interface is used by diagnostic manager to forward requests of service $29 to the application.
   * - DiagnosticExternalAuthenticationInterface
     - Required Port
     - :cpp:class:`ara::diag::ExternalAuthentication`
     - This interface is used by the application to retrieve an instance of :cpp:class:`ara::diag::ClientAuthentication` to handle the authentication state of a client (set authentication role).


The following section explains the required modelling elements as well as an example code-snippet to implement an authentication application.

.. _application_manifest:

Application Manifest files
~~~~~~~~~~~~~~~~~~~~~~~~~~

To instantiate the diagnostic interfaces, the application has to define the required and provided ports as applicable.
A provided port is defined for DiagnosticAuthenticationInterface. A required port is defined for DiagnosticExternalAuthenticationInterface.

.. literalinclude:: ../../example/AuthenticationApp/arxml/AuthenticationApp.hadl
   :encoding: utf-8

Code Snippet
~~~~~~~~~~~~

Authentication of a diagnostic client is done using the UDS service $29. The client initiates the authentication sequence using either a "Unidirectional
Certificate Verification" (subfunction verifyCertificateUnidirectional) or a "Bidirectional Certificate Verification" (subfunction verifyCertificateBidirectional).
This request is forwarded to the authentication application over ara::diag::Authentication API VerifyCertificateUnidirectional or VerifyCertificateBidirectional
respectively. The roles to be assigned to the client after authentication are also encoded in the certificate which is to be parsed by the application. After the
certificate verification is concluded by the application, the client sends the "ProofOfOwnership". After successful verification of the proof of ownership, the
application sets the user roles for the client and sets the authentication state of client to "authenticated".

To set the user roles, an ara::diag::ClientAuthentication instance based on the client's address using ara::diag::ExternalAuthentication::Get() API is retrieved.
The API takes either the client's address or the ``MetaInfo`` as passed in the ``ara::diag::Authentication::ProofOfOwnership`` API and returns a handle which is
used to set the authentication state and roles on the client. Addresses of the clients which can be authenticated (clients for which a handle can be retrieved)
have to be configured. The details of the configuration are explained in :ref:`diagnostic_external_authentication_identification`.

Once the handle is successfully retrieved, :cpp:func:`ara::diag::ClientAuthentication::Authenticate` API is used to authenticate the client and set its user role(s).

A high level sequence diagram is shown below:

.. uml:: authentication.plantuml

An example code is implemented by :cpp:class:`etas::vrte::dia::example::AuthenticationApp::AuthenticationApp`. Its overview is presented below.

.. doxygennamespace:: etas::vrte::dia::example::AuthenticationApp
   :project: VRTE
   :members:

Please have a look at the implementation of the example AuthenticationApp for further description.

Configuration of UDS Authentication Service ($29)
-------------------------------------------------

The diagnostic manager supports the following subfunctions of authentication service:

   * deAuthenticate (0x00)
   * verifyCertificateUnidirectional (0x01)
   * verifyCertificateBidirectional (0x02)
   * proofOfOwnership (0x03)
   * transmitCertificate (0x04)
   * authenticationConfiguration (0x08)

The subfunctions verifyCertificateUnidirectional, verifyCertificateBidirectional, proofOfOwnership and transmitCertificate are processed by application. The
subfunctions are mapped to application port using the `DiagnosticAuthenticationPortMapping`. The details of application port are explained in section :ref:`application_manifest`.

.. note::
  transmitCertificate subfunction is not completely specified in AR 21-11. This subfunction is mapped to application using `DiagnosticServiceGenericMapping`.
  The details are explained in :ref:`transmitCertificateConfiguration`.

Diagnostic Authentication Mapping
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The subfunctions of authentication service are mapped to application using the ``DiagnosticAuthenticationPortMapping``. See
`VRTE Adaptive Studio - DiagnosticAuthenticationPortMappingPage <../../../../../VRTE-AdaptiveTooling/vrte-adaptive-studio/temp_in/ud-edtr-dext-authentication.html#how-to-access-diagnosticauthenticationportmappingpage>`_.

Although it is possible to create individual port per subfunction, it is advisable to define one port for all subfunctions. Same port can be mapped to all the
subfunctions. In the example shown in  this document, only one port is created and is mapped to all the subfunctions.

Diagnostic External Authentication Mapping
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

``DiagnosticExternalAuthenticationPortMapping`` is used to map a required port typed by ``DiagnosticExternalAuthenticationInterface`` to a process. This port is
required by the application to convey the authentication state of a client to diagnostic manager. The definition of port is explained in section :ref:`application_manifest`.

.. _diagnostic_external_authentication_identification:

Diagnostic External Authentication Identification
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The application uses :cpp:class:`ara::diag::ExternalAuthentication` to get a ``ara::diag::ClientAuthentication`` instance which is responsible for that client.
``DiagnosticExternalAuthenticationIdentification`` specifies the addresses of a diagnostic client whose authentication state can be handled by the application.
Addresses for multiple clients are be configured by creating multiple instances of  ``DiagnosticExternalAuthenticationIdentification``. ``ara::diag::ExternalAuthentication``
creates as many handles as the number of configured ``DiagnosticExternalAuthenticationIdentification`` instances.

``DiagnosticExternalAuthenticationIdentification`` is configured in ``SoftwareClusterDiagnosticProps`` aggregated by ``SoftwareCluster`` as ``diagnosticProps``.

.. note::
  Configuration of address ranges is currently not supported. See known limitations for :ref:`authentication_known_limitations` for more details.

.. _transmitCertificateConfiguration:

Configuration of Transmit Certificate Subfunction (0x04)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In this section the workaround configuration for transmitCertificate subfunction is explained. This workaround will be removed with ar23-11.

Transmit certificate subfunction is configured as a custom service instance. The steps for the configuration are as follows:

   1. Add a custom service with SID = 0x29.

   .. image:: images/create_authentication_custom_service_class.png
      :align: center
      :alt: Create custom service class

   2. Add a custom service instance (Transmit Certificate). Specify the category as ``TxCertificate``. Configure ``EvaluationID`` as per project needs.

   .. image:: images/create_tx_certificate_as_custom_service_instance.png
      :align: center
      :alt: Create Transmit Certificate as Custom Service Instance

   3. Create a provided port typed by `DiagnosticGenericUdsInterface` type.

   4. Create a ``DiagnosticServiceGenericMapping`` that refers to the custom service instance and the provided port.

An implementation of ``ara::diag::GenericUDSService`` interface is not needed for transmit certificate subfunction. Instead the :cpp:func:`ara::diag::Authentication::TransmitCertificate`
API is used. This is done to minimize the migrating efforts once the correct mapping elements are provided in ar23-11. The port mapping created in step 4 is used
only to indicate that transmitCertificate subfunction is configured in DEXT. The generated port mapping takes the port same as the one for ``proofOfOwnership`` subfunction.
