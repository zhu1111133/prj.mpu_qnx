******************
Error Handling
******************

.. toctree::
   :maxdepth: 1

**Error Handling Overview:**

Error handling in crypto_api is done through e set of helper classes. Each of these classes if
implemented for a specific crypto context and should be derived for the base class ErrorHandlerCommon.

For every context defined method that returns an error another method will be defined inside the
corresponding error handling class, named ::Validate<method_name>. Any parameter needed to check
for an error should be passed in order to avoid multiple calls to the error handler inside the same
method

**Sequence Diagram Example:**

.. uml:: KeyDerivationFunctionCtxErrorHandler.plantuml

**Class Diagram Example:**

.. uml:: ErrorHandlingClassDiagram.plantuml

**Service Error Handling Overview:**

Error handling in dn crypto service is done by propagating the errors from the crypto provider via the
` field in the shared memory.
Every transformation call made through the IPC will be checked for errors within the context handlers.

**Sequence Diagram Example:**

.. uml:: SequenceApiServiceErrorHandling.plantuml
