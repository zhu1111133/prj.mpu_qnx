Running BT and QTs
***********************

- General idea for testing:
   - Deploy all files as mentioned in :ref:`Deployment of executables, manifests and libraries<deployment_files_for_qts>`.
   - For each QT:
      1. The Execution Management configuration location for the current QT has to be passed to the Execution Management via the ECUCFG_ENV_VAR_ROOTFOLDER.
      2. The LD_LIBRARY_PATH has to point to all common libraries + the ExMConfig.so needed for this QT.
      3. PROCESSIDENTIFIER shall be rb_exmd
      4. The Execution Management daemon shall be started (e.g. external script).
      5. The QT logic shall be performed

         - e.g.
            - processes are started/stopped by the Execution Management
            - the process itself performs some tests or
            - a control process monitors/verifies the behaviour of the other processes and performs the tests
            - for each required FunctionGroup state transition, the StateClient API has to be used
      6. At the end, the state transitions to FunctionGroup_X::Off and /FunctionGroups/MachineFG have to be called
         - this is mandatory in order to stop all processes.
      7. The script that started the Execution Management daemon, shall kill it.
         - all processes are stopped now.
      8. Go to next QT

- For performance reasons in the pipeline:
   - all QTs which can be run together (current assumption: all), shall run sequentially without restarting the Qemu.

   1. start Qemu (Linux or QNX)
   2.  run all QTs
        - all reports, files and configuration are located in QT specific directories
        - at the end of each QT, all processes started by the QT are stopped.
   3. stop Qemu