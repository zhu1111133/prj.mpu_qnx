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
    - CryptoProvider = "wolfssl"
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
    - CryptoProvider = "wolfssl"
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
    - CryptoProvider = "wolfssl"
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
