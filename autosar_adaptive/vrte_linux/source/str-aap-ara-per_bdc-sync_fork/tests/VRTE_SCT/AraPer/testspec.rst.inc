.. test_spec:: AraPer
   :id: TS_COMPONENT_ARA_PER
   :status: accepted
   :tests: SC_PER_ARA_PER, DD_CREATE_SC_PER_ARA_PER
   :satisfied_by: SCT_ARA_PER_TESTFILE

   **Test Design**

      This Test tests the api and classes defined inside ara::per component of persistency.

      Dependencies outside of component ara::per :need:`SC_PER_ARA_PER` are mocked
      and Valid Error Checks for fucntionalities under ara::per are checked.

      Used Methods to determine the test content:

      - Interface test


   **Test Details**

    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    |        **Test Case**                          |                        **Description**                                          |                   **Expected Result**                       |
    +===============================================+=================================================================================+=============================================================+
    | PeekChar_kPhysicalStorageFailure_check        |     check ``ReadAccessor::PeekChar()``  for PhysicalStorageFailure              |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | PeekChar_kValidationFailed_check              |     check ``ReadAccessor::PeekChar()`` for Validation failure                   |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | PeekChar_kNotInitialized_check                |     check ``ReadAccessor::PeekChar()``  called before initialisation            |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | PeekChar_kIsEof_check                         |     check ``ReadAccessor::PeekChar()``  called at end of a file                 |   returns ara::per::PerrErrc::kIsEof                        |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | PeekByte_kPhysicalStorageFailure_check        |     check ``ReadAccessor::PeekByte()``  for PhysicalStorageFailure              |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | PeekByte_kValidationFailed_check              |     check ``ReadAccessor::PeekByte()``  for Validation failure                  |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | PeekByte_kNotInitialized_check                |     check ``ReadAccessor::PeekByte()``  called before initialisation            |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | PeekByte_kIsEof_check                         |     check ``ReadAccessor::PeekByte()``  called at end of a file                 |   returns ara::per::PerrErrc::kIsEof                        |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetChar_kPhysicalStorageFailure_check         |     check ``ReadAccessor::GetChar()``  for PhysicalStorageFailure               |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetChar_kValidationFailed_check               |     check ``ReadAccessor::GetChar()``  for Validation failure                   |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetChar_kNotInitialized_check                 |     check ``ReadAccessor::GetChar()``  called before initialisation             |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetChar_kIsEof_check                          |     check ``ReadAccessor::GetChar()``  called at end of a file                  |   returns ara::per::PerrErrc::kIsEof                        |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetByte_kPhysicalStorageFailure_check         |     check ``ReadAccessor::GetByte()``  for PhysicalStorageFailure               |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetByte_kValidationFailed_check               |     check ``ReadAccessor::GetByte()``  for Validation failure                   |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetByte_kNotInitialized_check                 |     check ``ReadAccessor::GetByte()``  called before initialisation             |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetByte_kIsEof_check                          |     check ``ReadAccessor::GetByte()``  called at end of a file                  |   returns ara::per::PerrErrc::kIsEof                        |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadText_kPhysicalStorageFailure_check        |     check ``ReadAccessor::ReadText()``  for PhysicalStorageFailure              |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadText_kValidationFailed_check              |     check ``ReadAccessor::ReadText()``  for Validation failure                  |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadText_kNotInitialized_check                |     check ``ReadAccessor::ReadText()``  called before initialisation            |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadText_kIsEof_check                         |     check ``ReadAccessor::ReadText()``  called at end of a file                 |   returns ara::per::PerrErrc::kIsEof                        |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadText_N_kPhysicalStorageFailure_check      |     check ``ReadAccessor::ReadText(n)`` for PhysicalStorageFailure              |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadText_N_kValidationFailed_check            |     check ``ReadAccessor::ReadText(n)`` for Validation failure                  |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadText_N_kNotInitialized_check              |     check ``ReadAccessor::ReadText(n)`` called before initialisation            |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadText_N_kIsEof_check                       |     check ``ReadAccessor::ReadText(n)`` called at end of a file                 |   returns ara::per::PerrErrc::kIsEof                        |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadBinary_kPhysicalStorageFailure_check      |     check ``ReadAccessor::ReadBinary()``  for PhysicalStorageFailure            |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadBinary_kValidationFailed_check            |     check ``ReadAccessor::ReadBinary()``  for Validation failure                |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadBinary_kNotInitialized_check              |     check ``ReadAccessor::ReadBinary()``  called before initialisation          |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadBinary_kIsEof_check                       |     check ``ReadAccessor::ReadBinary()``  called at end of a file               |   returns ara::per::PerrErrc::kIsEof                        |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadBinary_N_kPhysicalStorageFailure_check    |     check ``ReadAccessor::ReadBinary(n)`` for PhysicalStorageFailure            |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadBinary_N_kValidationFailed_check          |     check ``ReadAccessor::ReadBinary(n)`` for Validation failure                |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadBinary_N_kNotInitialized_check            |     check ``ReadAccessor::ReadBinary(n)`` called before initialisation          |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadBinary_N_kIsEof_check                     |     check ``ReadAccessor::ReadBinary(n)`` called at end of a file               |   returns ara::per::PerrErrc::kIsEof                        |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadLine_kPhysicalStorageFailure_check        |     check ``ReadAccessor::ReadLine(char)``  for PhysicalStorageFailure          |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadLine_kValidationFailed_check              |     check ``ReadAccessor::ReadLine(char)``  for Validation failure              |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadLine_kNotInitialized_check                |     check ``ReadAccessor::ReadLine(char)``  called before initialisation        |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ReadLine_kIsEof_check                         |     check ``ReadAccessor::ReadLine(char)``  called at end of a file             |   returns ara::per::PerrErrc::kIsEof                        |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetPosition_check                             |     ``ReadAccessor::GetPosition()``  call checked                               |   expected mock function called , returned 0.               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | SetPosition_kNotInitialized_check             |     check ``ReadAccessor::SetPosition(n)``  called before initialisation        |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | SetPosition_kInvalidPosition_check            |     check ``ReadAccessor::SetPosition(n)`` called with invalid position         |   returns ara::per::PerrErrc::kInvalidPosition              |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | MovePosition_kNotInitialized_check            |  check ``ReadAccessor::MovePosition(mode,n)`` called before initialisation      |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | MovePosition_kInvalidPosition_check           |  check ``ReadAccessor::MovePosition(mode,n)`` called with invalid position      |   returns ara::per::PerrErrc::kInvalidPosition              |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | IsEof_check                                   |     check ``ReadAccessor::IsEof()`` called                                      |   expected mock funciton called IsEof.                      |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetSize_check                                 |     check ``ReadAccessor::GetSize()`` called                                    |   expected mock funciton called for GetSize.                |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | WriteText_kNotInitialized_check               | check ``ReadWriteAccessor::WriteText(StringView)`` called before initialisation |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | WriteText_kPhysicalStorageFailure_check       | check ``ReadWriteAccessor::WriteText(StringView)`` for PhysicalStorageFailure   |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | WriteBinary_kNotInitialized_check             | check ``ReadWriteAccessor::WriteBinary(_)`` called before initialisation        |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | WriteBinary_kPhysicalStorageFailure_check     | check ``ReadWriteAccessor::WriteBinary(_)`` for PhysicalStorageFailure          |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | operator1                                     | check call to ``ReadWriteAccessor::opearator<<``                                |   insertion successfull                                     |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | SyncToFile_kNotInitialized_check              | check ``ReadWriteAccessor::SyncToFile()`` called before initialisation          |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | SyncToFile_kPhysicalStorageFailure_check      | check ``ReadWriteAccessor::SyncToFile()`` for PhysicalStorageFailure            |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | SetFileSize_kNotInitialized_check             | check ``ReadWriteAccessor::SetFileSize(n)`` called before initialisation        |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | SetFileSize_kPhysicalStorageFailure_check     | check ``ReadWriteAccessor::SetFileSize(n)`` for PhysicalStorageFailure          |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | RegisterApplicationDataUpdateCallback_check   | check ``RegisterApplicationDataUpdateCallback()``                               |   expected mock funciton called.                            |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | RegisterRecoveryReportCallback_check          |     check ``RegisterRecoveryReportCallback(_)``                                 |   No exception thrown                                       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | updatePersistency_kNotInitialized             |     check ``UpdatePersistency()`` called before initialisation                  |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | updatePersistency_kResourceBusy               |     check ``UpdatePersistency()`` called in resource busy state                 |   returns ara::per::PerrErrc::kResourceBusy                 |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | updatePersistency_kPhysicalStorageFailure     |     check ``UpdatePersistency()`` has PhysicalStorageFailure                    |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | updatePersistency_kIntegrityCorrupted         |     check  ``UpdatePersistency()`` call has IntegrityCorrupted                  |   returns ara::per::PerrErrc::kIntegrityCorrupted           |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | updatePersistency_kValidationFailed           |     check  ``UpdatePersistency()`` call has ValidationFailure                   |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetPersistency_kNotInitialized              |     check ``ResetPersistency()`` called before initialisation                   |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetPersistency_kResourceBusy                |     check ``ResetPersistency()`` called in resource busy state                  |   returns ara::per::PerrErrc::kResourceBusy                 |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetPersistency_kPhysicalStorageFailure      |     check ``ResetPersistency()`` has PhysicalStorageFailure                     |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | OpenFileStorage_Aborts                        |     check ``OpenFileStorage(fs)`` called before initialisation                  |   Function Aborts                                           |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | OpenFileStorage_kResourceBusy                 |     check ``OpenFileStorage(fs)`` called on an already opened storage           |   returns ara::per::PerrErrc::kResourceBusy                 |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | OpenFileStorage_kStorageNotFound              |     check ``OpenFileStorage(fs)`` call to nonexisting storage                   |   returns ara::per::PerrErrc::kStorageNotFound              |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | RecoverAllFiles_Aborts                        |     check ``RecoverAllFiles(fs)`` called before initialisation                  |   Function Aborts                                           |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | RecoverAllFiles_kStorageNotFound              |     check ``RecoverAllFiles(fs)`` call to nonexisting storage                   |   returns ara::per::PerrErrc::kStorageNotFound              |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetAllFiles_Aborts                          |     check ``ResetAllFiles(fs)`` called before initialisation                    |   Function Aborts                                           |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetAllFiles_kResourceBusy                   |     check ``ResetAllFiles(fs)`` called on an already opened storage             |   returns ara::per::PerrErrc::kResourceBusy                 |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetAllFiles_kStorageNotFound                |     check ``ResetAllFiles(fs)`` call to nonexisting storage                     |   returns ara::per::PerrErrc::kStorageNotFound              |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetAllFiles_kPhysicalStorageFailure         |     check ``ResetAllFiles(fs)`` call has PhysicalStorageFailure                 |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetCurrentFileStorageSize_Aborts              |     check ``GetCurrentFileStorageSize(fs)`` called before initialisation        |   Function Aborts                                           |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | OpenKeyValueStorage_Aborts                    |     check ``OpenKeyValueStorage`` called before initialsation                   |   Function Aborts                                           |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | OpenKeyValueStorage_kStorageNotFound          |     check ``OpenKeyValueStorage`` called on nonexisting storage                 |   returns ara::per::PerrErrc::kStorageNotFound              |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | OpenKeyValueStorage_kResourceBusy             |     check ``OpenKeyValueStorage`` called on already opened storage              |   returns ara::per::PerrErrc::kResourceBusy                 |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | OpenKeyValueStorage_kPhysicalStorageFailure   |     check ``OpenKeyValueStorage`` call has PhysicalStorageFailure               |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | OpenKeyValueStorage_kIntegrityCorrupted       |     check ``OpenKeyValueStorage`` call has IntegrityCorrupted                   |   returns ara::per::PerrErrc::kIntegrityCorrupted           |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | OpenKeyValueStorage_kValidationFailed         |     check ``OpenKeyValueStorage`` call has ValidationFailed                     |   returns ara::per::PerrErrc::kValidationFailed             |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | RecoverKeyValueStorage_kNotInitialized        |     check ``RecoverKeyValueStorage(kvs)`` called before initialisation          |   returns ara::per::PerrErrc::kNotInitialized               |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetKeyValueStorage_Aborts                   |     check ``ResetKeyValueStorage(kvs)`` called before initialisation            |   Function Aborts                                           |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetKeyValueStorage_kResourceBusy            |     check ``ResetKeyValueStorage(kvs)`` called on an already opened storage     |   returns ara::per::PerrErrc::kResourceBusy                 |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetKeyValueStorage_kStorageNotFound         |     check ``ResetKeyValueStorage(kvs)`` call to nonexisting storage             |   returns ara::per::PerrErrc::kStorageNotFound              |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | ResetKeyValueStorage_kPhysicalStorageFailure  |     check ``ResetKeyValueStorage(kvs)`` call has PhysicalStorageFailure         |   returns ara::per::PerrErrc::kPhysicalStorageFailure       |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+
    | GetCurrentKeyValueStorageSize_Aborts          |     check ``GetCurrentKeyValueStorageSize(kvs)`` called before initialisation   |   Function Aborts                                           |
    +-----------------------------------------------+---------------------------------------------------------------------------------+-------------------------------------------------------------+


   **Test Execution**

      #. **Description**

            Create folder ``/test/sct/AraPer`` on the target.

         **Expected Result**

            Folder exists on target.


      #. **Description**

            Copy the helper script from ``tests/VRTE_SCT/AraPer/run.sh`` to ``/test/sct/AraPer`` on the target.

         **Expected Result**

           Script available on the target.


      #. **Description**

            Copy the test binary from ``_build_qnx_x86_64/tests/VRTE_SCT/AraPer/AraPer`` to ``/test/sct/AraPer`` on the target.

         **Expected Result**

            Binary is available on the target.


      #. **Description**

            Login to the target and change to ``/test/sct/AraPer``.

         **Expected Result**

            Shell is open and current folder is ``/test/sct/AraPer``. ls shows the script and the binary.


      #. **Description**

            Execute the script ``./run.sh``.

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::


               [==========] Running 84 tests from 1 test case.
               [----------] Global test environment set-up.
               [----------] 84 tests from CT_AraPer
               [ RUN      ] CT_AraPer.PeekChar_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.PeekChar_kPhysicalStorageFailure_check (17 ms)
               [ RUN      ] CT_AraPer.PeekChar_kValidationFailed_check
               [       OK ] CT_AraPer.PeekChar_kValidationFailed_check (1 ms)
               [ RUN      ] CT_AraPer.PeekChar_kNotInitialized_check
               [       OK ] CT_AraPer.PeekChar_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.PeekChar_kIsEof_check
               [       OK ] CT_AraPer.PeekChar_kIsEof_check (2 ms)
               [ RUN      ] CT_AraPer.PeekByte_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.PeekByte_kPhysicalStorageFailure_check (9 ms)
               [ RUN      ] CT_AraPer.PeekByte_kValidationFailed_check
               [       OK ] CT_AraPer.PeekByte_kValidationFailed_check (3 ms)
               [ RUN      ] CT_AraPer.PeekByte_kNotInitialized_check
               [       OK ] CT_AraPer.PeekByte_kNotInitialized_check (3 ms)
               [ RUN      ] CT_AraPer.PeekByte_kIsEof_check
               [       OK ] CT_AraPer.PeekByte_kIsEof_check (2 ms)
               [ RUN      ] CT_AraPer.GetChar_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.GetChar_kPhysicalStorageFailure_check (3 ms)
               [ RUN      ] CT_AraPer.GetChar_kValidationFailed_check
               [       OK ] CT_AraPer.GetChar_kValidationFailed_check (3 ms)
               [ RUN      ] CT_AraPer.GetChar_kNotInitialized_check
               [       OK ] CT_AraPer.GetChar_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.GetChar_kIsEof_check
               [       OK ] CT_AraPer.GetChar_kIsEof_check (2 ms)
               [ RUN      ] CT_AraPer.GetByte_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.GetByte_kPhysicalStorageFailure_check (2 ms)
               [ RUN      ] CT_AraPer.GetByte_kValidationFailed_check
               [       OK ] CT_AraPer.GetByte_kValidationFailed_check (1 ms)
               [ RUN      ] CT_AraPer.GetByte_kNotInitialized_check
               [       OK ] CT_AraPer.GetByte_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.GetByte_kIsEof_check
               [       OK ] CT_AraPer.GetByte_kIsEof_check (4 ms)
               [ RUN      ] CT_AraPer.ReadText_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.ReadText_kPhysicalStorageFailure_check (3 ms)
               [ RUN      ] CT_AraPer.ReadText_kValidationFailed_check
               [       OK ] CT_AraPer.ReadText_kValidationFailed_check (1 ms)
               [ RUN      ] CT_AraPer.ReadText_kNotInitialized_check
               [       OK ] CT_AraPer.ReadText_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.ReadText_kIsEof_check
               [       OK ] CT_AraPer.ReadText_kIsEof_check (2 ms)
               [ RUN      ] CT_AraPer.ReadText_N_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.ReadText_N_kPhysicalStorageFailure_check (4 ms)
               [ RUN      ] CT_AraPer.ReadText_N_kValidationFailed_check
               [       OK ] CT_AraPer.ReadText_N_kValidationFailed_check (2 ms)
               [ RUN      ] CT_AraPer.ReadText_N_kNotInitialized_check
               [       OK ] CT_AraPer.ReadText_N_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.ReadText__N_kIsEof_check
               [       OK ] CT_AraPer.ReadText__N_kIsEof_check (2 ms)
               [ RUN      ] CT_AraPer.ReadBinary_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.ReadBinary_kPhysicalStorageFailure_check (3 ms)
               [ RUN      ] CT_AraPer.ReadBinary_kValidationFailed_check
               [       OK ] CT_AraPer.ReadBinary_kValidationFailed_check (2 ms)
               [ RUN      ] CT_AraPer.ReadBinary_kNotInitialized_check
               [       OK ] CT_AraPer.ReadBinary_kNotInitialized_check (1 ms)
               [ RUN      ] CT_AraPer.ReadBinary_kIsEof_check
               [       OK ] CT_AraPer.ReadBinary_kIsEof_check (1 ms)
               [ RUN      ] CT_AraPer.ReadBinary_N_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.ReadBinary_N_kPhysicalStorageFailure_check (3 ms)
               [ RUN      ] CT_AraPer.ReadBinary_N_kValidationFailed_check
               [       OK ] CT_AraPer.ReadBinary_N_kValidationFailed_check (2 ms)
               [ RUN      ] CT_AraPer.ReadBinary_N_kNotInitialized_check
               [       OK ] CT_AraPer.ReadBinary_N_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.ReadBinary_N_kIsEof_check
               [       OK ] CT_AraPer.ReadBinary_N_kIsEof_check (3 ms)
               [ RUN      ] CT_AraPer.ReadLine_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.ReadLine_kPhysicalStorageFailure_check (3 ms)
               [ RUN      ] CT_AraPer.ReadLine_kValidationFailed_check
               [       OK ] CT_AraPer.ReadLine_kValidationFailed_check (2 ms)
               [ RUN      ] CT_AraPer.ReadLine_kNotInitialized_check
               [       OK ] CT_AraPer.ReadLine_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.ReadLine_kIsEof_check
               [       OK ] CT_AraPer.ReadLine_kIsEof_check (2 ms)
               [ RUN      ] CT_AraPer.GetPosition_check
               [       OK ] CT_AraPer.GetPosition_check (3 ms)
               [ RUN      ] CT_AraPer.SetPosition_kNotInitialized_check
               [       OK ] CT_AraPer.SetPosition_kNotInitialized_check (3 ms)
               [ RUN      ] CT_AraPer.SetPosition_kInvalidPosition_check
               [       OK ] CT_AraPer.SetPosition_kInvalidPosition_check (2 ms)
               [ RUN      ] CT_AraPer.MovePosition_kNotInitialized_check
               [       OK ] CT_AraPer.MovePosition_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.MovePosition_kInvalidPosition_check
               [       OK ] CT_AraPer.MovePosition_kInvalidPosition_check (1 ms)
               [ RUN      ] CT_AraPer.IsEof_check
               [       OK ] CT_AraPer.IsEof_check (3 ms)
               [ RUN      ] CT_AraPer.GetSize_check
               [       OK ] CT_AraPer.GetSize_check (2 ms)
               [ RUN      ] CT_AraPer.WriteText_kNotInitialized_check
               [       OK ] CT_AraPer.WriteText_kNotInitialized_check (3 ms)
               [ RUN      ] CT_AraPer.WriteText_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.WriteText_kPhysicalStorageFailure_check (2 ms)
               [ RUN      ] CT_AraPer.WriteBinary_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.WriteBinary_kPhysicalStorageFailure_check (3 ms)
               [ RUN      ] CT_AraPer.WriteBinary_kNotInitialized_check
               [       OK ] CT_AraPer.WriteBinary_kNotInitialized_check (3 ms)
               [ RUN      ] CT_AraPer.operator1
               [       OK ] CT_AraPer.operator1 (1 ms)
               [ RUN      ] CT_AraPer.SyncToFile_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.SyncToFile_kPhysicalStorageFailure_check (3 ms)
               [ RUN      ] CT_AraPer.SyncToFile_kNotInitialized_check
               [       OK ] CT_AraPer.SyncToFile_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.SetFileSize_kPhysicalStorageFailure_check
               [       OK ] CT_AraPer.SetFileSize_kPhysicalStorageFailure_check (2 ms)
               [ RUN      ] CT_AraPer.SetFileSize_kNotInitialized_check
               [       OK ] CT_AraPer.SetFileSize_kNotInitialized_check (2 ms)
               [ RUN      ] CT_AraPer.RegisterApplicationDataUpdateCallback_check
               [       OK ] CT_AraPer.RegisterApplicationDataUpdateCallback_check (3 ms)
               [ RUN      ] CT_AraPer.RegisterRecoveryReportCallback_check
               [       OK ] CT_AraPer.RegisterRecoveryReportCallback_check (2 ms)
               [ RUN      ] CT_AraPer.updatePersistency_kNotInitialized
               [       OK ] CT_AraPer.updatePersistency_kNotInitialized (2 ms)
               [ RUN      ] CT_AraPer.updatePersistency_kResourceBusy
               [       OK ] CT_AraPer.updatePersistency_kResourceBusy (6 ms)
               [ RUN      ] CT_AraPer.updatePersistency_kPhysicalStorageFailure
               [       OK ] CT_AraPer.updatePersistency_kPhysicalStorageFailure (3 ms)
               [ RUN      ] CT_AraPer.updatePersistency_kIntegrityCorrupted
               [       OK ] CT_AraPer.updatePersistency_kIntegrityCorrupted (2 ms)
               [ RUN      ] CT_AraPer.updatePersistency_kValidationFailed
               [       OK ] CT_AraPer.updatePersistency_kValidationFailed (3 ms)
               [ RUN      ] CT_AraPer.ResetPersistency_kNotInitialized
               [       OK ] CT_AraPer.ResetPersistency_kNotInitialized (2 ms)
               [ RUN      ] CT_AraPer.ResetPersistency_kResourceBusy
               [       OK ] CT_AraPer.ResetPersistency_kResourceBusy (3 ms)
               [ RUN      ] CT_AraPer.ResetPersistency_kPhysicalStorageFailure
               [       OK ] CT_AraPer.ResetPersistency_kPhysicalStorageFailure (4 ms)
               [ RUN      ] CT_AraPer.OpenFileStorage_kStorageNotFound
               [       OK ] CT_AraPer.OpenFileStorage_kStorageNotFound (4 ms)
               [ RUN      ] CT_AraPer.OpenFileStorage_kResourceBusy
               [       OK ] CT_AraPer.OpenFileStorage_kResourceBusy (4 ms)
               [ RUN      ] CT_AraPer.OpenFileStorage_Aborts
               [       OK ] CT_AraPer.OpenFileStorage_Aborts (2 ms)
               [ RUN      ] CT_AraPer.RecoverAllFiles_Aborts
               [       OK ] CT_AraPer.RecoverAllFiles_Aborts (2 ms)
               [ RUN      ] CT_AraPer.RecoverAllFiles_kStorageNotFound
               [       OK ] CT_AraPer.RecoverAllFiles_kStorageNotFound (3 ms)
               [ RUN      ] CT_AraPer.ResetAllFiles_Aborts
               [       OK ] CT_AraPer.ResetAllFiles_Aborts (3 ms)
               [ RUN      ] CT_AraPer.ResetAllFiles_kStorageNotFound
               [       OK ] CT_AraPer.ResetAllFiles_kStorageNotFound (2 ms)
               [ RUN      ] CT_AraPer.ResetAllFiles_kPhysicalStorageFailure
               [       OK ] CT_AraPer.ResetAllFiles_kPhysicalStorageFailure (2 ms)
               [ RUN      ] CT_AraPer.ResetAllFiles_kResourceBusy
               [       OK ] CT_AraPer.ResetAllFiles_kResourceBusy (2 ms)
               [ RUN      ] CT_AraPer.GetCurrentFileStorageSize_Aborts
               [       OK ] CT_AraPer.GetCurrentFileStorageSize_Aborts (1 ms)
               [ RUN      ] CT_AraPer.OpenKeyValueStorage_Aborts
               [       OK ] CT_AraPer.OpenKeyValueStorage_Aborts (2 ms)
               [ RUN      ] CT_AraPer.OpenKeyValueStorage_kStorageNotFound
               [       OK ] CT_AraPer.OpenKeyValueStorage_kStorageNotFound (3 ms)
               [ RUN      ] CT_AraPer.OpenKeyValueStorage_kResourceBusy
               [       OK ] CT_AraPer.OpenKeyValueStorage_kResourceBusy (4 ms)
               [ RUN      ] CT_AraPer.OpenKeyValueStorage_kPhysicalStorageFailure
               [       OK ] CT_AraPer.OpenKeyValueStorage_kPhysicalStorageFailure (2 ms)
               [ RUN      ] CT_AraPer.OpenKeyValueStorage_kIntegrityCorrupted
               [       OK ] CT_AraPer.OpenKeyValueStorage_kIntegrityCorrupted (3 ms)
               [ RUN      ] CT_AraPer.OpenKeyValueStorage_kValidationFailed
               [       OK ] CT_AraPer.OpenKeyValueStorage_kValidationFailed (4 ms)
               [ RUN      ] CT_AraPer.RecoverKeyValueStorage_kNotInitialized
               [       OK ] CT_AraPer.RecoverKeyValueStorage_kNotInitialized (3 ms)
               [ RUN      ] CT_AraPer.ResetKeyValueStorage_Aborts
               [       OK ] CT_AraPer.ResetKeyValueStorage_Aborts (2 ms)
               [ RUN      ] CT_AraPer.ResetKeyValueStorage_kStorageNotFound
               [       OK ] CT_AraPer.ResetKeyValueStorage_kStorageNotFound (3 ms)
               [ RUN      ] CT_AraPer.ResetKeyValueStorage_kPhysicalStorageFailure
               [       OK ] CT_AraPer.ResetKeyValueStorage_kPhysicalStorageFailure (3 ms)
               [ RUN      ] CT_AraPer.ResetKeyValueStorage_kResourceBusy
               [       OK ] CT_AraPer.ResetKeyValueStorage_kResourceBusy (3 ms)
               [ RUN      ] CT_AraPer.GetCurrentKeyValueStorageSize_Aborts
               [       OK ] CT_AraPer.GetCurrentKeyValueStorageSize_Aborts (2 ms)
               [----------] 84 tests from CT_AraPer (303 ms total)

               [----------] Global test environment tear-down
               [==========] 84 tests from 1 test case ran. (310 ms total)
               [  PASSED  ] 84 tests.

               All tests were executed successfully!
