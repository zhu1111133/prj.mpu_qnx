#################################################################
Error Handling Concept
#################################################################

******************************
Concept related Assumptions:
******************************

* As the FGM is threadless, it is only active when an interface function is called. This could either be the notification interface between FGM <-> APL or the controlling interface between FGC <-> FGM.
* We have to be robust against invalid API arguments.
* Changes to the application manifest are made consistent with related other changes (e.g. filesystem). This means e.g. there is no chance to have a application manifest pointing to an executable that is not yet existing because it is currently installed.

******************************
Concept
******************************

Rule of Thumb: Deal with the error at the lowest possible level. This means the caller has to handle a reported error of a callee if the callee could not handle it on his own. If you cannot handle an error, report it to the next upper layer.
Up to now the following points are aggreed with the ExM XAAP Parent Architect:

    * Critical errors are handled in the error hook
    * Transition errors are reported to the caller (SM setState()). Alternative action is a new command from SM. --> Execution Management does nothing until this alternative action arrives (last wins).
    * Responsible for the timeout monitoring and also error reporting of state transitions is the SM, because the SM has the overall view of different function groups.

.. figure:: ./images/ErrorHandling.png

******************************
API
******************************

Execution Management error reporting comprises two call-out functions that are invoked when an error condition is detected.

The call-outs must be implemented by the integrator before the Execution Management daemon is built.
 
The Execution Management error reporting API is defined within the exm::rep namespace to ensure that the API is separate from the AUTOSAR defined API in the ara::exec namespace.

See: :cpp:class:`exm::rep::IApplicationError` :cpp:class:`exm::rep::ICriticalError`