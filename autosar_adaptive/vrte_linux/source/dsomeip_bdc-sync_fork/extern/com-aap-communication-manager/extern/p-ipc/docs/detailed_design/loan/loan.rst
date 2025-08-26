loan
####

The loan component features a 'loan-restitute' communication protocol to support zero-copy messaging.
The protocol uses the following terms to give the user a better picture of the "whos and whats":

Loan
  Information about an object, which you can receive for further usage, but you don't own it.
  Think of it as a contract to get access to some big amount of data like a sample.

Restitution
  The process of a debitor giving a loan back to the creditor.

Creditor
  An entity capable of giving out loans.
  Think of it as a message sender, which owns a pool of samples.

Debitor
  An entity capable of receiving loans.
  Think of it as a message receiver, which has (limited) access to the creditor's pool of samples.

These terms show a crucial difference between direct and zero-copy messages:
While direct messages transport the real payload data (i.e. they are "self-contained"), zero-copy messages only transport metadata
about the availability of the "actual data" which resides in Shared Memory.
Upon receiving the zero-copy message, the debitor knows how to access the actual data and can process it.
The data must not be overwritten by the creditor as long as the debitor hasn't processed it yet. This is what we call the 'loan'. 
After processing the data, the debitor signals the creditor that it no longer needs access to the data. This is what we call the 'restitution'.

The loans can also be called buffers or samples. The data representing the loans is kept in so-called SamplePools or MemPools, which reside in Shared Memory.
The lifecycle of a loan is shown in the following state diagram. Note that there is no real state machine with this information in the code, the loan's states are represented by semantic context.

.. uml:: Buffer_Ownership_States.puml


Classes
***************

The following diagram shows the main classes used to implement loan-restitute messaging.
Note that the classes 'Example Sender' and 'Example Receiver' are just exemplary classes to showcase how senders and receivers integrate the
Creditor & Debitor classes. The loan-restitute layer is designed in a generic manner, so it can be integrated with any communication pattern where zero-copy messaging is desired.

.. uml:: CreditorDebitor_Classes.puml

The Creditor logic & LoanId message structure have been carefully designed to provide extensive information about the debitors while providing optimum performance:
Upon giving out a loan to one or more debitors, each debitor is assigned a unique ID.
This way there is not only information available how many restitutions are pending, but also which debitors haven't restituted the loan yet.
Having the information in this granularity is important for proper 'reclaim' actions in case a debitor crashes or goes rogue.
The unique debitor IDs internally relate to a specific bit position of a variable debitorStates in the loan's restitution state logic.


Sequence Diagrams
******************

The following sequence diagram shows a more detailed example, how loans & restitutions are sent and received through the PIPC middleware.

.. uml:: ZeroCopy_Message_Sequence.puml


API (doxygen)
***************

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1loan.html>`_.
