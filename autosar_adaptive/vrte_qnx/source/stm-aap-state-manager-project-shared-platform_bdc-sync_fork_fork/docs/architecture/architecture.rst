***********************
Data Model Dependencies
***********************

.. toctree::
    :maxdepth: 1

    DataModelDependencies/BP_SB_PUB.rst
    DataModelDependencies/SB_SC.rst
    DataModelDependencies/PUB_SC_DD.rst
    DataModelDependencies/building_blocks.rst

**************
Build Packages
**************

.. toctree::
    :maxdepth: 1

    BuildPackages/stm-project-daemon.rst
    BuildPackages/stm-project-if.rst

*********************
Binaries
*********************

.. toctree::
    :maxdepth: 1

    BinaryDescription/executables.rst
    BinaryDescription/shared_libraries.rst
    BinaryDescription/plugins.rst

*********************
Public Interfaces
*********************

.. toctree::
    :maxdepth: 4

    PublicInterfaces/provided/providedInterfaces.rst
    PublicInterfaces/required/requiredInterfaces.rst

*********************
Software Components
*********************

.. toctree::
    :maxdepth: 2
    
    ./SoftwareComponents/software_component.rst
    ./SoftwareComponents/common/software_component.rst
    ./SoftwareComponents/eh/software_component.rst
    ./SoftwareComponents/eh/seh/SEHResetRequest.rst
    ./SoftwareComponents/fgm/software_component.rst
    ./SoftwareComponents/sh/software_component.rst
    ./SoftwareComponents/smm/software_component.rst
    ./SoftwareComponents/persistencyhandler/software_component.rst
    ./PublicInterfaces/interfaces/componentIF.rst

****************
Configuration
****************

.. toctree::
    :maxdepth: 2

    Configuration/Configuration.rst

****************
Design Decisions
****************

.. toctree::
    :maxdepth: 2

    DesignDecisions/AliveTokenDistribution/alive_token_distribution.rst
    DesignDecisions/sota/sota.rst
    DesignDecisions/ecureset/ecureset.rst    

.. note:: The rest of the Design Decisions can be found inside their respective SoftwareComponent.

***************
Concepts
***************

.. toctree::
    :maxdepth: 4

    Concepts/StateMachine/statemachine_concept.rst

***************
Draft Concepts
***************

.. toctree::
    :maxdepth: 4

    DraftConcepts/ProtectionDomain/ProtectionDomain_concept.rst
    DraftConcepts/ComponentManager/ComponentManager_concept.rst
