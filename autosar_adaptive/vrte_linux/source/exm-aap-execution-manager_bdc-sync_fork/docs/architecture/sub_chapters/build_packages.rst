.. ####### BUILD PACKAGES #######


exm-daemon
===========

.. package:: exm-daemon
   :id: BP_EXM-DAEMON
   :status: accepted
   :includes: SB_EXE_RB-EXMD 
  
    ``exm-daemon`` Conan Package.
    
    Provided Binaries / Interfaces:

    .. needflow::
        :filter: (('BP_EXM-DAEMON' in id) or ('BP_EXM-DAEMON' in includes_back) or ('SB_EXE_RB-EXMD' in includes_back)) and (type == "package" or type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

   Execution Management daemon package.


exm-executionclient-lib
========================

.. package:: exm-executionclient-lib
   :id: BP_EXM-EXECUTIONCLIENT-LIB
   :status: accepted
   :includes: SB_LIB_RB-EXEC
  
    ``exm-executionclient-lib`` Conan Package.

    Provided Binaries / Interfaces:

    .. needflow::
        :filter: (('BP_EXM-EXECUTIONCLIENT-LIB' in id) or ('BP_EXM-EXECUTIONCLIENT-LIB' in includes_back) or ('SB_LIB_RB-EXEC' in includes_back)) and (type == "package" or type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

   Execution Client library package.

exm-stateclient-lib
====================

.. package:: exm-stateclient-lib
   :id: BP_EXM-STATECLIENT-LIB
   :status: accepted
   :includes: SB_LIB_RB-SC, SB_LIB_RB-ARASC
  
    ``exm-stateclient-lib`` Conan Package.

    Provided Binaries / Interfaces:

    .. needflow::
        :filter: (('BP_EXM-STATECLIENT-LIB' in id) or ('BP_EXM-STATECLIENT-LIB' in includes_back) or ('SB_LIB_RB-SC' in includes_back) or ('SB_LIB_RB-ARASC' in includes_back)) and (type == "package" or type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

   State Client library package.

exm-processstate-client-lib
===========================

.. package:: exm-processstate-client-lib
   :id: BP_EXM-PROCESSSTATE-CLIENT-LIB
   :status: draft
   :includes: SB_LIB_XAAP-PSC
  
    ``exm-processstate-client-lib`` Conan Package.

    Provided Binaries / Interfaces:

    .. needflow::
        :filter: (('BP_EXM-PROCESSSTATE-CLIENT-LIB' in id) or ('BP_EXM-PROCESSSTATE-CLIENT-LIB' in includes_back) or ('SB_LIB_XAAP-PSC' in includes_back)) and (type == "package" or type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

   Process State Client library package.