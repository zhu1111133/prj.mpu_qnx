.. test_spec:: SctPipeline
   :id: TS_COMPONENT_PIPELINE
   :status: accepted
   :tests: SC_PER_PIPELINE, DD_FS_INTERNAL_BUFFER, DD_FS_INTERNAL_BUFFER_SIZE, DD_PIPELINE_FACTORY,
           DD_WRITE_BINARY_ZERO_BYTES, DD_MODULAR_ACCESS_TO_UNDERLYING_OS
   :satisfied_by: TR_COMPONENT_PIPELINE
   :tags: test_interface, test_equi_class

   **Test Scope**

      This component test focuses on the ``pipeline`` software component. It tests any design decisions directly related
      to the component.

   **Test Design**

      The ``pipeline`` software component is used without modification.

      The following software components are mocked with gmock to verify the behaviour of `pipeline`:

      - utils
      - config

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Call ``pipeline::PipeFactory::createKvsPipe()`` with a valid configuration to construct a KeyValueStorage pipeline
      - Scenario 2: Call ``pipeline::PipeFactory::createFsPipe()`` with a valid configuration to construct a FileStorage pipeline
      - Scenario 3: Call ``pipeline::CBlk2Io::WriteBinary()`` with zero bytes
      - Scenario 4: Verify modular access to underlying OS
      - Scenario 5: Write text to the internal buffer and sync to the underlying filesystem
      - Scenario 6: Write a block's worth of text content, then write one more character to the internal buffer, causing a write to the filesystem
      - Scenario 7: Call ``pipeline::CBlk2Io::GetSize()`` before and after writing data to the buffer


      Used Methods to determine the test content

      - Interface test

   **Test Details**

      - Scenario 1: Call ``pipeline::PipeFactory::createKvsPipe()`` to construct a valid KeyValueStorage pipeline
   
      The intention of this test is to verify that a factory function can be used to easily construct a KeyValueStorage
      pipeline. This test scenario covers the design decision `DD_PIPELINE_FACTORY` for KeyValueStorage.

        #. Create a valid KeyValueStorage pipe

           **Description**

              Call ``pipeline::PipeFactory::createKvsPipe()`` with valid configuration

           **Expected Result**

              Operation is successful and a valid KeyValueStorage pipe is created


      - Scenario 2: Call ``pipeline::PipeFactory::createFsPipe()`` to construct a valid FileStorage pipeline
   
      The intention of this test is to verify that a factory function can be used to easily construct a FileStorage
      pipeline. This test scenario covers the design decision `DD_PIPELINE_FACTORY` for FileStorages.

        #. Create a valid FileStorage pipe

           **Description**

              Call ``pipeline::PipeFactory::createFsPipe()`` with valid configuration

           **Expected Result**

              Operation is successful and a valid FileStorage pipe is created
 

      - Scenario 3: Call ``pipeline::CBlk2Io::WriteBinary()`` with zero bytes
   
      The intention of this test is to verify that calling ``WriteBinary()`` with zero bytes does not result in an error.
      This test scenario covers the design decision `DD_WRITE_BINARY_ZERO_BYTES`.

        #. Create a valid FileStorage pipe

           **Description**

              Call ``pipeline::PipeFactory::createFsPipe()`` with valid configuration

           **Expected Result**

              Operation is successful and a valid FileStorage pipe is created

        #. Call ``pipeline::CBlk2Io::WriteBinary()`` with zero bytes

           **Description**

              Call ``pipeline::CBlk2Io::WriteBinary(ara::core::Span<const ara::core::Byte>{})``

           **Expected Result**

              Operation is successful and ``utils::PosixFileHandler::Write()`` variants were not called


      - Scenario 4: Verify modular access to underlying OS

      The intention of this test is to verify that the pipeline component uses an interface to access the underlying OS.
      To satisfy the design decision, we verify that the base class of ``utils::PosixFileHandler`` is abstract and
      that ``pipeline::CBlk2Io::ReadText()`` calls ``utils::PosixFileHandler`` functions. This test scenario covers
      the design decision `DD_MODULAR_ACCESS_TO_UNDERLYING_OS`.

        #. Verify that the base class of ``utils::PosixFileHandler`` is abstract

           **Description**

              Call ``std::is_base_of<utils::IFileHandler, utils::PosixFileHandler>::value``
              Call ``std::is_abstract<utils::IFileHandler>()``

           **Expected Result**

              Both operations return with ``true``

        #. Create a valid FileStorage pipe

           **Description**

              Call ``pipeline::PipeFactory::createFsPipe()`` with valid configuration

           **Expected Result**

              Operation is successful and a valid FileStorage pipe is created


        #. Call ``pipeline::CBlk2Io::ReadText()``

           **Description**

              Call ``pipeline::CBlk2Io::ReadText()``

           **Expected Result**

              Operation is successful and ``utils::PosixFileHandler::Read()`` was called


      - Scenario 5: Write text to the internal buffer and sync to the underlying filesystem

      The intention of this test is to verify that the pipeline component uses an internal buffer and does not write to
      the underlying filesystem if the buffer is not full, unless if it's explicitly flushed. The content written is
      smaller than the default block size, and therefore the buffer does not get written until flushed with a call to
      ``pipeline::CBlk2Io::SyncToFile()``. The test scenario covers the design decision `DD_FS_INTERNAL_BUFFER`.

        #. Create a valid FileStorage pipe

           **Description**

              Call ``pipeline::PipeFactory::createFsPipe()`` with valid configuration

           **Expected Result**

              Operation is successful and a valid FileStorage pipe is created

        #. Write text to the internal buffer

           **Description**

              Call ``pipeline::CBlk2Io::WriteText("abcdefg")``

           **Expected Result**

              Operation is successful and ``utils::PosixFileHandler::Write()`` was not called

        #. Sync the internal buffer to the underlying filesystem

           **Description**

              Call ``pipeline::CBlk2Io::SyncToFile()``

           **Expected Result**

              Operation is successful and ``utils::PosixFileHandler::Write()`` was called


      - Scenario 6: Write a block's worth of text content, then write one more character to the internal buffer, causing a write to the filesystem

      The intention of this test is to verify that the pipeline component writes to the underlying filesystem if the
      internal buffer is filled, without an explicit call to ``pipeline::CBlk2Io::SyncToFile()``. The test scenario covers
      the design decision `DD_FS_INTERNAL_BUFFER_SIZE`.

        #. Create a valid FileStorage pipe

           **Description**

              Call ``pipeline::PipeFactory::createFsPipe()`` with valid configuration

           **Expected Result**

              Operation is successful and a valid FileStorage pipe is created

        #. Write a block's worth of text to the internal buffer

           **Description**

              Call ``pipeline::CBlk2Io::WriteText()`` with content of size equal to the default block size

           **Expected Result**

              Operation is successful and ``utils::PosixFileHandler::Write()`` was not called

        #. Write one more character to the buffer, causing the buffer to overflow, triggering a write to the filesystem

           **Description**

              Call ``pipeline::CBlk2Io::WriteText("1")`` with a single character

           **Expected Result**

              Operation is successful and ``utils::PosixFileHandler::Write()`` was called
 
      - Scenario 7: Call ``pipeline::CBlk2Io::GetSize()`` before and after writing data to the buffer

      The intention of this test is to verify that the pipeline component includes the size of any unwritten content in
      the internal buffer when calling ``pipeline::CBlk2Io::GetSize()``. The test scenario covers the design decision
      `DD_GETSIZE_UNWRITTEN_DATA`.

        #. Create a valid FileStorage pipe

           **Description**

              Call ``pipeline::PipeFactory::createFsPipe()`` with valid configuration

           **Expected Result**

              Operation is successful and a valid FileStorage pipe is created

        #. Call GetSize() before writing data to the buffer

           **Description**

              Call ``pipeline::CBlk2Io::GetSize()``

           **Expected Result**

              Function returns ``0``

        #. Write text to the internal buffer

           **Description**

              Call ``pipeline::CBlk2Io::WriteText("0123456789")``

           **Expected Result**

              Operation is successful and ``utils::PosixFileHandler::Write()`` was not called

        #. Call GetSize() to verify that the data in the buffer is included in the size

           **Description**

              Call ``pipeline::CBlk2Io::GetSize()``

           **Expected Result**

              Function returns ``10``


   **Test Execution**

      #. **Description**

            Prepare the environment for running the test.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

         Change into the test folder ``/opt/vrte/VRTE_CT/SctPipeline`` and execute the binary ``SctPipeline``.

         **Expected Result**

            - Output: ``Execution of the binary './SctPipeline' with filter '*' was successful``
            - File ``SctPipeline.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``SctPipeline_stdout.log`` was created and contains the line ``[  PASSED  ] 7 tests.``
