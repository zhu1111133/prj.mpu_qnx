#####################
Product Documentation
#####################


************
Introduction
************

Persistency is a Functional Cluster within the Adaptive Platform architecture.

The Persistency Functional Cluster provides access to Adaptive Applications to the underlying file system - this is necessary for two reasons. Firstly, the Persistency Functional Cluster enables the Platform to enforce access control and resource management for storage and, secondly, the PSE51 sub-set of POSIX supported by AUTOSAR for Adaptive Applications does not allow direct access to the file system and therefore a platform abstraction is required. Adaptive Applications can use the Persistency Functional Cluster to store state across multiple driving cycles, access configuration data, etc.

As a Functional Cluster, Persistency presents a C++ API to applications that implements persistent storage of data either as flat files or as key-value databases. The C++ API is implemented within the AUTOSAR standard namespace ``ara::per``.

The Persistency API is implemented according to the AUTOSAR standard R21-11.

The Functional Cluster code, provided as part of a library with VRTE Middleware, must therefore be linked into any application that uses Persistency.


***********
Interaction
***********

Use of the Persistency APIs is only possible after a successful initialization. It is the responsibility of the application author to initialize all associated modules (including Persistency) by calling ``ara::core::Initialize()`` and verifying that the initialization was successful.

APIs can be clustered in four different categories:

* Global APIs that are valid for entire Persistency.
* APIs that are referencing the storage by the ``ara::core::InstanceSpecifier`` as an argument and could return shared handle to the storage.
* APIs that operate on the appropriate storage class using ``ara::per::SharedHandle`` and could return an unique handle to the file accessor.
* APIs that operate on the appropriate file accessor class using ``ara::per::UniqueHandle``.

See Section `API List`_ for details on the APIs.

*******************************
Features / Main Functionalities
*******************************

The Persistency Functional Cluster is responsible for managing an Adaptive Applications access to the underlying file system. The cluster enables the Adaptive Platform to control access to storage and thus enforce access control and resource management.

Persistency provides two platform abstractions that enable Adaptive Applications to access the file system:

-  File Storage: direct read/write access to files in a file array via an Adaptive Application's port prototypes. A file storage agregates a "file array" which is an AUTOSAR element that defines a collection of single files.
   A file storage is the deployment-side counterpart to a  **PersistencyFileStorageInterface**.

-  Key-Value Storage: a flat-database supporting pairs of keys and associated values.


File Storage
============

The RTA-VRTE implementation of Persistency supports direct file access via a port-prototype typed by a **PersistencyFileStorageInterface** mapped
to a FileStorage.

An Adaptive Application uses an instance of the :cpp:class:`ara::per::FileStorage` class (an object factory) to create read/write/read-write accessor classes that can then be used to access individual files within a File Array.

An instance of the :cpp:class:`ara::per::FileStorage` object factory is the only supported method for the instantiation of `Read accessor API`_ and `Read/Write accessor API`_ classes.

The :cpp:class:`ara::per::FileStorage` class cannot be instantiated directly but instead it is created via the :cpp:func:`ara::per::OpenFileStorage` function. The argument to the :cpp:func:`ara::per::OpenFileStorage` function is an
``InstanceSpecifier`` that specifies the **shortName** of the port-prototype. This object factory can then be used to create one or more file accessor objects.

.. code:: cpp

   #include <ara/per/file_storage.h> // Create an instance of the FileStorage object factory
   auto fs_res = OpenFileStorage(InstanceSpecifier( shortName ) );
   SharedHandle<FileStorage> fsh = fs_res.Value();

The :cpp:class:`ara::per::FileStorage` object factory can then be used to create instances of the file accessor classes `Read accessor API`_ and `Read/Write accessor API`_, that can then
read/write the file. The argument to the functions which create instances of the accessor classes, ``filename``, is the name of an entry in the File Array configured for the
:cpp:class:`ara::per::FileStorage`. The ``Value`` method of the returned value can be used to get the instance of the :cpp:class:`ara::per::FileStorage` class. This object can then be used to obtain the desired Accessor class.

.. code:: cpp

   // Get read access to file
   auto accessor_res = fsh->OpenFileReadOnly("filename" );
   if (accessor_res.HasValue()) auto file = std::move(accessor_res).Value();
   //...

See Section `File storage API`_ for details on the file access.


Key-Value Storage (KVS)
=======================

The Persistency Functional Cluster supports Key-Value Databases that can be used to impose a structure on information within a file.

A key-value database stores multiple data items where each item is a pair of a key and a value. The Persistency API provides mechanisms to operate on the pairs within a database including
locating values with a known key, finding all keys present in the database, and updating the value associated with a key.

The :cpp:class:`ara::per::KeyValueStorage` class cannot be instantiated directly but instead it is created via the :cpp:func:`ara::per::OpenKeyValueStorage` function. The argument to the :cpp:func:`ara::per::OpenKeyValueStorage` function is an
``InstanceSpecifier`` referring to a deployment which in turn defines a path to a folder where the Key-Value Database and its redundant copies will be created and managed.

The ``Value`` method of the returned value can be used to get the instance of the :cpp:class:`ara::per::KeyValueStorage` class. This object can then be used to operate on the database.

.. code:: cpp

   #include <ara/per/key_value_storage.h> // Create an instance of the
   KeyValueStorage class auto kvs_res = OpenKeyValueStorage(
   ara::core::InstanceSpecifier( shortName ) );
   SharedHandle<KeyValueStorage> kvsh = std::move( kvs_res.Value() );


.. warning::
    For speed reasons, the current implementation of KVS reads the entire
    storage into RAM when opening the KVS. Because of this, memory will be
    dynamically allocated at run-time. For safety-relevant applications,
    KVS should be opened before the application reports `kRunning` so that
    safety requirements regarding dynamic memory allocation are met.

    In addition, the creation of dynamic KV-pairs will also cause memory to
    be allocated dynamically at run-time, it is therefore recommended that
    KV-pairs are not dynamically created for safety-relevant applications.

Primitive Data
--------------


For primitive data, e.g. integers, the key-value pairs can then be accessed directly using methods of the :cpp:class:`ara::per::KeyValueStorage` class, e.g.:

.. code:: cpp

   kvsh->SetValue( "key", 123 );

The :cpp:class:`ara::per::KeyValueStorage` class supports overloaded methods for each of the standard AUTOSAR data types.


Complex Data
------------

Persistency also supports complex data in the form of ``Vector`` of primitive data types.
All other complex data types have to be serialized to the ``Vector`` of ``int8_t`` by the Adaptive Application.

.. code:: cpp

   kvsh->GetValue<ara::core::Vector<int8_t>>( "key" );

See Section `Key-Value storage API`_ for the Key-value database.


Access Control
==============

Access control, in particular parallel access, is defined for
Persistency by AUTOSAR.

Persistent data is never shared between two or more Processes, and hence
is always local to one Process. Key-Value Storages and File Storages are
mapped to Processes and Port Prototypes during deployment.

As part of deployment, only one Process can be defined for each mapping;
if data needs to be shared between Processes, the Functional Cluster
Communication Management should be used. Persistent data can, however,
be shared between multiple threads of the same application, running in
the context of the same Process. There are two ways to create shared
access:

#. The :cpp:class:`ara::per::SharedHandle` returned by :cpp:func:`ara::per::OpenKeyValueStorage` and :cpp:func:`ara::per::OpenFileStorage` can be copied to another thread.

#. The :cpp:func:`ara::per::OpenKeyValueStorage` or :cpp:func:`ara::per::OpenFileStorage` APIs can be called in independent threads for the same :cpp:class:`ara::per::KeyValueStorage` or :cpp:class:`ara::per::FileStorage`.
   :cpp:class:`ara::per::UniqueHandle` returned by :cpp:func:`ara::per::FileStorage::OpenFileReadWrite`, :cpp:func:`ara::per::FileStorage::OpenFileReadOnly` and :cpp:func:`ara::per::FileStorage::OpenFileWriteOnly` guarantees the access restriction.

Access to single keys of a :cpp:class:`ara::per::KeyValueStorage` from multiple threads at the same time is possible due to the atomic nature of operations on Key-Value Databases.
Access to a single files of a :cpp:class:`ara::per::FileStorage` from multiple threads is **not** possible due to the impossibility of synchronizing read and write access to a single file.


Resource Management
===================

The Persistency Functional Cluster supports configuration of both an upper and a lower limit for the resources used by either a
:cpp:class:`ara::per::KeyValueStorage` or a :cpp:class:`ara::per::FileStorage`.

Upper and lower limits for resource use can be defined using **PersistencyDeployment.maximumAllowedSize** and **PersistencyDeployment.minimumSustainedSize** respectively.

.. note:: Resource Management is not implemented yet


Data Consistency
================

The Persistency Functional Cluster takes care about data consistency and data integrity.

The following features are supported:

* AUTOSAR integrity checking: *CRC*

* AUTOSAR redundancy handling: *M out of N*

* Power fail-safe operation on redundant files, achieved by creation of working copy during opening of a Key-Value or a File storage.

Redundancy and integrity checking is optional in AUTOSAR, and it is also possible to use them in combination.

Redundancy is configured in two stages:

*  Application design stage: The application developer can enable or disable redundancy for the selected storages using **PersistencyInterface.redundancy**.

*  Deployment Stage: System integrator can configure desired handling(s) and scope for each storage separately using **PersistencyDeployment.redundancyHandling**.
   Scope can be collection level, means the redundancy handling is applied on entire storage, or element level by applying it on key value-pair or single file.


Integrity Checking: CRC
-----------------------

Integrity checking with CRC enables an adaptive application to detect data integrity issues. For Key Value Storages, integrity errors are reported when
:cpp:func:`ara::per::OpenKeyValueStorage` is called, guaranteeing that potential data integrity errors are detected and reported immediately. This is not
the case for the file storage as the Adaptive Application will have to evaluate the return value of the APIs used when accessing the file, since the
errors can be only detected during reading (See `Read accessor API`_).

The CRC Algorithm is configured by using **PersistencyRedundancyCrc.algorithmFamily** and **PersistencyRedundancyCrc.algorithmLength**.

The following CRC algorithms are available:

+------------------------+-------------------+
| **algorithmFamily**    |**algorithmLength**|
|                        +----+----+----+----+
|                        | 8  | 16 | 32 | 64 |
+------------------------+----+----+----+----+
| CRC_J1850              | x  | \- | \- | \- |
+------------------------+----+----+----+----+
| CRC_CCITT_FALSE        | \- | x  | \- | \- |
+------------------------+----+----+----+----+
| CRC_ETHERNET           | \- | \- | x  | \- |
+------------------------+----+----+----+----+
| CRC_0x42F0E1EBA9EA3693 | \- | \- | \- | x  |
+------------------------+----+----+----+----+
| CRC_8H2F               | x  | \- | \- | \- |
+------------------------+----+----+----+----+
| CRC_16ARC              | \- | x  | \- | \- |
+------------------------+----+----+----+----+
| CRC_32P4               | \- | \- | x  | \- |
+------------------------+----+----+----+----+

.. note:: Algorithm family ``CRC_16ARC`` is not yet supported.


Redundancy Handling: M out of N
-------------------------------

.. uml:: img/mofn.puml

In order for persistency to recover corrupted data, it is necessary to configure
redundancy handling. Redundancy is specified in the form **M** of **N** where
**N** states how many copies of the *master file* should be made, and **M** specifies
how many of the instances (including the *master file*) should match. The above diagram
shows a **3** of **4** configuration. If the content of **M** instances matches, then
these are considered to be the correct data, and data can be recovered. For the purposes
of the redundancy calculation, the specified **N** specified will effectively be **N+1**,
since **N** does not count the master file.

Enabling redundancy in this way brings more robustness along with the possibility
to recover from data corruption, however this is at the cost of more space being
used in the underlying filesystem.

.. tip:: The System integrator should consider:

   * Impact on the storage capacity.
   * Writing more data will shorten lifetime expectation of the non-volatile memory.
   * Run-time aspects: Increased time required for the initialization, access takes longer.
   * **M** and **N** should be selected such that a clear majority of files can be
     determined, usually by ensuring that **M** and **(N+1)-M** are not equal.

Redundancy is configured by using **PersistencyRedundancyMOutOfN.m** and **PersistencyRedundancyMOutOfN.n**.

Recovery
--------

When **M of N** redundancy handling is enabled, Persistency will attempt to recover data from
the redundant copies. Two different recovery methods are implemented: *Implicit* and *Best effort*.


Implicit
^^^^^^^^

When an adaptive application calls :cpp:func:`ara::per::OpenKeyValueStorage` or :cpp:func:`ara::per::OpenFileStorage`
and there is enough redundant information available to recover, Persistency will provide corrected data to the
adaptive application without any further action required. On the next write operation
(:cpp:func:`ara::per::KeyValueStorage::SyncToStorage` or :cpp:func:`ara::per::ReadWriteAccessor::SyncToFile`) corrupted
instances are replaced with corrected information. If there is not enough redundant information available, the open
function will return ``kValidationError``.


Best Effort
^^^^^^^^^^^

When implicit recovery has failed, the adaptive application may try to perform *best effort* recovery. This means that
Persistency will retry the recovery of persistently-stored data. When this is not possible, the content will be replaced
with the storage's initial values, or will be empty in case there is no initial content defined. Best effort recovery
is explicitly explicitly triggered the adaptive application by calling :cpp:func:`ara::per::RecoverAllFiles`,
:cpp:func:`ara::per::FileStorage::RecoverFile` or :cpp:func:`ara::per::RecoverKeyValueStorage`.


Install, Update and Removal of Persistent Data
==============================================

The Persistency FC implements functionality for:

* Installation of the Key-Value and File storages at very first startup.

* Updating of the currently installed Key-Value and File storages with the updated content while considering update strategy.

* Removal of data on collection and element level.

* Roll-back of the entire storage to previous version.

Adaptive application can implicitly trigger respective operation by calling :cpp:func:`ara::per::OpenKeyValueStorage` or :cpp:func:`ara::per::OpenFileStorage`. An application can also explicitly trigger update of persistent data explicitly by calling :cpp:func:`ara::per::UpdatePersistency`.

The updating of Executable, Manifest or files with initial content is not enforced at run-time; this is in responsibility of Update and Configuration management.

Decisions about Installation, Update, Removal or Roll-back are based on comparing the *actual* **PersistencyDeployment.version** with the *persistently stored* value. The **PersistencyDeployment.version**
represents the version of each storage defined within the ECUCFG Manifest.

The **Executable.Version** represents the version of the Adaptive Application and is provided by the Execution Management. This version is also persisted, but is only used to notify applications when the application has registered a callback using ``RegisterApplicationDataUpdateCallback``. In this case, the callback is called for each updated storage.


Installation
------------

If the persisted value of the **PersistencyDeployment.version** is not available when :cpp:func:`ara::per::OpenKeyValueStorage`, :cpp:func:`ara::per::OpenFileStorage` or :cpp:func:`ara::per::UpdatePersistency` was called, then Persistency will perform the installation.

The initial content defined in the manifest file is installed into the newly created storages. Initial content for both key-value and file storage can be defined at two stages. In Application design stage
and in the Deployment stage. Combination of both is allowed as well; in this case values in Deployment configuration have higher precedence as values in the App. Design stage. If there is not initial content defined,
only empty files are created. Update strategy is also considered during initialization; initialization is skipped when update strategy is ``DELETE``.

Configurations elements for initial content of a Key-Value Storage:

-  App. Design stage: **PersistencyDataRequiredComSpec.initValue**

-  Deployment stage: **PersistencyKeyValuePair.initValue**

Configurations elements for initial content of a File Storage:

-  App. Design stage: **PersistencyFileProxy.contentUri**

-  Deployment stage: **PersistencyFile.contentUri**

The **contentUri** represent a file system path to the file with initial content.


Update
------

If the actual **PersistencyDeployment.version** is higher than persisted value when :cpp:func:`ara::per::OpenKeyValueStorage`, :cpp:func:`ara::per::OpenFileStorage` or :cpp:func:`ara::per::UpdatePersistency` was called, then Persistency will perform the update.
A backup of the affected storages is created prior to the update in order to allow roll-back of data. See Section `Roll-Back`_.

During update, Persistency compares the content of the updated manifest with the content of the existing storages and perform update based on the update strategy. Update strategy can be defined during the App.
Design stage and Deployment stage configuration.

Within each configuration stage the update strategy can be configured on:

-  Collection level: Valid for the entire Key-Value or File Storage. Possible values are defined in **PersistencyCollectionLevelUpdateStrategyEnum**:

   - **DELETE**
   - **KEEP_EXISTING**

-  Element level: Valid only for single Key-Value pair or File. Possible values are defined in **PersistencyElementLevelUpdateStrategyEnum**:

   - **DELETE**
   - **KEEP_EXISTING**
   - **OVERWRITE**

Update strategy decision matrix:

+---------------------------------+---------------------------------+
| **App. Design Stage**           | **Deployment Stage**            |
+----------------+----------------+----------------+----------------+
| **Collection   | **Element      | **Collection   | **Element      |
| Level**        | Level**        | Level**        | Level**        |
+----------------+----------------+----------------+----------------+
| X              | X              | X              | **O**          |
+----------------+----------------+----------------+----------------+
| X              | **O** (1)      | **O**          | \-             |
+----------------+----------------+----------------+----------------+
| X              | \-             | X              | **O**          |
+----------------+----------------+----------------+----------------+
| X              | \-             | **O**          | \-             |
+----------------+----------------+----------------+----------------+
| \-             | X              | X              | **O**          |
+----------------+----------------+----------------+----------------+
| \-             | X              | **O**          | \-             |
+----------------+----------------+----------------+----------------+
| \-             | \-             | X              | **O**          |
+----------------+----------------+----------------+----------------+
| \-             | \-             | **O**          | \-             |
+----------------+----------------+----------------+----------------+

.. note::

   "X": Update strategy is defined
   "O": Update strategy is defined and selected
   \- : Update strategy is not defined

   (1): When elements are configured only in app. design, the update strategy for those elements will override the collection level strategy in deployment configuration

   Collection level in deployment stage configuration is mandatory attribute and will override app. design stage configuration.
   Update stratge in app. design configuration is only recomendation and will bever be used.

The selected update strategy is applied on elements:

   - **DELETE** Element is deleted.
   - **KEEP_EXISTING** No change, content provided in the updated manifest is not installed.
   - **OVERWRITE** Existing elements gets overwritten with content provided in the updated manifest.


Roll-Back
---------

If the actual **PersistencyDeployment.version** is lower than persisted value when:cpp:func:`ara::per::OpenKeyValueStorage`, :cpp:func:`ara::per::OpenFileStorage` or :cpp:func:`ara::per::UpdatePersistency` was called *and* the storage backup for the actual **PersistencyDeployment.version** exists, then the Storage data are replaced with the data from backup.


Security
========

.. note:: Security relevant requirements are not yet implemented.


.. _public_interface_label:

********
API List
********

AUTOSAR requires that public types shall be designed to allow implementation without dynamic memory allocation
(``RS_AP_00129``). Unfortunately doing this is not always feasible.

Each API in the following lists will mention whether or not it may perform dynamic memory allocation, and under what
potential conditions this might occur.

The allocation information aims to be comprehensive, but does not aim to list a complete set of specific conditions which
may cause a memory allocation. In particular, if a condition is omitted because a memory allocation is inevitable, that
should **NOT** be taken as an implicit suggestion that that condition shall never occur (e.g. with dynamic allocation from
a recovery callback).

The tags used have the following meaning:

- ``[allocates::public]``: performs dynamic memory allocations due to an SWS requirement specifying that an allocating type is returned
- ``[allocates::pmr]``: performs dynamic memory allocations using ``ara::core::pmr::safe_memory_resource`` of a fixed size, which is pre-allocated during ``ara::core::Initialize``
- ``[allocates::checked]``: all instances of allocations are caught and so the exception will be returned as an error
- ``[no_allocate]``: does not perform any dynamic memory allocations

File storage API
================

- :cpp:func:`ara::per::OpenFileStorage`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::per::SharedHandle<ara::per::FileStorage>``, as well as internal containers to hold
     file storage information and metadata.
- :cpp:func:`ara::per::RecoverAllFiles`
   - ``[allocates::checked]`` Internal containers to hold file storage information and metadata.
- :cpp:func:`ara::per::ResetAllFiles`
   - ``[allocates::checked]`` Internal containers to hold file storage information and metadata.
- :cpp:func:`ara::per::GetCurrentFileStorageSize`
   - ``[no_allocate]``

- :cpp:func:`ara::per::FileStorage::OpenFileReadWrite`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::per::UniqueHandle<ara::per::ReadWriteAccessor>``, as well as internal containers to hold
     file information and metadata.
- :cpp:func:`ara::per::FileStorage::OpenFileReadOnly`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::per::UniqueHandle<ara::per::ReadAccessor>``, as well as internal containers to hold
     file information and metadata.
- :cpp:func:`ara::per::FileStorage::OpenFileWriteOnly`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::per::UniqueHandle<ara::per::ReadWriteAccessor>``, as well as internal containers to hold
     file information and metadata.
- :cpp:func:`ara::per::FileStorage::GetAllFileNames`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::core::Vector<ara::core::String>``.
- :cpp:func:`ara::per::FileStorage::DeleteFile`
   - ``[allocates::pmr]`` Internal containers to hold file information and metadata.
- :cpp:func:`ara::per::FileStorage::FileExists`
   - ``[allocates::pmr]`` Internal containers to hold file information and metadata.
- :cpp:func:`ara::per::FileStorage::RecoverFile`
   - ``[allocates::pmr]`` Internal containers to hold file information and metadata.
- :cpp:func:`ara::per::FileStorage::ResetFile`
   - ``[allocates::pmr]`` Internal containers to hold file information and metadata.
- :cpp:func:`ara::per::FileStorage::GetCurrentFileSize`
   - ``[allocates::pmr]`` Internal containers to hold file information and metadata.
- :cpp:func:`ara::per::FileStorage::GetFileInfo`
   - ``[allocates::pmr]`` Internal containers to hold file information and metadata.

Read accessor API
-----------------

- :cpp:func:`ara::per::ReadAccessor::PeekChar`
   - ``[allocates::public]``, ``[allocates::checked]`` May need to allocate containers to pass to recovery callback.
- :cpp:func:`ara::per::ReadAccessor::PeekByte`
   - ``[allocates::public]``, ``[allocates::checked]`` May need to allocate containers to pass to recovery callback.
- :cpp:func:`ara::per::ReadAccessor::GetChar`
   - ``[allocates::public]``, ``[allocates::checked]`` May need to allocate containers to pass to recovery callback.
- :cpp:func:`ara::per::ReadAccessor::GetByte`
   - ``[allocates::public]``, ``[allocates::checked]`` May need to allocate containers to pass to recovery callback.
- :cpp:func:`ara::per::ReadAccessor::ReadText`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::core::String``, and may need to allocate containers to pass to recovery callback.
- :cpp:func:`ara::per::ReadAccessor::ReadBinary`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::core::Vector<ara::core::Byte>``, and may need to allocate containers to pass to recovery callback.
- :cpp:func:`ara::per::ReadAccessor::ReadLine`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::core::String``, and may need to allocate containers to pass to recovery callback.
- :cpp:func:`ara::per::ReadAccessor::GetSize`
   - ``[no_allocate]``

- :cpp:func:`ara::per::ReadAccessor::GetPosition`
   - ``[no_allocate]``
- :cpp:func:`ara::per::ReadAccessor::SetPosition`
   - ``[no_allocate]``
- :cpp:func:`ara::per::ReadAccessor::MovePosition`
   - ``[no_allocate]``
- :cpp:func:`ara::per::ReadAccessor::IsEof`
   - ``[no_allocate]``

Read/Write accessor API
-----------------------

- :cpp:func:`ara::per::ReadWriteAccessor::SyncToFile`
   - ``[no_allocate]``
- :cpp:func:`ara::per::ReadWriteAccessor::SetFileSize`
   - ``[no_allocate]`` (not implemented)
- :cpp:func:`ara::per::ReadWriteAccessor::WriteText`
   - ``[allocates::pmr]`` May create file and need to allocate internal containers to hold file information and metadata.
- :cpp:func:`ara::per::ReadWriteAccessor::WriteBinary`
   - ``[allocates::pmr]`` May create file and need to allocate internal containers to hold file information and metadata.
- :cpp:func:`ara::per::ReadWriteAccessor::operator<<`
   - ``[allocates::pmr]`` May create file and need to allocate internal containers to hold file information and metadata.


Key-Value storage API
=====================

- :cpp:func:`ara::per::OpenKeyValueStorage`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::per::SharedHandle<ara::per::KeyValueStorage>``, as well as internal containers to hold
     key-value storage information and metadata.
- :cpp:func:`ara::per::RecoverKeyValueStorage`
   - ``[allocates::checked]`` Internal containers to hold key-value storage information and metadata.
- :cpp:func:`ara::per::ResetKeyValueStorage`
   - ``[allocates::checked]`` Internal containers to hold key-value storage information and metadata.
- :cpp:func:`ara::per::GetCurrentKeyValueStorageSize`
   - ``[no_allocate]``

- :cpp:func:`ara::per::KeyValueStorage::GetAllKeys`
   - ``[allocates::public]``, ``[allocates::checked]`` Creates a ``ara::core::Vector<ara::core::String>``.
- :cpp:func:`ara::per::KeyValueStorage::KeyExists`
   - ``[no_allocate]``
- :cpp:func:`ara::per::KeyValueStorage::GetValue`
   - ``[allocates::public]``, ``[allocates::checked]`` Deserialization dynamically allocates a buffer, and also the return type if it's a container or string.
- :cpp:func:`ara::per::KeyValueStorage::SetValue`
   - ``[allocates::checked]`` Value is stored in memory.
- :cpp:func:`ara::per::KeyValueStorage::RemoveKey`
   - ``[no_allocate]``
- :cpp:func:`ara::per::KeyValueStorage::RecoverKey`
   - ``[no_allocate]`` (not implemented)
- :cpp:func:`ara::per::KeyValueStorage::ResetKey`
   - ``[allocates::public]``, ``[allocates::checked]`` Value is stored in memory.
- :cpp:func:`ara::per::KeyValueStorage::RemoveAllKeys`
   - ``[no_allocate]``
- :cpp:func:`ara::per::KeyValueStorage::SyncToStorage`
   - ``[no_allocate]``
- :cpp:func:`ara::per::KeyValueStorage::DiscardPendingChanges`
   - ``[allocates::pmr]`` May read old storage contents from disk into memory.

.. warning::

   The AUTOSAR specification states that calls to the `SetValue`, `GetValue`, `RemoveKey`,
   `RecoverKey`, or `ResetKey` APIs should only block each other in the case that they
   are operating on the same key-value pair. In the current implementation, these APIs
   will block each other even when operating on different key-value pairs.


Persistent Data Update and Removal API
======================================

The Persistency functional cluster allows updating, removing or
resetting of :cpp:class:`ara::per::FileStorage` and :cpp:class:`ara::per::KeyValueStorage`. An application
may also register a callback function that will be called after update.

- :cpp:func:`ara::per::RegisterApplicationDataUpdateCallback`
   - ``[no_allocate]``
- :cpp:func:`ara::per::UpdatePersistency`
   - ``[allocates::checked]``, ``[allocates::pmr]`` Internal containers to hold information and metadata.
- :cpp:func:`ara::per::ResetPersistency`
   - ``[allocates::checked]``, ``[allocates::pmr]`` Internal containers to hold information and metadata.

Extensions to Persistency error codes
=====================================

The error codes defined in :cpp:enum:`ara::per::PerErrc` are extended with VRTE specific error codes starting from 256.

Generic Failures
----------------

- :cpp:member:`kExtGeneric`
- :cpp:member:`kExtParameter`
- :cpp:member:`kExtInternal`
- :cpp:member:`kExtNotImplemented`
- :cpp:member:`kExtRecoveryFailed`
- :cpp:member:`kExtPartialRecovery`
- :cpp:member:`kExtArithmeticOverflow`

Configuration Loading API
-------------------------

These error codes are only raised during initialisation when the configuration is loaded, and are not raised at runtime.

- :cpp:member:`kExtConfigUnavailable`
- :cpp:member:`kExtConfigParsingFailed`
- :cpp:member:`kExtConfigConstraintFailed`
- :cpp:member:`kExtConfigAmbiguous`
- :cpp:member:`kExtConfigInconsistent`
- :cpp:member:`kExtConfigFieldNotSet`


*****************************
Configuration and Integration
*****************************

Configuration of persistency is split into two stages; Application Design and Integration. The workflow is very similar for files and key-value
databases, differing only by the names and types of elements and attributes.

.. figure:: img/persistency_configuration.png


Application Design
==================

Application Design involves the creation of Adaptive Software Components (SWC) by an Application Designer.
Applications access Persistency managed files and Key-Value databases through **PortPrototype** declared within an Adaptive Software Component (SWC).
Both provided and required port prototypes are used within an Adaptive SWC to access Persistent data; in the latter case a *provided* port specifies
**write** access and a *required* port specifies **read** access.

The Adaptive Studio **Application Design Editor** includes the Harmony
Application Design Language (HADL), a Domain Specific Language (DSL)
that supports the creation of ARXML manifest elements. For example,
to declare an ARXML package containing a single Adaptive SWC with
two port prototypes:

.. code:: cpp

   package RootPackageName {
      component MyComponent {
         provide PPort for Interface1
         require RPort for Interface2
      }
   }

A bi-directional *PRPort* specifies read/write access.

Each **PortPrototype** within the Adaptive SWC is categorized by an
interface. The HADL DSL ``interface<type>`` definition supports the
definition of AUTOSAR interfaces for either "file" or "key-value"
database access. Within the definition, the ``type`` defines the
Persistency interface type; ``PerFileProxy`` or ``PerKeyValueDatabase``.
The namespace ``<ns>`` is used to ensure that similarly named interfaces
are distinguishable when generated.

.. code:: cpp

   package RootPackageName {
      interface<type> <name> namespace <ns>
      ...
      }
   }

Within a ``PersistencyFileStorageInterface``, the Application Designer defines one or more ``PersistencyFileElement`` elements
each of which represents an individual file. Similarly, within a ``PersistencyKeyValueStorage``, one ore more ``PersistencyDataElement``,
each represent a single key-value pair in a key-value database.

The application interface to Persistency is orientated around the Adaptive SWC's port prototypes as the **shortName** of the port is known to the application designer.
The **shortName** is used to create an `InstanceSpecifier` to pass to the Persistency API, e.g. :cpp:func:`ara::per::OpenFileStorage` or :cpp:func:`ara::per::OpenKeyValueStorage`.
For example:

.. code:: cpp

   #include <ara/per/file_storage.h>
   auto fs_res = OpenFileStorage( InstanceSpecifier( shortName ) );

For more usage details, refer to section **Harmony Application Design PER Interface** of the Adaptive Studio documentation.


Integration / Deployment
========================

Integration involves the creation of a Persistency Deployment by an Integrator so that Port Prototypes and Persistency Interfaces created in the
Application Design can be used on a real filesystem. Adaptive Studio includes the **Persistency Deployments Creation Wizard** which simplifies integration and
the creation of a Persistency Deployment. For each **PersistencyFileStorageInterface** in the Application Design, a **PersistencyFileStorage** ARXML element is created.
For each **PersistencyFileElement**, a **PersistencyFile** ARXML element in the file array is created representing one file in the filesystem.

Similarly, for each **PersistencyKeyValueStorageInterface** in the Application Design, a **PersistencyKeyValueStorage** ARXML element is created, and for
each **PersistencyDataElement**, a **PersistencyKeyValuePair** ARXML element is created representing one key-value pair in the database.

Mapping elements are also created:

-  To associate port prototype and file array, a **PersistencyPortPrototypeToFileArrayMapping** ARXML element is created for each port prototype typed by a
   **PersistencyFileStorageInterface**.
   The mapping element references:

   - A PortPrototype (and hence a PersistencyFileProxyInterface and its PersistencyFileProxy elements)
   - A PersistencyFileArray (and hence the contained PersistencyFile elements)
   - A Process

-  To associate a port prototype and a Key-Value Database, a **PersistencyPortPrototypeToKeyValueDatabaseMapping** ARXML element is created for each port prototype typed by a
   **PersistencyKeyValueDatabaseInterface**.
   The mapping element references:

   - A PortPrototype (and hence a PersistencyKeyValueDatabaseInterface and its PersistencyDataElement elements)
   - A PersistencyKeyValueDatabase (and hence the contained PersistencyKey-ValuePair elements)
   - A Process

For more usage details, refer to section **Persistency Deployments Creation Wizard** of the Adaptive Studio documentation.

*****************
Known Limitations
*****************

**Known Limitations**: :doc:`known_limitations`
