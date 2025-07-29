.. _WAVE3_Diagnostics:

#####################################
Specification of WAVE3 Diagnostics
#####################################

Introduction and functional overview
====================================

Use cases
=========

Acronyms and abbreviations
==========================

Related documentation
=====================

Constraints and assumptions
===========================

Functional requirements
=======================

Diagnostic Server
-----------------

.. sw_req:: UDS Service ClearDiagnosticInformation (0x14) defined by ISO 14229-1 shall be configured as Custom Service.
   :id: WAVE3_DIAGNOSTICS_00001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices, SC_dia_vrte_flatcfg

   UDS Service ClearDiagnosticInformation (0x14) defined by ISO 14229-1 shall be configured as Custom Service.
   The Diagnostic Server instance shall call ara::diag::GenericUDSService::HandleMessage to process ClearDiagnosticInformation UDS service.

   .. verify:: ClearDiagnosticInformation service processing.
      :id: VC_WAVE3_DIAGNOSTICS_00001

      Verify

      1) that the Diagnostic Server calls the ara::diag::GenericUDSService::HandleMessage to process UDS service ClearDiagnosticInformation .

Besides the :ref:`NRC<NRC>` checking according to [:need:`SWS_DM_00101`] and [:need:`SWS_DM_00103`] the :ref:`DM<DM>` does no further service validation.
All other :ref:`NRC<NRC>` checks required by :ref:`ISO 14229-1<DOC_ISO_2d_14229_2d_1_2d_2013>` for UDS service ClearDiagnosticInformation have to be implemented in the
application called in [:need:`WAVE3_DIAGNOSTICS_00001`].

.. sw_req:: UDS Service ReadDTCInformation (0x19) defined by ISO 14229-1 shall be configured as Custom Service.
   :id: WAVE3_DIAGNOSTICS_00002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices, SC_dia_vrte_flatcfg

   UDS Service ReadDTCInformation (0x19) defined by ISO 14229-1 shall be configured as Custom Service.
   The Diagnostic Server instance shall call ara::diag::GenericUDSService::HandleMessage to process ReadDTCInformation UDS service.

   .. verify:: ReadDTCInformation service processing.
      :id: VC_WAVE3_DIAGNOSTICS_00002

      Verify

      1) that the Diagnostic Server calls the ara::diag::GenericUDSService::HandleMessage to process UDS service ReadDTCInformation .

Besides the :ref:`NRC<NRC>` checking according to [:need:`SWS_DM_00101`] and [:need:`SWS_DM_00103`] the :ref:`DM<DM>` does no further service validation.
All other :ref:`NRC<NRC>` checks required by :ref:`ISO 14229-1<DOC_ISO_2d_14229_2d_1_2d_2013>` for UDS service ReadDTCInformation have to be implemented in the
application called in [:need:`WAVE3_DIAGNOSTICS_00002`].

.. sw_req:: UDS Service ControlDTCSetting (0x85) defined by ISO 14229-1 shall be configured as Custom Service.
   :id: WAVE3_DIAGNOSTICS_00003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_rbdiag_udsservices, SC_rb_diag_udsservices, SC_dia_vrte_flatcfg

   UDS Service ControlDTCSetting (0x85) defined by ISO shall be configured as Custom Service.
   The Diagnostic Server instance shall call ara::diag::GenericUDSService::HandleMessage to process ControlDTCSetting UDS service.

   .. verify:: ControlDTCSetting service processing.
      :id: VC_WAVE3_DIAGNOSTICS_00003

      Verify

      1) that the Diagnostic Server calls the ara::diag::GenericUDSService::HandleMessage to process UDS service ControlDTCSetting .

Besides the :ref:`NRC<NRC>` checking according to [:need:`SWS_DM_00101`] and [:need:`SWS_DM_00103`] the :ref:`DM<DM>` does no further service validation.
All other :ref:`NRC<NRC>` checks required by :ref:`ISO 14229-1<DOC_ISO_2d_14229_2d_1_2d_2013>` for UDS service ControlDTCSetting have to be implemented in the
application called in [:need:`WAVE3_DIAGNOSTICS_00003`]. Subfunctions of the SID are not validated.

.. sw_req:: rb-dm shall provide a event over ara::com to Application whenever Tester present is received over functional address.
   :id: WAVE3_DIAGNOSTICS_00004
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 

   Diagnostic Server shall offer an ara::com event to notify about the tester present received over functional address.

   .. verify:: Functional Tester Present event notification to application.
      :id: VC_WAVE3_DIAGNOSTICS_00004

      Verify

      1) that the Diagnostic Server sets Programming session when this method is called and sends out a response if tester is connected.      
      
.. sw_req:: rb-dm shall provide Oem Specific Bytes in Routine Activation Response if it is enabled in configuration
   :id: WAVE3_DIAGNOSTICS_00005
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_doip

   Diagnostic Server shall provide Oem Specific Bytes in Routine Activation Response
   so that WAVE3 application can call ROutine Activation with Oem Data and check its echo back.

   .. verify:: Session Change service processing.
      :id: VC_WAVE3_DIAGNOSTICS_00005

      Verify

      1) that the Diagnostic Server sets Oem Specific Bytes in Response for Routine Activation Resquest with Oem Data from Tester.      

Diagnostic Event Management
---------------------------

Non-functional requirements
===========================

Performance requirements
========================

Quality requirements
====================

Other requirements
==================
