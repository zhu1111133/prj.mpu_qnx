**Overview:**
-------------

Elements in KeyStorageProvider
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The KeyStorageProvider deals with four different types of elements: CryptoObjects, KeySlots, VolatileTrustedContainer and IOInterfaces.

**CryptoObject**

A CryptoObject represents a key including its meta data as per AUTOSAR. 
In our context, the CryptoObject is a runtime entity, which can be used while perfroming crypto operations as well as querying any of its meta data.
The CryptoObject, within its lifetime, is stored in the RuntimeKeyContainer class. 
Any interaction via the CryptoObject is therefore implemented in the RuntimeKeyContainer and exposed via the IKeyStorageProvider interface.

**KeySlot**

A KeySlot is a storage container, which allows the persistent storage of CryptoObjects.
The KeySlot thus allows loading a CryptoObject from the persistent storage into the runtime storage and therefore its usage. 
The reverse operation of storing a CryptoObject from the runtime storage into the persistent storage is also supported.
KeySlots, as per AUTOSAR, define additional properties per KeySlot, such as a capacity for the persistent storage or restrictions what types of CryptoObjects may be stored in the KeySlot.
In our context, the KeySlots are handled by the KeySlotManager class.
Hereby, the KeySlotManager makes use of the RuntimeKeyContainer in order to cache the content (CryptoObject) of the KeySlot for runtime usage.
Appropriate APIs are exposed to the user via the IKeyStorageProvider interface.

**VolatileTrustedContainer**

A VolatileTrustedContainer is similiar to a KeySlot, as it provides a storage container for CryptoObjects.
However it does not persistently store its content as its name suggest, stored CryptoObjects are only stored until the destruction of the container or a crypto daemon restart.
In contrast to the CryptoObject, which is a runtime element and therefore also stored volatile, the VolatileTrustedContainer defines a container to hold CryptoObjects and allows importing to or loading from this container.
The resources allocated by a VolatileTrustedContainer i.e. the runtime storage are provided and maintained by the RuntimeKeyContainer.
The interaction with a VolatileTrustedContainer however is never done directly, but always via an IOInterface.

**IOInterface**

An IOInterface is a abstract handle for both KeySlots as well as VolatileTrustedContainer.
It therefore allows interacting with both elements in a common fashion.
The IOInterface also implements the bridging element between the AUROSAR keys and crypt namespaces.
Therefore, an IOInterface can be opened on a KeySlot (of the keys namespace) and then load the content via the CryptoProvider (of the crypt namespace).
IOInterfaces are handled by the KeyStorageProvider class. In-case the IOInterface refers to a KeySlot, every call will be forwarded to the KeySlotManager.

**Design Concepts**
-------------------

.. toctree::
   :maxdepth: 1

   concepts/deployments.rst
   concepts/lifetimes.rst
   concepts/multi_threading.rst
   concepts/machine_keySlots.rst

**Service-side Classes**
------------------------

**Connection between Handler and KeyStorageProvider**

.. uml:: class_diagrams/ClassKSPService_Handler.plantuml
..   :scale: 100 %

Internals of KeyStorageProvider
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**KeyStorageProvider Class**

.. uml:: class_diagrams/ClassKSPService_Internal.plantuml
..   :scale: 100 %

**KeySlotManager Class**

.. uml:: class_diagrams/ClassKeySlotManager.plantuml
..   :scale: 100 %

**RuntimeKeyContainer Class**

.. uml:: class_diagrams/ClassRuntimeKeyContainer.plantuml
..   :scale: 100 %

**DeploymentManager Class**

.. uml:: class_diagrams/ClassDeploymentManager.plantuml
..   :scale: 100 %

**Persistent Deployment Class**

.. uml:: class_diagrams/ClassPersistentDeployments.plantuml
..   :scale: 100 %

**Runtime Deployment Class**

.. uml:: class_diagrams/ClassRuntimeDeployments.plantuml
..   :scale: 100 %

**Keyslot binary file Class**

.. uml:: class_diagrams/ClassDeploymentConfigFilemanager.plantuml
..   :scale: 100 %

**Library-side Classes:**
-------------------------

.. uml:: class_diagrams/ClassKSPLibrary.plantuml
..   :scale: 100 %

**Sequence Diagrams:**
----------------------

.. toctree::
	:maxdepth: 1

	sequence_diagrams/sequence-diagrams.rst
