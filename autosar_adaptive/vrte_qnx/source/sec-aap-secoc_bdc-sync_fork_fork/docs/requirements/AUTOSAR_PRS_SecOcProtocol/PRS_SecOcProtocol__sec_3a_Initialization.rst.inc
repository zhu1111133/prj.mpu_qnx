Initialization
==============

The `SecOC`_ module provides an initialization function. This function initializes all internal global variables and
the buffers to store the `SecOC`_ I-PDUs and all intermediate results. The environment of the `SecOC`_ shall call the
initialization function before calling any other function of the `SecOC`_ module except function that return
information about `SecOC`_ implementation (example: version information).The implementer has to take care of errors
that might be returned by calling `SecOC`_ functions before initialization.

.. sw_req:: PRS_SecOc_00400
   :id: PRS_SECOC_00400
   :status: rejected
   :safety_level: QM
   :reject_reason: SecOC is implemented as a library in VRTE. Necessary buffers are allocated by COM
   
   Within `SecOC`_ initialization function, the module shall initialize all internal global variables and the buffers of
   the `SecOC`_ I-PDUs.
   
   (`RS_Main_00510`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00400
      
      <Verification criteria text>
   
.. sw_req:: PRS_SecOc_00401
   :id: PRS_SECOC_00401
   :status: rejected
   :safety_level: QM
   :reject_reason: This configuration parameter is not present in TPS manifest
   
   The AUTOSAR `SecOC`_ module shall fill not used areas of a transmitted Secured PDU with a value determined by
   configuration parameter *SecOCTxPduUnusedAreasDefault* e.g. 0xFF.
   
   (`SRS_BSW_00101`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_SECOC_00401
      
      <Verification criteria text>
   
