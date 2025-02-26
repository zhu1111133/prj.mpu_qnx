X509PublicKeyInfo
=================

.. test_spec:: X509PublicKeyInfo
    :id: TS_BT_X509PublicKeyInfo
    :status: accepted
    :tests:
        SB_LIB_ARA_CRYPTO,
        SB_EXE_CRYPTO_DAEMON,
        SWS_CRYPT_EXT_00004,
        SWS_CRYPT_24414,
        SWS_CRYPT_24412,
        SWS_CRYPT_20001,
        SWS_CRYPT_24411,
        SWS_CRYPT_24413,
        SWS_CRYPT_24410,
        SWS_CRYPT_24415,
        SWS_CRYPT_24400,
        SWS_CRYPT_24401,
        PUB_X509PUBLICKEYINFO,
        SWS_CRYPT_EXT_00015

| **<Objective>**
| Verify X509 PublicKeyInfo requirements

| **<Summary>**
|   Additional certificates with different signature algorithms derived of key types : ECDSA , ECC-NIST, RSA 2k,3k,4k
|      Some additional information can be found from https://csrc.nist.gov/projects/pki-testing for reference.

| **<Pre-Conditions>**
|     1) ECU started and AP machine booted with all configured apps running
|     2) CryptoProvider instantiated

**<Configuration>**

1) Common - WolfSSL InstanceSpecifier

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC1_CryptoProviderInstanceSpecifier
   :end-at: kC1_CryptoProviderInstanceSpecifier

2) Common - Format Specifier DER Encoding

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC2_CertificateParseFormat
   :end-at: kC2_CertificateParseFormat

3) NIST Good CA Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC3_Cert1DerData
   :end-at: }

4) NIST Good CA Cert - InstanceSpecifier for Internal Storage

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC4_Cert2InstanceSpecifier
   :end-at: kC4_Cert2InstanceSpecifier

5) NIST Good CA Cert - Signature Size

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC5_SignatureSizeCert1Cert2
   :end-at: kC5_SignatureSizeCert1Cert2

6) NIST Good CA Cert - Signature Alg Id String

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC6_SignatureAlgString
   :end-at: kC6_SignatureAlgString

7) NIST Good CA Cert - Hash Size

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC7_HashSize
   :end-at: kC7_HashSize

8) NIST Good CA Cert - Hash Alg Id String

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC8_HashAlgString
   :end-at: kC8_HashAlgString

9) Common - Test Message

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC9_Message
   :end-at: }

10) NIST Good CA Cert - Expected Signature of Test Message

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC10_SignatureCert1Cert2
   :end-at: }

11) Custom RSA3072 Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC4_Cert3DerData
   :end-at: }

12) Custom RSA3072 Cert - InstanceSpecifier for Internal Storage

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC12_Cert4InstanceSpecifier
   :end-at: kC12_Cert4InstanceSpecifier

13) Custom RSA3072 Cert - Signature Size

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC13_SignatureSizeCert3Cert4
   :end-at: kC13_SignatureSizeCert3Cert4

14) Custom RSA3072 Cert - Expected Signature of Test Message

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC14_SignatureCert3Cert4
   :end-at: kC14_SignatureCert3Cert4


15) Undefined CryptoProvider InstanceSpecifier
.. literalinclude:: ../../tests/VRTE_QT/QT_TESTS_SPEC/X509PublicKeyInfo/X509PublicKeyInfo_TestData.hpp
   :start-at: kC15_CryptoProviderInstanceSpecifier
   :end-at: }

| **<Current Limitations>**
|    1) Only RSA2048 and RSA3072 are currently supported. Thus only the corresponding tests are implemented.
|    2) Only Wolfssl provider is currently supported. Thus only the corresponding tests are implemented.
|  3) TS4 & TS6 require certificates which do not specificy a separate Hash algorithm e.g. ED25519. Since the corresponding certificate types are not supported at the moment, the corresponding test are not implemented.
|  4) TS29-TS32 are failing, due to a missing implementation of a dependency (PublicKey::HashPublicKey).
|  5) TS17 & TS18 are failing, due to a bug in SetKey functionality of PublicVerifierCtx. Hereby, check requires a different AlgId than provided in the extracted public key.

**<C1 : common steps to be followed for the TS which uses external certificates>**
        - Load x509 provider
        - Parse the input certificate
        - Load the crypto provider

**<C2 : common steps to be followed for the TS which uses internal certificates>**
        - Load x509 provider
        - Load input certificate from storage
        - Load the crypto provider

**<Chapter A : Verify X509 PublicKeyInfo using Wolfssl provider>**

Retrieve the Public Key

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS01]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get the public Key using subject public Key Info instance -> Encrypt sample
      -  Encrypt a plain text using the extracted key and check if its same as the expected encrypted text
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS02]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get the public Key using subject public Key Info instance
      -  Encrypt a plain text using the extracted key and check if its same as the expected encrypted text
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Get the Hash AlgorithmId

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS03]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get the Hash Algorthm Id using subject public Key Info instance
      -  Valid Hash Algorthm Id
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS04]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get Hash algorithm id when signature algorithm specification does not include a concrete hash function
      -  Returns kAlgIdAny
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS05]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get the Hash Algorthm Id using subject public Key Info instance
      -  Valid Hash Algorthm Id
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS06]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get Hash algorithm id when signature algorithm specification does not include a concrete hash function
      -  Returns kAlgIdAny
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Get the Required Hash Size

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS07]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get the hash size required by current signature algorithm
      -  Required Hash size in bytes
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS08]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get the hash size required by current signature algorithm
      -  Required Hash size in bytes
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Get the Signature Size

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS09]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get size of the signature value produced and required by the current algorithm
      -  size of the signature value in bytes
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS10]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get size of the signature value produced and required by the current algorithm
      -  size of the signature value in bytes
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Get the AlgorithmId

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS11]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get the CryptoPrimitiveId instance
      -  Valid unique pointer to CryptoPrimitiveId with matching AlgId to the used certificate
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS12]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get the CryptoPrimitiveId instance
      -  Valid unique pointer to CryptoPrimitiveId with matching AlgId to the used certificate
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Verify the uniqueness of the provided and kept public keys

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS13]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Provide the public key instance similar to the stored public key
      -  Returns true
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS14]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Provide the public key instance Different from the stored public key
      -  Returns false
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS15]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Provide the public key instance similar to the stored public key
      -  Returns true
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS16]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Provide the public key instance Different from the stored public key
      -  Returns false
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Verify default provider usage when CryptoProvider is Nullptr
.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1
   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS01]
      -  Follow C1 -> Using a crypto provider undefined, extract the subject public Key Info from the input certificate -> Get the public Key using subject public Key Info instance -> Encrypt sample
      -  Encrypt a plain text using the extracted key and check if its same as the expected encrypted text
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS02]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get the public Key using subject public Key Info instance
      -  Encrypt a plain text using the extracted key and check if its same as the expected encrypted text
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

**<Chapter B : Verify X509 PublicKeyInfo using openssl provider>**

Retrieve the Public Key

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS17]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get the public Key using subject public Key Info instance
      -  Encrypt a plain text using the extracted key and check if its same as the expected encrypted text
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS18]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get the public Key using subject public Key Info instance
      -  Encrypt a plain text using the extracted key and check if its same as the expected encrypted text
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Get the Hash AlgorithmId

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS19]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get the Hash Algorthm Id using subject public Key Info instance
      -  Valid Hash Algorthm Id
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS20]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get Hash algorithm id when signature algorithm specification does not include a concrete hash function
      -  Returns kAlgIdAny
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS21]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get the Hash Algorthm Id using subject public Key Info instance
      -  Valid Hash Algorthm Id
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS22]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get Hash algorithm id when signature algorithm specification does not include a concrete hash function
      -  Returns kAlgIdAny
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Get the Required Hash Size

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS23]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get the hash size required by current signature algorithm
      -  Required Hash size in bytes
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS24]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get the hash size required by current signature algorithm
      -  Required Hash size in bytes
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Get the Signature Size

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS25]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get size of the signature value produced and required by the current algorithm
      -  size of the signature value in bytes
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS26]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get size of the signature value produced and required by the current algorithm
      -  size of the signature value in bytes
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Get the AlgorithmId

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS27]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Get the CryptoPrimitiveId instance
      -  Unique pointer to CryptoPrimitiveId
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS28]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Get the CryptoPrimitiveId instance
      -  Unique pointer to CryptoPrimitiveId
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)

Verify the uniqueness of the provided and kept public keys

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Note
   *  -  [TS29]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Provide the public key instance similar to the stored public key
      -  Returns true
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS30]
      -  Follow C1 -> Extract the subject public Key Info from the input certificate -> Provide the public key instance Different from the stored public key
      -  Returns false
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS31]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Provide the public key instance similar to the stored public key
      -  Returns true
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
   *  -  [TS32]
      -  Follow C2 -> Extract the subject public Key Info from the input certificate -> Provide the public key instance Different from the stored public key
      -  Returns false
      -  The same test step can be repeated for all the public key algorithms(ECCNIST, ECDSA, RSA 1024, RSA 2048, RSA 3072, RSA 4096)
