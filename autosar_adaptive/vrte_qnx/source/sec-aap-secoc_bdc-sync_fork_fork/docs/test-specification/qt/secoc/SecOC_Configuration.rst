SecOC Test Configuration
========================

.. test_conf:: Configuration data for SecOC BTs
    :id: TC_SECOC

    This configuration file describes test data for use in SecOC BTs.

.. _Complete Flow QT1 Config:

Complete Flow QT1 Config
------------------------

SecOCCryptoCfg:
    - AuthAlgo = "CMAC/AES-128"
    - CryptoProvider = "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP"
    - KeySlot = "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTKeySlot"

AuthConfig:
    - DataId = 0x25
    - AuthInfoTxLength = 64
    - FreshnessValID = 0
    - FreshnessValueLength = 64
    - FreshnessValueTxLength = 8
    - SecOCAuthenticationBuildAttempts = 10

VerifyCfg:
    - DataId = 0x25
    - AuthInfoTxLength = 64
    - FreshnessValID = 0
    - FreshnessValueLength = 64
    - FreshnessValueTxLength = 8
    - SecOCAuthenticationBuildAttempts = 10
    - SecOCAuthenticationVerifyAttempts = 10

.. _Complete Flow QT1 Message:

Complete Flow QT1 Message
------------------------

.. literalinclude:: /tests/VRTE_QT/Utils/test_util.hpp                   
   :language: c++
   :linenos:
   :start-at: authentic_pdu_440
   :end-at: }

.. _Complete Flow QT1 Expected Secured Message:

Complete Flow QT1 Expected Secured Message
-----------------------------------------

.. literalinclude:: /tests/VRTE_QT/Utils/test_util.hpp                  
   :language: c++
   :linenos:
   :start-at: secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440
   :end-at: }

.. _Complete Flow QT2 Config:

Complete Flow QT2 Config
------------------------

SecOCCryptoCfg:
    - AuthAlgo = "CMAC/AES-128"
    - CryptoProvider = "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP"
    - KeySlot = "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTKeySlot"

AuthConfig:
    - DataId = 0x1
    - AuthInfoTxLength = 64
    - FreshnessValID = 0
    - FreshnessValueLength = 64
    - FreshnessValueTxLength = 64
    - SecOCAuthenticationBuildAttempts = 10

VerifyCfg:
    - DataId = 0x1
    - AuthInfoTxLength = 64
    - FreshnessValID = 0
    - FreshnessValueLength = 64
    - FreshnessValueTxLength = 64
    - SecOCAuthenticationBuildAttempts = 10
    - SecOCAuthenticationVerifyAttempts = 10

.. _Complete Flow QT2 Message:

Complete Flow QT2 Message
-------------------------

.. literalinclude:: /tests/VRTE_QT/Utils/test_util.hpp                   
   :language: c++
   :linenos:
   :start-at: authentic_pdu_312
   :end-at: }

.. _Complete Flow QT2 Expected Secured Message:

Complete Flow QT2 Expected Secured Message
------------------------------------------

.. literalinclude:: /tests/VRTE_QT/Utils/test_util.hpp                  
   :language: c++
   :linenos:
   :start-at: secured_pdu_TxProcessing_Tx1H0A64B0F64T64_A312
   :end-at: }

.. _Complete Flow QT3 Config:

Complete Flow QT3 Config
------------------------

SecOCCryptoCfg:
    - AuthAlgo = "CMAC/AES-128"
    - CryptoProvider = "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP"
    - KeySlot = "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTKeySlot"

AuthConfig:
    - DataId = 0x1
    - AuthInfoTxLength = 64
    - FreshnessValID = 0
    - FreshnessValueLength = 8
    - FreshnessValueTxLength = 8
    - SecOCAuthenticationBuildAttempts = 10

VerifyCfg:
    - DataId = 0x1
    - AuthInfoTxLength = 64
    - FreshnessValID = 0
    - FreshnessValueLength = 8
    - FreshnessValueTxLength = 8
    - SecOCAuthenticationBuildAttempts = 10
    - SecOCAuthenticationVerifyAttempts = 10

.. _Complete Flow QT3 Message:

Complete Flow QT3 Message
-------------------------

.. literalinclude:: /tests/VRTE_QT/Utils/test_util.hpp                   
   :language: c++
   :linenos:
   :start-at: authentic_pdu_368
   :end-at: }

.. _Complete Flow QT3 Expected Secured Message:

Complete Flow QT3 Expected Secured Message
------------------------------------------

.. literalinclude:: /tests/VRTE_QT/Utils/test_util.hpp                  
   :language: c++
   :linenos:
   :start-at: secured_pdu_TxProcessing_Tx1H0A64B0F8T8_A368
   :end-at: }

.. _KeySlot Application:

KeySlot Application Type
------------------------

Identification
   - InstanceSpecifier: "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTKeySlot"

PrototypeProps
   - SlotType: kApplication
   - AlgId: kAlgIdAny
   - SlotCapacity: 256U
   - ObjectType: kSymmetricKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: true
   - ContentAllowedUsage: kAllowSignature, kAllowVerification

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kAes128
   - ObjectSize: 16U
   - ContentAllowedUsage: kAllowSignature, kAllowVerification
   - ObjectType: kSymmetricKey

Payload
   - Byte-Length: 16U
   - Value: 0x4DBFB3E63420269E1D01238EDD1FD0E7

Mapped UID 
   - 0


.. _KeySlot Machine:

KeySlot Machine Type
--------------------

Identification
   - InstanceSpecifier: "RB/VRTE/KSMAP_secoc_machineKeySlot"

PrototypeProps
   - SlotType: kMachine
   - AlgId: kAlgIdAny
   - SlotCapacity: 256U
   - ObjectType: kSymmetricKey
   - AllocateSpareSlot: false
   - AllowContentTypeChange": false
   - MaxUpdateAllowed: 100
   - ExportAllowed: true
   - ContentAllowedUsage: kAllowSignature, kAllowVerification

ContentProps
   - COUID.GeneratorUid.mQwordMs: 0x 1
   - COUID.GeneratorUid.mQwordLs: 0x 2
   - COUID.VersionStamp: 0
   - AlgId: kAes128
   - ObjectSize: 16U
   - ContentAllowedUsage: kAllowSignature, kAllowVerification
   - ObjectType: kSymmetricKey

Payload
   - Byte-Length: 16U
   - Value: 0x4DBFB3E63420269E1D01238EDD1FD0E7

Mapped UID 
   - 0


Configuration of the CryptoModuleInstantiation
--------------------

.. code-block:: xml
   
   <CRYPTO-MODULE-INSTANTIATION>
      <SHORT-NAME>CryptoModuleInstantiation_PrpClass1</SHORT-NAME>
      <ADMIN-DATA>
      <SDGS>
         <SDG GID="CryptoUsers-Stack">
            <SDG GID="COM">
            <SDX-REF DEST="PROCESS">/RB/VRTE/FlexibleSafety/Processs/SecOC_QTProcess</SDX-REF>
            </SDG>
         </SDG>
         ...
      </SDGS>
      </ADMIN-DATA>
      ...
   </CRYPTO-MODULE-INSTANTIATION>
