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


Lifetimes & Reference Counting
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In order to properly manage the lifetime of objects in the context of the KeyStorageProvider, reference counting is utilized.
Reference counting is hereby implemented in the RuntimeKeyContainer as well as the KeySlotManager classes.
Once a reference count reaches zero, the corresponding element is cleaned-up and the allocated resources are released.

The following use-cases for modifying the reference count are supported:

**RuntimeKeyContainer**

* **CryptoObject on Library-side**

  * Every CryptoObject on the library-side maintains the reference count on the corresponding RuntimeKeyContainer element. 
  * At creation it is incremented, at destruction decremented.

* **Usage of CryptoObject**

  * When setting a CryptoObject on a CryptoContext via e.g. SetKey, the reference count of the corresponding RuntimeKeyContainer element is incremented. 
  * At the destruction of the CryptoContext the reference count is decremented. 
  * When a CryptoObject is already set on a CryptoContext, but then replaced with another e.g. by another call to SetKey, the reference count of the (old) CryptoObject is decremented.
  * Each library-side CryptoContext corresponds to an element on the backend-side. This backend-side element triggers the increment / decrement operations for the CryptoObject.

* **Caching of KeySlot contents**

  * A KeySlot whose content is already cached into the RuntimeKeyContainer maintains the reference count on the corresponding RuntimeKeyContainer element. 
  * Hereby the KeySlotManager is maintaining the reference count. 
  * The lifetime of the corresponding element in the KeySlotManager extends the lifetime of the element in the RuntimeKeyContainer. 
  * Once the content of the KeySlot changes, the KeySlotManager releases the element in the RuntimeKeyContainer and thereby decrements the reference count on it, before then incrementing the reference count of the new RuntimeKeyContainer element, which caches the new content of the KeySlot.

* **VolatileTrustedContainer**

  * Each VolatileTrustedContainer defines the lifetime of the corresponding reserved element in the RuntimeKeyContainer via its IOInterface on the library-side.
  * Additionally a IOInterface of a VolatileTrustedContainer may also maintain an InstanceHandle, which represents the usable instance of the VolatileTrustedContainer. The lifetime of this usable instance is extended by the IOInterface.

**KeySlot RefCount:**

* **KeySlot on Library-side**

  * Every KeySlot object on the library-side maintains the reference count on the corresponding element in the KeySlotManager.
  * At creation it is incremented, at destruction decremented.

* **LoadAllKeySlots**

  * LoadAllKeySlots is a special case, hereby, the reference count is incremented for all elements in the KeySlotManager, in order to load the contents of the KeySlots at startup.
  * This initial increment of the reference count is never undone; thus all elements stay alive until the shutdown of the system.
  
* **IOInterface on Library-side associated with a KeySlot**

  * An IOInterface created by opening a KeySlot will increment the reference count of the corresponding element in the KeySlot manager.
  * Once the IOInterface is destroyed, the reference is decremented.

* **Daemon-side KeySlot operations**

  * Some operations can change a KeySlot without involving an IOInterface.
  * Before performing such a operation the reference count of the corresponding KeySlotManager element is incremented and after the operation decremented.
  * These operations are performed by the KeyStorageProvider class on the daemon side.
