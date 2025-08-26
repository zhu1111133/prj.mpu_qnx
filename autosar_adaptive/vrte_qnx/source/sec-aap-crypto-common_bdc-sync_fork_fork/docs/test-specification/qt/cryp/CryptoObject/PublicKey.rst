PublicKey
=========

.. test_spec:: CryptoObjectPublicKey
	:id: TS_BT_CryptoObjectPublicKey
	:status: accepted
	:tests: SB_LIB_ARA_CRYPTO, SWS_CRYPT_10200, SWS_CRYPT_10711

Qualification tests in this test specification verify the functional requirements for the PublicKey APIs from the implementation of the virtual class PublicKey.

| **<Pre-Conditions>**
| 	1) ECU started and AP machine booted with all configured apps running

| **<Configuration>**
|  C1) InstanceSpecifier = "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"
|
|  C2)
  "3082014881010082017B83017B8401018501108601038701048801038901008A01008B82012630820122300D06092A864886F70D01010105000382010F00"
  "3082010A0282010100E0B14B99CD61CD3DB9C2076668841324FA3174F33CE66FFD514394D34178D29A49493276"
  "B6777233E7D46A3E68BC7CA7E899E901D54F6DEE0749C3E48DDF68685867EE2AE66DF88EB563F6DB137A9F6B17"
  "5A112E0EDA8368E88E45EFE1CE14BC6016D52639627066AF1872C72F60B9161C1D237EEB34B0F841B3F0896F9F"
  "E0E16B0F74352D101292CC464A7E7861BBEB86F6DF6151CB265417C66C565ED8974BD8FC984D5DDFD4EB91A3D5"
  "234CE1B5467F3ADE375F802EC07293F1236EFA3068BC91B158551C875C5DC0A9D6FA321BF9421F08DEAC910E35"
  "C1C28549EE8EED8330CF70595FF70B94B49907E27698A9D911F7AC0706AFCB1A4A39FEB38B0A80490203010001"
|
|  C3)
  "3082010A0282010100E0B14B99CD61CD3DB9C2076668841324FA3174F33CE66FFD514394D34178D29A49493276"
  "B6777233E7D46A3E68BC7CA7E899E901D54F6DEE0749C3E48DDF68685867EE2AE66DF88EB563F6DB137A9F6B17"
  "5A112E0EDA8368E88E45EFE1CE14BC6016D52639627066AF1872C72F60B9161C1D237EEB34B0F841B3F0896F9F"
  "E0E16B0F74352D101292CC464A7E7861BBEB86F6DF6151CB265417C66C565ED8974BD8FC984D5DDFD4EB91A3D5"
  "234CE1B5467F3ADE375F802EC07293F1236EFA3068BC91B158551C875C5DC0A9D6FA321BF9421F08DEAC910E35"
  "C1C28549EE8EED8330CF70595FF70B94B49907E27698A9D911F7AC0706AFCB1A4A39FEB38B0A80490203010001"
|
|  C4)
  "306081010082017B83017B8401018501108601038701088801018901008A01008B4011111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111"
|
|  C5)
  "0342000411111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111"
|
|  C6)
  "304081010082017B83017B8401018501108601038701078801018901008A01008B201111111111111111111111111111111111111111111111111111111111111111"
|
|  C7)
  "0321001111111111111111111111111111111111111111111111111111111111111111"
|
|  C8)
  "304081010082017B83017B8401018501108601038701098801018901008A01008B201111111111111111111111111111111111111111111111111111111111111111"
|
|  C9)
  "0321001111111111111111111111111111111111111111111111111111111111111111"
|
|  C10)
  "E0B14B99CD61CD3DB9C2076668841324FA3174F33CE66FFD514394D34178D29A49493276"
  "B6777233E7D46A3E68BC7CA7E899E901D54F6DEE0749C3E48DDF68685867EE2AE66DF88EB563F6DB137A9F6B17"
  "5A112E0EDA8368E88E45EFE1CE14BC6016D52639627066AF1872C72F60B9161C1D237EEB34B0F841B3F0896F9F"
  "E0E16B0F74352D101292CC464A7E7861BBEB86F6DF6151CB265417C66C565ED8974BD8FC984D5DDFD4EB91A3D5"
  "234CE1B5467F3ADE375F802EC07293F1236EFA3068BC91B158551C875C5DC0A9D6FA321BF9421F08DEAC910E35"
  "C1C28549EE8EED8330CF70595FF70B94B49907E27698A9D911F7AC0706AFCB1A4A39FEB38B0A8049010001"
|
|  C11)
  "11111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111"
|
|  C12)
  "1111111111111111111111111111111111111111111111111111111111111111"
|
|  C13)
  "1111111111111111111111111111111111111111111111111111111111111111"
|
|  C14)
  "04820103"
  "E0B14B99CD61CD3DB9C2076668841324FA3174F33CE66FFD514394D34178D29A49493276B6777233E7D46A3E68BC7C"
  "A7E899E901D54F6DEE0749C3E48DDF68685867EE2AE66DF88EB563F6DB137A9F6B175A112E0EDA8368E88E45EFE1CE"
  "14BC6016D52639627066AF1872C72F60B9161C1D237EEB34B0F841B3F0896F9FE0E16B0F74352D101292CC464A7E78"
  "61BBEB86F6DF6151CB265417C66C565ED8974BD8FC984D5DDFD4EB91A3D5234CE1B5467F3ADE375F802EC07293F123"
  "6EFA3068BC91B158551C875C5DC0A9D6FA321BF9421F08DEAC910E35C1C28549EE8EED8330CF70595FF70B94B49907"
  "E27698A9D911F7AC0706AFCB1A4A39FEB38B0A8049010001"
|
|  C15)
   "044011111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111"
|
|  C16)
   "04201111111111111111111111111111111111111111111111111111111111111111"

| **<Common test steps>**
|  CTS1) Load crypto provider using InstanceSpecifier from C1)

**<QT-1 : ExportPublicly RSA public key as DER>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a RSA public key using DER format.

| **<Summary>**
| Import a RSA public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C2
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatDerEncoded
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C3
      -  Data is equal to C3
      -

**<QT-2 : ExportPublicly SECP256R1 public key as DER>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a SECP256R1 public key using DER format.

| **<Summary>**
| Import a SECP256R1 public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C4
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatDerEncoded
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C5
      -  Data is equal to C5
      -

**<QT-3 : ExportPublicly ED25519 public key as DER>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a ED25519 public key using DER format.

| **<Summary>**
| Import a ED25519 public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C6
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatDerEncoded
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C7
      -  Data is equal to C7
      -

**<QT-4 : ExportPublicly CURVE25519 public key as DER>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a CURVE25519 public key using DER format.

| **<Summary>**
| Import a CURVE25519 public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C8
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatDerEncoded
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C9
      -  Data is equal to C9
      -

**<QT-5 : ExportPublicly RSA public key as RAW>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a RSA public key using RAW format by concatenating modulus N and public exponent E.

| **<Summary>**
| Import a RSA public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C2
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatRawValueOnly
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C10
      -  Data is equal to C10
      -

**<QT-6 : ExportPublicly SECP256R1 public key as RAW>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a SECP256R1 public key using RAW format.

| **<Summary>**
| Import a SECP256R1 public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C4
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatRawValueOnly
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C11
      -  Data is equal to C11
      -

**<QT-7 : ExportPublicly ED25519 public key as RAW>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a ED25519 public key using RAW format.

| **<Summary>**
| Import a ED25519 public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C6
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatRawValueOnly
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C12
      -  Data is equal to C12
      -

**<QT-8 : ExportPublicly CURVE25519 public key as RAW>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a CURVE25519 public key using RAW format.

| **<Summary>**
| Import a CURVE25519 public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C8
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatDerEncoded
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C13
      -  Data is equal to C13

**<QT-9 : ExportPublicly RSA public key as PEM>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a RSA public key using PEM format by adding x-bytes for length of byte-array; usually 1-2 Bytes.

| **<Summary>**
| Import a RSA public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C2
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatPemEncoded
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C14
      -  Data is equal to C14
      -

**<QT-10 : ExportPublicly SECP256R1 public key as PEM>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a SECP256R1 public key using PEM format.

| **<Summary>**
| Import a SECP256R1 public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C4
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatPemEncoded
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C15
      -  Data is equal to C15
      -

**<QT-11 : ExportPublicly ED25519 public key as PEM>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a ED25519 public key using PEM format.

| **<Summary>**
| Import a ED25519 public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C6
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatPemEncoded
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C16
      -  Data is equal to C16
      -

**<QT-12 : ExportPublicly CURVE25519 public key as PEM>**

| **<Objective>**
| Verify correct behaviour of ExportPublicly() API for a CURVE25519 public key using PEM format.

| **<Summary>**
| Import a CURVE25519 public key and load it.
| ExportPublicly() that loaded key and verify that the exported data is correct.

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25
   :stub-columns: 1

   *  -  Test Step
      -  Description
      -  Pass Criteria
      -  Requirement tested
   *  -  [TS1]
      -  Create a VolatileTrustedContainer using the CryptoProvider from CTS1
      -  No errors and valid VolatileTrustedContainer instance returned
      -
   *  -  [TS2]
      -  ImportPublicObject using the CryptoProvider from CTS1, the IOInterface from TS1 and serialized data from C8
      -  No errors
      -
   *  -  [TS3]
      -  LoadPublicKey from the IOInterface from TS1 using the CryptoProvider from CTS1
      -  No errors and valid PublicKey instance returned
      -
   *  -  [TS4]
      -  ExportPublicly the PublicKey from TS3 using Serializable::kFormatPemEncoded
      -  No errors
      -
   *  -  [TS5]
      -  Compare the data from TS4 with C16
      -  Data is equal to C16
      -
