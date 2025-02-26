Certificate verification APIs
=============================

.. test_spec:: X509Verify
    :id: TS_BT_X509Verify
    :status: accepted
    :links: TC_X509
    :tests:
        SB_LIB_ARA_CRYPTO,
        SB_EXE_CRYPTO_DAEMON,
        SWS_CRYPT_40618,
        SWS_CRYPT_40619,
        SWS_CRYPT_20905,
        SWS_CRYPT_40221,
        PUB_X509PROVIDER,
        SWS_CRYPT_EXT_00015,
        SWS_CRYPT_EXT_00020,
        SWS_CRYPT_EXT_00021

| **<Objective>**
|   Implement Certificate verification

| **<Summary>**
|   We will need additional certificates with different signature algorithms derived of this key types : ECDSA , ECC-NIST, RSA 2k,3k,4k
|   Some additional information can be referred from here https://csrc.nist.gov/projects/pki-testing (This is just for reference provided)

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) CryptoProvider instantiated
|   3) For VerifyCertChain test specification there should be at least 3 certificates available in the chain
|   4) Different certificates are needed for e.g
|    a) EE certificate with wrong signature
|    b) EE certificate expired
|    c) one root certificate which is not valid only (already expired)
|    d) certificates with different signature algorithms (Reference link for supported algorithms : https://www.cryptosys.net/pki/manpki/pki_SupportedAlgorithms.html
|    e) certificate with custom extensions.

| **<Configuration>**
|  1) TrustAnchorRootCertificate as machine root certificate (This is needed because if root certificate is not passed, then the machine certificate has to be used for verification)

1) Common - Format Specifier DER Encoding

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC1_CertificateParseFormat
   :end-at: kC1_CertificateParseFormat

2) Common - InstanceSpecifier Machine Root of Trust

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC2_MachineRootOfTrustInstancespecifier
   :end-at: kC2_MachineRootOfTrustInstancespecifier

3) NIST Good CA Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC3_GoodCaCert
   :end-at: }

4) NIST Good Entity Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC4_GoodEntityCert
   :end-at: }

5) NIST Bad Signed CA Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC5_BadSignedCaCert
   :end-at: }

6) NIST InvalidEESignatureTest3EE Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC6_InvalidEntityCert
   :end-at: }

7) NIST InvalidNameChainingTest1EE Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC7_EntityCertForInvalidEntityIssuer
   :end-at: }

8) NIST BadNotAfterDateCA Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC8_CaCertBadNotAfterDate
   :end-at: }

9) NIST BadNotBeforeDateCA Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC9_CaCertBadNotBeforeDate
   :end-at: }

10) NIST InvalidEEnotAfterDateTest6EE Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC10_EntityCertBadNotAfterDate
   :end-at: }

11) NIST InvalidEEnotBeforeDateTest2EE Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC11_EntityCertBadNotBeforeDate
   :end-at: }

12) Custom Chain - Intermediate Not Matching Root - Root Cert - InstanceSpecifier

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::InstanceSpecifier kC12_RootForIntermediateIssuerNotMatchingRoot
   :end-at: }

13) Custom Chain - Invalid Self Signed Root - Root Cert - InstanceSpecifier

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::InstanceSpecifier kC13_RootForInValidSignedRoot
   :end-at: }

14) Custom Chain - Root not yet valid - Root Cert - InstanceSpecifier

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::InstanceSpecifier kC14_RootForNotYetValidRoot
   :end-at: }

15) Custom Chain - Root expired - Root Cert - InstanceSpecifier

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::InstanceSpecifier kC15_RootForExpiredRoot
   :end-at: }

16) Custom Chain - Intermediate Not Matching Root - Intermediate Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::Vector<std::uint8_t> kC16_IntermediateForIntermediateIssuerNotMatchingRoot
   :end-at: }

17) Custom Chain - Intermediate Not Matching Root - Entity Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::Vector<std::uint8_t> kC17_EntityForIntermediateIssuerNotMatchingRoot
   :end-at: }

18) Custom Chain - Invalid Self Signed Root - Intermediate Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::Vector<std::uint8_t> kC18_IntermediateForInvalidSignedRoot
   :end-at: }

19) Custom Chain - Root not yet valid - Intermediate Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::Vector<std::uint8_t> kC19_IntermediateForNotYetValidRoot
   :end-at: }

20) Custom Chain - Root not yet valid - Entity Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::Vector<std::uint8_t> kC20_EntityForNotYetValidRoot
   :end-at: }

21) Custom Chain - Root expired - Intermediate Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::Vector<std::uint8_t> kC21_IntermediateForExpiredRoot
   :end-at: }

22) Custom Chain - Root expired - Entity Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: core::Vector<std::uint8_t> kC22_EntityForExpiredRoot
   :end-at: }

23) Common - RSA4096 InstanceSpecifier Machine Root of Trust

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC23_rsa4096MachineRootOfTrustInstancespecifier
   :end-at: kC23_rsa4096MachineRootOfTrustInstancespecifier

24) RSA4096CA  Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC24_Rsa4096CA
   :end-at: }

25) RSA4096 End Entity Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC25_Rsa4096EE
   :end-at: }

26) Common - SECP256R1 InstanceSpecifier Machine Root of Trust

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC26_secp256r1MachineRootOfTrustInstancespecifier
   :end-at: kC26_secp256r1MachineRootOfTrustInstancespecifier

27) SECP256R1  Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC26_Secp256r1CA
   :end-at: }

28) SECP256R1 End Entity Cert - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC27_Secp256r1EE
   :end-at: }

29) ICA RSA2048  - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC29_ICA_2048
   :end-at: }

30) EE RSA2048  - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: kC30_EE_2048
   :end-at: }

31) ICA RSA2048  - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC1_ExtensionParserICA
   :end-at: }

32) ExtensionParser - Leaf Certificate - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC2_ExtensionParserEE
   :end-at: }

33) ExtensionParser - Leaf Certificate Signature Corrupted - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC3_BadExtensionParserEE
   :end-at: }

34) ExtensionParser - Leaf Certificate expired - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC4_AfterDateExtensionParserEE
   :end-at: }

35) ExtensionParser - Leaf Certificate Signature Corrupted and expired - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC5_BadSign_ExpireDateExtensionParserEE
   :end-at: }

36) ExtensionParser - Root expired - Intermediate expired certificate - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC6_ExtensionParserExpireICAExpireRoot
   :end-at: }

37) ExtensionParser - Good Root - Intermediate expired Certificate - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC7_ExtensionParserExpireICAGoodRoot
   :end-at: }

37) ExtensionParser - Root expired - Intermediate Good Certificate - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC8_ExtensionParserGoodICAExpireRoot
   :end-at: }

38) ExtensionParser - Root expired - Intermediate Good - Good Leaf Certificate - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC9_ExtensionParserGoodEEGoodICAExpireRoot
   :end-at: }

39) ExtensionParser - Root expired - Intermediate expired - expired Leaf Certificate - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC10_ExtensionParserExpireEEExpireICAExpireRoot
   :end-at: }

40) ExtensionParser - Good Root - Intermediate expired - Good Leaf Certificate - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC11_ExtensionParserGoodEEExpireICAGoodRoot
   :end-at: }

41) ExtensionParser - Root expired - Intermediate expired - Good Leaf Certificate - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC12_ExtensionParserGoodEEExpireICAExpireRoot
   :end-at: }

42) ExtensionParser - Good Root - Intermediate expired - Leaf Certificate expired - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC13_ExtensionParserExpireEEExpireICAGoodRoot
   :end-at: }

42) ExtensionParser - Root expired - Good Intermediate - Leaf Certificate expired - DER Encoded

.. literalinclude:: ../../tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Provider_TestData.hpp
   :start-at: KC14_ExtensionParserExpireEEGoodICAExpireRoot
   :end-at: }


| **<Current Limitations>**
|  1) Only RSA2048,RSA4096,SECP256R1 are currently tested
|  2) Only Wolfssl provider is currently supported. Thus only the corresponding tests are implemented.
|  3) Expected status flags, for test cases, where the root is invalid are not yet finalized and may need to be revisited.

| **<common steps to be followed for VerifyCert TS>**
|  1) Load x509 provider
|  2) Parse end entity certificate
|  3) Load required root certificate from persistent storage (not needed for verification against machine root)
|  4) Verification will be done depends on input specified in below each TS.
|  5) ParseCustomCertExtensions is optional to skip the Date Validity check.

| **<common steps to be followed for VerifyCertChain TS>**
|  1) Load x509 provider
|  2) Parse end entity certificate(EE)
|  3) Parse intermetidate certificate(CA)
|  4) Create a vector containing EE and CA
|  5) Load required root certificate from persistent storage (not needed for verification against machine root)
|  6) Verification against vector will be done depends on input specified in below each TS.
|  7) ParseCustomCertExtensions is optional to skip the Date Validity check.

**<Chapter A [SWS_CRYPT_40618] : VerifyCert>**

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS01]
      -  Cerificate verification with valid signature of both root and user certificate
      -  Verification kValid
   *  -  [TS02]
      -  Cerificate verification with invalid signature user certificate and valid signature for root certificate
      -  Verification kInvalid
   *  -  [TS03]
      -  Cerificate verification with invalid signature root certificate and valid signature for user certificate
      -  Verification kNoTrust
   *  -  [TS04]
      -  Certificate verification with expired root certificate
      -  Verification kNoTrust
   *  -  [TS05]
      -  Cerificate verification with expired user certificate
      -  Verification kExpired
   *  -  [TS06]
      -  Cerificate verification with user certificate which is not yet valid (Certificate start date is not yet started)
      -  Verification kFuture
   *  -  [TS07]
      -  Cerificate verification with root certificate which is not yet valid (Certificate start date is not yet started)
      -  Verification kNoTrust
   *  -  [TS08]
      -  Certificate verification with single certificate where issuer's name of user certificate does not match with subject's name of root certificate
      -  Verification kUnknown
   *  -  [TS09]
      -  Ceritificate Verification with machine root certificate since root certificate is not passed
      -  Verification kValid
   *  -  [TS10]
      -  Certificate verification with single certificate where issuer's name of user certificate does not match with subject's name of Machine root certificate
      -  Verification kUnknown
   *  -  [TS11]
      -  Certificate verification with single certificate where issuer's name of user certificate does not match with subject's name of rsa4096root certificate
      -  Verification kUnknown
   *  -  [TS12]
      -  Certificate verification with single certificate where issuer's name of user certificate does not match with subject's name of sec256r1root certificate
      -  Verification kUnknown
   *  -  [TS13]
      -  Cerificate verification with valid signature of both root and user certificate
      -  Verification and GetStatus kValid
   *  -  [TS14]
      -  Cerificate verification with invalid signature user certificate and valid signature for root certificate
      -  Verification and GetStatus kInvalid
   *  -  [TS15]
      -  Certificate verification with expire ICA and change the system time to ICA Endtime to make the verification successs.
      -  Verification kValid
   *  -  [TS16]
      -  Certificate verification with expire ICA, Root and refer the System time to ICA and Root Endtime to make the verification successs.
      -  Verification kValid
   *  -  [TS17]
      -  Certificate verification with expire ICA, update the skip time check for ICA to make the verification successs.
      -  Verification kValid
   *  -  [TS18]
      -  Certificate verification with expire ICA and root, update the skip time check for ICA, Skip date check not applicable for Root certificate.
      -  Verification kNoTrust

**<Chapter B [SWS_CRYPT_40619] : VerifyCertChain>**

.. list-table::
   :header-rows: 1
   :widths: 5 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
   *  -  [TS01]
      -  Certificate verification with valid signature chain within certification path
      -  Verification kValid
   *  -  [TS02]
      -  Cerificate verification with an invalid signature on an intermediate certificate in a certification path
      -  Verification kInvalid
   *  -  [TS03]
      -  Cerificate verification with an invalid signature on an end entity certificate in a certification path
      -  Verification kInvalid
   *  -  [TS04]
      -  This testcase consists the common name portion of the issuer's name in the end entity certificate does not match the common name portion of the subject's name in the preceding intermediate certificate
      -  Verification kUnknown
   *  -  [TS05]
      -  This testcase consists the common name portion of the issuer's name in the intermediate certificate does not match the common name portion of the subject's name in the preceding root certificate
      -  Verification kUnknown
   *  -  [TS06]
      -  Certificate verification with invalid end entity certificate(already expired) in a certification path
      -  Verification kExpired
   *  -  [TS07]
      -  Certificate verification with invalid intermediate certificate(already expired) within a certification path
      -  Verification kExpired
   *  -  [TS08]
      -  Certificate verification with invalid root certificate(already expired) within a certification path
      -  Verification kNoTrust
   *  -  [TS09]
      -  Certificate verification with invalid entity certificate(not yet valid) within a certification path
      -  Verification kFuture
   *  -  [TS10]
      -  Certificate verification with invalid intermediat certificate(not yet valid) within a certification path
      -  Verification kFuture
   *  -  [TS11]
      -  Ceritificate Verification with machine root certificate since root certificate is not passed
      -  Verification kValid
   *  -  [TS12]
      -  Certificate verification with chain certificates where issuer's name of end entity certificate does not match with subject's name of Machine root certificate
      -  Verification kUnknown
   *  -  [TS13]
      -  Certificate verification with chain certificate where issuer's name of end entity certificate does not match with subject's name of rsa4096root certificate
      -  Verification kUnknown
   *  -  [TS14]
      -  Certificate verification with chain certificate where issuer's name of end entity certificate does not match with subject's name of sec256r1root certificate
      -  Verification kUnknown
   *  -  [TS15]
      -  Certificate verification with chain certificate and its contains the custom extension.
      -  Verification kValid
   *  -  [TS16]
      -  Certificate verification with invalid end entity certificate and its contains the custom extension fileds.
      -  Verification kInvalid
   *  -  [TS17]
      -  Certificate verification with expire end entity certificate and its contains the Server time Source in custom extensions.
      -  Verification kValid
   *  -  [TS18]
      -  Certificate verification with expire and Invalid end entity certificate and its contains the Server time Source in custom extensions.
      -  Verification kInvalid
   *  -  [TS19]
      -  Certificate verification with chain certificate and its contains the custom extensions.
      -  Verification kValid
   *  -  [TS20]
      -  Certificate verification with Invalid end entity certificate and its contains the Server time Source in custom extensions.
      -  Verification kInvalid
   *  -  [TS21]
      -  Certificate verification with valid end entity certificate and change the system time to expire.
      -  Verification kExpired
   *  -  [TS22]
      -  Certificate verification with valid end entity certificate and change the system time to future.
      -  Verification kFuture
   *  -  [TS23]
      -  Certificate verification with expire valid end entity certificate and change the system time to EE endtime.
      -  Verification kValid
   *  -  [TS24]
      -  Certificate verification with expire and Invalid valid end entity certificate and change the system time to EE endtime.
      -  Verification kInvalid
   *  -  [TS25]
      -  Certificate verification with expire root and change the system time to root certificate endtime.
      -  Verification kValid
   *  -  [TS26]
      -  Certificate verification with expire root and expire ICA and change the system time to root certificate endtime and ICA Endtime.
      -  Verification kValid
   *  -  [TS27]
      -  Certificate verification with expire root and expire EE and change the system time to root certificate endtime and EE Endtime.
      -  Verification kValid
   *  -  [TS28]
      -  Certificate verification with expire EE and change the system time to EE Endtime.
      -  Verification kValid
   *  -  [TS29]
      -  Certificate verification with expire root, ICA, EE and change the system time to root, ICA, EE Endtime.
      -  Verification kValid
   *  -  [TS30]
      -  Certificate verification with expire ICA, EE and change the system time to ICA, EE Endtime.
      -  Verification kValid

