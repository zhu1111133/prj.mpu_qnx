******************
getSwClusterList()
******************

Implements
========== 

   - :need:`VRTE_SWS_FLATCFG_00005`
   - :need:`VRTE_SWS_FLATCFG_00104`


Implemented by
==============

   :cpp:func:`flatcfg::FlatCfg::getSwClusterList`


Task
====

   - Get the available SWClusters for the FC (which was set in the constructor).
   - Check the filenames for validity according to :need:`VRTE_SWS_FLATCFG_00005`
     
     - Given pattern has to be matched (see also :need:`DD_FLATCFG_CFG_NAME_ERRORS`)
     - Only one process (including none) is allowed in one directory
     - Only files for the current FC shall be checked 


Design Decisions
================

   none


Diagrams
========

   .. uml:: 

      @startuml
         title getSwClusterList()

         start
         if (getConfigPath()) then (successful)
            if (getConfigFiles(configPath)) then (successful)
               :return checkFilesAndGetSwClusterList(configFiles);
               stop
            else (failed)
               :return Error;
               end
            endif
         else (failed)
            :return Error;
            end
         endif
      @enduml
