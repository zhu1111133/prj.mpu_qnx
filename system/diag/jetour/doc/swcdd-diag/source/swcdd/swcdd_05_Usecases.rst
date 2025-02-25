.. _swcdd-use-cases:

Use Cases
=========

.. TIP::

    The use cases should describe what other actors (user, other
    applications, testers, …) expect from the subsystem and they shall
    consider the standard (non-error) behavior as well as expected error
    cases and if available also critical behavior which may cause
    instable behavior (e.g. race conditions, non-standard situations
    which need to be analyzed in detail). Possible misuse of the object
    of this document has to be discovered, documented and escalated to
    the responsible head of department. Use unique namings for the use
    cases and reuse it in later chapters too, where the use cases will
    be reflected (dynamic description). See Example below. The use cases
    shall be grouped by the defined architecture driving groups of
    requirements.

    **Tailoring:** The number of use cases can differ with respect to
    the criticality as identified by the risk management and/or SWAD.
    With this number of use cases also the number of dynamic
    descriptions differ (see later sections of the template).

Description of all major use cases derived from the architecture driving
groups of requirements and Design Quality Attributes with respect to the
criticality of the subsystem/SWCDD as identified by the risk management
and/or SWAD. The use cases will be referenced in later chapters of this
document (e.g. Dynamic) and can be used as input for test
specifications.

Below diagram gives a brief overview of diag use cases.
-------------------------------------------------------

.. image:: /img/diagusecase.drawio.png

Diagnostic Use Case in SOC Domain
-------------------------------------------------------

.. image:: /img/socdiagusecase.drawio.png

Diagnostic Use Case in MCU Domain
-------------------------------------------------------

.. image:: /img/mcudiagusecase.drawio.png

Customer Diagnosis
-------------------------------------------------------

Diag application shall support below defined UDS service as defined in ISO14229.

1.DiagnosticSessionControl(0x10)

2.Security Access (0x27)

3.ECUReset (0x11) 

4.ClearDiagnosticInformation (0x14)

5.ReadDTCInformation (0x19)

6.ReadDataByIdentifier (0x22)

7.CommunicationControl (0x28)

8.WriteDataByIdentifier(0x2E)

9.InputOutputControlByIdentifier(0x2F)

10.RoutineControl (0x31)

11.TesterPresent (0x3E)

12.ControlDTCSetting (0x85)

13.RequestDownload(0x34)

14.Transfer Data(0x36)

15.RequestTransferExit(0x37)

16.RequestFileTransfer(0x38)

Product/Dv Diagnosis
-------------------------------------------------------

Diag application should be available to test below modules base on requirement.

1.Read SW version

2.Read HW version

3.Power control

4.Thermal

5.Can

6.IO&ADC test

7.Camera

8.Video out

9.Security

10.GNSS/IMU

11.Ethernet
