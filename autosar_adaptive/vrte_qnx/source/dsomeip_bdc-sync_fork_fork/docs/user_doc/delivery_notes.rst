=============
Delivery Notes
=============

Remark
~~~~~~~
The known limitations of the VRTE COM-SOMEIP implementation are summarized in the :doc:`known_limitations` section.

Summary of changes from user perspective
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
- **Release 24-06:**

New feature(s):

- No new feature

Defect fixes:

- Fix issue related to initial event and SubscribeACK concurrency
- Fixed initial event dropped after re-offer
- Fix crash of gateway because tx request route not found.

Minor changes:

- Handling parallel requests for different methods or instances
- Fixes in testing and traceability
- Use vrte_fs instead of flatc
- Enhance QNX-specific documentation
- Optimize TCP send
- Add limitation regarding StartFindService after reboot for services with ANY
- Fix someip build warnings after migrating to vrte-fs 10.13.0 version

- **Release 24-03:**

New feature(s):

- Add functionality for Subscribe Counter handling (dsomeip server side only)

Defect fixes:

- Fixed BT Link Up Link Down
- Accept events contained in multiple eventgroups even if some eventgroups are not subcribed (TTL expired or NACKed)
- Deletion of incorrect method request in special cases of timeout of another request.
- Usage of unconfigured endpoints.
- Not sending initial notifier for empty fields.
- Fix issue related to StartFindService from Stopped state when link down-link up.

Minor changes:

- Change system_variant_profiles to version ~2.17.0
- Verified TPS_MANI_03005
- Fix SCA warning for binary paranthesised logop operator in application GW
- Migrate to vrte-fs 11.x.y
- Eliminate unneeded map lookups from udp_handler
- Created SOMEIPSRV_FORMAT_01/03 of TC8 tests
- Applied clang format
- Performance improvement by eliminating certain redundant map lookups for TCP and UDP.
- Enhancement of TC8 tests.
- Update to exm-executionclient-lib 7.x
- Add limitation for network communication for consumers of same provided instance.
- Add limitation and requirement note for PRS_SOMEIPSD_00833.
- Add limitations based on xAAP implementation.
- Update Subscribe Counter documentation and set PRS_SOMEIPSD_00468 to verified.
- Rerun performance measurements.
- Update COM version to latest release 10.5.0
- Decrease timings in BT_Dynamic_link_down_link_up_TTL to speed up test run


COM-SOMEIP Release 10.1.4
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.1.4

New Feature:

Minor:

- Update TC8 conanfile to also contain the safety option

Defect fix:

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.1.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.1.3

New Feature:

Minor:

- add safety option to conan recipe of BT

Defect fix:

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.1.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.1.2

New Feature:

Minor:

- add safety option to conan recipe
- update version requirements for googletest-vrte

Defect fix:

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.1.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.1.1

New Feature:

Minor:

- Switch to linux dunfell variant until kirkstone adapation is done

Defect fix:

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.1.0

New Feature:

Minor:

- Integration of socket polling feature with tooling

Defect fix:

- Fix TCP reception for incomplete SOME/IP headers/messages

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.0.5
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.0.5

New Feature:

- Enable socket polling at startup to allow slower network interface initialization

Minor:

- Point to latest COM submodule

Defect fix:

- Fix network interface initial state handling for multiple services

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.0.4
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.0.4

New Feature:

Minor:

- Update azure pipelines template to [10.2.0]

Defect fix:

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.0.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.0.3

New Feature:

Minor:

- Updated VariantDataPackageVersion to [~2.19.0]

Defect fix:

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.0.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.0.2

New Feature:

Minor:

- Use latest COM for testing.

Defect fix:

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.0.1

New Feature:

Minor:

- Make server-side TCP keepalive configuration optional.

Defect fix:

- Fix crash of gateway because tx request route not found.

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 10.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT10.0.0

New Feature:

- Reuse message buffers from COM.

Minor:

- Increase sd_map_handler coverage.
- Update to pytatoo 4.1.1.
- Add limitation for IP_MULTICAST_LOOP option on QNX.
- Enable vrte_fs cache on pipeline.

Defect fix:

- Minor test lockfile fix for pipeline

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.2.4
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.2.4

New Feature:

- No new feature

Minor:

- Handling parallel requests for different methods or instances

Defect fix:

- No defect fix

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.2.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.2.3

New Feature:

- No new feature

Minor:

- Upgrade to use core-types/4.x.y
- Improvements in testing and traceability
- Use vrte_fs instead of flatc
- Enhance QNX-specific documentation

Defect fix:

- Fixes in testing and traceability.

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.2.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.2.2

New Feature:

- No new feature

Minor:

- Change system_variant_profiles to version ~2.18.0
- Optimize TCP send
- Update COM submodule version
- Use pytatoo test execution classes
- Fixed some BTs that fail
- Add limitation regarding StartFindService after reboot for services with ANY
- Modify logging for subscribe counter map
- Update verification criteria to PRS_SOMEIPSD_EXT_103 
- Run performance measurements on a new machine and update documentation with new results
- Fix someip build warnings after migrating to vrte-fs 10.13.0 version

Defect fix:

- Fix issue related to initial event and SubscribeACK concurrency
- Fixed initial event dropped after re-offer

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.2.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.2.1

New Feature:

- No new feature

Minor:

- Update COM version to latest release 10.5.0
- Decrease timings in BT_Dynamic_link_down_link_up_TTL to speed up test run

Defect fix:

- No defect fix

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.2.0

New Feature:

- Add functionality for Subscribe Counter handling (dsomeip server side only)

Minor:

- Add limitation for network communication for consumers of same provided instance.
- Add limitation and requirement note for PRS_SOMEIPSD_00833.
- Add limitations based on xAAP implementation.
- Update Subscribe Counter documentation and set PRS_SOMEIPSD_00468 to verified.
- Rerun performance measurements.

Defect fix:

- Fix issue related to StartFindService from Stopped state when link down-link up.

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.1.5
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.1.5

New Feature:

- No new feature

Minor:

- Update to exm-executionclient-lib 7.x

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.1.4
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.1.4

New Feature:

- No new feature

Minor:

- Performance improvement by eliminating certain redundant map lookups for TCP and UDP.
- Enhancement of TC8 tests.

Defect fix:

- Deletion of incorrect method request in special cases of timeout of another request.
- Usage of unconfigured endpoints.
- Not sending initial notifier for empty fields.

End User Impact: NO impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.1.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.1.3

New Feature:

- No new feature

Minor:

- Verified TPS_MANI_03005
- Fix SCA warning for binary paranthesised logop operator in application GW
- Migrate to vrte-fs 11.x.y
- Eliminate unneeded map lookups from udp_handler
- Created SOMEIPSRV_FORMAT_01/03 of TC8 tests
- Applied clang format

Defect fix:

- Fixed BT Link Up Link Down
- Accept events contained in multiple eventgroups even if some eventgroups are not subcribed (TTL expired or NACKed)

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.1.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.1.2

New Feature:

- No new feature

Minor:

- Change system_variant_profiles to version ~2.17.0

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.1.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.1.1

New Feature:

- No new feature

Minor:

- Delete shrink_to_fit() to improve CPU load

Defect fix:

- Fix initial event missing when subscription status is updated to SUBSCRIBED while trying to send it

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.1.0

New Feature:

- No new feature

Minor:

- Support pytatoo 3.3.1
- Add vrte_fs tool as dependency to Conan recipe
- Add performance measurements and comparison of dsomeip, vsomeip and iperf v3.7
- Migrate COM submodule to 10.0.1

Defect fix:

- Fix launching of RTs
- Cleanup eventgroup from notify subscription status
- Fix missing test spec from documentation
- Fix SCA warning - INVALIDATE_ITERATOR
- Enable multicast_loop

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.11
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.11

New Feature:

- No new feature

Minor:

- Fix documentation front page.

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.10
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.10

New Feature:

- No new feature

Minor:

- Update to core-types 3.

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.9
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.9

New Feature:

- No new feature

Defect fix:

- Fix m_tx_subscribe_someip_map should be protected by a mutex lock

Minor:

- Cleanup unnecessary logs and configuration elements from BTs 
- Update BT for burstSize and wait for segmented data
- Add extended user documentation for configuration of TP message parameters

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.8
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.8

New Feature:

- No new feature

Defect fix:

- Fix BT_Dynamic_All_SD_Phases after DSL update

Minor: 

- Migrate COM submodule to 9.0.1
- First DSL implementation

End User Impact: NO Impact

Documentation Status: Not Documented


COM-SOMEIP Release 9.0.7
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.7

New Feature:

- No new feature

Defect fix:

- Occasionally Subscribe Eventgroup entry for a TCP event is not accepted depending on the timing of establishing a TCP connection and receiving Subscribe Eventgroup, and SubscribeEventgroupNack is returned.
- Removed unused errorDomain variable from BT and RT test configuration.

Minor: 

- Migrate COM submodule to 9.0.0
- Clean up unused code in BT tests
- Provide documentation for Flatcfg DSL
- Added UT to check thread-safety of thread-safe functions
- Fixed SCA warnings

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.6
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.6
 
New Feature:

- No new feature

Defect fix:

- Fixed conversion script for RTs

Minor:

- Fixed BT_Dynamic_Restart_Application
- Increase code coverage in protcol_handler.cpp
- Added log files for TC8 tests
- Remove unneeded configuration from BT_Dynamic_1_1_RequestResponse_UDP and BT_Dynamic_9_1_SendNotification_UDP_TCP 
- Extended custom gateway test with new use cases
- Provide documentation for ara log logger API

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.5
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.5

New feature:

- Added basic test that uses custom gateway
- Added detailed design page

Defect fix:

- Implementation of the Server State Machine(Service) does not conform to PRS_SOMEIPSD_00434 for not ready state

Minor:

- Updated .gitignore
- Added developer documentation regarding concurrency of functions

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.4
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.4

Minor:

- Relax system_variant_profiles version to ~2.14.0

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.3

New feature:

- Robustness test: Add high stress test with short interval msg sending (Capacity of data size : large, execution time : long period)
- TC8: Create Dut environment for TC8 conformance testing

Defect fix:

- Implementation of the Client State Machine(Service) does not conform to PRS_SOMEIPSD_00435 for requested but not ready state
- Occasionally the server fails to send event immediately after the client receives a subscribe ack

Minor:

- Increase UT coverage for libsomeip/message
- Remove unused flatcfg mocks/stubs for UTs
- Update PR templates
- Update .gitignore and IgnoreSrcItemList of OSS scan

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.2

Minor:

- Sync build script to azure to use stable system_variant_profiles

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.1

Minor:

- Switch to stable system_variant_profiles 2.14.17

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 9.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT9.0.0

New feature:

- Enhancements in the configuration format and parser that will enable support for providing an instance on multiple VLANs in the future. See also the known limitation regarding this.
- Support for running Coverity and Astree SCA via ara-dev, enhancement to local scripts for using conan lockfile
- TC8 tests infrastructure and content preparation
- Robustness tests infrastructure and content preparation

Defect fix:

- Multiple documentation fixes related to traceability: requirements delegation to/from COM, testing of the public interface

Minor:

- Test refactoring and C++ test pattern improvements related to availability callbacks and the act function
- Update of test specifications for code reviewed requirements

End User Impact: NO Impact

Documentation Status: Not Documented

COM-SOMEIP Release 8.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT8.0.1

New feature:

- No new feature

Defect fix:

- Fix insufficient mutex lock scope not protecting search_key for process_closing of tcp_handler and udp_handler
- Add in tcp_handler::process_closing notification for cv in start_process map corresponding to empty dst endpoint

Minor:

- Migrate to Pytatoo 3.1

COM-SOMEIP Release 8.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT8.0.0

New feature:

- No new feature

Defect fix:

- Implement lock-related fixes in tcp_handler and udp_handler

Minor:

- Update package dependecies version to last major

COM-SOMEIP Release 7.3.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.3.2

New feature:

- No new feature

Defect fix:

- Fixed the defect that gateway is closed after 5 seconds sporadically in COM 

Minor:

- Added conan lock functionality

COM-SOMEIP Release 7.3.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.3.1

New feature:

- No new feature

Minor:

- Fixed BT_Multiclient_UDP.

COM-SOMEIP Release 7.3.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.3.0

New feature:

- No new feature

Minor:

- Fixed BTs to allow for initial events.

COM-SOMEIP Release 7.2.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.2.1

New feature:

- No new feature

Minor:

- Fixed test_spec status to accepted for a unit test.

COM-SOMEIP Release 7.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.2.0

New feature:

- No new feature

Defect fix:

- Fixed the defect that the receiver cancel reassembly when overlapping or duplicated segments of SOME/IP-TP is received even if the configuration "udp_cancel_overlapped_data" is set false.

Minor:

- Fixed BTs affected by timing issues

COM-SOMEIP Release 7.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.1.0

New feature:

- Added TCP keepalive functionality
  
End User Impact:

- User can enable keepalive functionality server-side

Documentation Status:

- Not documented

Minor:

- Updated known_limitations with removal of EIDC

COM-SOMEIP Release 7.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT7.0.0

New feature:

- Remove EIDC flag (as it was removed from R21-11)
- Added TCP keepalive preparation work (JSON configuration)

Minor:

- Remove eventgroups_id from subscribe/unsubscribe interface
- Fix several failing QTs
- SCA fixes

COM-SOMEIP Release 6.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT6.0.1

New feature:

- No new feature

Minor:

- Update VariantDataPackageVersion

COM-SOMEIP Release 6.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT6.0.0

New feature:

- No new feature

Minor:

- Fix several failing QTs
- SCA fixes
- Update package dependecies version to last major
- Fix generated documentation

COM-SOMEIP Release 5.0.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT5.0.3

New feature:

- No new feature

Minor:

- Update known limitations (reassambly of duplicated/overlapping TP segments)
- Update user doc (Multiple Network interfaces STUDIO example configuration)
- Update COM delegated requirements

COM-SOMEIP Release 5.0.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT5.0.2

New feature:

- No new feature

Minor:

- Update user doc (Multiple Network interfaces ARXML to JSON)
- Update COM delegated requirements

COM-SOMEIP Release 5.0.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT5.0.1

New feature:

- No new feature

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

New feature:

- No new feature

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

New feature:

- No new feature

Minor:

- Update variant data package to version 2.12.0

COM-SOMEIP Release 4.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT4.0.0

New feature:

- No new feature

Minor:

- Needed major version release because downstream major releases from dependency packages

COM-SOMEIP Release 3.2.4
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.2.4

New feature:

- No new feature

Minor:

- Upgrade to googletest-vrte version 1.12.2
- SCA fixes
- Added threadID and threadname to threads for dsomeip gateway
- Fix event and method data loss when running OfferService immediately after StopOfferService
- Change dependecies version (log-framework 3.0.1)

COM-SOMEIP Release 3.2.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.2.2

New feature:

- No new feature

Minor:

- SCA fixes
- New qualification tests and test fixes

COM-SOMEIP Release 3.2.1
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.2.1

New feature:

- No new feature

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

New feature:

- No new feature

Minor:

- SCA fixes
- New qualification tests

COM-SOMEIP Release 3.0.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT3.0.0

New feature:

- No new feature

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

New feature:

- No new feature

Minor:

- Switch to caret ranges for Conan dependencies.

COM-SOMEIP Release 1.2.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.2.0

New feature:

- No new feature

Minor:

- Support core-types/[~1.2.0]

COM-SOMEIP Release 1.1.0
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.1.0

New feature:

- No new feature

Minor:

- Support core-types/[~1.1.0]

COM-SOMEIP Release 1.0.3
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.0.3

New feature:

- No new feature

Defect fix:

- Revert requirement for core-types/[~1.1.0]

Minor:

- Support core-types/[~1.0.2]

COM-SOMEIP Release 1.0.2
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Release tag: https://dev.azure.com/bosch-denso-common/VRTE-Communication/_git/dsomeip?version=GT1.0.2

New feature:

- No new feature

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
