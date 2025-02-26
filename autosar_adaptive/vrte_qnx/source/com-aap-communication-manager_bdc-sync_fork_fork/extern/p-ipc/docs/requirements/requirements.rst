################
SWS Requirements
################

This page shall give an overview where you find which requirement.
In PIPC we provide two products: the PIPC which is a submodule of COM and just used via COM and the PIPC_SA which is a standalone product and can be used by other functional cluster within the platform.
PIPC_SA is not directly delivered to the customer.
Therefore PIPC maintains requirements which are delegated by COM to PIPC, called SWS_PIPC_COM. Requirements for PIPC-SA which specify the scope the PIPC_SA package provides.
As the bases the PIPC requirements are maintained internally. PIPC_COM and PIPC_SA requirements reference towards these PIPC base requirements.

**************************
The requirements structure
**************************

According to the Process Work Instructions. All requirements delegated from COM to PIPC have the name SWS_PIPC_COM_*. All requirements for the PIPC-SA package have the name SWS_PIPC_SA_*. All other requirements have the ID SWS_PIPC_*.
The *Product* Requirements are maintained in this `repository <https://dev.azure.com/bosch-denso-common/VRTE-SystemArchitecture/_git/vrte-sw-subsystem-joint-platform>`_.
The Product requirements distinguish between RS_PIPC_SA_* and RS_PIPC_COM_*.
The below picture shows the dependencies of the requirements.

.. figure:: general_overview.drawio.svg
   :scale: 120%
   :align: center


****************
SWS Requirements
****************

The requirements folder includes a pipc, a pipc-com and a pipc-sa folder. The pipc-com and pipc-sa folder includes the requirements which are specific for the COM usage or the usage of the PIPC-SA package.
The pipc folder includes the requirements which are common for both products plus the functional and non-functional for the PIPC stack.

.. toctree::
   pipc/requirements_pipc.rst
   pipc-sa/requirements_pipc-sa.rst
   pipc-com/requirements_pipc-com.rst
   requirements_analysis.rst
