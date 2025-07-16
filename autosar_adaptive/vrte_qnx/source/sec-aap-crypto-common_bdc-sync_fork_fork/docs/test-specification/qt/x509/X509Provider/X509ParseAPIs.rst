Certificate parsing APIs
========================

.. test_spec:: X509Parse
    :id: TS_BT_X509Parse
    :status: accepted
    :links: TC_X509
    :tests:
        SB_LIB_ARA_CRYPTO,
        SB_EXE_CRYPTO_DAEMON,
        SWS_CRYPT_40600,
        SWS_CRYPT_40601,
        SWS_CRYPT_40099,
        SWS_CRYPT_40614,
        SWS_CRYPT_20004,
        SWS_CRYPT_40604,
        SWS_CRYPT_40113,
        SWS_CRYPT_40914,
        SWS_CRYPT_40915,
        SWS_CRYPT_40943,
        PUB_LOADX509PROVIDER,
        PUB_X509PROVIDER
    :tags: test_req_based

    Qualification tests in this test specification verify functional requirements for the implementation of the function ParseCert in virtual class X509Provider

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running
|   2) x509Provider instantiated

| **<Configuration>**

| C1) DER Encoding of TrustAnchorRootCertificate

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Parse.cpp
   :start-at: kC1_TrustAnchorRootCertificateDer
   :end-at: ;

| C2) PEM Encoding of TrustAnchorRootCertificate

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Parse.cpp
   :start-at: kC2_TrustAnchorRootCertificatePem
   :end-at: ;

| C3) DER Encoding of :ref:`GoodCACert`

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Parse.cpp
   :start-at: kC3_GoodCACertDer
   :end-at: ;

| C4)  DER Encoded End Entity Certificate

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Parse.cpp
   :start-at: kC4_ValidEndEntityCertificateDer
   :end-at: ;

| C5) DER Format

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Parse.cpp
   :start-at: kC5_DerSerializationFormatId
   :end-at: ;

| C6) PEM Format

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Parse.cpp
   :start-at: kC6_PemSerializationFormatId
   :end-at: ;

| C7) Invalid Data Blob

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Parse.cpp
   :start-at: kC7_InvalidCertData
   :end-at: ;

| C8) valid Custom Extensions Data Blob

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Parse.cpp
   :start-at: kC8_ValidExtensionCertificateDer
   :end-at: ;

| C9) Invalid Custom Extensions Data Blob

.. literalinclude:: /tests/VRTE_BT/QT_TESTS_SPEC/X509Provider/X509Parse.cpp
   :start-at: kC9_InvalidExtensionCertificateDer
   :end-at: ;

| **<Current Limitations>**
|  1) No known limitations

**<QT1_ParseCert_for_RSASelfSignedCertificateDer>**

| **<Objective>**
| Parse a RSA Self Signed Certificate in Der format.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C1) as the certificate data and C5) as the cert format.
| Verify that the parsed certificate is in specific syntax of X.509 certificates as per virtual class Certificate.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C1) with format C5) (ParseCert()) => parsedCertificate
      -  Valid certificate uptr returned
      -  SWS_CRYPT_40614
   *  -  [TS3]
      -  Verify that parsedCertificate is as per syntax of x509 certificates
      -  cert Members/ Contents for the virtual class ara:crypto:x509:Certificate as per syntax of x509 cert is avaialable.(Verify for IssuerDn, SubjectDn, AuthorityKeyId, SubjectKeyId, StartTime, EndTime, SerialNumber, X509Version, IsCA)
      -  SWS_CRYPT_20004, SWS_CRYPT_40113

**<QT2_ParseCert_for_RSASelfSignedCertificatePem>**

| **<Objective>**
| Parse a RSA Self Signed Certificate in Pem format.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C2) as the certificate data and C6) as the cert format.
| Verify that the parsed certificate is in specific syntax of X.509 certificates as per virtual class Certificate.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C2) with format C6) (ParseCert()) => parsedCertificate
      -  Valid certificate uptr returned
      -  SWS_CRYPT_40614
   *  -  [TS3]
      -  Verify that the parsed certificate is as per syntax of x509 certificates
      -  cert Members/ Contents for the virtual class ara:crypto:x509:Certificate as per syntax of x509 cert is avaialable.(Verify for IssuerDn, SubjectDn, AuthorityKeyId, SubjectKeyId, StartTime, EndTime, SerialNumber, X509Version, IsCA)
      -  SWS_CRYPT_20004, SWS_CRYPT_40113

**<QT3_ParseCert_for_GoodCertificateDer>**

| **<Objective>**
| Parse a CA Certificate in Der format.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C3) as the certificate data and C5) as the cert format.
| Verify that the parsed certificate is in specific syntax of X.509 certificates as per virtual class Certificate.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C3) with format C5) (ParseCert()) => parsedCertificate
      -  Valid certificate uptr returned
      -  SWS_CRYPT_40614
   *  -  [TS3]
      -  Verify that the parsed certificate is as per syntax of x509 certificates
      -  cert Members/ Contents for the virtual class ara:crypto:x509:Certificate as per syntax of x509 cert is avaialable.(Verify for IssuerDn, SubjectDn, AuthorityKeyId, SubjectKeyId, StartTime, EndTime, SerialNumber, X509Version, IsCA)
      -  SWS_CRYPT_20004, SWS_CRYPT_40113

**<QT4_ParseCert_for_ValidEndEntityCertificate>**

| **<Objective>**
| Parse a Valid End Entity Certificate in Pem format.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C4) as the certificate data and C5) as the cert format.
| Verify that the parsed certificate is in specific syntax of X.509 certificates as per virtual class Certificate.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C4) with format C5) (ParseCert()) => parsedCertificate
      -  Valid certificate uptr returned
      -  SWS_CRYPT_40614
   *  -  [TS3]
      -  Verify that the parsed certificate is as per syntax of x509 certificates
      -  cert Members/ Contents for the virtual class ara:crypto:x509:Certificate as per syntax of x509 cert is avaialable.(Verify for IssuerDn, SubjectDn, AuthorityKeyId, SubjectKeyId, StartTime, EndTime, SerialNumber, X509Version, IsCA)
      -  SWS_CRYPT_20004, SWS_CRYPT_40113

**<QT5_ParseCert_Failed>**

| **<Objective>**
| Verify, that invalid data is detected when parsing a certificate.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C7) as the certificate data and C5) as the cert format.
| Verify that the parsed certificate returns the appropriate error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C7) with format C5) (ParseCert()) => parsedCertificate
      -  The returned result shall contain an kInvalidArgument error.
      -  SWS_CRYPT_40614

**<QT6_ParseCert_PEM_Format_Failed>**

| **<Objective>**
| Verify, that invalid Pem format data is detected when parsing a certificate.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C1) as the certificate data and C6) as the cert format.
| Verify that the parsed certificate returns the appropriate error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C1) with format C6) (ParseCert()) => parsedCertificate
      -  The returned result shall contain an kInsufficientResource error.
      -  SWS_CRYPT_40614

**<QT7_ParseCustomCertExtensionsForAllOid_ParsingSuccess>**

| **<Objective>**
| Parse a Valid Custom Extension Certificate in DER format.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C8) as the certificate data and C5) as the cert format.
| Verify that the extensions of the provided certificate and calls the corresponding callbacks of the provided customExtensionsParser for each parsed ASN.1 element

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C8) with format C5) (ParseCert()) => parsedCertificate
      -  Valid certificate uptr returned
      -  SWS_CRYPT_40614
   *  -  [TS3]
      -  Verify that the parsed certificate has valid Extensions
      -  calls the corresponding callbacks of the provided customExtensionsParser for each parsed ASN.1 element.
      -  SWS_CRYPT_40914,SWS_CRYPT_40943

**<QT8_ParseCustomCertExtensionsForAllOid_ParsingFailed>**

| **<Objective>**
| Verify, that Invalid Custom Extensions Certificate is detected when parsing a certificate.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C9) as the certificate data and C5) as the cert format.
| Verify that the parsing the extensions fails or calling one of the callback returns an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C9) with format C5) (ParseCert()) => parsedCertificate
      -  Valid certificate uptr returned
      -  SWS_CRYPT_40614
   *  -  [TS3]
      -  Verify that the parsed certificate has Invalid Extension.
      -  If any call to one of the callbacks returns an error, the parsing stops and returns kRuntimeFault.
      -  SWS_CRYPT_40914,SWS_CRYPT_40943

**<QT9_ParseCustomCertExtensionsWithProvideOid_ParsingSuccess>**

| **<Objective>**
| Parse a Valid Custom Extension Certificate with provided oid.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C8) as the certificate data and C5) as the cert format.
| Verify that the extensions of the provided certificate and calls the corresponding callbacks of the provided customExtensionsParser for each parsed ASN.1 element

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C8) with format C5) (ParseCert()) => parsedCertificate
      -  Valid certificate uptr returned
      -  SWS_CRYPT_40614
   *  -  [TS3]
      -  Verify that the parsed certificate has provided oid.
      -  calls the corresponding callbacks of the provided customExtensionsParser for each parsed ASN.1 element.
      -  SWS_CRYPT_40915,SWS_CRYPT_40943

**<QT10_ParseCustomCertExtensionsWithProvideOid_ParsingFailed>**

| **<Objective>**
| Verify, that Invalid Custom Extensions Certificate is detected when parsing a certificate with provided oid.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C9) as the certificate data and C5) as the cert format.
| Verify that the parsing the extensions fails or calling one of the callback returns an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C9) with format C5) (ParseCert()) => parsedCertificate
      -  Valid certificate uptr returned
      -  SWS_CRYPT_40614
   *  -  [TS3]
      -  Verify that the parsed certificate has Invalid Extension.
      -  If any call to one of the callbacks returns an error, the parsing stops and returns kRuntimeFault.
      -  SWS_CRYPT_40915,SWS_CRYPT_40943

**<QT11_ParseCustomCertExtensionsWithProvideOid_NotFound_Failed>**

| **<Objective>**
| Verify, that the ertificate doesn’t contain an extension with the provided Oid.

| **<Summary>**
| Use the loaded x509Provider and Call ParseCert with C8) as the certificate data and C5) as the cert format.
| Verify that the certificate doesn’t contain an extension with the provided Oid and returns an error.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  parse certificate C8) with format C5) (ParseCert()) => parsedCertificate
      -  Valid certificate uptr returned
      -  SWS_CRYPT_40614
   *  -  [TS3]
      -  Verify that the certificate doesn’t contain an extension with the provided Oid.
      -  returns an error kUnexpectedValue.
      -  SWS_CRYPT_40915,SWS_CRYPT_40943
