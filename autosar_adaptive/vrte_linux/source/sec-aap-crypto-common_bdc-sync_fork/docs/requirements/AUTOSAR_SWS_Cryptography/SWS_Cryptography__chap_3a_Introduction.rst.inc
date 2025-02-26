************************************
Introduction and functional overview
************************************

This specification describes the functionality and the configuration for the Adaptive AUTOSAR Functional Cluster Cryptography (\ `FC Crypto`_\ ) and its API (\ `CryptoAPI`_, which is part of the AUTOSAR Adaptive Platform Foundation. 

The `FC Crypto`_ offers applications and other Adaptive AUTOSAR Functional Cluster a standardized interface, which provides operations for cryptographic and related calculations. These operations include cryptographic operations, key management, and certificate handling. `FC Crypto`_ manages the actual implementations of all operations, the configuration, and the brokering of operations from applications to implementations. The standardized interface is exposed by the `CryptoAPI`_. 

The `FC Crypto`_ and its `CryptoAPI`_ supports both public-key and symmetric-key cryptography. It allows applications to use mechanisms such as authentication, encryption, and decryption for automotive services.

