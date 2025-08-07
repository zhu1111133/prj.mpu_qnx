Secure Access
~~~~~~~~~~~~~

OEM Secure Access Settings
^^^^^^^^^^^^^^^^^^^^^^^^^^^
+---------------------+----------------------------+-------------------+
|Parameter            |Value                       |Comment            |
+=====================+============================+===================+
|seed length          | 128 bit                    |                   |
+---------------------+----------------------------+-------------------+
|algorithm            | aes128-cmac                |                   |
+---------------------+----------------------------+-------------------+
|security key         |                            |  customer supply  |
+---------------------+----------------------------+-------------------+
|security key size    | 128 bit                    |                   |
+---------------------+----------------------------+-------------------+
|security key storage | SOC:RPMB, MCU:Keystorage   |                   |
+---------------------+----------------------------+-------------------+

Bosch Secure Access Message Definitions
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Challenge Message
+++++++++++++++++

**Scheme of the Challenge in ASN.1 Syntax**

.. code-block:: asn1
    :linenos:

    Challenge-Schema DEFINITIONS AUTOMATIC TAGS ::=
    BEGIN
    ChallengeMsg ::= SEQUENCE {
        version [0] INTEGER (0 .. 255),
        messageType [1] INTEGER (0 .. 255),
        useCaseID [10] INTEGER (0 .. 255),
        nonce [16] OCTET STRING (SIZE (0 .. 255)) OPTIONAL,
        deviceID [17] OCTET STRING (SIZE (0 .. 255)) OPTIONAL,
        trustAnchor [32] OCTET STRING (SIZE (0 .. 255)) OPTIONAL,
        authzOID [33] OBJECT IDENTIFIER (SIZE (0 .. 255)) OPTIONAL,
        authzBits [34] OCTET STRING (SIZE (0 .. 255)) OPTIONAL,
        authzMask [35] OCTET STRING (SIZE (0 .. 255)) OPTIONAL
        }
    END

**Challenge Item Definition**

+-------------------+-------------------------------+---------------------+------------------------------------------------+
|Challenge item     |Value                          |Source of data       |Description                                     |
+===================+===============================+=====================+================================================+
|version            |= 1 (fix,1Byte)                |Defined by (3)       |Defines the version of the challenge/response   |
|                   |                               |                     |scheme defined by (3)  “Version=1”              |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|messageType        |= 0 (fix, 2Byte)               |Defined by (3)       |Message type definition: “Challenge=0”          |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|useCaseID          |= 0 (variable, 1 Byte)         |                     |“Use Case = 0” (Security Access)                |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|nonce              |= Random no (optional, 8 Byte) |RNG of HSM           |True Random Number (derived from TNRG           |
|                   |                               |                     |inside HSM or restored form DFlash or Zero)     |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|deviceID           |48 Oct. Str.(optional)         |Indirect (HSM data)  |Unique ID of the Device ID is given as a string.|
|                   |                               |                     |The information has to be delivered during      |
|                   |                               |                     |production phase!To be clarified when and       |
|                   |                               |                     |how this could be delivered!                    |
|                   |                               |                     |For Example:                                    |
|                   |                               |                     |- MDG1: Chip ID | RB serial no                  |
|                   |                               |                     |- CC: RB serial no                              |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|trustAnchor        |64 Oct. Str.(optional)         |Indirect(CertSlot-ID)|Authority name which issued the certificate     |
|                   |                               |                     |defined by CertSlot-ID                          |
|                   |                               |                     |(Bosch CVC: Holder ID of the Certificate        |
|                   |                               |                     |defined by CertSlot-ID)                         |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|authzOID           |32 Oct. Str.(optional)         |Indirect(OID-ID)     |OID of the authorization template. Identifying  |
|                   |                               |                     |basically the RB project the ECU belongs to.    |
|                   |                               |                     |OID is stored inside HSM and is identified by   |
|                   |                               |                     |OID-ID.                                         |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|authzBits          |16 Oct. Str.(optional)         |                     |Authorization bits of the user certificate      |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|authzMask          |16 Oct. Str.(optional)         |                     |Authorization mask for the authorization bits   |
+-------------------+-------------------------------+---------------------+------------------------------------------------+

Response Message
++++++++++++++++

**Scheme of the Response in ASN.1 Syntax**

.. code-block:: asn1
    :linenos:

    Response-Schema DEFINITIONS AUTOMATIC TAGS ::=
    BEGIN
        ResponseMsg ::= SEQUENCE {
        version [0] INTEGER (0 .. 255),
        messageType [1] INTEGER (0 .. 255),
        signature [41] OCTET STRING (SIZE (0 .. 65535)),
        certChain [42] SEQUENCE(SIZE(0..1)) OF Certificate
        }
        Certificate ::= OCTET STRING (SIZE (0 .. 65535))
    END

• The element version is an integer which describes the version
• The element messageType is an integer which describes the message type
• Both elements have a maximum value 256
• The element signature is a sequence of bytes of maximum size of 65535 byte
• The element certChain is a sequence of 0 or 1 Certificate elements
• The element Certificate is a sequence of bytes of maximum size of 65535 byte

**Response Item Definition**

+-------------------+-------------------------------+---------------------+------------------------------------------------+
|Response item      |Value                          |Source of data       |Description                                     |
+===================+===============================+=====================+================================================+
|version            |= 1 (fix,1Byte)                |Defined by (3)       |Defines the version of the challenge/response   |
|                   |                               |                     |scheme defined by (3) “Version=1”               |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|messageType        |= 0 (fix, 2Byte)               |Defined by (3)       |Message type definition: “Response=1”           |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|signature          |256 Oct Str                    |KMS                  |Signature, the verify the Challenge             |
|                   |                               |                     |Signature-Algorithm: RSASSA-PSS Key length 2048 |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
|certChain          |256 Oct Str(Optinal)           |KMS                  |Contains the User Certificate that is valid for |
|                   |                               |                     |the Use Case. With the private key of the User  |
|                   |                               |                     |Certificate the signature is calculated. The    |
|                   |                               |                     |User Certificate itself could be validated with |
|                   |                               |                     |the corresponding effective root certificate    |
|                   |                               |                     |of the device.                                  |
+-------------------+-------------------------------+---------------------+------------------------------------------------+
