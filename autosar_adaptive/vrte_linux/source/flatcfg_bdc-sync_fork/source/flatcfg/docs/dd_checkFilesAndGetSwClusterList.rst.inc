*******************************
checkFilesAndGetSwClusterList()
*******************************

Implements
========== 

   - :need:`VRTE_SWS_FLATCFG_00005`


Implemented by
==============

   :cpp:func:`flatcfg::FlatCfg::checkFilesAndGetSwClusterList`


Task
====

   - Check if the names in the provided list 
   
     - are conform to the naming pattern.
     - belong to exactly one process (no process name also counts as one process!)
   
   - Extract the SWCluster names for the current FunctionCluster and return them.
   

Design Decisions
================

   .. des_dec:: Only use one regular expression
      :id: DD_FLATCFG_GET_LIST_REGEX
      :status: accepted
      :relates_to: SC_FLATCFG

      Normally there would be multiple regular expressions:

      - one to check the naming 
      - one to check if the relevant names belong to one process
      - one to extract the SWCluster names

      These can be combined into one regular expression and thus
      the list of files has to be processed only once.

      This improves runtime a lot but increases the complexity of the code and for unit testing.
      
      Yet it was decided that the runtime improvements are more important than the other two.
      
      To tackle the complexity, the comments in this function shall be even more precise than usual.


Diagrams
========

   .. uml:: 

      @startuml
         title checkFilesAndGetSwClusterList()

         start
         while (fileList) is (fileName available)
            if (regex_match(fileName)) (regex matches)
               if (processName == lastProcessName) (only one process)
                  if (SWClusterName is not in list) (new SWCluster)
                     :add SWClusterName to list;
                  endif
               else (multiple processes)
                  :return Error:kMultipleProcessesInPath;
                  end
               endif
            else (no match)
               :return Error:kInvalidFileName;
               end
            endif
         endwhile (no more fileName)
         :return list of SWCluster names;
         stop

      @enduml
