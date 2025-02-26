Load APIs
====================

.. test_spec:: X509LoadAPIs
    :id: TS_BT_X509LoadAPIs
    :status: accepted
    :links: TC_X509
    :tests: 
        SB_LIB_ARA_CRYPTO, 
        SB_EXE_CRYPTO_DAEMON, 
        SWS_CRYPT_40600,
        SWS_CRYPT_40601,
        SWS_CRYPT_40099,
        SWS_CRYPT_40641,
        SWS_CRYPT_40604,
        PUB_LOADX509PROVIDER,
        PUB_X509PROVIDER,
        SWS_CRYPT_EXT_00015

..
    SWS_CRYPT_40099, LoadX509Provider()  
    SWS_CRYPT_40641, LoadCertificate(ara::core::InstanceSpecifier &iSpecify)      

Qualification tests in this test specification verify the functional requirements for the Load APIs from the implementation of the x509 provider

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) :ref:`GoodCACert`
|  C2) :ref:`RandomObject`
|  C3) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_GoodCACert"

| **<Common test steps>**
|  CTS1) Load X509 Provider

**<QT-1 : Loading certificates>**

| **<Objective>**
| Verify Load apis work as expected when handling certificates present in memory

| **<Summary>**
|  Try LoadCertificate() to load a non existing certificate -> error
|  Try LoadCertificate() to load an existing certificate -> success
|  Try LoadCertificate() to load an existing item which is not a certificate -> error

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
      -  load certificate from a non existing slot (LoadCertificate() with non existing InstanceSpecifier)
      -  Returned result does not contain a uptr to a certificate (!HasValue(),CryptoErrorDomain::kUnreservedResource)
      -  SWS_CRYPT_40641
   *  -  [TS3]
      -  load certificate from a slot containing a x509 certificate (LoadCertificate() with InstanceSpecifier of C1)
      -  Returned result contains a uptr to a certificate (HasValue())
      -  SWS_CRYPT_40641
   *  -  [TS4]
      -  load certificate from a slot containing a non x509 certificate (LoadCertificate() with InstanceSpecifier of C2)
      -  Returned result does not contain a uptr to a certificate (!HasValue(),CryptoErrorDomain::kUnsupportedFormat)
      -  SWS_CRYPT_40641

**<QT-2 : Generate CertSlotConfiguration>**
| **<Objective>**
| Verify Load apis work as expected when handling generation of CertSlot configuration
| **<Summary>**
|  Try LoadCertificate() to load a non existing certificate -> error
|  Try LoadCertificate() to load an existing certificate -> success
|  Try LoadCertificate() to load an existing item which is not a certificate -> error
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
      -  load certificate from a non existing slot (LoadCertificate() with non existing InstanceSpecifier)
      -  Returned result does not contain a uptr to a certificate (!HasValue(),CryptoErrorDomain::kUnreservedResource)
      -  SWS_CRYPT_40641
   *  -  [TS3]
      -  load certificate from a slot containing a x509 certificate (LoadCertificate() with InstanceSpecifier of C3)
      -  Returned result contains a uptr to a certificate (HasValue())
      -  SWS_CRYPT_40641
   *  -  [TS4]
      -  load certificate from a slot containing a non x509 certificate (LoadCertificate() with InstanceSpecifier of C2)
      -  Returned result does not contain a uptr to a certificate (!HasValue(),CryptoErrorDomain::kUnsupportedFormat)
      -  SWS_CRYPT_40641
