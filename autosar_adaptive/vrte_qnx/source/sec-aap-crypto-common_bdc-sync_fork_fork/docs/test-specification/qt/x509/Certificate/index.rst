X509Object, X509BasicCertInfo & X509Certificate
===============================================

.. test_spec:: X509Certificate
    :id: TS_BT_X509Certificate
    :status: accepted
    :links: TC_X509
    :tests: 
        SB_LIB_ARA_CRYPTO, 
        SB_EXE_CRYPTO_DAEMON, 
        SWS_CRYPT_40600,
        SWS_CRYPT_40601,
        SWS_CRYPT_40900, 
        SWS_CRYPT_40911,
        SWS_CRYPT_40100,
        SWS_CRYPT_40112,
        SWS_CRYPT_EXT_00004,
        SWS_CRYPT_40101,
        SWS_CRYPT_40200,
        SWS_CRYPT_40202,
        SWS_CRYPT_40201,
        SWS_CRYPT_40217,
        SWS_CRYPT_40215,
        SWS_CRYPT_40213,
        SWS_CRYPT_40216,
        SWS_CRYPT_40214,
        SWS_CRYPT_40218,
        SWS_CRYPT_40211,
        SWS_CRYPT_30226, 
        SWS_CRYPT_30227,
        SWS_CRYPT_40604,
        PUB_CERTIFICATE,
        PUB_BASICCERTINFO,
        PUB_LOADX509PROVIDER,
        PUB_X509OBJECT,
        SWS_CRYPT_EXT_00015,
        SWS_CRYPT_10711
    :tags: test_req_based
        
    
Qualification tests in this test specification verify all functional requirements for the 
implementation of the virtual class X509Certificate and the requirements implemented in 
X509Certificate inherited from X509Object and X509BasicCertInfo.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) :ref:`GoodCACert`
|  C2) :ref:`ValidCertificatePathTest1EE`

| **<Common test steps>**
|  CTS1) Load X509 Provider

**<QT-1 : Certificate methods from Utpr>**

| **<Objective>**
| Verify Certificate methods work as expected when called from a Uptr

| **<Summary>**
|  Try LoadCertificate() to load an existing certificate (Uptr) -> success
|  Verify that all methods in Certificate class return the expected values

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
      -  load certificate from a slot (LoadCertificate() with InstanceSpecifier of C1)
      -  Returned result contains a uptr to a certificate (HasValue())
      -  SWS_CRYPT_40200, SWS_CRYPT_40201
   *  -  [TS3]
      -  Call Version() on the certificate
      -  Returned result as **Version** in C1) 
      -  SWS_CRYPT_40211
   *  -  [TS4]
      -  Call SubjectPubKey() on the certificate
      -  Returned X509PublicKeyInfo& to the public key in C1) (Value to be verified in X509PublicKeyInfo BTs)
      -  SWS_CRYPT_EXT_00004
   *  -  [TS5]
      -  Call SubjectDn() on the certificate
      -  Returned reference to **Subject DN** in C1) (Value to be verified in X509DN BTs)
      -  SWS_CRYPT_40100, SWS_CRYPT_40112
   *  -  [TS6]
      -  Call IssuerDn() on the certificate
      -  Returned reference to **Issuer DN** in C1) (Value to be verified in X509DN BTs)
      -  SWS_CRYPT_40213
   *  -  [TS7]
      -  Call StartTime() on the certificate
      -  Returned result as **Valid From** in C1) 
      -  SWS_CRYPT_40214
   *  -  [TS8]
      -  Call EndTime() on the certificate
      -  Returned result as **Valid To** in C1) 
      -  SWS_CRYPT_40215
   *  -  [TS9]
      -  Call SerialNumber() on the certificate
      -  Returned result as **Serial Number** in C1) 
      -  SWS_CRYPT_40216
   *  -  [TS10]
      -  Call AuthorityKeyId() on the certificate
      -  Returned result as **Authority Key Identifier** in C1) 
      -  SWS_CRYPT_40217
   *  -  [TS11]
      -  Call SubjectKeyId() on the certificate
      -  Returned result as **Subject Key Identifier** in C1) 
      -  SWS_CRYPT_40218

**<QT-2 : Certificate methods from Utprc>**

| **<Objective>**
| Verify Certificate methods work as expected when called from a Uptrc

| **<Summary>**
|  Try FindCertBySn() to find an existing certificate (Uptrc) -> success
|  Verify that all methods in Certificate class return the expected values

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider()), Parse and import C2) in volatile memory
      -  Valid instance returned, certificate parsing and import succeeded
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  Find certificate with S/N and DN of C2 (FindCertBySn())
      -  Returned result contains a uptrc to a certificate (HasValue())
      -  SWS_CRYPT_40200, SWS_CRYPT_40202
   *  -  [TS3]
      -  Call Version() on the certificate
      -  Returned result as **Version** in C2) 
      -  SWS_CRYPT_40211
   *  -  [TS4]
      -  Call SubjectPubKey() on the certificate
      -  Returned X509PublicKeyInfo& to the public key in C2) (Value to be verified in X509PublicKeyInfo BTs)
      -  SWS_CRYPT_EXT_00004
   *  -  [TS5]
      -  Call SubjectDn() on the certificate
      -  Returned Utprc to **Subject DN** in C2) (Value to be verified in X509DN BTs)
      -  SWS_CRYPT_40112
   *  -  [TS6]
      -  Call IssuerDn() on the certificate
      -  Returned Utprc to **Issuer DN** in C2) (Value to be verified in X509DN BTs)
      -  SWS_CRYPT_40213
   *  -  [TS7]
      -  Call StartTime() on the certificate
      -  Returned result as **Valid From** in C2) 
      -  SWS_CRYPT_40214
   *  -  [TS8]
      -  Call EndTime() on the certificate
      -  Returned result as **Valid To** in C2) 
      -  SWS_CRYPT_40215
   *  -  [TS9]
      -  Call SerialNumber() on the certificate
      -  Returned result as **Serial Number** in C2) 
      -  SWS_CRYPT_40216
   *  -  [TS10]
      -  Call AuthorityKeyId() on the certificate
      -  Returned result as **Authority Key Identifier** in C2) 
      -  SWS_CRYPT_40217
   *  -  [TS11]
      -  Call SubjectKeyId() on the certificate
      -  Returned result as **Subject Key Identifier** in C2) 
      -  SWS_CRYPT_40218

**<QT-3 : MyProvider>**

|  Try LoadCertificate() to load an existing certificate (Uptr) -> success
|  Use MyProvider method of certificate for some X509Provider operation -> success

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
      -  load certificate from a slot (LoadCertificate() with InstanceSpecifier of C1)
      -  Returned result contains a uptr to a certificate (HasValue())
      -  SWS_CRYPT_40201
   *  -  [TS3]
      -  Using the MyProvider method of [TS2], Parse and import C2) in volatile memory and Find certificate with S/N and DN of C2 (MyProvider().FindCertBySn())
      -  Returned result contains a uptrc to a certificate (HasValue())
      -  SWS_CRYPT_40900, SWS_CRYPT_40911

**<QT-4 : ExportPublicly>**

|  Try LoadCertificate() to load an existing certificate (Uptr) -> success
|  Export certificate from a slot in a PEM format -> success
|  Export certificate from a slot in a DER format -> success
|  Export certificate from a slot in a RAW format, its return the kUnsupportedFormat error -> success
|  Export certificate from a slot in a Default format, its return the kUnsupportedFormat error -> success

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
      -  load certificate from a slot (LoadCertificate() with InstanceSpecifier of C1)
      -  Returned result contains a uptr to a certificate (HasValue())
      -  SWS_CRYPT_40201
   *  -  [TS3]
      -  Export certificate from a slot with PEM format
      -  Returned result contains a byes of certificate (HasValue())
      -  SWS_CRYPT_10711
   *  -  [TS4]
      -  Export certificate from a slot with DER format
      -  Returned result contains a byes of certificate (HasValue())
      -  SWS_CRYPT_10711
   *  -  [TS5]
      -  Export certificate from a slot with RAW format
      -  Returned result as kUnsupportedFormat
      -  SWS_CRYPT_10711
   *  -  [TS6]
      -  Export certificate from a slot with Default format
      -  Returned result as kUnsupportedFormat
      -  SWS_CRYPT_10711
