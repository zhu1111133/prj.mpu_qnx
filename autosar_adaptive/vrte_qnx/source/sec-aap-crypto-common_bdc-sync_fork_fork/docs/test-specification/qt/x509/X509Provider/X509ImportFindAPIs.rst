Import and Find APIs
====================

.. test_spec:: X509ImportFindAPIs
    :id: TS_BT_X509ImportFindAPIs
    :status: accepted
    :links: TC_X509
    :tests: 
        SB_LIB_ARA_CRYPTO, 
        SB_EXE_CRYPTO_DAEMON, 
        SWS_CRYPT_40600,
        SWS_CRYPT_40601,
        SWS_CRYPT_40099,
        SWS_CRYPT_40621,
        SWS_CRYPT_40635,
        SWS_CRYPT_40622,
        SWS_CRYPT_40633,
        SWS_CRYPT_40604,
        PUB_LOADX509PROVIDER,
        PUB_X509PROVIDER,
        SWS_CRYPT_EXT_00016

Qualification tests in this test specification verify the functional requirements for the import and Find APIs from the implementation of the x509 provider

| **<Pre-Conditions>**
|   1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) :ref:`EECert1`
|  C2) :ref:`EECertReadOnly`
|  C3) :ref:`ValidCertificatePathTest1EE`
|  C4)  ara::crypto::x509::Certificate::Uptr parsedCert = nullptr;


| **<Common test steps>**
|  CTS1) Load X509 Provider

**<QT_1 : Find,Import and Remove certificates in volatile memory>**

| **<Objective>**
| Verify import, remove and find apis work as expected when handling certificates imported into volatile memory

| **<Summary>**
|  Verify that CleanupVolatileStorage() cleans up the volatile storage -> success
|  Try FindCertBySn() with a non existing certificate -> error
|  Try FindCertBySn() with a certificate imported in volatile memory -> success
|  Try Import() to import a parsed certificate into volatile memory-> success
|  Try Import() to import a parsed certificate which is already in volatile memory-> error
|  Try Remove() with a existing certificate -> success
|  Try Remove() with a non existing certificate -> error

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
      -  clean up volatile storage (CleanupVolatileStorage())
      -  (success, void function)
      -  SWS_CRYPT_40635
   *  -  [TS3]
      -  Returned result does not contain a uptr (!HasValue(), CryptoErrorDomain::kUnknownIdentifier)
      -  Find certificate with S/N and DN of C3 (FindCertBySn())
   *  -  [TS4]
      -  Find certificate with S/N and DN of C3 (FindCertBySn())
      -  Returned result contains a uptr to the certificate imported
   *  -  [TS5]
      -  import the content of C4 into volatile memory (Import() with nullopt as InstanceSpecifier)
      -  import failed (!HasValue(), CryptoErrorDomain::kInvalidArgument)
      -  SWS_CRYPT_40621
   *  -  [TS6]
      -  import parsedCertificate into volatile memory (Import() with nullopt as InstanceSpecifier)
      -  import failed (!HasValue(), CryptoErrorDomain::kContentDuplication)
   *  -  [TS7]
      -  import parsedCertificate into volatile memory (Import() with nullopt as InstanceSpecifier)
      -  import performed succesully (HasValue())
   *  -  [TS8]
      -  remove parsedCertificate from volatile memory (Remove())
      -  Returned true (certificate found and deleted)
      -  SWS_CRYPT_40622
   *  -  [TS9]
      -  remove parsedCertificate from volatile memory (Remove())
      -  Returned false (certificate not found)




**<QT_2 : Find,Import and Remove certificates in persistent memory>**

| **<Objective>**
| Verify find,import and remove apis work as expected when handling certificates imported into persistent memory

| **<Summary>**
|  Try FindCertBySn() with a non existing certificate -> error
|  Try FindCertBySn() with a certificate imported in persistent memory -> success
|  Try Import() to import a parsed certificate into a read only slot in persistent memory-> error
|  Try Import() to import a parsed certificate into persistent memory-> success
|  Try Import() to import a parsed certificate which is already in persistent memory-> error
|  Try Remove() with a existing certificate -> success
|  Try Remove() with a non existing certificate -> error

.. list-table:: 
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Instantiate x509 provider (LoadX509Provider())
      -  Valid instance returned
      -  SWS_CRYPT_40099,SWS_CRYPT_40600,SWS_CRYPT_40601,SWS_CRYPT_40604
   *  -  [TS2]
      -  Find certificate with S/N and DN of C3 (FindCertBySn()) before import
      -  Returned result does not contain a uptr to certficate and  (Return false) with error(CryptoErrc::kUnknownIdentifier)
      -  SWS_CRYPT_40633
   *  -  [TS3]
      -  Find certificate with S/N and DN of C3 (FindCertBySn()) after import
      -  Returned result contains a uptr to the certificate imported
   *  -  [TS4]
      -  import the content of C4 into persistent memory (Import() with nullopt as InstanceSpecifier)
      -  import failed (!HasValue(), CryptoErrorDomain::kInvalidArgument)
      -  SWS_CRYPT_40621
   *  -  [TS5]
      -  import valid parsedCertificate into persistent memory (Import() with nullopt as InstanceSpecifier)
      -  import performed succesully (HasValue())
   *  -  [TS6]
      -  remove valid parsedCertificate from persistent memory (Remove())
      -  Returned true (certificate found and deleted)
      -  SWS_CRYPT_40622
   *  -  [TS7]
      -  remove null parsedCertificate from persistent memory (Remove())
      -  Returned false (certificate not found)
