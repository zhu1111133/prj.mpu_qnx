OEM Secure Access
^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../uml/secure_access/oem_secure_access_dynamic_design.uml

• Diagnostics Tester send 27 01/11 for oem secure access unlock.
• Diagnostic Service call the GetSeed interface of Exe_SecManager.
• Exe_SecManager transmit the message to MCU by EINC.
• If Exe_SecManager failed to get the seed from the MCU, it will try to call the hb_get_hrng to get the TRNG.
• Exe_SecManager then return the result to Diagnostic Service.
• Diagnostic Service return 67 ** for success and 7F ** failure to Diagnostics Tester.
• Diagnostics Tester calculate the token with the seed and send the token back to Diagnostic Service by 27 **
• Diagnostic Service call the SecAccVerify interface of Exe_SecManager.
• Exe_SecManager will check the status of secure flag and lifecycle, if secure flag is not enable and lifecycle is init/production/customizing, then the secure access will be by-passed.
• If not in the condition of previous step, Exe_SecManager will firstly send the message to mcu for verification. When the verification by MCU is passed,it will send the success result to Diagnostics Tester step by step.
• Once the verification by MCU is failed, Exe_SecManager will call the EVP_DigestSign to calculate the token by TEE and finially compare token, if the two tokens are the same, Exe_SecManager will send the success result to Diagnostics Tester step by step, or it will return a failure result.


Bosch Secure Access
^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: ../uml/secure_access/bosch_secure_access_dynamic_design.uml

• Diagnostics Tester send 27 61 for bosch secure access unlock.
• Diagnostic Service call the GetRBChallenge interface of Exe_SecManager.
• Exe_SecManager transmit the message to MCU RbDiag_SA by EINC.
• RbDiag_SA will generate trng and pack the trng into challenge format.
• Exe_SecManager then return the challenge to Diagnostic Service.
• Diagnostics Tester use the previous challenge to get the response from KMS server. 
• Diagnostics Tester send 27 62 with challenge for bosch secure access unlock.
• if lifecycle is series or secure flag is enable, Exe_SecManager transmit the message to MCU RbDiag_SA by EINC, or it will return OK to by-pass secure access.
• If not in the condition of previous step, RbDiag_SA will verify the token from diagnostics tester, and return the verification result to the diagnostics tester.