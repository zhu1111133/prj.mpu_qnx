##########
Unit Tests
##########

**Test Design:**

GoogleTest Framework is used. There are no external dependencies that require mocking, this test only relies
on the Operating System and C++ library constructs. The tests are used for verification of MOCK EXPECT_CALLS
and API return values. In cases of non-recoverable errors where an exception is expected, the tests verify
that the program aborts using the ASSERT_EXIT GoogleTest macro.

All requirement based testing is done in the Binary and Component tests, therefore no tests are tagged with
the `test_req_based` test tag.

**Test Environment & Preparation:**

A clean image of all supported Operating Systems is used as the base, onto which all tests that are expected
to be executed and their respective dependencies (in this case, the GoogleTest libraries) are copied onto.
For source-code instrumentation in order to generate code coverage reports, the CTC++ tool library is also 
deployed on the test image. The JSPL tooling scripts are used to achieve this, via the pytatoo framework.

**Test Execution:**

Once the test image is prepared, it is started on the respective target platforms. The pytatoo framework
offers a set of utilities that are used to remotely execute the tests on the target from the host, which
is followed by transferring the test results to the host via an ssh session. The test results are parsed
using python scripts from the pytatoo framework to classify results into their respective categories for
the standard reports in the documentation, and CTC++ provides utilities that help collect the instrumented
source-code object files and parse/render them into an HTML report that is included in the documentation.

**Expected Result:**

All the individual test-cases defined below must pass successfully, without reporting any errors.


************
AraPerApi_UT
************

.. doxygenpage:: PersistencyAPIUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: per_api_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: UpdatePersistencyUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: update_persistency_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: ResetPersistencyUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: reset_persistency_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: OpenFileStorageUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: open_file_storage_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: RecoverAllFilesUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: recover_all_files_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: ResetAllFilesUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: reset_all_files_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: GetCurrentFileStorageSizeUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: get_current_file_storage_size_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: OpenKeyValueStorageUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: open_key_value_storage_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: RecoverKeyValueStorageUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: recover_key_value_storage_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: ResetKeyValueStorageUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: reset_key_value_storage_ut
   :project: ARA-PER-Documentation

.. doxygenpage:: GetCurrentKeyValueStorageSizeUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: get_current_key_value_storage_size_ut
   :project: ARA-PER-Documentation


*********
blk2io_UT
*********

.. doxygenpage:: Blk2IOUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: blk2io_ut
   :project: ARA-PER-Documentation
   :content-only:

*******
ccrc_UT
*******

.. doxygenpage:: CCRCUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: ccrc_ut
   :project: ARA-PER-Documentation
   :content-only:

*********************
chrono_measurement_UT
*********************

.. doxygenpage:: ChronoUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: chrono_ut
   :project: ARA-PER-Documentation
   :content-only:

*************************
CReadWriteAccessorImpl_UT
*************************

.. doxygenpage:: ReadWriteAccessorUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: read_write_accessor_ut
   :project: ARA-PER-Documentation
   :content-only:

********************
CReadAccessorImpl_UT
********************

.. doxygenpage:: ReadAccessorUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: read_accessor_ut
   :project: ARA-PER-Documentation
   :content-only:

*********************
CUpdateStrategyKVS_UT
*********************

.. doxygenpage:: UpdateStrategyUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: update_strategy_ut
   :project: ARA-PER-Documentation
   :content-only:

**********************
IVersionPersistency_UT
**********************

.. doxygenpage:: VersionPersistencyUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: version_persistency_ut
   :project: ARA-PER-Documentation
   :content-only:

******************
KeyValueStorage_UT
******************

.. doxygenpage:: KeyValueStorageUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: key_value_storage_ut
   :project: ARA-PER-Documentation
   :content-only:

***********************
PersistencyContainer_UT
***********************

.. doxygenpage:: PersistencyContUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: pers_cont_ut
   :project: ARA-PER-Documentation
   :content-only:

*************************
PersistencyFileStorage_UT
*************************

.. doxygenpage:: PersFileUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: pers_file_ut
   :project: ARA-PER-Documentation
   :content-only:

************************
PersistencyInitialize_UT
************************

.. doxygenpage:: PersInitUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: pers_init_ut
   :project: ARA-PER-Documentation
   :content-only:

*****************************
PersistencyKeyValueStorage_UT
*****************************

.. doxygenpage:: PersKeyVUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: pers_keyv_ut
   :project: ARA-PER-Documentation
   :content-only:

*************************
PersistencyStorageInfo_UT
*************************

.. doxygenpage:: PersStoreUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: pers_stor_ut
   :project: ARA-PER-Documentation
   :content-only:

*****************
VersionChecker_UT
*****************

.. doxygenpage:: VersChckUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: vers_check_ut
   :project: ARA-PER-Documentation
   :content-only:

*******************
backup_file_info_UT
*******************

.. doxygenpage:: BackupInfoUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: backup_file_info_ut
   :project: ARA-PER-Documentation
   :content-only:

**************
blockdriver_UT
**************

.. doxygenpage:: BlockDriveUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: block_drive_ut
   :project: ARA-PER-Documentation
   :content-only:

******************
file_state_info_UT
******************

.. doxygenpage:: FileStateInfoUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: file_state_info_ut
   :project: ARA-PER-Documentation
   :content-only:

********************
file_storage_impl_UT
********************

.. doxygenpage:: FileStorageImplUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: file_storage_impl_ut
   :project: ARA-PER-Documentation
   :content-only:

***********
kvs_impl_UT
***********

.. doxygenpage:: kvsimplUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: kvs_impl_ut
   :project: ARA-PER-Documentation
   :content-only:

***************************
persistency_elmnt_helper_UT
***************************

.. doxygenpage:: PersElmnUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: pers_elmn_ut
   :project: ARA-PER-Documentation
   :content-only:

*********************
persistency_helper_UT
*********************

.. doxygenpage:: PersHelpUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: pers_help_ut
   :project: ARA-PER-Documentation
   :content-only:

***************
pipe_factory_UT
***************

.. doxygenpage:: PipeFactUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: pipe_fact_ut
   :project: ARA-PER-Documentation
   :content-only:

*************
redundancy_UT
*************

.. doxygenpage:: RedundancyUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: redundancy_ut
   :project: ARA-PER-Documentation
   :content-only:

****************
size_observer_UT
****************

.. doxygenpage:: SizeObsvUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: size_obsv_ut
   :project: ARA-PER-Documentation
   :content-only:

****************
stream_buffer_UT
****************

.. doxygenpage:: StrmBuffUnitTests
   :project: ARA-PER-Documentation
.. doxygennamespace:: strm_buff_ut
   :project: ARA-PER-Documentation
   :content-only:

*****************************
updatestrategy_filestorage_UT
*****************************

.. doxygenpage:: UpdtFileUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: updt_file_ut
   :project: ARA-PER-Documentation
   :content-only:

*************************
updatestrategy_storage_UT
*************************

.. doxygenpage:: UpdtStorUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: updt_stor_ut
   :project: ARA-PER-Documentation
   :content-only:

*******************
work_transaction_UT
*******************
.. doxygenpage:: WorkTranUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: work_tran_ut
   :project: ARA-PER-Documentation
   :content-only:

************
file_lock_UT
************

.. doxygenpage:: FileLockUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: file_lock_ut
   :project: ARA-PER-Documentation
   :content-only:

*********************
file_system_helper_UT
*********************

.. doxygenpage:: FileSystemHelperUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: file_system_helper_ut
   :project: ARA-PER-Documentation
   :content-only:

*****************
PerErrorDomain_UT
*****************

.. doxygenpage:: PerErrorDomainUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: per_error_domain_ut
   :project: ARA-PER-Documentation
   :content-only:

*******************
PosixFileHandler_UT
*******************

.. doxygenpage:: PosxFileUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: posx_file_ut
   :project: ARA-PER-Documentation
   :content-only:

***********************
VersionInfo_LibrbPer_UT
***********************

.. doxygenpage:: VersInfoUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: vers_info_ut
   :project: ARA-PER-Documentation
   :content-only:

****************
shared_handle_UT
****************

.. doxygenpage:: SharHandUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: shar_hand_ut
   :project: ARA-PER-Documentation
   :content-only:

**************
Environment_UT
**************

.. doxygenpage:: EnvironmentUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: environment_ut
   :project: ARA-PER-Documentation
   :content-only:

****************
unique_handle_UT
****************

.. doxygenpage:: UniqHndlUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: uniq_hndl_ut
   :project: ARA-PER-Documentation
   :content-only:

*********************
checked_arithmetic_UT
*********************

.. doxygenpage:: CheckedArithmeticUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: checked_arithmetic_ut
   :project: ARA-PER-Documentation
   :content-only:

*************
serializer_UT
*************

.. doxygenpage:: SerializerUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: serializer_ut
   :project: ARA-PER-Documentation
   :content-only:

****************
string_helper_UT
****************

.. doxygenpage:: GetFNameUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: get_fname_ut
   :project: ARA-PER-Documentation
   :content-only:

.. doxygenpage:: GetDirUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: get_dir_ut
   :project: ARA-PER-Documentation
   :content-only:

.. doxygenpage:: DirExistsUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: dir_exists_ut
   :project: ARA-PER-Documentation
   :content-only:

.. doxygenpage:: RemoveUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: remove_ut
   :project: ARA-PER-Documentation
   :content-only:

**********************
PersistencyCallback_UT
**********************

.. doxygenpage:: PersistencyCallbackUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: persistency_callback_ut
   :project: ARA-PER-Documentation
   :content-only:

****************
VersionNumber_UT
****************

.. doxygenpage:: VersNumUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: vers_num_ut
   :project: ARA-PER-Documentation
   :content-only:

***************
ccrc_factory_UT
***************

.. doxygenpage:: CCRCFactoryUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: ccrc_factory_ut
   :project: ARA-PER-Documentation
   :content-only:

**************
ZStringView_UT
**************

.. doxygenpage:: ZStringViewUnitTests
   :project: ARA-PER-Documentation

.. doxygennamespace:: test_zstring_view_ut
   :project: ARA-PER-Documentation
   :content-only:
