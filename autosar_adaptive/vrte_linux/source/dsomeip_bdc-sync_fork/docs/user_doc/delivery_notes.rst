Release Notes
--------------

The known limitations of the VRTE COM implementation are summarized in the :doc:`docs/user_doc/known_limitations` section.

COM-SOMEIP Release 7.3.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.3.0

Minor:

- Fixed BTs to allow for initial events.

COM-SOMEIP Release 7.2.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.2.1

Minor:

- Fixed test_spec status to accepted for a unit test.

COM-SOMEIP Release 7.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.2.0

Defect fix:

- Fixed the defect that the receiver cancel reassembly when overlapping or duplicated segments of SOME/IP-TP is received even if the configuration "udp_cancel_overlapped_data" is set false.

Minor:

- Fixed BTs affected by timing issues

COM-SOMEIP Release 7.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.1.0

New feature:

- Added TCP keepalive functionality

Defect fix:

- 

Minor:

- Updated known_limitations with removal of EIDC

COM-SOMEIP Release 7.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.0.0

New feature:

- Remove EIDC flag (as it was removed from R21-11)
- Added TCP keepalive preparation work (JSON configuration)

Defect fix:

- 

Minor:

- Remove eventgroups_id from subscribe/unsubscribe interface
- Fix several failing QTs
- SCA fixes


COM-SOMEIP Release 6.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT6.0.1

Minor:

- Update VariantDataPackageVersion


COM-SOMEIP Release 6.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT6.0.0

Minor:

- Fix several failing QTs
- SCA fixes
- Update package dependecies version to last major
- Fix generated documentation


COM-SOMEIP Release 5.0.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT5.0.3

Minor:

- Update known limitations (reassambly of duplicated/overlapping TP segments)
- Update user doc (Multiple Network interfaces STUDIO example configuration)
- Update COM delegated requirements


COM-SOMEIP Release 5.0.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT5.0.2

Minor:

- Update user doc (Multiple Network interfaces ARXML to JSON)
- Update COM delegated requirements


COM-SOMEIP Release 5.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT5.0.1

Minor:

- Update azure pipeline templates to 6.2.0
- Update QT tests documentation
- Link UTs to architecture components
- SCA fixes
- Add control channel to several QT tests
- Change COM version to latest


COM-SOMEIP Release 5.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT5.0.0

New feature:

- Support for multiple network-interface - 1(service instance) : 1(network-interface)

Minor:

- Link QTs to architecture components
- Improve several failing QTs
- SCA fixes


COM-SOMEIP Release 4.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT4.1.0

Minor:

- Fix failing tests due to STUDIO update
- Fix for logging by update to latest COM version
- JSON schema implementation
- QT test for Scapy serialization
- SCA fixes
- Add several new QTs
- Add static SD design document update


COM-SOMEIP Release 4.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT4.0.1

Minor:

- Update variant data package to version 2.12.0


COM-SOMEIP Release 4.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT4.0.0

Minor:

- Needed major version release because downstream major releases from dependency packages


COM-SOMEIP Release 3.2.4
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.2.4

Minor:

- Upgrade to googletest-vrte version 1.12.2
- SCA fixes
- Added threadID and threadname to threads for dsomeip gateway
- Fix event and method data loss when running OfferService immediately after StopOfferService
- Change dependecies version (log-framework 3.0.1)


COM-SOMEIP Release 3.2.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.2.2

Minor:

- SCA fixes
- New qualification tests and test fixes


COM-SOMEIP Release 3.2.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.2.1

Defect fix:

- Handle qualification test failure


COM-SOMEIP Release 3.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.2.0

New feature:

- Service versioning


COM-SOMEIP Release 3.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.1.0

Minor:

- SCA fixes
- New qualification tests


COM-SOMEIP Release 3.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.0.0

Minor:

- Update to use new major version of log modules


COM-SOMEIP Release 2.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT2.0.0

New feature:

- Implementation of VLAN Priority.


COM-SOMEIP Release 1.3.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.3.0

New feature:

- Support validation of events and field notifiers to eventgroup assignment.

Defect fix:

- Support receiving empty event (empty struct, sizeOfStructLengthField = 0).

Minor:

- Remove ecucfg-lib from dependencies.


COM-SOMEIP Release 1.2.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.2.1

Minor:

- Switch to caret ranges for Conan dependencies.


COM-SOMEIP Release 1.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.2.0

Minor:

- Support core-types/[~1.2.0]


COM-SOMEIP Release 1.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.1.0

Minor:

- Support core-types/[~1.1.0]


COM-SOMEIP Release 1.0.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.0.3

Defect fix:

- Revert requirement for core-types/[~1.1.0]

Minor:

- Support core-types/[~1.0.2]


COM-SOMEIP Release 1.0.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.0.2

Defect fix:

- Fix REQUEST_RESPONSE_DELAY handling for PRS_SOMEIPSD_00417, PRS_SOMEIPSD_00419.
- When using FindService with any InstanceId, availability_handler is now called immediately.

Minor:

- Support core-types/[~1.1.0]


COM-SOMEIP Release 1.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.0.1

New feature:

- Support SomeIpBurstTransmission

Defect fix:

- Fix SD behavior when reboot detected

Minor:

- add AA and SD JSON constraints
