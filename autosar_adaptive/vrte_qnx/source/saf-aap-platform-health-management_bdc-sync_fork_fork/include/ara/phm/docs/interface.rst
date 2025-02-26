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

    .. doxygenclass:: ara::phm::SupervisedEntityImplWrapper
        :project: Platform_Health_Management

.. _ara-phm-recoveryaction:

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

    **Non-AUTOSAR extension RecoveryHandlerAsync(..)**

    The ``RecoveryHandlerAsync(..)`` method provides the possibility to let the Recovery Action complete its work asynchronously.
    However the default implementation, which can be found in ``ara/phm/recovery_action.h``, 
    calls the original AUTOSAR-defined ``RecoveryHandler(..)`` method in a synchronous manner. 
    It only fulfills the interface by returning a future.

    See ``__ASYNC_BEHAVIOR__`` sections in above code example for both approaches.

    *******
    Classes
    *******

    Requirements implemented in ara::phm::RecoveryAction:

    .. needlist::
       :types: sw_req
       :tags: UT_RECOVERYNOTIFICATION-RECOVERYACTION

    .. doxygenclass:: ara::phm::RecoveryAction
        :members:
        :project: Platform_Health_Management

    .. doxygenenum:: ara::phm::TypeOfSupervision
        :project: Platform_Health_Management

    .. doxygenenum:: ara::phm::PhmErrc
        :project: Platform_Health_Management

    .. doxygenfunction:: ara::phm::MakeErrorCode
        :project: Platform_Health_Management

