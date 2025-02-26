distinguised name APIs
======================

.. test_spec:: X509DnAPIs
    :id: TS_BT_X509DnAPIs
    :status: accepted
    :links: TC_X509
    :tests: 
        SB_LIB_ARA_CRYPTO, 
        SB_EXE_CRYPTO_DAEMON, 
        SWS_CRYPT_40600,
        SWS_CRYPT_40601,
        SWS_CRYPT_40099,
        SWS_CRYPT_40611,
        SWS_CRYPT_40612,
        SWS_CRYPT_40604,
        PUB_LOADX509PROVIDER,
        PUB_X509PROVIDER
      
        
Qualification tests in this test specification verify the functional requirements for the distinguised name related APIs from the implementation of the x509 provider

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) dn = "/C=US/O=Test Certificates 2011/CN=Good CA"
|  C2) dn = "xxxxxxxxxxxxxxxxx"
|  C3) dn = "/C=US/O=Test Certificates 2011/CN=xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"

| **<Common test steps>**
|  CTS1) Load X509 Provider

**<QT-1 : Building distinguised name>**

| **<Objective>**
| Verify the API which builds a distinguised name from a StringView

| **<Summary>**
|  Try BuildDn() with incorrect format -> error
|  Try BuildDn() with unsupported length -> error
|  Try BuildDn() with well formed string view -> success
|  Try CreateEmptyDn() -> success (Value to be verified in X509PublicKeyInfo BTs)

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
      -  Build distinguished name with well formed distinguised StringView (BuildDN() with C1)
      -  Returned result contains a uptrc to a distinguised name (HasValue() => Value to be verified in X509PublicKeyInfo BTs)
      -  SWS_CRYPT_40612
   *  -  [TS3]
      -  Build distinguished name where dn argument has incorrect format (BuildDN() with C2)
      -  Returned result does not contain a uptr to a distinguised name (!HasValue(), kInvalidArgument)
      -  SWS_CRYPT_40612
   *  -  [TS4]
      -  Build distinguished name where dn argument has unsupported length (BuildDN() with C3)
      -  Returned result does not contain a uptr to a distinguised name (!HasValue(), kInvalidInputSize)
      -  SWS_CRYPT_40612
   *  -  [TS5]
      -  Create an empty X.509 Distinguished Name (CreateEmptyDn())
      -  Returned result contains a uptr to a distinguised name (HasValue() => Value to be verified in X509PublicKeyInfo BTs)
      -  SWS_CRYPT_40611
