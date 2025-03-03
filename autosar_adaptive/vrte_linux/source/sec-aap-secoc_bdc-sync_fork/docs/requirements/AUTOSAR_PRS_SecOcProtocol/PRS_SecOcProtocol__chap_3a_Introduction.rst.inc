*************************
Introduction and overview
*************************

**Authentication and integrity protection** of sensitive data is necessary to protect correct and safe functionality of
the vehicle systems - this ensures that received data comes from the right ECU and has the correct value.

The `SecOC`_ module as described in this document provides functionality necessary to verify the authenticity and
freshness of PDU based communication between ECUs within the vehicle architecture. The approach requires both the
sending ECU and the receiving ECU to implement a `SecOC`_ module.

To provide message freshness, the `SecOC`_ module on the sending and receiving side get freshness from an external
Freshness Manager for each uniquely identifiable `Secured I-PDU`_, i.e. for each secured communication link.

On the sender side, the `SecOC`_ module creates a `Secured I-PDU`_ by adding authentication information to the outgoing
`Authentic I-PDU`_. The authentication information comprises of an `Authenticator`_ (e.g. Message Authentication Code)
and optionally a Freshness Value. Regardless if the Freshness Value is or is not included in the Secure I-PDU payload,
the Freshness Value is considered during generation of the `Authenticator`_. When using a Freshness Counter instead of
a Timestamp, the Freshness Counter should be incremented by the Freshness Manager prior to providing the authentication
information to the receiver side. On the receiver side, the `SecOC`_ module checks the freshness and authenticity of
the `Authentic I-PDU`_ by verifying the authentication information that has been appended by the sending side `SecOC`_
module. To verify the authenticity and freshness of an `Authentic I-PDU`_, the `Secured I-PDU`_ provided to the
receiving side `SecOC`_ should be the same `Secured I-PDU`_ provided by the sending side `SecOC`_ and the receiving
side `SecOC`_ should have knowledge of the Freshness Value used by the sending side `SecOC`_ during creation of the
`Authenticator`_.


.. include:: PRS_SecOcProtocol__sec_3a_ProtocolPurpose.rst.inc


.. include:: PRS_SecOcProtocol__sec_3a_ProtocolApplicability.rst.inc


.. include:: PRS_SecOcProtocol__sec_3a_Dependencies.rst.inc

