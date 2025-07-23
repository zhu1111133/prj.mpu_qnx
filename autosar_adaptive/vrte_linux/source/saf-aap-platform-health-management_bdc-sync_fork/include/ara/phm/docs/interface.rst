##########################
ara::phm::SupervisedEntity
##########################

.. pub_if:: SupervisedEntity
    :id: PUB_ARA_PHM_SUPERVISEDENTITY
    :status: accepted
    :realized_by:         
        SC_ARA_PHM_LIB,    
        SC_BOSCH_VRTE_SAF_IFAPPL, 
        SC_BOSCH_VRTE_SAF_IPC,
        SC_BOSCH_VRTE_SAF_FACTORY,
        SC_BOSCH_VRTE_SAF_TIMERS

    ********
    Overview
    ********

    .. needflow:: Realization of SupervisedEntity
        :filter: ('PUB_ARA_PHM_SUPERVISEDENTITY' == id) or ('PUB_ARA_PHM_SUPERVISEDENTITY' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    *************
    Usage example
    *************

    CMakeLists.txt
    ==============

    .. literalinclude:: ../../../../tests/VRTE_PT/phm-lib/source/lib/CMakeLists.txt
        :language: cmake

    Example \*.hpp
    ==============

    .. literalinclude:: ../../../../tests/VRTE_PT/phm-lib/source/lib/supervised_entity_example.hpp
        :language: cpp

    Example \*.cpp
    ==============

    .. literalinclude:: ../../../../tests/VRTE_PT/phm-lib/source/lib/supervised_entity_example.cpp
        :language: cpp

    *******
    Classes
    *******
 
    .. doxygenclass:: ara::phm::SupervisedEntity
        :members:
        :project: Platform_Health_Management
    
    .. doxygentypedef:: ara::phm::Checkpoint
        :project: Platform_Health_Management

    .. doxygenenum:: ara::phm::LocalSupervisionStatus
        :project: Platform_Health_Management

    .. doxygenenum:: ara::phm::GlobalSupervisionStatus
        :project: Platform_Health_Management

########################
ara::phm::RecoveryAction
########################

.. pub_if:: RecoveryAction
    :id: PUB_ARA_PHM_RECOVERYACTION
    :status: accepted
    :realized_by:         
        SC_ARA_PHM_RECOVERY-NOTIFICATION
    
    ********
    Overview
    ********

    .. needflow:: Realization of RecoveryAction
        :filter: ('PUB_ARA_PHM_RECOVERYACTION' == id) or ('PUB_ARA_PHM_RECOVERYACTION' in realized_by_back) 
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    *************
    Usage example
    *************

    CMakeLists.txt
    ==============

    .. literalinclude:: ../../../../tests/VRTE_PT/phm-recovery-lib/source/lib/CMakeLists.txt
        :language: cmake

    Example \*.hpp
    ==============

    .. literalinclude:: ../../../../tests/VRTE_PT/phm-recovery-lib/source/lib/recovery_action_example.hpp
        :language: cpp

    Example \*.cpp
    ==============

    .. literalinclude:: ../../../../tests/VRTE_PT/phm-recovery-lib/source/lib/recovery_action_example.cpp
        :language: cpp

    *******
    Classes
    *******
    
    .. doxygenclass:: ara::phm::RecoveryAction
        :members:
        :project: Platform_Health_Management

    .. doxygenenum:: ara::phm::TypeOfSupervision
        :project: Platform_Health_Management

