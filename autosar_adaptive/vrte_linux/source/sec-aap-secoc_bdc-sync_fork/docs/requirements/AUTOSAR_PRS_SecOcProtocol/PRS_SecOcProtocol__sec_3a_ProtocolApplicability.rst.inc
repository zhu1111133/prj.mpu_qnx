Applicability of the protocol
=============================

The `SecOC`_ protocol is used in all ECUs where secure communication is necessary.


Constraints and assumptions
---------------------------

This chapter has no content.


Limitations
-----------

The protocol specification aims to ensure compatibility between AP and CP, and it assumes the communication is realized
over ethernet.

Depending of the communication paradigm between AP and CP, the functionality of the protocol is limited. In the case of
SOME/IP, the protocol will not support separate transmission of Authentic PDU and Cryptographic PDU and will not
support usage of part of the payload as freshness information. (the details are described in the chapter Configuration
Parameters.)


Adaptation in case of asymmetric approach
-----------------------------------------

Although this document consequently uses the terms and concepts from symmetric cryptography, the `SecOC`_ module can be
configured to use both, symmetric as well as asymmetric cryptographic algorithms. In case of an asymmetric approach
using digital signatures instead of the MAC-approach described throughout the whole document, some adaptations must be
made:

#. Instead of a shared secret between sender and (all) receivers, a key pair consisting of public key and secret key is
   used. The secret (or private) key is used by the sender to generate the signature, the corresponding public keys is
   used by (all) receiver(s) to verify the signature. The private key must not be feasibly computable from the public key
   and it shall not be assessable by the receivers.
#. In order to verify a message, the receiver needs access to the complete signature / output of the signature generation
   algorithm. Therefore, a truncation of the signature as proposed in the `MAC`_ case is NOT possible. The parameter
   ``SecOCAuthInfoTruncLength`` has to be set to the complete length of the signature.
#. The signature verification uses a different algorithm then the signature generation. So instead of "rebuilding" the
   `MAC`_ on receiver side and comparing it with the received (truncated) `MAC`_ as given above, the receiver / verifier
   performs the verification algorithm using the *DataToAuthenticator* (including full counter) and the signature as
   inputs and getting a Boolean value as output, determining whether the verification passed or failed.

