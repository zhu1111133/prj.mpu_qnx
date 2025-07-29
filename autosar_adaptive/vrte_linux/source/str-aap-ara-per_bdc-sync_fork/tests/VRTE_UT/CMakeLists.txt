# @copyright 2021 Robert Bosch GmbH. All rights reserved.

## ara/per
add_subdirectory(AraPerApi_UT)
add_subdirectory(CReadAccessorImpl_UT)
add_subdirectory(CReadWriteAccessorImpl_UT)
add_subdirectory(KeyValueStorage_UT)
add_subdirectory(PerErrorDomain_UT)
add_subdirectory(PersistencyCallback_UT)
add_subdirectory(shared_handle_UT)
add_subdirectory(unique_handle_UT)

## config
add_subdirectory(Dummy_UT)
add_subdirectory(backup_file_info_UT)

## file_storage
add_subdirectory(file_lock_UT)
add_subdirectory(file_storage_impl_UT)
add_subdirectory(file_state_info_UT)

## key_value_storage
add_subdirectory(kvs_impl_UT)

## persistency
add_subdirectory(PersistencyContainer_UT)
add_subdirectory(PersistencyFileStorage_UT)
add_subdirectory(PersistencyInitialize_UT)
add_subdirectory(PersistencyKeyValueStorage_UT)
add_subdirectory(PersistencyStorageInfo_UT)

## pipeline
add_subdirectory(blk2io_UT)
add_subdirectory(blockdriver_UT)
add_subdirectory(redundancy_UT)
add_subdirectory(pipe_factory_UT)
add_subdirectory(stream_buffer_UT)
add_subdirectory(PosixFileHandler_UT)

## resource_management
add_subdirectory(size_observer_UT)

## update_and_install
add_subdirectory(IVersionPersistency_UT)
add_subdirectory(updatestrategy_filestorage_UT)
add_subdirectory(CUpdateStrategyKVS_UT)
add_subdirectory(VersionChecker_UT)
add_subdirectory(VersionFileHandler_UT)
add_subdirectory(VersionNumber_UT)

## utils
add_subdirectory(ccrc_UT)
add_subdirectory(ccrc_factory_UT)
add_subdirectory(chrono_measurement_UT)
add_subdirectory(execution_client_UT)
add_subdirectory(file_system_helper_UT)
add_subdirectory(persistency_elmnt_helper_UT)
add_subdirectory(persistency_helper_UT)
add_subdirectory(serializer_UT)
add_subdirectory(string_helper_UT)
add_subdirectory(work_transaction_UT)
add_subdirectory(updatestrategy_storage_UT)

## unsorted (sorting yet to be done)
add_subdirectory(VersionInfo_LibrbPer_UT)
