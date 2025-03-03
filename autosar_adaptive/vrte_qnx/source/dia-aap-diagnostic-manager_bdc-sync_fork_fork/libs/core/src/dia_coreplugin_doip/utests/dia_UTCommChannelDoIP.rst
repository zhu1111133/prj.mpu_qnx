..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ATTENTION: This file is NOT automatically generated! Please edit it manually.



dia_UTCommChannelDoIP
=====================

.. test_spec:: CommChannelDoIP_UT::sendAsync_suppressResponseOnCancelling
   :id: TS_UT_CommChannelDoIP_UT_sendAsync_suppressResponseOnCancelling
   :status: accepted
   :tests: SWS_DM_00279

   Test Design
   -----------

   Goal
   ~~~~

   Diagnostic Server instance shall skip sending any response

   Procedure
   ~~~~~~~~~

   Set the UDS is canceled.
   Execute the UDS responding with sendAsync.

   Verification
   ~~~~~~~~~~~~

   Check if not calling pSender->onDiagnosisResponse.

   Test Steps
   ----------

   1. Verify if not calling pSender->onDiagnosisResponse

      **Expected Result:**
      pSender->onDiagnosisResponse is not called

.. test_spec:: CommChannelDoIP_UT::sendAsync_notSuppressResponseOnCancelling
   :id: TS_UT_CommChannelDoIP_UT_sendAsync_notSuppressResponseOnCancelling
   :status: accepted
   :tests: SWS_DM_00280

   Test Design
   -----------

   Goal
   ~~~~

   Diagnostic Server instance shall not skip sending response

   Procedure
   ~~~~~~~~~

   Set the UDS is not canceled.
   Execute the UDS responding with sendAsync.

   Verification
   ~~~~~~~~~~~~

   Check if calling pSender->onDiagnosisResponse.

   Test Steps
   ----------

   1. Verify if calling pSender->onDiagnosisResponse

      **Expected Result:**
      pSender->onDiagnosisResponse is called
