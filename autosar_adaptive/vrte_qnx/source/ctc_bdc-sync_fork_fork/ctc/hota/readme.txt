Verifysoft Technology GmbH                            Testwell CTC++ 9.1.4
18 March 2022                                             HOTA source code


Overview
=========

This folder of the Testwell CTC++ installation contains the runtime layer
for the HOTA (Host-Target) workflow of coverage measurement.

This runtime is delivered as plain C code and has to be compiled and linked
to the test executable. 

In the HOTA workflow, the customer's code to be tested is executed on an
(embedded) target. The runtime is responsible for writing out the coverage
counters. This part, located in 
	targsend.c, 
is typically adapted by the user to fit to the target.

Detailed information is given in the Testwell CTC++ Help (Docs folder of
the Testwell CTC++ installation).


License / Permission of Usage
==============================

In contrast to other parts of Testwell CTC++, the core functionality of the
HOTA runtime library is the adaptability by the user.

Hence Verifysoft Technology GmbH grants every customer of Testwell CTC++
the right to use, copy and modify the source code provided in the files
    targcust.c
    targdata.c
    targsend.c 
    targdata.h
    transfer.h
    ctctypes.h	
with the purpose to measure code coverage with Testwell CTC++. 
