Optional Execution Context
==========================

Some *ara::com* API's with an asynchronous callback allow the use of an optional execution context parameter (see [:need:`STK_CM_11352`], [:need:`STK_CM_11352`], [:need:`STK_CM_11354`], [:need:`STK_CM_11356`], [:need:`STK_CM_11358`], [:need:`STK_CM_11360`], [:need:`STK_CM_11362`]). The execution context parameter gives the user more control over the execution environment of a method call.

.. stake_req:: Minimal behaviour of provided Execution Context
   :id: STK_CM_11364
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   
   An optionally provided execution context executor shall:
   
   - execute every function that it was passed to.

   - execute each function it was passed to only once.

   (`RS_CM_00204`_)
   
   .. verify:: <VC Head>
      :id: VC_STK_CM_11364
      
      <Verification criteria text>
   
