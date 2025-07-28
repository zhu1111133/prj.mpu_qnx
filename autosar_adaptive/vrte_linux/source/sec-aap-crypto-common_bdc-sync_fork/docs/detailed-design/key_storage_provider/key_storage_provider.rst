KeyStorageProvider detailed design
==================================

**Overview:**
-------------

Elements in KeyStorageProvider
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The KeyStorageProvider deals with four different types of elements: CryptoObjects, KeySlots, VolatileTrustedContainer and IOInterfaces.

**CryptoObject**

A CryptoObject represents a key including its meta data as per AUTOSAR. 
In our context, the CryptoObject is a runtime entity, which can be used while perfroming crypto operations as well as querying any of its meta data.
The CryptoObject, within its lifetime, is stored in the RamKeyContainer class. 
Any interaction via the CryptoObject is therefore implemented in the RamKeyContainer and exposed via the IKeyStorageProvider interface.

**KeySlot**

A KeySlot is a storage container, which allows the persistent storage of CryptoObjects.
The KeySlot thus allows loading a CryptoObject from the persistent storage into the runtime storage and therefore its usage. 
The reverse operation of storing a CryptoObject from the runtime storage into the persistent storage is also supported.
KeySlots, as per AUTOSAR, define additional properties per KeySlot, such as a capacity for the persistent storage or restrictions what types of CryptoObjects may be stored in the KeySlot.
In our context, the KeySlots are handled by the KeySlotManager class.
Hereby, the KeySlotManager makes use of the RamKeyContainer in order to cache the content (CryptoObject) of the KeySlot for runtime usage.
Appropriate APIs are exposed to the user via the IKeyStorageProvider interface.

**VolatileTrustedContainer**

A VolatileTrustedContainer is similiar to a KeySlot, a storage container for CryptoObjects.
The VolatileTrustedContainer however does not persistently store its content but as the name suggest only till a restart or the destruction of the container.
In contrast to the CryptoObject, which is a runtime element and therefore also stored volatile, the VolatileTrustedContainer defines a container to hold CryptoObjects and allow Importing to or loading from this container.
The resources allocated by a VolatileTrustedContainer i.e. the runtime storage are provided and maintained by the RamKeyContainer.
The interaction with a VolatileTrustedContainer however is never done directly, but always via a IOInterface.

**IOInterface**

An IOInterface is a abstract handle for both KeySlots as well as VolatileTrustedContainer.
It therefore allows interacting with both elements in a common fashion.
Furthermore, is the IOInterface the bridging element between the AUROSAR keys and crypt namespaces.
Therefore, a IOInterface can be opened on a KeySlot (of the keys namespace) and used to load the content via the CryptoProvider (of the crypt namespace).
IOInterfaces are handled by the KeyStorageProvider class. In-case, the IOInterface refers to a KeySlot, any call might be forwarded to the KeySlotManager.

**Service-side Classes**
------------------------

**Connection between Handler and KeyStorageProvider**

.. uml:: class_diagrams/ClassKSPService_Handler.plantuml
..   :scale: 100 %

**Internals of KeyStorageProvider**

.. uml:: class_diagrams/ClassKSPService_Internal.plantuml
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

**Design Concepts**
-------------------

Reference Counting
^^^^^^^^^^^^^^^^^^

In order to properly manage the lifetime of objects in the context of the KeyStorageProvider, reference counting is utilized.
Reference counting is hereby implemented in the RamKeyContainer as well as the KeySlotManager classes.
Once a reference count reaches zero, the corresponding element is cleaned-up and the allocated resources are released.

In the following, the use-cases for modifying the reference counts are described.

**RamKeyContainer**

* **CryptoObject on Library-side**

  * Every CryptoObject on the library-side maintains the reference count on the corresponding RamKeyContainer element. 
  * At creation it is incremented, at destruction decremented.

* **Usage of CryptoObject**

  * When setting a CryptoObject on a CryptoContext via e.g. SetKey, the reference count of the corresponding RamKeyContainer element is incremented. 
  * At the destruction of the CryptoContext the reference count is decremented. 
  * Also when a CryptoObject is already set on a CryptoContext, but then replaced with another e.g. by another call to SetKey, the reference count of the (old) CryptoObject is decremented.
  * Each library-side CryptoContext gives rise to a corresponding element on the backend-side. This backend-side element triggers the increment / decrement operations for the CryptoObject.

* **Caching of KeySlot contents**

  * A KeySlot, whose content is already cached into the RamKeyContainer maintains the reference count on the corresponding RamKeyContainer element. 
  * Hereby, the KeySlotManager is maintaining, the reference count. 
  * The lifetime of the corresponding element in the KeySlotManager extends the lifetime of the element in the RamKeyContainer. 
  * Once the content of the KeySlot changes, the KeySlotManager, releases the element in the RamKeyContainer (and therefore decrements the reference count on it), before it then increments the reference count of the new RamKeyContainer element, which does cache the new content of the KeySlot.

* **VolatileTrustedContainer**

  * Each VolatileTrustedContainer does define the lifetime of the corresponding reserved element in the RamKeyContainer via its IOInterface on the library-side.
  * Additionally, can a IOInterface of a VolatileTrustedContainer also maintain an InstanceHandle, which represents the usaable instance of the VolatileTrustedContainer. The lifetime of this usable instance, is extended by the IOInterface.

**KeySlot RefCount:**

* **KeySlot on Library-side**

  * Every KeySlot object on the library-side maintains the reference count on the corresponding element in the KeySlotManager.
  * At creation it is incremented, at destruction decremented.

* **LoadAllKeySlots**

  * LoadAllKeySlots is a special case, hereby, the reference count is incremented for all elements in the KeySlotManager, in order to load the contents of the KeySlots at startup.
  * This initial increment of the reference count is never undone; thus all elements stay alive till the shutdown of the system.
  
* **IOInterface on Library-side associated with a KeySlot**

  * A IOInterface created by opening a KeySlot will increment the reference count of the corresponding element in the KeySlot manager.
  * Once the IOInterface is destroyed, the reference is decremented.

* **Daemon-side KeySlot operations**

  * Some operations can change a KeySlot without involving a IOInterface.
  * Before performing such a operation, the reference count of the corresponding KeySlotManager element is incremented and after the operation decremented.
  * These operations are performed by the KeyStorageProvider class on the daemon side.
  
Multi-Threaded access to CryptoObjects
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

CryptoObjects might need simultaneous access from multiple threads i.e. a key might be used in multiple different crypto contexts, which may reside in different threads.
On the other hand, are CryptoObjects potentially confidential information, which might need restrictive storage constraints and specific handling.
Furthermore, are the resources which fulfil  the restrictive storage constraints limited.
In order to fulfil  all these goals, all CryptoObjects are commonly stored in the RamKeyContainer.
Hereby, the RamKeyContainer can make use of an appropriate, restrictive storage mechanism.
Furthermore, in order to allows multi-threaded access to the data, certain restrictions are implemented and need to be followed in order to use content of the RamKeyContainer.

Each element in the RamKeyContainer, is therefore in one of the two states: writeable or read-only.

A writeable element can be modified via APIs of the RamKeyContainer e.g. new data can be stored in the element or the content properties can be changed. 
As long as the state is writeable, reading of the data is not allowed.

In order to access the data, the element needs to be switched into the read-only state via an RamKeyContainer API. 
After this switch, the data of the element can be access, however no modifications are possible.
Hereby, it is not possible to switch the element back into the writeable state.
This is due to the fact, that some entity may has already requested and stored a reference to the data stored in the element.

By implementing this state handling, a concurrent (read) access to CryptoObjects is possible, while still having a single, dedicated storage location.
