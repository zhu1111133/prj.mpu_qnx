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

.. sw_req:: DoIP TP shall prioritize tester connections
   :id: WAVE3_DIAGNOSTICS_00005
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_coreplugin_doip

   DoIP shall prioritize testers to accept or reject connection based on their priorities.

   .. verify:: New connection with lower priority than existing one is rejected.
      :id: VC_WAVE3_DIAGNOSTICS_00006_1

      Verify

      1) that the Diagnostic Server rejects the incoming tester of lower priority with NRC 0x01 when communication with higher priority tester is already in progress.

   .. verify:: New connection with higher priority shall be accepted and existing connection shall be closed.
      :id: VC_WAVE3_DIAGNOSTICS_00006_2

      Verify

      2) that the Diagnostic Server close the existing connection and sends a cancel event when new connection of higher priority is accepted.

   .. verify:: New connection with same priority as that of exisitng connection shall be rejected.
      :id: VC_WAVE3_DIAGNOSTICS_00006_3

      Verify

      3) that the Diagnostic Server rejects the incoming tester having priority same as that of existing tester with Generic NACK 0x01. 

.. sw_req:: rb-dm shall provide a event over ara::com to Application whenever Tester present is received over functional address.
   :id: WAVE3_DIAGNOSTICS_00004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_dia_vrteplugin_extended_udsservices

   Diagnostic Server shall offer an ara::com event to notify about the tester present received over functional address.

   .. verify:: Functional Tester Present event notification to application.
      :id: VC_WAVE3_DIAGNOSTICS_00004

      Verify

      1) that the Diagnostic Server sets Programming session when this method is called and sends out a response if tester is connected.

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
