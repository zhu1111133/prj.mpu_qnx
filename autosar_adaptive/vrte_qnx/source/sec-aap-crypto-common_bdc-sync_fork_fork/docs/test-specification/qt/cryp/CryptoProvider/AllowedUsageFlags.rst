AllowedUsageFlags
==================================================

.. test_spec:: AllowedUsageFlags
	:id: TS_BT_AllowedUsageFlags
	:status: accepted
	:tests: SB_LIB_ARA_CRYPTO, SB_EXE_CRYPTO_DAEMON, SWS_CRYPT_00005, SWS_CRYPT_00009, SWS_CRYPT_40970, SWS_CRYPT_13100, SWS_CRYPT_13101, SWS_CRYPT_13102, SWS_CRYPT_13103, SWS_CRYPT_13104, SWS_CRYPT_13105, SWS_CRYPT_13106, SWS_CRYPT_13107, SWS_CRYPT_13108, SWS_CRYPT_13109, SWS_CRYPT_13110, SWS_CRYPT_13111, SWS_CRYPT_13112, SWS_CRYPT_13113, SWS_CRYPT_13114, SWS_CRYPT_13115, SWS_CRYPT_13116, SWS_CRYPT_13117, SWS_CRYPT_13118, SWS_CRYPT_13119, SWS_CRYPT_13120, SWS_CRYPT_13121, SWS_CRYPT_13122, SWS_CRYPT_24811, SWS_CRYPT_24801, SWS_CRYPT_20711

Qualification tests in this test specification verify the functional requirements for each AllowedUsageFlag.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running
| 	2) CryptoProvider instantiated

| **<Configuration>**
|	C1) StringView AlgId = "AES-128"
|	C2) AllowedUsageFlags = kAllowPrototypedOnly
|	C3) AllowedUsageFlags = kAllowDataEncryption
|	C4) AllowedUsageFlags = kAllowDataDecryption
|	C5) AllowedUsageFlags = kAllowSignature
|	C6) AllowedUsageFlags = kAllowVerification
|	C7) AllowedUsageFlags = kAllowKeyAgreement
|	C8) AllowedUsageFlags = kAllowKeyDiversify
|	C9) AllowedUsageFlags = kAllowRngInit
|	C10) AllowedUsageFlags = kAllowKdfMaterial
|	C11) AllowedUsageFlags = kAllowKeyExporting
|	C12) AllowedUsageFlags = kAllowKeyImporting
|	C13) AllowedUsageFlags = kAllowExport
|	C14) AllowedUsageFlags = kAllowExactModeOnly
|	C15) AllowedUsageFlags = kAllowDerivedDataEncryption
|	C16) AllowedUsageFlags = kAllowDerivedDataDecryption
|	C17) AllowedUsageFlags = kAllowDerivedSignature
|	C18) AllowedUsageFlags = kAllowDerivedVerification
|	C19) AllowedUsageFlags = kAllowDerivedKeyDiversify
|	C20) AllowedUsageFlags = kAllowDerivedRngInit
|	C21) AllowedUsageFlags = kAllowDerivedKdfMaterial
|	C22) AllowedUsageFlags = kAllowDerivedKeyExporting
|	C23) AllowedUsageFlags = kAllowDerivedKeyImporting
|	C24) AllowedUsageFlags = kAllowDerivedExactModeOnly
|	C25) AllowedUsageFlags = kAllowKdfMaterialAnyUsage
| 	C26) InstanceSpecifier = “wolfssl”

**<QT-1 : AllowedUsageFlags - Generate a key with specific AllowedUsageFlag>**

| **<Objective>**
| Verify if each instance of AllowedUsageFlag is correctly generated.

| **<Summary>**
| Instantiate a CryptoProvider and generate a SymmetricKey with a specific AllowedUsageFlag.
| Verify if the generated SymmetricKey`s AllowedUsageFlag matches the expected AllowedUsageFlag.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1
   
   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a CryptoProvider -> LoadCryptoProvider(C26)
      -  Valid instance of CryptoProvider returned
      -  [SWS_CRYPT_00005], [SWS_CRYPT_00009]
   *  -  [TS2]
      -  Generate an AlgId using the CryptoProvider from TS1 and C1 -> CryptoProvider::ConvertToAlgId(C1)
      -  Valid AlgId returned
      -  [SWS_CRYPT_40970], [SWS_CRYPT_20711]
   *  -  [TS3]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C2 -> CryptoProvider->GenerateSymmetricKey(TS2, C2)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C2 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13100], [SWS_CRYPT_24811], [SWS_CRYPT_24801]
   *  -  [TS4]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C3 -> CryptoProvider->GenerateSymmetricKey(TS2, C3)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C3 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13101], [SWS_CRYPT_24811]
   *  -  [TS5]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C4 -> CryptoProvider->GenerateSymmetricKey(TS2, C4)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C4 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13102], [SWS_CRYPT_24811]
   *  -  [TS6]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C5 -> CryptoProvider->GenerateSymmetricKey(TS2, C5)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C5 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13103], [SWS_CRYPT_24811]
   *  -  [TS7]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C6 -> CryptoProvider->GenerateSymmetricKey(TS2, C6)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C6 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13104], [SWS_CRYPT_24811]
   *  -  [TS8]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C7 -> CryptoProvider->GenerateSymmetricKey(TS2, C7)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C7 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13105], [SWS_CRYPT_24811]
   *  -  [TS9]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C8 -> CryptoProvider->GenerateSymmetricKey(TS2, C8)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C8 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13106], [SWS_CRYPT_24811]
   *  -  [TS10]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C9 -> CryptoProvider->GenerateSymmetricKey(TS2, C9)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C9 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13107], [SWS_CRYPT_24811]
   *  -  [TS11]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C10 -> CryptoProvider->GenerateSymmetricKey(TS2, C10)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C10 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13108], [SWS_CRYPT_24811]
   *  -  [TS12]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C11 -> CryptoProvider->GenerateSymmetricKey(TS2, C11)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C11 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13109], [SWS_CRYPT_24811]
   *  -  [TS13]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C12 -> CryptoProvider->GenerateSymmetricKey(TS2, C12)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C12 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13110], [SWS_CRYPT_24811]
   *  -  [TS14]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C13 -> CryptoProvider->GenerateSymmetricKey(TS2, C13)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C13 (hint: use SymmetricKey::GetAllowedUsage)
      -  , [SWS_CRYPT_24811]
   *  -  [TS15]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C14 -> CryptoProvider->GenerateSymmetricKey(TS2, C14)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C14 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13111], [SWS_CRYPT_24811]
   *  -  [TS16]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C15 -> CryptoProvider->GenerateSymmetricKey(TS2, C15)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C15 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13112], [SWS_CRYPT_24811]
   *  -  [TS17]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C16 -> CryptoProvider->GenerateSymmetricKey(TS2, C16)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C16 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13113], [SWS_CRYPT_24811]
   *  -  [TS18]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C17 -> CryptoProvider->GenerateSymmetricKey(TS2, C17)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C17 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13114], [SWS_CRYPT_24811]
   *  -  [TS19]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C18 -> CryptoProvider->GenerateSymmetricKey(TS2, C18)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C18 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13115], [SWS_CRYPT_24811]
   *  -  [TS20]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C19 -> CryptoProvider->GenerateSymmetricKey(TS2, C19)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C19 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13116], [SWS_CRYPT_24811]
   *  -  [TS21]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C20 -> CryptoProvider->GenerateSymmetricKey(TS2, C20)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C20 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13117], [SWS_CRYPT_24811]
   *  -  [TS22]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C21 -> CryptoProvider->GenerateSymmetricKey(TS2, C21)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C21 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13118], [SWS_CRYPT_24811]
   *  -  [TS23]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C22 -> CryptoProvider->GenerateSymmetricKey(TS2, C22)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C22 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13119], [SWS_CRYPT_24811]
   *  -  [TS24]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C23 -> CryptoProvider->GenerateSymmetricKey(TS2, C23)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C23 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13120], [SWS_CRYPT_24811]
   *  -  [TS25]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C24 -> CryptoProvider->GenerateSymmetricKey(TS2, C24)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C24 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13121], [SWS_CRYPT_24811]
   *  -  [TS26]
      -  Generate a SymmetricKey with the AlgId from TS2 and the flags from C25 -> CryptoProvider->GenerateSymmetricKey(TS2, C25)
      -  Valid SymmetricKey returned with AllowedUsgeFlag that matchtes the AllowedUsageFlag from C25 (hint: use SymmetricKey::GetAllowedUsage)
      -  [SWS_CRYPT_13122], [SWS_CRYPT_24811]
