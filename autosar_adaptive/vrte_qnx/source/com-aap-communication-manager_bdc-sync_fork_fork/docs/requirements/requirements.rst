Requirements
============

This is the main page of the Communication Management requirements. The requirements are categorized in the following sub-sections:
- Stakeholder requirements
- Protocol requirements
- Software requirements

The stakeholder requirements are structured as follows:
- Stakeholder Requirements: Those are requirements which come from AUTOSAR or other stakeholders. The AUTOSAR Requirements are imported from AUTOSAR and are structure according to the AUTOSAR documents.
- PRS: Those are requirements which are defined by the AUTOSAR PRS.

The Software requirements are structured as follows:
- Delegated Requirements: Those requirements are delegated from other clusters to COM.
- Software Requirements: Those are requirements which are defined by the COM cluster.

The Software Requirements defined by the COM cluster are structured as follows:
- SWS_CM_ARA_[0-9]{5}_[0-9]{1}: Those are requirements satisfy AUTOSAR SWS requirements and are directly from AUTOSAR SWS requirements. The 5 digit number of the SWS_CM_ARA\_ requirement relates to the number of the satisfied AUTOSAR SWS requirement. The last digit is the number of the requirement in the COM SWS and indicates the number of requirements defined to satisfy the AUTOSAR SWS requirement.
- SWS_CM_EXT_[0-9]{5}_[0-9]{1}: Those are requirements which defined by COM. They do not directly contribute to the satisfaction of AUTOSAR SWS requirements.

The overview of the requirements is shown in the following figure:

.. figure:: requirementsOverview.drawio.svg
   :align: center
   :width: 45%

.. toctree::
   :maxdepth: 1

   Stakeholder_Reqs/index.rst
   AUTOSAR_PRS_E2EProtocol/AUTOSAR_PRS_E2EProtocol.rst
   PRS_E2EProtocol_Ext/PRS_E2EProtocol_Ext.rst
   SWS_CommunicationManagement/index.rst
   Delegated_Requirements/Delegated_Requirements.rst
   SWS_CommunicationManagement_Analysis/SWS_CommunicationManagement_Analysis.rst
   AUTOSAR_TPS_ManifestSpecification/index.rst
