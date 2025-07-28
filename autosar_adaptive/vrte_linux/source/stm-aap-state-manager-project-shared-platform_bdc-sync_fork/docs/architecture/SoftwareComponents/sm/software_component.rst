###############
Startup Manager
###############



.. sw_comp:: StartupManager
    :id: SC_STM_SM
    :status: draft
    :relates_to: PUB_ARA_STM_PERSISTENCYHANDLER
    

        This component manages dynamically startup of the whole system. Interacts with FunctionGroupManager, ComponentManager and EventManager. Currently all FunctionGroups and Sync points are ard coded.


      **Detailed Design**: :ref:`link<sm_detailed_design-reference-label>`

.. des_dec:: StartupManager interactions
    :id: DD_STM_SM
    :status: accepted
    :relates_to: SC_STM_SM

    This is how :need:`SC_STM_SM` , :need:`SC_STM_EH` and `ara::PER` interact.


        Here is the static view:

        .. uml::

            package ara::PER{           
              component [librb-per]
              interface loadFile
            }

            package STM{
              component SM
              component EH
              component FGM
              component CM
            }

            EH -> SM : handleEvent
            SM -( loadFile : - 
            loadFile - [librb-per]
            SM --> FGM : EV_EH_SET_FG_STATE
            SM --> CM : EV_EH_SET_COMPONENT_STATE

 
    Here is the dynamic view:

    .. uml:: ../../SequenceDiagrams/internal/13_Startup.puml


