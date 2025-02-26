:sectnum:

###################
Requirement Reports
###################

************************
Requirement overview
************************

.. needpie:: AUTOSAR Requirement overview 
   :labels: verified, implemented, accepted, in clarification, new/changed, rejected, obsolete 
   :explode: 0.0, 0.1, 0.2, 0.3, 0.35, 0.45, 0.5
   :colors: lightgreen, lightblue, gold, coral, red, grey, crimson
   

   type == 'sw_req' and ("SWS_EM_0" in id or "SWS_EM_CONSTR" in id) and status == 'verified'
   type == 'sw_req' and ("SWS_EM_0" in id or "SWS_EM_CONSTR" in id) and status == 'implemented'
   type == 'sw_req' and ("SWS_EM_0" in id or "SWS_EM_CONSTR" in id) and status == 'accepted'
   type == 'sw_req' and ("SWS_EM_0" in id or "SWS_EM_CONSTR" in id) and status == 'in clarification'
   type == 'sw_req' and ("SWS_EM_0" in id or "SWS_EM_CONSTR" in id) and status == 'new/changed'
   type == 'sw_req' and ("SWS_EM_0" in id or "SWS_EM_CONSTR" in id) and status == 'rejected'
   type == 'sw_req' and ("SWS_EM_0" in id or "SWS_EM_CONSTR" in id) and status == 'obsolete'


.. needpie:: Extended Requirement overview 
   :labels: verified, implemented, accepted, in clarification, new/changed, rejected, obsolete 
   :explode: 0.0, 0.1, 0.2, 0.3, 0.35, 0.45, 0.5
   :colors: lightgreen, lightblue, gold, coral, red, grey, crimson

   type == 'sw_req' and "SWS_EM_EXT" in id and status == 'verified'
   type == 'sw_req' and "SWS_EM_EXT" in id and status == 'implemented'
   type == 'sw_req' and "SWS_EM_EXT" in id and status == 'accepted'
   type == 'sw_req' and "SWS_EM_EXT" in id and status == 'in clarification'
   type == 'sw_req' and "SWS_EM_EXT" in id and status == 'new/changed'
   type == 'sw_req' and "SWS_EM_EXT" in id and status == 'rejected'
   type == 'sw_req' and "SWS_EM_EXT" in id and status == 'obsolete'

******************************
Status and Traceability Checks
******************************

Incomplete verified state
=========================

Filter rule:
   - Status is verified
   - AND one of the following conditions is met
  
     - No Child verification criteria
     - No Satisfied_by link(s) to one or more Software Binary in state accepted
     - No Satisfied_by link(s) to one or more Software Component in state accepted
     - No Tested_by link(s) to Binary TestSpecification(s)

.. needtable::
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by
   :style: table
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req' and need['status'] == 'verified':
         hasVerificationCriteria = False
         linkedToBinary = False
         linkedToComponent = False
         linkedToTestSpec = False
         for child in need['parent_needs_back']:
            if needs_dict[child]['type'] == 'verify':
               hasVerificationCriteria = True
         for links_id in need['satisfied_by']:
            if needs_dict[links_id]['type'] == 'sw_bin' and needs_dict[links_id]['status'] == 'accepted':
               linkedToBinary = True            
            if needs_dict[links_id]['type'] == 'sw_comp' and needs_dict[links_id]['status'] == 'accepted':
               linkedToComponent = True
         for links_id in need['tests_back']:
            if 'TS_BINARY' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
         if not hasVerificationCriteria or not linkedToBinary or not linkedToComponent or not linkedToTestSpec:
            results.append(need)


Missing tags
============

Filter rule:
   - Status accepted, implemented or verified
   - No tags (used for linking to Azure WI)

.. needtable::
   :filter: type == 'sw_req' and (status == 'accepted' or status == 'implemented' or status == 'verified') and not tags
   :style: table
   :style_row: needs_red_border
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

Missing Reject Reason
=====================

Filter rule:
   - Status obsolete, rejected
   - No reject_reason defined

.. needtable::
   :filter: type == 'sw_req' and (status == 'obsolete' or status == 'rejected') and not reject_reason
   :style: table
   :style_row: needs_red_border
   :columns: id, status, title, reject_reason, tags, parent_needs_back, tests_back, satisfied_by

****************
Requirement Data
****************

Verified
========

.. needtable::
   :filter: type == 'sw_req' and status == 'verified'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

Implemented
===========

.. needtable::
   :filter: type == 'sw_req' and status == 'implemented'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

Accepted
========

.. needtable::
   :filter: type == 'sw_req' and status == 'accepted'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

In Clarification
================

.. needtable::
   :filter: type == 'sw_req' and status == 'in clarification'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

New / Changed
=============

.. needtable::
   :filter: type == 'sw_req' and status == 'new/changed'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

Obsolete
========

.. needtable::
   :filter: type == 'sw_req' and status == 'obsolete'
   :style: table
   :columns: id, status, reject_reason, title, tags, parent_needs_back, tests_back, satisfied_by

Rejected
========

.. needtable::
   :filter: type == 'sw_req' and status == 'rejected'
   :style: table
   :columns: id, status, reject_reason, title, tags, parent_needs_back, tests_back, satisfied_by

#####################
Software Test Reports
#####################

.. needpie:: Test specifications (Types)
   :labels: QualificationTests, ComponentTests, UnitTests
   :explode: 0.2, 0.2, 0.2
   :colors: lightskyblue, violet, gold

   type == 'test_spec' and 'TS_QT' in id
   type == 'test_spec' and 'TS_COMPONENT' in id
   type == 'test_spec' and 'TS_CLASS' in id

.. _code_coverage_filtered_out_files:

*********************************************
Filtered out files from Code Coverage report
*********************************************

The following files are not considered in the Code Coverage report

- p-ipc header files
   - reason: these files belong to the p-ipc solution and are not part of the execution management implementation code
   - next steps: once the p-ipc is delivered as a standlone library, these files will be removed from the execution management code  
   - files:

      .. line-block::

         deliverables/src/p-ipc/include/exm/pipc/
         ├── Config.hpp
         ├── e2e
         │   ├── IntegralWrapper.hpp
         │   ├── internal
         │   │   ├── IntegralInverseProtected.hpp
         │   │   ├── IntegralUnprotected.hpp
         │   │   ├── TypeInverseProtected.hpp
         │   │   └── TypeUnprotected.hpp
         │   ├── Trusted.hpp
         │   └── TypeWrapper.hpp
         ├── NodeId.hpp
         ├── pimp
         │   ├── Channel.hpp
         │   ├── Queue.hpp
         │   ├── SeqAndCnt.hpp
         │   ├── Socket.hpp
         │   └── TISocket.hpp
         ├── Pipc.hpp
         ├── psx
         │   └── Psx.hpp
         ├── queue
         │   └── internal
         │       └── ReturnVal.hpp
         ├── ReturnCode.hpp
         ├── shmem
         │   ├── MappedPtr.hpp
         │   └── Mapping.hpp
         └── utils
            ├── CacheLineSize.hpp
            ├── ErrorHandler.hpp
            ├── ErrorType.hpp
            ├── Expect.hpp
            ├── FastSemaphore.hpp
            ├── Semaphore.hpp
            ├── String.hpp
            ├── StringView.hpp
            └── TimeSpec.hpp

- helper cpp and hpp for tests 
   - reason: not part of the execution management implementation code
   - files

      .. line-block::
         tests/common/
         ├── AraExecMacros.hpp
         ├── aralogmock_example_UT
         │   ├── aralogmock_example_UT.cpp
         │   └── CMakeLists.txt
         ├── CMakeLists.txt
         ├── completion_dummy.cpp
         ├── DummyLog.hpp
         ├── DummyMocks.cpp
         ├── ErrorMonitor.cpp
         ├── ErrorMonitor.hpp
         ├── ErrorReporter.cpp
         ├── ErrorReporter.hpp
         ├── exm_config_test
         │   ├── CMakeLists.txt
         │   └── src
         │       ├── ErrorHook.cpp
         │       ├── ExMConfig.cpp
         │       └── ExMConfig.hpp
         ├── ExpectationsWrapper.hpp
         ├── FileOpen.hpp
         ├── FileSync.hpp
         ├── function_replacement
         │   ├── CondVar.cpp
         │   ├── CondVar.hpp
         │   ├── Fcntl.cpp
         │   ├── Fcntl.hpp
         │   ├── FunctionReplacement.hpp
         │   ├── Mutex.cpp
         │   ├── Mutex.hpp
         │   ├── Pipe.cpp
         │   ├── Pipe.hpp
         │   ├── Process.cpp
         │   ├── Process.hpp
         │   ├── RLimit.cpp
         │   ├── RLimit.hpp
         │   ├── Sched.cpp
         │   ├── SchedCtl.cpp
         │   ├── SchedCtl.hpp
         │   ├── Sched.hpp
         │   ├── Signal.cpp
         │   ├── Signal.hpp
         │   ├── Stdio.cpp
         │   ├── Stdio.hpp
         │   ├── SysConf.cpp
         │   ├── SysConf.hpp
         │   ├── Thread.cpp
         │   ├── Thread.hpp
         │   ├── Time.cpp
         │   ├── Time.hpp
         │   ├── Unistd.cpp
         │   ├── Unistd.hpp
         │   ├── Wait.cpp
         │   └── Wait.hpp
         ├── gmock_extra_action.hpp
         ├── integration_test_helper.hpp
         ├── ManipulativeSendableMessage.hpp
         ├── MfeHelper.hpp
         ├── mock_libs
         │   ├── CMakeLists.txt
         │   └── librb-aralog
         │       ├── CMakeLists.txt
         │       └── mock_librb-aralog.cpp
         ├── mocks
         │   ├── Mock_AppContainerElement.hpp
         │   ├── Mock_EcuCfg.hpp
         │   ├── Mock_Expectations.hpp
         │   ├── Mock_FlatbufferParser.hpp
         │   ├── Mock_FlatCfg.hpp
         │   ├── Mock_FlatCfgUtils.hpp
         │   ├── Mock_IAppInstanceFuncGroupRegistration.hpp
         │   ├── Mock_IAppInstanceLauncher.hpp
         │   ├── Mock_IAppInstanceLauncherNotificator.hpp
         │   ├── Mock_IAppInstanceWorker.hpp
         │   ├── Mock_IAppInstanceWorkerNotificator.hpp
         │   ├── Mock_IAppInstPropertiesAccessor.hpp
         │   ├── Mock_IApplicationError.hpp
         │   ├── Mock_IChannel.hpp
         │   ├── Mock_IChannelMessage.hpp
         │   ├── Mock_IConfigGetter.hpp
         │   ├── Mock_IConfigLoaderDriver.hpp
         │   ├── Mock_ICriticalError.hpp
         │   ├── Mock_IEarlyAppAccessor.hpp
         │   ├── Mock_IExecInfo.hpp
         │   ├── Mock_IExecInstanceStaticDataAccessor.hpp
         │   ├── Mock_IExecutionClientExt.hpp
         │   ├── Mock_IExecutionClient_R1911.hpp
         │   ├── Mock_IExecutor.hpp
         │   ├── Mock_IFileDescriptor.hpp
         │   ├── Mock_IFuncGroup.hpp
         │   ├── Mock_IFuncGroupNotificator.hpp
         │   ├── Mock_IFuncGroupStaticDataAccessor.hpp
         │   ├── Mock_IFuncGroupUniqueIdTranslator.hpp
         │   ├── Mock_IFunctionDependencies.hpp
         │   ├── Mock_ILoaderControl.hpp
         │   ├── Mock_ILoaderRegistrar.hpp
         │   ├── Mock_ILog.hpp
         │   ├── Mock_ILogStaticDataAccessor.hpp
         │   ├── Mock_IMutex.hpp
         │   ├── Mock_InstanceIf.hpp
         │   ├── Mock_IOperation.hpp
         │   ├── Mock_IProcessFd.hpp
         │   ├── Mock_IProcess.hpp
         │   ├── Mock_IResoureGroupStaticDataAccessor.hpp
         │   ├── Mock_ISecurityPolicy.hpp
         │   ├── Mock_ISerialize.hpp
         │   ├── Mock_IShutdownAccessor.hpp
         │   ├── Mock_ISpecialStateTransitionCheck.hpp
         │   ├── Mock_IStateClient.hpp
         │   ├── Mock_IStateClientNotificator.hpp
         │   ├── Mock_IStateClient_R1911.hpp
         │   ├── Mock_IStateClient_R2011.hpp
         │   ├── Mock_IStateClient_R2111.hpp
         │   ├── Mock_IThreadAttrParserUtility.hpp
         │   ├── Mock_ITimeout.hpp
         │   ├── Mock_ITimeoutNotificator.hpp
         │   ├── Mock_ITimeoutServer.hpp
         │   ├── Mock_ITimeoutServices.hpp
         │   ├── Mock_ManifestFrontEnd.hpp
         │   └── Mock_ProcessStateNotifier.hpp
         ├── README.md
         ├── SecurityPolicy.cpp
         ├── SecurityPolicy.hpp
         ├── TestLogger.hpp
         ├── TestMacros.hpp
         └── ValidateVersionInfo.hpp

- flatbuffers generated header file exm_flatcfg_generated.h
   - reason: the generated headers file is not part of execution manager implementation, and therefore is not unit tested. The proper generation of the file is withint the tooling scope. 
   - file:

      deliverables/src/config_loader/inc/cfgldr/ar-21-11/exm_flatcfg_generated.h

**********
Work Items
**********

Requirements with an "implemented by" relation:

.. needtable::
    :types: sw_req
    :columns: id;status;implemented by
    :style: datatable
    :sort: status

Work items with an "implements" relation:

.. needtable::
    :types: work_item
    :columns: id;wi_id;status;implements;title;wi_link
    :style: datatable
    :sort: status