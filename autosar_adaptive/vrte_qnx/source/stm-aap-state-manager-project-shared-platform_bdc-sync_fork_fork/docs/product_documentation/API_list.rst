********
API List
********

---------------------------
provided ara:com interfaces
---------------------------

..
    - ComponentStateRequest()
- TriggerOut_StateMachine()
- TriggerOut_FunctionGroup()
- UpdateRequest()
- RequestState()

.. note::
    service interfaces incompatible to the StateMachine approach:

    - (REMOVED) TriggerOut_<OSM>
    - (REMOVED) TriggerInOut_<FunctionGroup>
    - (REMOVED) TriggerIn_<FunctionGroup>

---------------------------
required ara:com interfaces
---------------------------

- NetworkState()
..
    - ComponentStateStatus()

---------------------------
provided C++ interfaces
---------------------------

- RecoveryAction()
- DiagnosticMonitor()

---------------------------
required C++ interfaces
---------------------------

- ExecutionClient()
- StateClient()
- EcuResetRequest()
- PhmReporter()
- GetValue() / SetValue()



----------------------------------------------------------
Detailed descriptions of Interface API can be found here: 
----------------------------------------------------------

.. toctree::
    :maxdepth: 4

    ../architecture/PublicInterfaces/provided/providedInterfaces.rst
    ../architecture/PublicInterfaces/required/requiredInterfaces.rst
