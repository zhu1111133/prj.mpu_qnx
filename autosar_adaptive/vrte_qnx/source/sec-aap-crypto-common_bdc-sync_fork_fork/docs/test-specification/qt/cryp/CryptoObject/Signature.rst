Signature
=========

.. test_spec:: CryptoObjectSignature
	:id: TS_BT_CryptoObjectSignature
	:status: accepted
	:tests: SB_LIB_ARA_CRYPTO, SWS_CRYPT_10200, SWS_CRYPT_10711

Qualification tests in this test specification verify the functional requirements for the Signature APIs from the implementation of the virtual class Signature.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|
|  C2) StringView = "RSA-2048"
|
|  C3) StringView = "SHA-256"
|
|  C4) StringView = "RSASSA/PKCS1-v1_5,SHA-256,RSA-2048"
|
|  C5) AllowedUsageFlags = kAllowSignature
|
|  C6)
  "bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603d81e376d"
  "ac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e624cbb24"
  "f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d0fd1cddb4a"
  "3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b77629d1a7e8"
  "f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99a816d142c1"
  "55fe91c93c38f928fb1558e3743d545ec3cf8ff4b8"
|  
|  C7) StringView = "ECDSA/SECP256R1/SHA-256"
|
|  C8) 
  "98a70222f0b8121aa9d30f813d683f809e462b469c7ff87639499bb94e6dae4131f85042463c2a355a2003d062adf5"
  "aaa10b8c61e636062aaad11c2a26083406"
|  
|  C9) StringView = "SECP256R1"
|
|  C10)
  "304502210098a70222f0b8121aa9d30f813d683f809e462b469c7ff87639499bb94e6dae41022031f85042463c2a35"
  "5a2003d062adf5aaa10b8c61e636062aaad11c2a26083406"
|  
|  C11)
  "0382010100bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f6"
  "03d81e376dac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad"
  "9e624cbb24f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d"
  "0fd1cddb4a3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b7"
  "7629d1a7e8f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99"
  "a816d142c155fe91c93c38f928fb1558e3743d545ec3cf8ff4b8"
|  
|  C12)
  "04820100bd4d7db1d17c3f56062a1dd4307d939ddd403cbf04b0866603541fa8de37ce80bf06d796efdead6963f603"
  "d81e376dac20454c4964c1e6fa347c8dd7684215580779be97f94c8279efd0169ea0cfdd282d3538bafe067ff5ad9e"
  "624cbb24f42f1811287fda0903afd3b516875a8ebdbc81b4a63286a35bd66156f657f110b9909e983043133cbf0d0f"
  "d1cddb4a3e1fe0962e412af91682e44262869524c92557f5d8fb385fa16e87304aaf534e90d256684600381770b776"
  "29d1a7e8f4cbc9f956a1e0d2e41bf57207c677abf6f38094ed0e6ad4810d49eb09b51ed29ad6087f72ee019a4f99a8"
  "16d142c155fe91c93c38f928fb1558e3743d545ec3cf8ff4b8")

| **<Common test steps>**
|  CTS1) Load crypto provider using InstanceSpecifier from C1)

**<QT-1 : ExportPublicly Signature as RAW>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for Signature using RAW format.

| **<Summary>**
| Generate a signature and load it.
| ExportPublicly() the signature in raw format and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Using crypto provider from CTS1 generate a private key by calling GeneratePrivateKey() with C2 and C5
      -  No errors and valid Private key instance returned
      -
   *  -  [TS2]
      -  Using crypto provider from CTS1 create a signature by calling CreateSignature() with C4, C6, the key from TS1 and C3
      -  No errors and valid Signature instance returned
      -
   *  -  [TS3]
      -  ExportPublicly the Signature from TS2 using Serializable::kFormatRawValueOnly
      -  No errors 
      -
   *  -  [TS4]
      -  Compare the data from TS3 with C6
      -  Data is equal to C3
      -
      
**<QT-2 : ExportPublicly SECP256R1 Signature as DER>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for SECP256R1 Signature using DER format.

| **<Summary>**
| Generate a signature and load it.
| ExportPublicly() the signature in DER format and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Using crypto provider from CTS1 generate a private key by calling GeneratePrivateKey() with C9 and C5
      -  No errors and valid Private key instance returned
      -
   *  -  [TS2]
      -  Using crypto provider from CTS1 create a signature by calling CreateSignature() with C7, C8, the key from TS1 and C3
      -  No errors and valid Signature instance returned
      -
   *  -  [TS3]
      -  ExportPublicly the Signature from TS2 using Serializable::kFormatDerEncoded
      -  No errors 
      -
   *  -  [TS4]
      -  Compare the data from TS3 with C10
      -  Data is equal to C10
      -
      
**<QT-3 : ExportPublicly Signatures as DER>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for Signature using DER format.

| **<Summary>**
| Generate a signature and load it.
| ExportPublicly() the signature in DER format and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Using crypto provider from CTS1 generate a private key by calling GeneratePrivateKey() with C2 and C5
      -  No errors and valid Private key instance returned
      -
   *  -  [TS2]
      -  Using crypto provider from CTS1 create a signature by calling CreateSignature() with C4, C6, the key from TS1 and C3
      -  No errors and valid Signature instance returned
      -
   *  -  [TS3]
      -  ExportPublicly the Signature from TS2 using Serializable::kFormatDerEncoded
      -  No errors 
      -
   *  -  [TS4]
      -  Compare the data from TS3 with C11
      -  Data is equal to C11
      -
      
**<QT-4 : ExportPublicly Signatures as PEM>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for Signature using PEM format.

| **<Summary>**
| Generate a signature and load it.
| ExportPublicly() the signature in PEM format and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Using crypto provider from CTS1 generate a private key by calling GeneratePrivateKey() with C2 and C5
      -  No errors and valid Private key instance returned
      -
   *  -  [TS2]
      -  Using crypto provider from CTS1 create a signature by calling CreateSignature() with C4, C6, the key from TS1 and C3
      -  No errors and valid Signature instance returned
      -
   *  -  [TS3]
      -  ExportPublicly the Signature from TS2 using Serializable::kFormatPemEncoded
      -  No errors 
      -
   *  -  [TS4]
      -  Compare the data from TS3 with C12
      -  Data is equal to C12
      -
