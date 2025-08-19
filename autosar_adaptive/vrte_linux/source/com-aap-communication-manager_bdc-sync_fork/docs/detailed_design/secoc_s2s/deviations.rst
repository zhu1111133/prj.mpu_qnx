SecOc + S2S Deviations from the Specification
=============================================

Since the scope for DN requirements for SecOC S2S is only to know if a SecOC Event has S2S or not, the implementation has been narrowed, having some deviations or shortcuts from the original SecOC S2S design from the AUTOSAR documentation.
Here are presented such deviations:

SecOcCryptoServiceMapping Removed
---------------------------------

Originally, the documentation requires the PduTriggering to reference a SecOcCryptoServiceMapping that references the elements listed below. This mapping is not required for the implementation and has been removed.

- CryptoServicePrimitive
- CryptoServiceKey
- CryptoServiceQueue

.. _`SecOC Configuration Showing the Removed Elements from the Implementation`:

.. figure:: img/SecOcConfiguration.png

Attributes Removed
------------------

In several elements there are several attributes that have been removed. Reason being that these are not critical to the SecOC S2S Event Identification.
The following listed elements have been edited:

SecureCommunicationFreshnessProps. All attributes have been removed, except:
- freshnessValueLength
- freshnessValueTxLength

SecureCommunicationProps. All attributes have been removed, except:
- dataId
- freshnessValueId

IPduPort. All attributes have been removed.

.. _`Attributes Removed from the Input for Signal Based SecOC Configuration`:

.. figure:: img/InputForSignalBasedSecOCConfig.png

ServiceInterfaceElementSecureComConfig Attributes Ignored
---------------------------------------------------------

This one is not technically a deviation, but it is worth stressing. Since both ServiceInterfaceElementSecureComConfig and SecureCommunicationProps contain dataId and freshnessValueId, the documentation states that the attributes in ServiceInterfaceElementSecureComConfig will be ignored.

.. _`Attributes Ignored from ServiceInterfaceElementSecureComConfig`:

.. figure:: img/ClassicSecOcAndAdaptiveCryptoKeySlot.png

PduToFrameMapping is Out of Scope
---------------------------------

This one impacts the definition of the byte order for signal based network binding with signal-based serialization.
The byte order of the parameters in the payload shall be defined by the respective packingByteOrder of IsignalToIPduMapping, not considering the packingByteOrder of PduToFrameMapping.
The reason for this is that there are many items to consider if PduToFrameMapping is supported.
