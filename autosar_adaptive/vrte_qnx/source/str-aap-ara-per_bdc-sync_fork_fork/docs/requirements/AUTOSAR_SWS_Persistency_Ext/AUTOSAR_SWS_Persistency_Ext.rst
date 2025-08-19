#######################################
Additional Specification of Persistency
#######################################

*********************
Related Documentation
*********************

Input Documents & Related Standards and Norms
=============================================

_`DOC_RS_2d_RSPersistency`: "Requirements on Persistency"; Publisher: AUTOSAR

********************
Requirements Tracing
********************

The following table references the requirements specified in the AUTOSAR RS Persistency `DOC_RS_2d_RSPersistency`_,
and links to the fulfilments of these. Please note that if column "Satisfied by" is empty for a specific
requirement, this means that this requirement is not fulfilled by this document.


   +-------------------+--------------------------------------------------------------------------------------------------------------------------+---------------------------------------------+
   | **Requirement**   | **Description**                                                                                                          | **Satisfied by**                            |
   +===================+==========================================================================================================================+=============================================+
   | [_`RS_PER_00001`] | Persistency shall support storage of persistent data                                                                     | [:need:`SWS_AUTOSAR_PERSISTENCY_EXT_00001`] |
   |                   |                                                                                                                          | [:need:`SWS_AUTOSAR_PERSISTENCY_EXT_00002`] |
   +-------------------+--------------------------------------------------------------------------------------------------------------------------+---------------------------------------------+
   | [_`RS_PER_00002`] | Persistency shall support to retrieve data that has been persistently stored on a platform instance                      | [:need:`SWS_AUTOSAR_PERSISTENCY_EXT_00001`] |
   |                   |                                                                                                                          | [:need:`SWS_AUTOSAR_PERSISTENCY_EXT_00002`] |
   +-------------------+--------------------------------------------------------------------------------------------------------------------------+---------------------------------------------+
   | [_`RS_PER_00003`] | Persistency shall support identification of data using a unique identifier                                               | [:need:`SWS_AUTOSAR_PERSISTENCY_EXT_00002`] |
   +-------------------+--------------------------------------------------------------------------------------------------------------------------+---------------------------------------------+
   | [_`RS_PER_00004`] | Persistency shall support access to file-like structures                                                                 | [:need:`SWS_AUTOSAR_PERSISTENCY_EXT_00001`] |
   +-------------------+--------------------------------------------------------------------------------------------------------------------------+---------------------------------------------+


************************
Functional specification
************************

.. sw_req:: The persistency functionality shall manage the access to files for adaptive applications.
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00001
   :dng_id: 184574
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_ARA_PER, SC_PER_FILE_STORAGE

   The persistency functionality shall manage the access to files for adaptive applications.

   .. verify:: Configure persistency->FileElement for an AAP and verify if the configured file can be accessed.
      :id: VC_SWS_AUTOSAR_PERSISTENCY_EXT_00001

      Configure persistency->FileElement for an AAP and verify if the configured file can be accessed.

   (`RS_PER_00001`_, `RS_PER_00002`_, `RS_PER_00004`_)

.. sw_req:: The persistency functionality shall provide a key-value data storage for adaptive applications.
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00002
   :dng_id: 184575
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_ARA_PER, SC_PER_KEY_VALUE_STORAGE

   The persistency functionality shall provide a key-value data storage for adaptive applications.

   .. verify:: Configure persistency->KVS for an AAP and verify if the configured KVS can be accessed.
      :id: VC_SWS_AUTOSAR_PERSISTENCY_EXT_00002

      Configure persistency->KVS for an AAP and verify if the configured KVS can be accessed.

   (`RS_PER_00001`_, `RS_PER_00002`_, `RS_PER_00003`_)

.. sw_req:: The persistency functionality shall apply the changed configuration without restarting of the process.
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00003
   :dng_id: 223162
   :status: rejected
   :reject_reason: Autosar does not require this (actually `SWS_PER_00408`_ could be interpreted that it is not allowed) nor specify an interface to do this
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_CONFIG

   The persistency functionality shall apply the changed configuration without restarting of the process.

   .. verify:: 1. Start the persistency with initial configuration
      :id: VC_SWS_AUTOSAR_PERSISTENCY_EXT_00003

      1. Start the persistency with initial configuration
      2. Change the configuration
      3. Trigger persistency to read the new configuration
      4. Verify whether changes in new configuration is applied.


.. sw_req:: The persistency functionality shall provide a serialization format for lists of key-value storage. Examples for serialization formats are CSV, JSON and XML.
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00004
   :dng_id: 184616
   :status: rejected
   :reject_reason: There is no reason to use a plain text format besides being easier to debug (which is a rare usecase), it will only use more space and runtime.
   :safety_level: QM
   :securityrelevant: False

   The persistency functionality shall provide a serialization format for lists of key-value storage. Examples for serialization formats are CSV, JSON and XML.

   .. verify:: Configure persistency->KVS for an AAP, add several Key-Value pairs and verify if the the file in the file system has CSV format.
      :id: VC_SWS_AUTOSAR_PERSISTENCY_EXT_00004

      Configure persistency->KVS for an AAP, add several Key-Value pairs and verify if the the file in the file system has CSV format.


.. sw_req:: The ara::per shall use ara::log for tracing its actions
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00005
   :dng_id: 209114
   :status: rejected
   :reject_reason: Tracing is internal to ara::per and has no impact on functionality
   :safety_level: QM
   :securityrelevant: False

   The ara::per shall use ara::log for tracing its actions


***************************
Non-functional requirements
***************************

.. sw_req:: The ara::per shall provide power fail safe operation on files
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00006
   :dng_id: 218092
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_PIPELINE, SC_PER_UTILS

   The ara::per shall provide power fail safe operation on files.

   .. verify:: Issue the power reset during data are being written (SyncToStorage or flush()) and verify whether data integrity is given in next power cycle.
      :id: VC_SWS_AUTOSAR_PERSISTENCY_EXT_00006

      Issue the power reset during data are being written (SyncToStorage or flush()) and verify whether data integrity is given in next power cycle.


.. sw_req:: The ara::per throughput for file operations
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00007
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PER_FILE_STORAGE

   The throughput for read and write operations on files using ara::per shall be at least 80% of the throughput via native interface.

   .. verify:: Measure throughputs
      :id: VC_SWS_AUTOSAR_PERSISTENCY_EXT_00007

      1. Measure throughput for read and write operations using ara::per
      2. Measure throughput for read and write operations using native interface (Posix, stdio, std::stream, ...)
      3. Compare the results



*******************
Safety requirements
*******************

.. sw_req:: The ara::per functionality shall provide an interface that a user of the ara::per API can call to indicate that the ara::per functionality shall prevent access to all operations except: getValue()
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00100
   :dng_id: 197444
   :status: rejected
   :reject_reason: Safety in ara::per is defined via safety relevant system requirements: RS_PER_00008 and RS_PER_00009
   :safety_level: QM
   :securityrelevant: False

   The ara::per functionality shall provide an interface that a user of the ara::per API can call to indicate that the ara::per functionality shall prevent access to all operations except: getValue()


.. sw_req:: If the user of the ara::per API has called the access-prohibiting function, the ara::per functionality shall block access to all operations with the exception of getValue(). In case of violation, the ara::per API shall return with the following error: (TBD
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00101
   :dng_id: 197445
   :status: rejected
   :reject_reason: Safety in ara::per is defined via safety relevant system requirements: RS_PER_00008 and RS_PER_00009
   :safety_level: QM
   :securityrelevant: False

   If the user of the ara::per API has called the access-prohibiting function, the ara::per functionality shall block access to all operations with the exception of getValue(). In case of violation, the ara::per API shall return with the following error: (TBD)


.. sw_req:: The ara::per functionality shall load all key-value database into the process specific local RAM during initialization.
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00102
   :dng_id: 197446
   :status: rejected
   :reject_reason: Safety in ara::per is defined via safety relevant system requirements: RS_PER_00008 and RS_PER_00009
   :safety_level: QM
   :securityrelevant: False

   The ara::per functionality shall load all key-value database into the process specific local RAM during initialization.


.. sw_req:: The ara::per functionality shall exclusively serve set and get requests to key-value pairs through process local RAM operations.
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00103
   :dng_id: 197447
   :status: rejected
   :reject_reason: Safety in ara::per is defined via safety relevant system requirements: RS_PER_00008 and RS_PER_00009
   :safety_level: QM
   :securityrelevant: False

   The ara::per functionality shall exclusively serve set and get requests to key-value pairs through process local RAM operations.


.. sw_req:: The ara::per functionality shall exclusively write out key-value database into persistent storage on call to the respective flush/sync-to-storage functions.
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00104
   :dng_id: 197448
   :status: rejected
   :reject_reason: Safety in ara::per is defined via safety relevant system requirements: RS_PER_00008 and RS_PER_00009
   :safety_level: QM
   :securityrelevant: False

   The ara::per functionality shall exclusively write out key-value database into persistent storage on call to the respective flush/sync-to-storage functions.

*********************
Security requirements
*********************

.. sw_req:: The ``ara::per`` functionality shall create files and directories with Owner-only read/write permissions
   :id: SWS_AUTOSAR_PERSISTENCY_EXT_00200
   :status: verified
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_FILE_STORAGE, SC_PER_KEY_VALUE_STORAGE

   The ``ara::per`` functionality shall create files and directories with Owner-only read/write permissions to prevent access by non-owner processes:

   - Files shall be created with permissions ``-rw-------``;
   - Directories with permissions ``drwx------``.

   .. verify:: Check permissions
      :id: VC_SWS_AUTOSAR_PERSISTENCY_EXT_00200

      1. Read the permissions of the created files and directories
      2. Check that the permissions are ``-rw-------`` and ``drwx------`` respectively
