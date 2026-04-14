.. _byd_otaclient_diagprovider_write_data_by_identifier:

OTA DIA Write data by identifier
====================================================

The WriteDataByIdentifier service allows the tester to write data record values to the ECU identified by recordDataIdentifiers.
The tester request message contains recordDataIdentifier (2 byte) value that identifies the data record maintained by the ECU.
Upon receiving a WriteDataByIdentifier request, the ECU will update the data elements of the records specified by the recordDataIdentifier parameter(s) and
transmit a positive response containing the associated dataRecord parameter(s).

The following chapter describes all requirements for `OTA dia write data by identifier`.

