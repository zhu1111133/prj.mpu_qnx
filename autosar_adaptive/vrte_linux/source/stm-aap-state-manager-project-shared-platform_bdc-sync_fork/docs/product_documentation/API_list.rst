********
API List
********

---------------------------
provided ara:com interfaces
---------------------------

- ComponentStateRequest()
- TriggerInOutFG()
- OsmStateNotifier()
- TriggerInternalState()
- UpdateRequest()

---------------------------
required ara:com interfaces
---------------------------

- NetworkState()
- ComponentStateStatus()

---------------------------
provided C++ interfaces
---------------------------

- RecoveryAction()
- DiagnosticMonitor()
- DiagnosticConversation()

---------------------------
required C++ interfaces
---------------------------

- ExecutionClient()
- StateClient()
- EcuResetRequest()
- DeadlineSuperVision()
- GetValue() / SetValue()



----------------------------------------------------------
Detailed descriptions of Interface API can be found here: 
----------------------------------------------------------

.. toctree::
    :maxdepth: 4

    ../architecture/PublicInterfaces/provided/providedInterfaces.rst
    ../architecture/PublicInterfaces/required/requiredInterfaces.rst