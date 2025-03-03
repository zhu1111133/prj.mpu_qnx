************************
Functional specification
************************

The AUTOSAR Adaptive architecture organizes the software of the AUTOSAR Adaptive foundation as functional clusters. These clusters offer common functionality as services to the applications. The Functional Cluster Cryptography (\ `FC Crypto`_\ ) is part of the AUTOSAR Adaptive Platform Foundation.

The `FC Crypto`_ provides the infrastructure to access multiple implementations of cryptographic operations through a standardized interface, *CryptoAPI*. Operations provided by `FC Crypto`_ are grouped into different *providers*, each of them implements specific domain of cryptography-related functionality:

- *CryptoProvider*
- *KeyStorageProvider*
- *X.509* Certificate Management Provider

This specification includes the syntax of the *API*, the relationship of the API to the model and describes semantics.


.. include:: SWS_Cryptography__sec_3a_FunctionalClusterLifecyle.rst.inc


.. include:: SWS_Cryptography__sec_3a_ArchitecturalConcepts.rst.inc


.. include:: SWS_Cryptography__sec_3a_CryptoApiStructure.rst.inc


.. include:: SWS_Cryptography__sec_3a_CryptoApiElements.rst.inc


.. include:: SWS_Cryptography__sec_3a_NamingConvention.rst.inc

