X509DN
======

.. test_spec:: X509DN
    :id: TS_BT_X509DN
    :status: accepted
    :links: TC_X509
    :tests: 
        SB_LIB_ARA_CRYPTO, 
        SB_EXE_CRYPTO_DAEMON, 
        SWS_CRYPT_40600,
        SWS_CRYPT_40601,
        SWS_CRYPT_40400,
        SWS_CRYPT_40401,
        SWS_CRYPT_40402,
        SWS_CRYPT_40403,
        SWS_CRYPT_40412,
        SWS_CRYPT_40413,
        SWS_CRYPT_40414,
        SWS_CRYPT_40416,
        SWS_CRYPT_40411,
        SWS_CRYPT_40611,
        SWS_CRYPT_40612,
        SWS_CRYPT_40604,
        PUB_X509DN,
        PUB_LOADX509PROVIDER,
        PUB_X509OBJECT,
        SWS_CRYPT_EXT_00015

.. 
    remove comment and add here test configuration link when available
    :links: TC_xxx

Qualification tests in this test specification verify all functional requirements for the implementation of the virtual class X509DN.

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) InstanceSpecifier = "CryptoQTExecutable/RSCP_CryptoQTUser/RP_GoodCACert"
|  C2) x509DnString = "/CN=Good CA"
|  C3) attribute = static_cast<AttributeId>(0xFFFF), id = "Good CA"
|  C4) attribute = kCommonName, id = ""
|  C5) attribute = kCommonName, id = "Good CA"
|  C6) x509DnString = "/C=US/O=Test Certificates 2011/CN=Good CA"

| **<Common test steps>**
|  CTS1) Load X509 Provider

**<QT-1 : X509DN methods from X509DN object>**

| **<Objective>**
| Verify X509DN methods work as expected when called from a X509DN instance

| **<Summary>**
|  Try LoadCertificate() to load an existing certificate (Uptr) -> success
|  Try SubjectDn() or IssuerDn() to get well known instances of class X509DN -> success
|  Verify that all methods in X509DN class return the expected values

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
      -  Call SubjectDn() on the certificate
      -  Returned const X509DN& referencing **Subject DN** in C1) 
      -  SWS_CRYPT_40400
   *  -  [TS4]
      -  Call GetAttribute() on the X509DN object with AttributeId kCommonName
      -  Returned CN from **Subject DN** in C1) 
      -  SWS_CRYPT_40403, SWS_CRYPT_40413
   *  -  [TS5]
      -  Call GetAttribute() on the X509DN object with AttributeId kOrganization
      -  Returned O from **Subject DN** in C1) 
      -  SWS_CRYPT_40403, SWS_CRYPT_40413
   *  -  [TS6]
      -  Call GetAttribute() on the X509DN object with AttributeId kCountry
      -  Returned C from **Subject DN** in C1) 
      -  SWS_CRYPT_40403, SWS_CRYPT_40413
   *  -  [TS7]
      -  Call GetDnString() on the X509DN object 
      -  Returned string from **Subject DN** in C1) 
      -  SWS_CRYPT_40411
   *  -  [TS8]
      -  Call IssuerDn() on the certificate
      -  Returned const X509DN& referencing **Issuer DN** in C1) (Value to be verified in X509DN BTs)
      -  SWS_CRYPT_40400
   *  -  [TS9]
      -  Call GetAttribute() on the X509DN object with AttributeId kCommonName
      -  Returned CN from **Issuer DN** in C1) 
      -  SWS_CRYPT_40403, SWS_CRYPT_40413
   *  -  [TS10]
      -  Call GetAttribute() on the X509DN object with AttributeId kOrganization
      -  Returned O from **Issuer DN** in C1) 
      -  SWS_CRYPT_40403, SWS_CRYPT_40413
   *  -  [TS11]
      -  Call GetAttribute() on the X509DN object with AttributeId kCountry
      -  Returned C from **Issuer DN** in C1) 
      -  SWS_CRYPT_40403, SWS_CRYPT_40413
   *  -  [TS12]
      -  Call GetDnString() on the X509DN object 
      -  Returned string from **Issuer DN** in C1) 
      -  SWS_CRYPT_40411


**<QT-2 : X509DN methods from X509DN Utrp and Utrpc>**

| **<Objective>**
| Verify X509DN methods work as expected when called from a X509DN unique pointer

| **<Summary>**
|  Try BuildDn() to generate a X509DN::Uptrc -> success
|  Try CreateEmptyDn() to generate a X509DN::Uptr to an empty X509DN -> success
|  Try SubjectDn() or IssuerDn() to get well known instances of class X509DN -> success
|  Verify that all methods in X509DN class return the expected values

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
      -  build a X509DN object and get a Uptrc to it (BuildDn() with string of C2)
      -  Returned result contains a uptrc to a X509DN (HasValue())
      -  SWS_CRYPT_40402, SWS_CRYPT_40612
   *  -  [TS3]
      -  Call GetDnString() on the uptrc
      -  Returned value is the same as string of C2) 
      -  SWS_CRYPT_40411
   *  -  [TS4]
      -  create an empty X509DN object and get a Uptr to it (CreateEmptyDn())
      -  Returned result contains a uptr to a X509DN (HasValue())
      -  SWS_CRYPT_40401,SWS_CRYPT_40611
   *  -  [TS5]
      -  Call SetAttribute() on the uptr with with attribute and id of C3)
      -  Returned result invalid (!HasValue(), CryptoErrorDomain::kUnknownIdentifier)
      -  SWS_CRYPT_40414
   *  -  [TS6]
      -  Call SetAttribute() on the uptr with with attribute and id of C4)
      -  Returned result invalid (!HasValue(), CryptoErrorDomain::kUnexpectedValue)
      -  SWS_CRYPT_40414
   *  -  [TS7]
      -  Call SetAttribute() on the uptr with with attribute and id of C5)
      -  Returned value valid (HasValue())
      -  SWS_CRYPT_40414
   *  -  [TS8]
      -  Call GetDnString() on the uptrc
      -  Returned value is the same as string of C2) 
      -  SWS_CRYPT_40411
   *  -  [TS9]
      -  create an empty X509DN object and get a Uptr to it (CreateEmptyDn())
      -  Returned result contains a uptrc to a X509DN (HasValue())
      -  SWS_CRYPT_40401,SWS_CRYPT_40611
   *  -  [TS10]
      -  Call SetDn() on the uptr with with attribute and id of C6)
      -  Returned value valid (HasValue())
      -  SWS_CRYPT_40412
   *  -  [TS11]
      -  Call GetAttribute() on the X509DN object with AttributeId kCommonName
      -  Returned CN from Subject DN in C1)
      -  SWS_CRYPT_40403, SWS_CRYPT_40413
   *  -  [TS12]
      -  Call GetAttribute() on the X509DN object with AttributeId kOrganization
      -  Returned CN from Subject DN in C1)
      -  SWS_CRYPT_40403, SWS_CRYPT_40413
   *  -  [TS13]
      -  Call GetAttribute() on the X509DN object with AttributeId kCountry
      -  Returned CN from Subject DN in C1)
      -  SWS_CRYPT_40403, SWS_CRYPT_40413
   *  -  [TS14]
      -  Call GetDnString() on the uptrc
      -  Returned value is the same as string of C6) 
      -  SWS_CRYPT_40411
