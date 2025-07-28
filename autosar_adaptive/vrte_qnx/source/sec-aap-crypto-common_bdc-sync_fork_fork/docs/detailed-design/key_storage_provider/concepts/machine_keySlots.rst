..
    ==================================================================================
    C O P Y R I G H T
    ----------------------------------------------------------------------------------
    © 2023 ETAS GmbH
    
    The reproduction, distribution and utilization of this file as
    well as the communication of its contents to others without express
    authorization is prohibited. Offenders will be held liable for the
    payment of damages. All rights reserved in the event of the grant
    of a patent, utility model or design.


Machine Type KeySlots
=====================


**Overview:**
-------------

AUTOSAR defines two different types of KeySlots: Application Type as well as Machine Type KeySlots.
The main difference between these two types, is which entities are allowed to use the KeySlot and in which manner.

**Application Type KeySlots** are defined exclusive for one Application. 
Only this Application has access to the KeySlot and is allowed to use the KeySlot (e.g. load and use the key material cryptographic operations) and manage it (e.g. save new key material to the KeySlot). 
No other entity, besides this Application is allowed to access the KeySlot.

**Machine Type KeySlots** are defined for Cross-Functional-Cluster use-cases. 
A Functional Cluster which maps to such a KeySlot is allowed to use the KeySlot. 
The Functional Cluster however is not allowed to modify the KeySlot. 
In order to modify the KeySlot, additionally a Key Manager Application may be configured. 
This application is allowed to use and modify the KeySlot.

.. note::
    Access control in VRTE in general and in Crypto is done based on UIDs. This approach shall also be followed in this concept.

**Analysis:**
-------------

**Configuration**
^^^^^^^^^^^^^^^^^

KeySlots of the Application Type are defined in the Application Design and mapped to the KeySlots defined on the Machine via the ``CryptoKeySlotToPortPrototypeMapping``.

.. image:: assets/img/applMapping.png

The KeyManager Application in the case of a Machine Type KeySlot follows the same principle.

The FCs, using a Machine Type KeySlot are mapped via separate mappings as defined in the TPS Manifest chapter "Cross-FunctionalCluster interaction". 
Hereby, different use-cases use a dedicated mapping, this allows linking KeySlots for FC specific sub-elements in the model. 
All these mappings are based on the ``FunctionalClusterInteractsWithFunctionalClusterMapping``.

**InstanceSpecifier**
^^^^^^^^^^^^^^^^^^^^^

AR does define InstanceSpecifier representations of cross functional cluster interactions in SWC_CORE_10203.
The InstanceSpecifier is build based on the shortNames of the ``ARPackage``s and the shortName of the ``FunctionalClusterInteractsWithFunctionalClusterMapping`` itself, separated by ``/``.

In the following example, this results in the InstanceSpecifier: ``FCInteractions/RadarServiceBrakeEventKeyId``

.. image:: assets/img/iSpec.png

.. warning::
    The above example graphic from AR depicts the InstanceSpecifier with a leading ``/``. This however is not in accordance with SWC_CORE_10203. InstanceSpecifier shall not start with a ``/``.

**COM Use-cases**
^^^^^^^^^^^^^^^^^

In the SecOC use-case, a link between the ``ServiceInterfaceElementSecureComConfig`` from the COM world and the ``CryptoKeySlot`` is created via the ``ComSecOcToCryptoKeySlotMapping``.

.. image:: assets/img/secOcMapping.png

In VRTE, the COM / SomeIP (which performs the SecOC operations) is implemented via a dedicated daemon (``someip_domain_gateway``) and is thus running in a dedicated process.
Thus all cryptographic operations for this use-case are actually performed by the SecOC process. 
Thus it is mandatory to grant the SIPGW process the ability to use the corresponding KeySlot.

The implementation of COM as a dedicated process is however a detail not defined by AR. 
Thus, there is no direct way in AR to establish a link to the process in order to grant it the required access permissions on the KeySlot. 
Furthermore, new implementations may split COM into even further processes.
The link to the COM process / processes needs to be established manually.

Besides the SecOC use-case, does AR define the ``ComKeyToCryptoKeySlotMapping``, which allows the usage of KeySlots for TLS and IPSec based communication.
Both configurations follow hereby the same manner, in the sense that they map a "COM" specific element to a KeySlot, which is the base for the generation of the InstanceSpecifier.
As of now however, neither TLS nor IPSec are implemented or using a configured KeySlot.
Thus, the focus for now lies on the SecOC use-case.
The general idea to grant the processes of COM access to KeySlots used in such a mappings however still holds true.

**Persistency (ara::per) Use-cases**
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The persistency use-case is defined as follows: a ``PersistencyDeployment`` / ``PersistencyDeploymentElement`` may be linked to a ``CryptoKeySlot`` via the ``PersistencyDeploymentToCryptoKeySlotMapping`` / ``PersistencyDeploymentElementToCryptoKeySlotMapping``. 
The ``PersistencyDeployment`` itself is linked to a ``Process`` via the ``PersistencyPortPrototypeToDeploymentMapping``, which represents the applications process making use of the PER functionality.

.. image:: assets/img/perMapping.png

In VRTE, PER is completely implemented as a Library. 
Thus any Application or FC making use of PER links to the PER lib. 
Any PER operation is executed in the scope of the user process. 
This also implies, that access to such KeySlots needs to be given to the process using the PER library.

AR does hereby not restrict the usage of a KeySlot to a single deployment (PER user).
Thus the number of processes allowed to access the KeySlot is variable. 
Access control for Machine Type KeySlots thus needs to be able to handle a variable number of accessors.


**Multiple SWCLs referring to a single KeySlot:**
-------------------------------------------------

Contrary to Application Type KeySlots, multiple entities may be interested in a single Machine Type KeySlot. 
Furthermore, these entities may reside in different SoftwareClusters.

Currently the FlatCfg bin files are created on a SWCL basis.
A dedicated flatcfg bin file is created for each SWCL.
Each of these flatcfg bin files contains the KeySlots, any process of the SWCL is mapping to.

With the introduction of multiple KeySlot users, these users may be part of different SWCLs.
In such use-cases multiple flatcfg bin files, may contain definitions for one and the same KeySlots.
Such multiple definitions either need to be prevented or properly handled.

**Solution:**
--------------

**Support ComSecOcToCryptoKeySlotMapping and derive UIDs in the EcuCfg DSL**
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Extend the EcuCfg DSL to:

- Parse ``ComSecOcToCryptoKeySlotMapping`` and derive the required InstanceSpecifier as per AR.
- Gather all required UIDs to determine access to Machine Type KeySlots.
- Validate that the type of a KeySlot targeted by a ``ComSecOcToCryptoKeySlotMapping`` is of MachineType, otherwise a warning shall be generated.

.. note::
    As of the current design, we only support ``ComSecOcToCryptoKeySlotMapping`` and no other cross FC use-cases.

**N-to-1 Mapping of InstanceSpecifier to KeySlots**
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

With Machine Type KeySlots, n-to-1 mappings to KeySlots are required.
KeySlots within KSP shall be identified via numerical values. 
Only during the ``LoadKeySlot`` call the `InstanceSpecifier` shall be used and translated to the corresponding numerical value via the ``IKeyManagerConfig::getKeySlotId()`` API.

In order to allow this multiplicity, the association of a `InstanceSpecifier` to a KeySlot shall be external to the KeySlot itself.
This allows linking multiple `InstanceSpecifier` to a single KeySlot.
To store this information `FlatCfg` needs to maintain a mapping structure, mapping each `InstanceSpecifier` to the corresponding `KeySlotId`.
During the ``LoadKeySlot`` call, the ``KeySlotId`` of an ``InstanceSpecifier`` can be queried via ``IKeyManagerConfig::getKeySlotId()`` from this structure.

During the parse phase of `FlatCfg` this structure shall be filled for each ``InstanceSpecifier``.

**SDG Extension to gather the COM Processes**
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In VRTE the COM FC is implemented in several processes including execution manifests.
AR does not define a way to query the COM processes, since AR does not require it to be dedicated processes at all. 

The following approaches were considered bridge this gap but rejected to:

- ``functionClusterAffiliation`` on the ``Process`` class may identify the affiliation with COM
    - No definitions for FC COM exist.
- ``NonOsModuleInstantiation`` on the ``Machine`` class may identify the affiliation with COM
    - No ``NonOsModuleInstantiation`` definitions for FC COM exist.
- ``SecureCommunicationDeployment`` on the ``Machine`` may allow adding elements to allow linking to the COM process.
    - `AR21-11` does not provide a definition of ``SecureCommunicationDeployment`` and can thus not yet be extended.

The following approach was chosen:

.. des_dec:: Identification of COM Processes
    :id: DD_KSP_CROSSFC_COMIDENTIFICATION
    :status: draft
    :relates_to: SC_SVC_KEYS

    In order to get the UIDs of the COM processes a manual link needs to be established to each process.
    This link will be established via an SDG Extension under the ``CryptoMoudelInstantiation`` as per the following example:

    .. literalinclude:: assets/code/COM_SDG.xml
        :language: xml
    
.. note::
    Currently only two very different Cross-FC use-cases are defined by AR, which makes it hard to define a generic pattern.
    With the addition of new cross-FC use-cases potentially similar gaps arise or the (link to process) gap is closed in an AR manner.
    In such a scenario this design decision shall be revisited.

**KeySlot usage by multiple SWCL**
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In order to prevent any issues due to multiple definitions of KeySlots in different flatcfg bin files, the following strategies were considered but rejected:

- Strategy to always allocate a KeySlots to a single bin file.
    - The identified approaches all required to have the complete configuration available. Otherwise, clashed cannot be prevented.

The following approach was chosen:

.. des_dec:: Allow multi definition of KeySlot in flatcfg bin files
    :id: DD_KSP_CFG_MULTIDEFINITION_OF_KEYSLOTS
    :status: draft
    :relates_to: SC_SVC_CONFIG

    All FlatCfg bin files may contain all relevant KeySlots. 
    This potentially leads to multiple definitions, which is accepted.
    During parsing of the flatcfg bin files, all definitions shall be verified among each other.
    If a non matching definition is identified, this represents a configuration error and the corresponding KeySlot shall be reject with a error log.

.. note::
    We should additionally also verify this during the generation of flatcfg files and prevent thus such issues.
    This however introduces the limitation, that we need the complete configuration to generate flatcfg bin files.
    This however is a separate point to take care of.

**Extension of KeySlotManager & RuntimeKeyContainer to support multiple UIDs**
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In order to fulfill the needs to grant multiple processes access to a single KeySlot (e.g PER use-case) the following approaches were analyzed:

- Using GIDs to provide access rights to multiple processes to single KeySlot
    - The caller authentication is implemented via the IPC. Hereby, different IPC mechanisms provide different identifier. The UID + primary GID could be queried by all relevant IPC mechanisms. Fetching supplementary groups however was not supported by all IPC mechanisms. Requiring the process to use the "KeySlot GID" as its primary GID may clash with other use-case and does seems not feasible.

The following approach was chosen:

.. des_dec:: Allow multiple UIDs access to a KeySlot
    :id: DD_KSP_CROSSFC_MULTIACCESS
    :status: draft
    :relates_to: SC_SVC_KEYS

    In order to fulfill the needs for access control, we extend the ``KeySlotManager`` class as well as the ``RuntimeKeyContainer`` class to support storing multiple UIDs for each element (``KeySlot`` & ``CryptoObject``).

    Each element needs:

    - a single UID to determine RW access
    - a variable number of UIDs to determine RO accesses. 
    
    The variable number of RO accesses can be implemented using e.g. a ``ara::core::Vector`` which would allow to make use of pre-allocated memory pools in case no dynamic memory allocations are allowed at the respective point in time.

.. note::
    The exact details for these extensions are not in scope of this concept.
    The proposal here, however, shall be taken as input, so that access control can serve also KeySlots with multiple users. 
    To be planned separately when access control on KeySlots & RuntimeKeyMaterial is worked on. 
    Hint: access control during LoadKeySlot shall still be performed.

**Collection of all UIDs to populate KeySlotmanager & RuntimeKeyContainer**
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Proposals:

- Pre-Loading: In order to populate the UIDs to enable access control on KeyMaterial, we shall extend the ``IKeyManagerConfig`` Interface with a method to gather all UIDs allowed to access this particular KeySlot.
- On-Demand: Add new UIDs at each LoadKeySlot to the respective elements (KeySlotManager & RuntimeKeyContainer) (Afaik. No ``IKeyManagerConfig`` changes required.)

.. note::
    The exact details for these extensions are not in scope of this concept.
    The proposal here, however, shall be taken as input, so that access control can serve also KeySlots with multiple users. 
    To be planned separately when access control on KeySlots & RuntimeKeyMaterial is worked on. 
    Hint: access control during LoadKeySlot shall still be performed.


**Detailed analysis of Machine keyslots used by Persistency**
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

**Instance specifier format **

Derived as per ``SWC_CORE_10203`` No deviations in case persistency use cases.

**Access control of keyslots for persistency use cases**

With the understanding of AUTOSAR explanation in the section "7.2.1" of ``AUTOSAR_AP_SWS_Cryptography`` and the concept available already in sections above.
There would be one process that would have Read and Write access which is key manager application. There could be more than one process that would have read-only access
to the keyslot based on how the user configures.

This is same as in case of Machine keyslots used by COM processes.

**Special consideration for keyslots used in case of ara::per **

#. ara::per is implemented as a "library-only" FC in VRTE.
#. Therefore, the processes which perform cryptographic operations using loaded key in the ``crypto_daemon`` could be non-trusted application processes.
#. Though the key material is concealed from the user process of ara::crypto, more than 2 processes using a same key to perform cryptographic operations pose a security threat.

**Design decisions**

#. ara::crypto does not impose any additional restrictions on the number of processes that can use a keyslot, and shall simply allow as configured by the user.

Rationale :
    #. There are no AUTOSAR requirements to impose restrictions on the number of processes that can use a keyslot for persistency use cases.
    #. If ara::crypto imposes a restriction then it could contradict a project specific requirement.
    #. If there are project specific  requirements in the future, that must be handled in a way that does not contradict the AUTOSAR requirements or requirements from other projects.
    #. Therefore, any further requirements regarding access control of keyslots for persistency use cases must be handled in a configurable manner and not generalized for all users.
    #. It is possible for the users of xAAP to restrict the number of processes accessing keyslots purely by configuring arxml elements.
    #. The restrictions, constraints which are applicable at tool level or by ara::persistency are beyond the scope of ara::crypto.

.. des_dec:: UID collection for persistency use cases
    :id: DD_KSP_PER_CROSSFC_ACCESS_UIDS
    :status: draft
    :relates_to: SC_SVC_KEYS
    
    List of UIDs which have read-only access to machine keyslots meant for persistency use cases from persistency deployment mappings.
    The persistency use-case is defined as follows: a ``PersistencyDeployment`` / ``PersistencyDeploymentElement`` may be linked to a ``CryptoKeySlot`` via the ``PersistencyDeploymentToCryptoKeySlotMapping`` / ``PersistencyDeploymentElementToCryptoKeySlotMapping``.
    The ``PersistencyDeployment`` itself is linked to a ``Process`` via the ``PersistencyPortPrototypeToDeploymentMapping``, which represents the applications process making use of the PER functionality.
