Known limitations
=================

The following functional domains and descriptions are still missing in the current version of Crypto API specification:

- **Asynchronous interfaces**
  
  Currently there is only a synchronous API specification and asynchronous behavior (if required) should be implemented on the consumer application level. It can be done via utilization of dedicated execution threads for long-time operations.
- **Full X.509 certificate support incl. OCSP and OCSP stabling**
  
  `CryptoAPI`_ doesn't provide complete specification of the X.509 certificates management on the client (ECU) side yet. Current version of Crypto API specifies only minimal subset of interfaces responsible for basic X.509 functionality and related on utilization of cryptographic algorithms. Current API supports extraction and parsing of only basic attributes of X.509 certificates and certification requests. An extension of the API specification by additional interfaces dedicated for complete support of X.509 extensions is planned for the next release of this specification.
  
  **Note:** Generally current specification of the X.509 Provider API is preliminary and subject for extensions and changes.
- **Formats of certificate objects**
  
  Current version of `CryptoAPI`_ has minimal support of well-known cryptographic formats encoding/decoding: support of only DER and PEM encoding for X.509 certificates and certificate signing requests is required from any implementation of `CryptoAPI`_. For other cryptographic objects an implementation can support only "raw" formats. Following extension of the `CryptoAPI`_ by unified interfaces for encoding/decoding of complex objects to standard formats is planned for the next release of this specification.

