*******************
load(SwClusterName)
*******************

Implements
==========

   - :need:`VRTE_SWS_FLATCFG_00105`


Implemented by
==============

   :cpp:func:`flatcfg::FlatCfg::load`


Task
====

   - Allocate required amount of memory on each call
   - Load content of the file which is associated with the given SWCluster into the memory
   - Return shared pointer to the allocated memory


Design Decisions
================

   .. des_dec:: Use of shared pointer
      :id: DD_FLATCFG_LOAD_SHARED_POINTER
      :status: accepted
      :relates_to: SC_FLATCFG

      Shared pointer is used instead of internal book-keeping within FlatCfg.

      Benefits:

      - Achieve state-less implementation of FlatCfg
      - Prevent asymmetric handling with memory allocation:

        - allocation done by the FlatCfg
        - memory gets released automatically when there is no use for it

      Each call of the load() function will allocate memory and return shared pointer.
      Client can load and use different version of the configuration, memory gets released by invalidating of the shared pointer.


Diagrams
========

   .. uml::

       @startuml
           title load(SwClusterName)
           start
           if (is there a file associated with the SwClusterName) then (yes)
              if (open file) then (successful)
                 if (allocate memory) then (successful)
                    if (read file to memory) then (successful)
                       :return shared pointer to data;
                       stop
                    else (failed)
                       :return Error:kFileAccessError;
                       end
                    endif
                 else (failed)
                    :return Error:kMemoryAllocationFailed;
                    end
                 endif
              else (failed)
                 :return Error:kFileNotFound;
                 end
              endif
           else (no)
              :return Error:kInvalidSWCLName;
              end
           endif
       @enduml
