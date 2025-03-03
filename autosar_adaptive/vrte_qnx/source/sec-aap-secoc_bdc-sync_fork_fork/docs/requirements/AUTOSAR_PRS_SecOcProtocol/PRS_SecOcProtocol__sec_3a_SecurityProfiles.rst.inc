Security Profiles
=================


Overview of security profiles
-----------------------------

The specification of the module Secure Onboard Communication allows different configurations for which cryptographic
algorithms and modes to use for the `MAC`_ calculation and how the truncation of the `MAC`_ and freshness value (if
applicable) shall be done. The security profiles provide a consistent set of values for a subset of configuration
parameters that are relevant for the configuration of Secure Onboard Communication.

.. sw_req:: PRS_SecOc_00600
   :id: PRS_SECOC_00600
   :status: rejected
   :safety_level: QM
   :reject_reason: Security profiles configuration is not present in TPS manifest

   Each Security Profile shall provide the configuration values for the authentication algorithm (parameter
   *algorithmFamily*, *algorithmMode* and *algorithmSecondaryFamily* in *CryptoServicePrimitive*\ ), length of freshness
   Value, if applicable (parameter ``SecOCFreshnessValueLength``\ ), length of truncated Freshness Value (parameter
   ``SecOCFreshnessValueTruncLength``\ ), length of truncated `MAC`_ (parameter ``SecOCAuthInfoTruncLength``\ ), and a
   description of the profile.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00600
      
      <Verification criteria text>

   .. note::
      Necessary security profile configuration can be passed by COM during SecOC instantiation
   

SecOC Profile 1 (or 24Bit-CMAC-8Bit-FV)
---------------------------------------

.. sw_req:: PRS_SecOc_00610
   :id: PRS_SECOC_00610
   :status: rejected
   :safety_level: QM
   :reject_reason: Security profiles configuration is not present in TPS manifest

   Using the CMAC algorithm based on AES-128 according to NIST SP 800-38B to calculate the `MAC`_, use the eight least
   significant bit of the freshness value as truncated freshness value and use the 24 most significant bits of the `MAC`_
   as truncated `MAC`_.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00610
      
      <Verification criteria text>
   
   
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | **Parameter**                                                                                              | **Configuration value**   |
   +============================================================================================================+===========================+
   | The algorithm for the `MAC`_ (parameter *algorithmFamily*\ )                                               | CRYPTO_ ALGOFAM_ AES      |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | The algorithm mode for the `MAC`_ (parameter *algorithmMode*\ )                                            | CRYPTO_ ALGOMODE_ CMAC    |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Additional algorithm family configuration (parameter *algorithmSecondaryFamily*, not used in this profile) | CRYPTO_ ALGOFAM_ NOT_ SET |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Length of Freshness Value (parameter ``SecOCFreshnessValueLength``\ )                                      | Not Specified             |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Length of truncated Freshness Value (parameter ``SecOCFreshnessValueTruncLength``                          | 8 bits                    |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Length of truncated `MAC`_ (parameter ``SecOCAuthInfoTruncLength``\ )                                      | 24 bits                   |
   +------------------------------------------------------------------------------------------------------------+---------------------------+


SecOC Profile 2 (or 24Bit-CMAC-No-FV)
-------------------------------------

.. sw_req:: PRS_SecOc_00620
   :id: PRS_SECOC_00620
   :status: rejected
   :safety_level: QM
   :reject_reason: Security profiles configuration is not present in TPS manifest

   Using the CMAC algorithm based on AES-128 according to NIST SP 800-38B to calculate the `MAC`_, don't use any freshness
   value at all and use the 24 most significant bits of the `MAC`_ as truncated `MAC`_. The profile shall only be used if
   no synchronized freshness value is established. There is no restriction to a special bus.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00620
      
      <Verification criteria text>    
   
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | **Parameter**                                                                                              | **Configuration value**   |
   +============================================================================================================+===========================+
   | The algorithm for the `MAC`_ (parameter *algorithmFamily*\ )                                               | CRYPTO_ ALGOFAM_ AES      |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | The algorithm mode for the `MAC`_ (parameter *algorithmMode*\ )                                            | CRYPTO_ ALGOMODE_ CMAC    |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Additional algorithm family configuration (parameter *algorithmSecondaryFamily*, not used in this profile) | CRYPTO_ ALGOFAM_ NOT_ SET |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Length of Freshness Value (parameter ``SecOCFreshnessValueLength``\ )                                      | 0                         |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Length of truncated Freshness Value (parameter ``SecOCFreshnessValueTruncLength``                          | 0 bits                    |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Length of truncated `MAC`_ (parameter ``SecOCAuthInfoTruncLength``\ )                                      | 24 bits                   |
   +------------------------------------------------------------------------------------------------------------+---------------------------+


SecOC Profile 3 (or JASPAR)
---------------------------

.. sw_req:: PRS_SecOc_00630
   :id: PRS_SECOC_00630
   :status: rejected
   :safety_level: QM
   :reject_reason: Security profiles configuration is not present in TPS manifest

   This profile depicts one configuration and usage of the JasPar counter base `FV`_ with Master-Slave Synchronization
   method. It uses the CMAC algorithm based on AES-128 according to NIST SP 800-38B Appendix-A to calculate the `MAC`_.
   Use the 4 least significant bits of the freshness value as truncated freshness value and use the 28 most significant
   bits of the `MAC`_ as truncated `MAC`_. Freshness Value provided to `SecOC`_ shall be constructed as described in the
   [UC_ SecOC_ 00202]. The profile shall be used for CAN.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00630
      
      <Verification criteria text>
   
   
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | **Parameter**                                                                                              | **Configuration value**   |
   +============================================================================================================+===========================+
   | The algorithm for the `MAC`_ (parameter *algorithmFamily*\ )                                               | CRYPTO_ ALGOFAM_ AES      |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | The algorithm mode for the `MAC`_ (parameter *algorithmMode*\ )                                            | CRYPTO_ ALGOMODE_ CMAC    |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Additional algorithm family configuration (parameter *algorithmSecondaryFamily*, not used in this profile) | CRYPTO_ ALGOFAM_ NOT_ SET |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Length of Freshness Value (parameter ``SecOCFreshnessValueLength``\ )                                      | 64 bits                   |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Length of truncated Freshness Value (parameter ``SecOCFreshnessValueTruncLength``                          | 4 bits                    |
   +------------------------------------------------------------------------------------------------------------+---------------------------+
   | Length of truncated `MAC`_ (parameter ``SecOCAuthInfoTruncLength``\ )                                      | 24 bits                   |
   +------------------------------------------------------------------------------------------------------------+---------------------------+

