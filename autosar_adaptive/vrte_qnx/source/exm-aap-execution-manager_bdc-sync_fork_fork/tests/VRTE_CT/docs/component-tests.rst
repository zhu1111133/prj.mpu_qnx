Component Tests
===============

Test strategy
*************

- The artifacts to be tested are:
   - Execution Management daemon
   - Execution Management ExecClient library
   - Execution Management StateClient library
   - Execution Management ProcessStateClient library

- The Execution Management CTs shall test the interfaces of a component and also its interaction with other components. 

ProcessDriver
**************

.. toctree::
   :maxdepth: 1

   ../processDriver_CT/docs/PRD_MFE_CT.rst
   ../processDriver_CT/docs/PRD_APL_CT.rst

ProcessStateClient
******************

.. toctree::
   :maxdepth: 1

   ../process_state_client_CT/docs/PDBC_CT.rst
   ../process_state_client_CT/docs/PSC_CT.rst

ProcessStateNotifier
********************

.. toctree::
   :maxdepth: 1

   ../process_state_notifier_CT/docs/PDBP_CT.rst
   ../process_state_notifier_CT/docs/PSN_CT.rst

ApplicationLauncher & ApplicationWorker
***************************************

.. toctree::
   :maxdepth: 1

   ../apl_apw_CT/docs/APL_APW_FGM_CT.rst
   ../apl_apw_CT/docs/APL_APW_PRD_CT.rst

ExecutionClient
****************

.. toctree::
   :maxdepth: 1

   ../exclt_CT/docs/EXCLT_EXT_CT.rst
   ../exclt_CT/docs/EXCLT_CT.rst

ExecutionManager
****************

.. toctree::
   :maxdepth: 1

   ../em_CT/docs/ExecutionManager_Linux_CT.rst
   ../em_CT/docs/ExecutionManager_QNX_CT.rst

ConfigLoader
************

.. toctree::
   :maxdepth: 1

   ../cfgldr_CT/docs/CFGLDR_MFE_CT.rst

Loader
******

.. toctree::
   :maxdepth: 1

   ../ldr_CT/docs/LDR_APL_CT.rst
   ../ldr_CT/docs/LDR_ARG_CT.rst
   ../ldr_CT/docs/LDR_CFGLDR_CT.rst
   ../ldr_CT/docs/LDR_EM_CT.rst
   ../ldr_CT/docs/LDR_MFE_CT.rst

State Client & FuncGroupClient
******************************

.. toctree::
   :maxdepth: 1

   ../state_client_fgclt_CT/docs/STATE_CLIENT_FGCLT_CT.rst

Threrad Client
**************

.. toctree::
   :maxdepth: 1

   ../thclt_CT/docs/THCLT_CT.rst

Manifest FrontEnd
*****************

.. toctree::
   :maxdepth: 1

   ../mfe_CT/docs/MFE_APL_CT.rst
   ../mfe_CT/docs/MFE_CFGLDR_CT.rst
   ../mfe_CT/docs/MFE_EM_CT.rst
   ../mfe_CT/docs/MFE_FGA_CT.rst
   ../mfe_CT/docs/MFE_FGC_CT.rst

FunctionGroupController
***********************

.. toctree::
   :maxdepth: 1

   ../fgctrl_CT/docs/FGCTRL_FGClient_CT.rst
   ../fgctrl_CT/docs/FGCTRL_FGM_EM_CT.rst

FunctionGroupManager
********************

.. toctree::
   :maxdepth: 1

   ../fgm_CT/docs/FGM_EM_CT.rst
   ../fgm_CT/docs/FGM_FGCTRL_CT.rst

SESReporter
***********

.. toctree::
   :maxdepth: 1

   ../ses_reporter_CT/docs/SES_REPORTER_CT.rst
