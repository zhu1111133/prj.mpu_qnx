..
    copyright (c) 2023 by DENSO CORPORATION. All rights reserved.

TC8
***


.. test_spec:: Service Discovery Offer Message
    :id: SOMEIPSRV_SETUP_01
    :status: accecpted
    :tests:

    Test Design
    -----------

        Setup Verification for SOME/IP and SOME/IP-SD TESTER expects Service Discovery Offer Message from DUT


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Entry Type is set to 0x01

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Entry Type is set to 0x01


    Test Result
    ---------------

        `SOMEIPSRV_SETUP_01`_


.. test_spec:: DUT Sends SOME/IP Response Message to SOME/IP Request Message
    :id: SOMEIPSRV_SETUP_02
    :status: accecpted
    :tests:

    Test Design
    -----------

        Setup Verification


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        4. DUT: Sends SOME/IP Response Message

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        4. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_SETUP_02`_


.. test_spec:: Client ID
    :id: SOMEIPSRV_FORMAT_01
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Client ID shall be set statically to 0x0000


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Client ID is set to 0x0000

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Client ID is set to 0x0000


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_01`_


.. test_spec:: Session ID
    :id: SOMEIPSRV_FORMAT_02
    :status: accecpted
    :tests:

    Test Design
    -----------

        After initialization of the Service Discovery Module, the Session ID for messages sent by the local ECU shall be 0x0001.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto (<SERVICE-ID-1-INITIAL-WAIT-TIME> + <CLIENT1-LISTEN-TIME>) second) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Session ID is set to 0x0001

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Session ID is set to 0x0001


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_02`_


.. test_spec:: Protocol Version
    :id: SOMEIPSRV_FORMAT_03
    :status: accecpted
    :tests:

    Test Design
    -----------

        The value for the Protocol Version field shall be statically set to 0x01


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Protocol Version is set to 0x01

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Protocol Version is set to 0x01


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_03`_


.. test_spec:: Interface Version
    :id: SOMEIPSRV_FORMAT_04
    :status: accecpted
    :tests:

    Test Design
    -----------

        The value for the Interface Version field shall be statically set to 0x01


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Interface Version is set to 0x01

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Interface Version is set to 0x01


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_04`_


.. test_spec:: Message Type
    :id: SOMEIPSRV_FORMAT_05
    :status: accecpted
    :tests:

    Test Design
    -----------

        The value for the Message Type field shall be statically set to 0x02


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        3. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_05`_


.. test_spec:: Return Code
    :id: SOMEIPSRV_FORMAT_06
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Return Code field shall be statically set to 0x00
        NOTE: This test case is for SD message


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Return Code is set to 0x00

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Return Code is set to 0x00


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_06`_


.. test_spec:: Reboot Flag
    :id: SOMEIPSRV_FORMAT_07
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Reboot Flag shall be set to '1' for all messages after reboot until the Session ID of the Request ID field wraps and thus starts with 0x0001 again. After that the Reboot Flag shall be set to '0'.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Reboot Flag bit is set to 1

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Reboot Flag bit is set to 1


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_07`_


.. test_spec:: Unicast Flag
    :id: SOMEIPSRV_FORMAT_08
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Unicast Flag of the Flag field shall be set to Unicast Flag and shall be set to '1', meaning: This ECU supports receiving Unicast messages.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Unicast Flag bit is set to 1

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Unicast Flag bit is set to 1


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_08`_


.. test_spec:: Undefined bits in the Flag field
    :id: SOMEIPSRV_FORMAT_09
    :status: accecpted
    :tests:

    Test Design
    -----------

        Undefined bits within the Flag field shall be statically set to '0'


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Six Flag bits other than Reboot and Unicast bits is set to 0

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Six Flag bits other than Reboot and Unicast bits is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_09`_


.. test_spec:: Reserved bits
    :id: SOMEIPSRV_FORMAT_10
    :status: accecpted
    :tests:

    Test Design
    -----------

        All bits of the Reserved field shall be statically set to 0 binary.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Reserved is set to 0x000000

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Reserved is set to 0x000000


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_10`_


.. test_spec:: Length of the Type 1 Entry
    :id: SOMEIPSRV_FORMAT_11
    :status: accecpted
    :tests:

    Test Design
    -----------

        The length of the Type 1 Entry shall be 16 bytes
        NOTE: Offer Service is unnder Entry Type 1


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Entry Type is set to 0x01
            - Entry Length is set to (NumberOfEntries*16)

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 4. TESTER: Verify that received SOME/IP Notification Message contains:

            - Entry Type is set to 0x01
            - Entry Length is set to (NumberOfEntries*16)


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_11`_


.. test_spec:: Index First Option Run of the Type 1 Entry
    :id: SOMEIPSRV_FORMAT_12
    :status: accecpted
    :tests:

    Test Design
    -----------

        The "Index First Option Run" field of the Type 1 Entry format layout shall carry the index of the first option of the first option run of this entry in the option array.
        NOTE: Offer Service is under Entry Type 1


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Index 1st Option in Entry Array is set to 0

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Index 1st Option in Entry Array is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_12`_


.. test_spec:: Number of Option 1 of the Type 1 Entry
    :id: SOMEIPSRV_FORMAT_13
    :status: accecpted
    :tests:

    Test Design
    -----------

        [SWS_SD_00168] The "Number of Option 1" of the Type 1 Entry format layout shall carry the number of options the first option run uses.
        NOTE: Offer Service is under Entry Type 1


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Num of Opt 1 in Entry Array is greater than or equal to 1

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Num of Opt 1 in Entry Array is greater than or equal to 1


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_13`_


.. test_spec:: Service ID field of the Type 1 Entry
    :id: SOMEIPSRV_FORMAT_14
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Service ID field of the Type 1 Entry format layout shall carry the Service ID of the service, statically configured using the parameter SdServerServiceID and SdClientServiceID, depending on being a server or client entry.
        NOTE: Offer Service is unnder Entry Type 1


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        4. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_14`_


.. test_spec:: Instance ID field of the Type 1 Entry
    :id: SOMEIPSRV_FORMAT_15
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Instance ID field of the Type 1 Entry format layout shall carry the Instance ID of the service, statically configured using the parameter SdServerServiceInstanceID and SdClientServiceInstanceID, depending on being a server or client entry.
        NOTE: Offer Service is unnder Entry Type 1


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Instance ID in Entry Array is set to <SERVICE-ID-1-INSTANCE-ID>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Instance ID in Entry Array is set to <SERVICE-ID-1-INSTANCE-ID>


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_15`_


.. test_spec:: Major Version field of the Type 1 Entry
    :id: SOMEIPSRV_FORMAT_16
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Major Version field of the Type 1 Entry format layout shall carry the SdServerServiceMajorVersion and SdClientServiceMajorVersion, depending on being a server or client entry.
        NOTE: Offer Service is unnder Entry Type 1


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Major Version in Entry Array is set to <SERVICE-ID-1-MAJ-VER>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Major Version in Entry Array is set to <SERVICE-ID-1-MAJ-VER>


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_16`_


.. test_spec:: TTL field of the Type 1 Entry
    :id: SOMEIPSRV_FORMAT_17
    :status: accecpted
    :tests:

    Test Design
    -----------

        The TTL field of the Type 1 Entry format layout defines the lifetime of the entry in seconds configured using the parameter SdServerTimerTTL and SdClientTimerTTL, except for Stop-Entries, which have a TTL of 0
        NOTE: Offer Service is unnder Entry Type 1


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to <SERVICE-ID-1-TTL>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to <SERVICE-ID-1-TTL>


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_17`_


.. test_spec:: Minor Version field of the Type 1 Entry
    :id: SOMEIPSRV_FORMAT_18
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Minor Version field of the Type 1 Entry format layout shall carry the SdServerServiceMinorVersion and SdClientServiceMinorVersion.
        NOTE: Offer Service is unnder Entry Type 1


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Minor Version in Entry Array is set to <SERVICE-ID-1-MINOR-VER>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Minor Version in Entry Array is set to <SERVICE-ID-1-MINOR-VER>


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_18`_


.. test_spec:: Type field of the Type 2 Entry
    :id: SOMEIPSRV_FORMAT_19
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Type field of the Type 2 Entry format layout shall carry one of the following values, depending of the purpose of the sent message: 0x06 to encode SubscribeEventgroup and StopSubscribeEventgroup 0x07 to encode SubscribeEventgroupAck and SubscribeEventgroupNack
        NOTE: SubscribeEventgroupAck is unnder Entry Type 2 Test case is to verify SubscribeEventgroupAck


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_19`_


.. test_spec:: Length of Type 2 Entries
    :id: SOMEIPSRV_FORMAT_20
    :status: accecpted
    :tests:

    Test Design
    -----------

        The length of Type 2 Entries shall be 16 bytes.
        NOTE: SubscribeEventgroupAck is unnder Entry Type 2


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:7

            - Entry Length is set to (NumberOfEntries*16)

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Entry Length is set to (NumberOfEntries*16)


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_20`_


.. test_spec:: Index First Option Run field of the Type 2 Entry
    :id: SOMEIPSRV_FORMAT_21
    :status: accecpted
    :tests:

    Test Design
    -----------

        The "Index First Option Run" field of the Type 2 Entry format layout shall carry the index of the first option of the first option run of this entry in the option array.
        NOTE: SubscribeEventgroupAck is under Entry Type 2


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Index 1st Option in Entry Array is set to 0

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Index 1st Option in Entry Array is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_21`_


.. test_spec:: Number of Option 1 of the Type 2 Entry
    :id: SOMEIPSRV_FORMAT_22
    :status: accecpted
    :tests:

    Test Design
    -----------

        The "Number of Option 1" of the Type 2 Entry format layout shall carry the number of options the first option run uses.
        NOTE: SubscribeEventgroupAck is under Entry Type 2


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Num of Opt 1 in Entry Array is greater than or equal to 1

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Num of Opt 1 in Entry Array is greater than or equal to 1


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_22`_


.. test_spec:: Service ID field of the Type 2 Entry
    :id: SOMEIPSRV_FORMAT_23
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Service ID field of the Type 2 Entry format layout shall carry the Service ID of the eventgroups service, statically configured using the parameter SdServerServiceID and SdClientServiceID, depending on being a server or client entry.
        NOTE: SubscribeEventgroupAck is under Entry Type 2


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_23`_


.. test_spec:: Instance ID field of the Type 2 Entry
    :id: SOMEIPSRV_FORMAT_24
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Instance ID field of the Type 2 Entry format layout shall carry the Instance ID of the eventgroups service statically configured using the parameter SdServerServiceInstanceID and SdClientServiceInstanceID, depending on being a server or client entry.
        NOTE: SubscribeEventgroupAck is unnder Entry Type 2


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Instance ID in Entry Array is set to <SERVICE-ID-1-INSTANCE-ID>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Instance ID in Entry Array is set to <SERVICE-ID-1-INSTANCE-ID>


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_24`_


.. test_spec:: Major Version field of the Type 2 Entry
    :id: SOMEIPSRV_FORMAT_25
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Major Version field of the Type 2 Entry format layout shall carry the SdServerServiceMajorVersion and SdClientServiceMajorVersion, depending on being a server or client entry.
        NOTE: SubscribeEventgroupAck is under Entry Type 2


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1> 
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Major Version in Entry Array is set to <SERVICE-ID-1-MAJ-VER>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Major Version in Entry Array is set to <SERVICE-ID-1-MAJ-VER>


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_25`_


.. test_spec:: TTL field of the Type 2 Entry Entry
    :id: SOMEIPSRV_FORMAT_26
    :status: accecpted
    :tests:

    Test Design
    -----------

        The TTL field of the Type 2 Entry Entry format layout defines the lifetime of the entry in seconds configured using the parameter SdServerTimerTTL and SdClientTimerTTL, except for Stop- or Nack-Entries, which use a TTL of 0.
        NOTE: SubscribeEventgroupAck is under Entry Type 2


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to <SERVICE-ID-1-TTL>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to <SERVICE-ID-1-TTL>


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_26`_


.. test_spec:: Reserved field, which follows the TTL field of the Type 2 Entry
    :id: SOMEIPSRV_FORMAT_27
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Reserved field, which follows the TTL field of the Type 2 Entry format layout, shall be statically set to 0x0000.
        NOTE: SubscribeEventgroupAck is under Entry Type 2


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Reserved in Entry Array is set to 0x0000

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Reserved in Entry Array is set to 0x0000


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_27`_


.. test_spec:: Eventgroup ID field of the Type 2 Entry
    :id: SOMEIPSRV_FORMAT_28
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Eventgroup ID field of the Type 2 Entry format layout shall carry the ID of an Eventgroup,
        configured using the parameter SdConsumedEventGroupID.
        NOTE: SubscribeEventgroupAck is under Entry Type 2


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_FORMAT_28`_


.. test_spec:: Length field of the IPv4 Endpoint Option
    :id: SOMEIPSRV_OPTIONS_01
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Length field of the IPv4 Endpoint Option shall be set to 0x0009


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 1

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Length of IPv4 EndPoint Option is set to 0x0009

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Length of IPv4 EndPoint Option is set to 0x0009


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_01`_


.. test_spec:: Type field of the IPv4 Endpoint Option
    :id: SOMEIPSRV_OPTIONS_02
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Type field of the IPv4 Endpoint Option shall be statically set to 0x04.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Type of Option Array is set to SOMEIP_OPTION_IPV4_ENDPOINT

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Type of Option Array is set to SOMEIP_OPTION_IPV4_ENDPOINT


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_02`_


.. test_spec:: Reserved field of the IPv4 Endpoint Option
    :id: SOMEIPSRV_OPTIONS_03
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Reserved field of the IPv4 Endpoint Option (followed by the IPv4-Address field) of the Configuration Option segment shall be statically set to 0x00.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 1

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - First Reserved Field in IPv4 EndPoint Option is set to 0x00

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - First Reserved Field in IPv4 EndPoint Option is set to 0x00


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_03`_


.. test_spec:: IPv4-Address field of the IPv4 Endpoint Option
    :id: SOMEIPSRV_OPTIONS_04
    :status: accecpted
    :tests:

    Test Design
    -----------

        The IPv4-Address field [32 bits] of the IPv4 Endpoint Option shall be set to the local IP address of the relevant Service or Eventgroup.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 1

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - IP Address in IPv4 EndPoint Option is set to <SERVER1-IP-ADDR>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - IP Address in IPv4 EndPoint Option is set to <SERVER1-IP-ADDR>


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_04`_


.. test_spec:: Reserved field of the IPv4 Endpoint Option
    :id: SOMEIPSRV_OPTIONS_05
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Reserved field of the IPv4 Endpoint Option shall statically be set to 0x00.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 1

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Second Reserved Field in IPv4 EndPoint Option is set to 0x00

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Second Reserved Field in IPv4 EndPoint Option is set to 0x00


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_05`_


.. test_spec:: Layer 4 Protocol field of the IPv4 Endpoint Option
    :id: SOMEIPSRV_OPTIONS_06
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Layer 4 Protocol field [8 bits] (L4-Proto) of the IPv4 Endpoint Option shall be set to one of the following values, depending on the port specified: 0x06: TCP 0x11: UDP
        NOTE: Checking For UDP.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 1

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Transport Protocol in IPv4 EndPoint Option is set to 0x11

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Transport Protocol in IPv4 EndPoint Option is set to 0x11


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_06`_


.. test_spec:: Port Number field of the IPv4 Endpoint Option
    :id: SOMEIPSRV_OPTIONS_07
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Port Number field [16 bits] of the IPv4 Endpoint Option shall carry the UDP or TCP port number for the service instance or Eventgroup.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 1

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Port Number in IPv4 EndPoint Option is set to <SERVICE-ID-1-UDP-PORT>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Port Number in IPv4 EndPoint Option is set to <SERVICE-ID-1-UDP-PORT>


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_07`_


.. test_spec:: Length field of the IPv4 Multicast Option
    :id: SOMEIPSRV_OPTIONS_08
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Length field [16 bits] of the IPv4 Multicast Option shall be set to 0x0009.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_MULTICAST

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Length of IPv4 Multicast Option is set to 0x0009

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Length of IPv4 Multicast Option is set to 0x0009


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_08`_


.. test_spec:: Type field of the IPv4 Multicast Option
    :id: SOMEIPSRV_OPTIONS_09
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Type field [8 bits] of the IPv4 Multicast Option shall be statically set to 0x14.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Type of Option Array is set to SOMEIP_OPTION_IPV4_MULTICAST

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Type of Option Array is set to SOMEIP_OPTION_IPV4_MULTICAST


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_09`_


.. test_spec:: Reserved field after IPv4 Address of the IPv4 Multicast Option
    :id: SOMEIPSRV_OPTIONS_10
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Reserved field [8 bits] of the IPv4 Multicast Option (followed by the IPv4-Address field) of the Configuration Option segment shall be statically set to 0x00.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_MULTICAST

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - First Reserved Field in IPv4 Multicast Option is set to 0x00

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - First Reserved Field in IPv4 Multicast Option is set to 0x00


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_10`_


.. test_spec:: IPv4-Address field of the IPv4 Multicast Option
    :id: SOMEIPSRV_OPTIONS_11
    :status: accecpted
    :tests:

    Test Design
    -----------

        The IPv4-Address field [32 bits] of the IPv4 Multicast Option shall be set to the Multicast IP address of the Eventgroup.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_MULTICAST

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - IP Address in IPv4 Multicast Option is set to <EVENT-GROUP-ID-1-SI-1-MulticastAddr>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - IP Address in IPv4 Multicast Option is set to <EVENT-GROUP-ID-1-SI-1-MulticastAddr>


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_11`_


.. test_spec:: Reserved field of the IPv4 Multicast Option
    :id: SOMEIPSRV_OPTIONS_12
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Reserved field [8 bits] of the IPv4 Multicast Option shall statically be set to 0x00.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_MULTICAST

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Second Reserved Field in IPv4 Multicast Option is set to 0x00

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

       | 4. DUT: Sends SOME/IP Notification Message
       | 7. DUT: Sends SOME/IP Notification Message
       | 8. TESTER: Verify that received SOME/IP Notification Message contains:

           - Second Reserved Field in IPv4 Multicast Option is set to 0x00


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_12`_


.. test_spec:: Layer 4 Protocol field of the IPv4 Multicast Option for UDP
    :id: SOMEIPSRV_OPTIONS_13
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Layer 4 Protocol field [8 bits] (L4-Proto) of the IPv4 Multicast Option shall be set to 0x11 (UDP).


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_MULTICAST

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Transport Protocol in IPv4 Multicast Option is set to 0x11

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

       | 4. DUT: Sends SOME/IP Notification Message
       | 7. DUT: Sends SOME/IP Notification Message
       | 8. TESTER: Verify that received SOME/IP Notification Message contains:

           - Transport Protocol in IPv4 Multicast Option is set to 0x11


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_13`_


.. test_spec:: Port Number field of the IPv4 Multicast Option
    :id: SOMEIPSRV_OPTIONS_14
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Port Number field [16 bits] of the IPv4 Multicast Option shall carry the port number for transporting Multicast Events of the Eventgroup.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_MULTICAST

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - Port Number in IPv4 Multicast Option is set to <SERVICE-ID-1-UDP-PORT>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

       | 4. DUT: Sends SOME/IP Notification Message
       | 7. DUT: Sends SOME/IP Notification Message
       | 8. TESTER: Verify that received SOME/IP Notification Message contains:

           - Port Number in IPv4 Multicast Option is set to <SERVICE-ID-1-UDP-PORT>


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_14`_


.. test_spec:: Layer 4 Protocol field of the IPv4 Endpoint Option for TCP
    :id: SOMEIPSRV_OPTIONS_15
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Layer 4 Protocol field [8 bits] (L4-Proto) of the IPv4 Endpoint Option shall be set to one of the following values, depending on the port specified: 0x06: TCP 0x11: UDP
        NOTE: Checking For TCP.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-2>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-2>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-2>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 1

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Transport Protocol in IPv4 EndPoint Option is set to 0x06

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-2>


    Expected Result
    ---------------

       | 4. DUT: Sends SOME/IP Notification Message
       | 5. TESTER: Verify that received SOME/IP Notification Message contains:

           - Transport Protocol in IPv4 EndPoint Option is set to 0x06


    Test Result
    ---------------

        `SOMEIPSRV_OPTIONS_15`_


.. test_spec:: Instance ID if all service instances shall be returned
    :id: SOMEIPSRV_SD_MESSAGE_01
    :status: accecpted
    :tests:

    Test Design
    -----------

        Instance ID shall be set to 0xFFFF, if all service instances shall be returned. It shall be set to the Instance ID of a specific service instance, if just a single service instance shall be returned.
        NOTE: Checking For Instance ID 0xFFFF.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 2

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - SOME/IP Find Service Entry Service Instance ID set to 0xFFFF
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Expected Offer Services' Service ID set to <SERVICE-ID-1>
            - Number Of Expected Offer Service Entries set to 2

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Number of expected Offer Service Entry is set to 2

        6. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 2 to <extractedInstID2>

        7. TESTER: Verify that received SOME/IP Notification Message contains:

            - Service Instance ID of Offer Service Entry 1 is not set to extractedInstID2

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Number of expected Offer Service Entry is set to 2

        | 7. TESTER: Verify that received SOME/IP Notification Message contains:

            - Service Instance ID of Offer Service Entry 1 is not set to extractedInstID2


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_01`_


.. test_spec:: Instance ID if a specific instance shall be returned
    :id: SOMEIPSRV_SD_MESSAGE_02
    :status: accecpted
    :tests:

    Test Design
    -----------

        Instance ID shall be set to 0xFFFF, if all service instances shall be returned. It shall be set to the Instance ID of a specific service instance, if just a single service instance shall be returned.
        NOTE: Checking For Specific Instance ID.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 2

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - SOME/IP Find Service Entry Service Instance ID set to 0xFFFF
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Expected Offer Services' Service ID set to <SERVICE-ID-1>
            - Number Of Expected Offer Service Entries set to 2

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Number of expected Offer Service Entry is set to 2

        6. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 2 to <extractedInstID2>

        7. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        8. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - SOME/IP Find Service Entry Service Instance ID set to extractedInstID1
            - Service ID in Entry Array set to <SERVICE-ID-1>

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        10. DUT: Sends SOME/IP Notification Message

        11. TESTER: Verify that received SOME/IP Notification Message contains:

            - Number of expected Offer Service Entry is set to 1

        12. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - SOME/IP Find Service Entry Service Instance ID set to extractedInstID2
            - Service ID in Entry Array set to <SERVICE-ID-1>

        13. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        14. DUT: Sends SOME/IP Notification Message

        15. TESTER: Verify that received SOME/IP Notification Message contains:

            - Number of expected Offer Service Entry is set to 1

        16. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Number of expected Offer Service Entry is set to 2

        | 10. DUT: Sends SOME/IP Notification Message
        | 11. TESTER: Verify that received SOME/IP Notification Message contains:

            - Number of expected Offer Service Entry is set to 1

        | 14. DUT: Sends SOME/IP Notification Message
        | 15. TESTER: Verify that received SOME/IP Notification Message contains:

            - Number of expected Offer Service Entry is set to 1


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_02`_


.. test_spec:: Major Version when any version shall be returned
    :id: SOMEIPSRV_SD_MESSAGE_03
    :status: accecpted
    :tests:

    Test Design
    -----------

        Major Version shall be set to 0xFF, that means that services with any version shall be returned. If set to value different than 0xFF, services with this specific major version shall be returned only.
        NOTE: Checking For Major Version 0xFF.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - SOME/IP Find Service Entry Service Major Version set to 0xFF
            - SOME/IP Find Service Entry TTL set to 0xFFFFFF
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Major Version in Entry Array is set to <SERVICE-ID-1-MAJ-VER>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Major Version in Entry Array is set to <SERVICE-ID-1-MAJ-VER>


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_03`_


.. test_spec:: Major Version when a specific version shall be returned
    :id: SOMEIPSRV_SD_MESSAGE_04
    :status: accecpted
    :tests:

    Test Design
    -----------

        Major Version shall be set to 0xFF, that means that services with any version shall be returned. If set to value different than 0xFF, services with this specific major version shall be returned only.
        NOTE: Checking For Specific Major Version.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - SOME/IP Find Service Entry Service Major Version set to <SERVICE-ID-1-MAJ-VER>
            - SOME/IP Find Service Entry TTL set to 0xFFFFFF
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Major Version in Entry Array is set to <SERVICE-ID-1-MAJ-VER>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Major Version in Entry Array is set to <SERVICE-ID-1-MAJ-VER>


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_04`_


.. test_spec:: Minor Version when any version shall be returned
    :id: SOMEIPSRV_SD_MESSAGE_05
    :status: accecpted
    :tests:

    Test Design
    -----------

        Minor Version shall be set to 0xFFFF FFFF, that means that services with any version shall be returned. If set to a value different to 0xFFFF FFFF, services with this specific minor version shall be returned only.
        NOTE: Checking For Minor Version 0xFFFFFFFF.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - SOME/IP Find Service Entry Service Minor Version set to 0xFFFFFFFF
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Minor Version in Entry Array is set to <SERVICE-ID-1-MINOR-VER>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Minor Version in Entry Array is set to <SERVICE-ID-1-MINOR-VER>


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_05`_


.. test_spec:: Minor Version when a specific version shall be returned
    :id: SOMEIPSRV_SD_MESSAGE_06
    :status: accecpted
    :tests:

    Test Design
    -----------

        Minor Version shall be set to 0xFFFF FFFF, that means that services with any version shall be returned. If set to a value different to 0xFFFF FFFF, services with this specific minor version shall be returned only.
        NOTE: Checking For Specific Minor Version.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - SOME/IP Find Service Entry Service Minor Version set to <SERVICE-ID-1-MINOR-VER>
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Minor Version in Entry Array is set to <SERVICE-ID-1-MINOR-VER>

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Minor Version in Entry Array is set to <SERVICE-ID-1-MINOR-VER>


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_06`_


.. test_spec:: TTL and the lifetime of a service instance
    :id: SOMEIPSRV_SD_MESSAGE_07
    :status: accecpted
    :tests:

    Test Design
    -----------

        TTL shall be set to the lifetime of the service instance. After this lifetime the service instance shall considered not been offered.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to <SERVICE-ID-1-TTL>

        6. TESTER: Wait till <SERVICE-ID-1-TTL> To Timeout offer service from DUT

        7. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        8. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        9. DUT: Does not send SOME/IP Response Message

        10. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to <SERVICE-ID-1-TTL>

        | 9. DUT: Does not send SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_07`_


.. test_spec:: Offer Service entries for IPv4
    :id: SOMEIPSRV_SD_MESSAGE_08
    :status: accecpted
    :tests:

    Test Design
    -----------

        Offer Service entries shall always reference at least an IPv4 or IPv6 Endpoint Option to signal how the service is reachable.
        NOTE: Test is for IPv4.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_08`_


.. test_spec:: Endpoint Options Port Numer
    :id: SOMEIPSRV_SD_MESSAGE_09
    :status: accecpted
    :tests:

    Test Design
    -----------

        The IP addresses and port numbers of the Endpoint Options shall also be used for transporting events and notification events, In the case of UDP this information is used for the source address and the source port of the events and notification events.
        NOTE: This test is for UDP port.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1

        6. TESTER: Extracts the content of SOMEIP IPv4 Endpoint Option Transport Port to <extractedport>

        7. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        8. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        10. DUT: Sends SOME/IP Notification Message

        11. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-1-EG-ID-1>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-1>
            - Service ID : <SERVICE-ID-1>

        12. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Message Expected UDP Src Port set to extractedport
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-1>

        13. DUT: Sends SOME/IP Notification Message

        14. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1

        | 10. DUT: Sends SOME/IP Notification Message
        | 13. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_09`_


.. test_spec:: Stop offer service and TTL field
    :id: SOMEIPSRV_SD_MESSAGE_10
    :status: accecpted
    :tests:

    Test Design
    -----------

        The stop offer service entry type shall be used to stop offering service instances. Stop Offer Service entries shall set the entry fields exactly like the Offer Service entry they are stopping, except: TTL shall be set to 0x000000.
        NOTE: Check For TTL.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_STOP_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        7. DUT: Sends SOME/IP Notification Message

        8. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to 0


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message
        | 8. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_10`_


.. test_spec:: Eventgroup entry type
    :id: SOMEIPSRV_SD_MESSAGE_11
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Subscribe Eventgroup entry type shall be used to subscribe to an eventgroup.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1

        6. TESTER: Extracts the content of SOMEIP IPv4 Endpoint Option Transport Port to <extractedport>

        7. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        8. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        10. DUT: Sends SOME/IP Notification Message

        11. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-1-EG-ID-1>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-1>
            - Service ID : <SERVICE-ID-1>

        12. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Message Expected UDP Dest Port set to extractedport
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-1>

        13. DUT: Sends SOME/IP Notification Message

        14. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1

        | 10. DUT: Sends SOME/IP Notification Message
        | 13. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_11`_


.. test_spec:: Stop Subscribe Eventgroup entry
    :id: SOMEIPSRV_SD_MESSAGE_12
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Stop Subscribe Eventgroup entry type shall be used to stop subscribing to eventgroups. Stop Subscribe Eventgroup entries shall set the entry fields exactly like the Subscribe Eventgroup entry they are stopping, except: TTL shall be set to 0x000000.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1

        6. TESTER: Extracts the content of SOMEIP IPv4 Endpoint Option Transport Port to <extractedport>

        7. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        8. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        10. DUT: Sends SOME/IP Notification Message

        11. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-1-EG-ID-1>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-1>
            - Service ID : <SERVICE-ID-1>

        12. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Message Expected UDP Dest Port set to extractedport
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-1>

        13. DUT: Sends SOME/IP Notification Message

        14. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_STOP_SUBSCRIBE
            - SOME/IP Subscribe Eventgroup Entry TTL set to 0
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1
            - Major Version in Subscribe EventGroup Entry set to <SERVICE-ID-1-MAJ-VER>

        15. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-1-EG-ID-1>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-1>
            - Service ID : <SERVICE-ID-1>

        16. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Message Expected UDP Dest Port set to extractedport
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-1>

        17. DUT: Does not send SOME/IP Notification Message

        18. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1

        | 10. DUT: Sends SOME/IP Notification Message
        | 13. DUT: Sends SOME/IP Notification Message
        | 17. DUT: Does not send SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_12`_


.. test_spec:: Subscribe Eventgroup Acknowledgment entry type
    :id: SOMEIPSRV_SD_MESSAGE_13
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Subscribe Eventgroup Acknowledgment entry type shall be used to indicate that Subscribe Eventgroup entry was accepted. Subscribe Eventgroup Acknowledgment entries shall set the entry fields in the following way: Type shall be set to 0x07 (SubscribeEventgroupAck). Service ID, Instance ID, Major Version, Eventgroup ID, TTL, and Reserved shall be the same value as in the Subcribe that is being answered.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - SOME/IP Subscribe Eventgroup Entry TTL set to 0xFFFFFF
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1
            - Major Version in Subscribe EventGroup Entry set to <SERVICE-ID-1-MAJ-VER>
            - Reserved Field in Subscribe EventGroup Ack Entry set to 0

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK

        8. DUT: Sends SOME/IP Notification Message

        9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry is set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry is set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry is set to <EVENT-GROUP-ID-1-SI-1>
            - TTL in Subscribe EventGroup Ack Entry is set to 0xFFFFFF
            - Reserved Field in Subscribe EventGroup Ack Entry is set to 0
            - Major Version in Subscribe EventGroup Ack Entry is set to <SERVICE-ID-1-MAJ-VER>

        10. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

       | 4. DUT: Sends SOME/IP Notification Message
       | 8. DUT: Sends SOME/IP Notification Message
       | 9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry is set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry is set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry is set to <EVENT-GROUP-ID-1-SI-1>
            - TTL in Subscribe EventGroup Ack Entry is set to 0xFFFFFF
            - Reserved Field in Subscribe EventGroup Ack Entry is set to 0
            - Major Version in Subscribe EventGroup Ack Entry is set to <SERVICE-ID-1-MAJ-VER>


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_13`_


.. test_spec:: Subscribe Eventgroup Negative Acknowledgment entry type
    :id: SOMEIPSRV_SD_MESSAGE_14
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Subscribe Eventgroup Negative Acknowledgment entry type shall be used to indicate that Subscribe Eventgroup entry was NOT accepted. Subscribe Eventgroup Negative Acknowledgment entries shall set the entry fields in the following way: Type shall be set to 0x07 (SubscribeEventgroupAck). Service ID, Instance ID, Major Version, Eventgroup ID and Reserved shall be the same value as in the subscribe that is being answered. The TTL shall be set to 0x000000.
        NOTE: Check For TTL Field and Type.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - SOME/IP Subscribe Eventgroup Entry TTL set to 0xFFFFFF
            - Service ID in Subscribe Eventgroup Entry set to <UNKNOWN-SERVICE-ID>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1
            - Major Version in Subscribe EventGroup Entry set to <SERVICE-ID-1-MAJ-VER>
            - Reserved Field in Subscribe EventGroup Ack Entry set to 0

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <UNKNOWN-SERVICE-ID>

        8. DUT: Sends SOME/IP Notification Message

        9. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Subscribe EventGroup Ack Entry is set to 0

        10. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 9. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Subscribe EventGroup Ack Entry is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_14`_


.. test_spec:: Subscribe Eventgroup Negative Acknowledgment entry type
    :id: SOMEIPSRV_SD_MESSAGE_15
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Subscribe Eventgroup Negative Acknowledgment entry type shall be used to indicate that Subscribe Eventgroup entry was NOT accepted. Subscribe Eventgroup Negative Acknowledgment entries shall set the entry fields in the following way: Type shall be set to 0x07 (SubscribeEventgroupAck). Service ID, Instance ID, Major Version, Eventgroup ID and Reserved shall be the same value as in the subscribe that is being answered. The TTL shall be set to 0x000000.
        NOTE: Checking for later Condition that Service ID, Instance ID, Major Version, Eventgroup ID and Reserved shall be the same value as in the subscribe .


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - SOME/IP Subscribe Eventgroup Entry TTL set to 0xFFFFFF
            - Service ID in Subscribe Eventgroup Entry set to <UNKNOWN-SERVICE-ID>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1
            - Major Version in Subscribe EventGroup Entry set to <SERVICE-ID-1-MAJ-VER>
            - Reserved Field in Subscribe EventGroup Ack Entry set to 0

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <UNKNOWN-SERVICE-ID>

        8. DUT: Sends SOME/IP Notification Message

        9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry is set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry is set to <EVENT-GROUP-ID-1-SI-1>
            - TTL in Subscribe EventGroup Ack Entry is set to 0
            - Reserved Field in Subscribe EventGroup Ack Entry is set to 0
            - Major Version in Subscribe EventGroup Ack Entry is set to <SERVICE-ID-1-MAJ-VER>

        10. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry is set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry is set to <EVENT-GROUP-ID-1-SI-1>
            - TTL in Subscribe EventGroup Ack Entry is set to 0
            - Reserved Field in Subscribe EventGroup Ack Entry is set to 0
            - Major Version in Subscribe EventGroup Ack Entry is set to <SERVICE-ID-1-MAJ-VER>


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_15`_


.. test_spec:: Subscribe Eventgroup Negative Acknowledgment entry type
    :id: SOMEIPSRV_SD_MESSAGE_16
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Subscribe Eventgroup Negative Acknowledgment entry type shall be used to indicate that Subscribe Eventgroup entry was NOT accepted. Subscribe Eventgroup Negative Acknowledgment entries shall set the entry fields in the following way: Type shall be set to 0x07 (SubscribeEventgroupAck). Service ID, Instance ID, Major Version, Eventgroup ID and Reserved shall be the same value as in the subscribe that is being answered. The TTL shall be set to 0x000000. Reasons for sending a Subscribe Eventgroup Negative Acknowledgment include: Combination of Service ID, Instance ID, Eventgroup ID, and Major Version is unknown.
        NOTE: Test For Unknown Service ID.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - SOME/IP Subscribe Eventgroup Entry TTL set to 0xFFFFFF
            - Service ID in Subscribe Eventgroup Entry set to <UNKNOWN-SERVICE-ID>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1
            - Major Version in Subscribe EventGroup Entry set to <SERVICE-ID-1-MAJ-VER>
            - Reserved Field in Subscribe EventGroup Ack Entry set to 0

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK

        8. DUT: Sends SOME/IP Notification Message

        9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry is set to <UNKNOWN-SERVICE-ID>
            - TTL in Subscribe EventGroup Ack Entry is set to 0

        10. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry is set to <UNKNOWN-SERVICE-ID>
            - TTL in Subscribe EventGroup Ack Entry is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_16`_


.. test_spec:: Subscribe Eventgroup Negative Acknowledgment entry type
    :id: SOMEIPSRV_SD_MESSAGE_17
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Subscribe Eventgroup Negative Acknowledgment entry type shall be used to indicate that Subscribe Eventgroup entry was NOT accepted. Subscribe Eventgroup Negative Acknowledgment entries shall set the entry fields in the following way: Type shall be set to 0x07 (SubscribeEventgroupAck). Service ID, Instance ID, Major Version, Eventgroup ID and Reserved shall be the same value as in the subscribe that is being answered. The TTL shall be set to 0x000000. Reasons for sending a Subscribe Eventgroup Negative Acknowledgment include: Combination of Service ID, Instance ID, Eventgroup ID, and Major Version is unknown.
        NOTE: Test For Unknown Instance ID.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - SOME/IP Subscribe Eventgroup Entry TTL set to 0xFFFFFF
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1+1
            - Major Version in Subscribe EventGroup Entry set to <SERVICE-ID-1-MAJ-VER>
            - Reserved Field in Subscribe EventGroup Ack Entry set to 0

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>

        8. DUT: Sends SOME/IP Notification Message

        9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry is set to extractedInstID1+1
            - TTL in Subscribe EventGroup Ack Entry is set to 0

        10. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry is set to extractedInstID1+1
            - TTL in Subscribe EventGroup Ack Entry is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_17`_


.. test_spec:: Subscribe Eventgroup Negative Acknowledgment entry type
    :id: SOMEIPSRV_SD_MESSAGE_18
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Subscribe Eventgroup Negative Acknowledgment entry type shall be used to indicate that Subscribe Eventgroup entry was NOT accepted. Subscribe Eventgroup Negative Acknowledgment entries shall set the entry fields in the following way: Type shall be set to 0x07 (SubscribeEventgroupAck). Service ID, Instance ID, Major Version, Eventgroup ID and Reserved shall be the same value as in the subscribe that is being answered. The TTL shall be set to 0x000000. Reasons for sending a Subscribe Eventgroup Negative Acknowledgment include: Combination of Service ID, Instance ID, Eventgroup ID, and Major Version is unknown.
        NOTE: Test For Unknown Major Version.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - SOME/IP Subscribe Eventgroup Entry TTL set to 0xFFFFFF
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1
            - Major Version in Subscribe EventGroup Entry set to <SERVICE-ID-1-MAJ-VER+1>
            - Reserved Field in Subscribe EventGroup Ack Entry set to 0

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>

        8. DUT: Sends SOME/IP Notification Message

        9. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Subscribe EventGroup Ack Entry is set to 0
            - Major Version in Subscribe EventGroup Ack Entry is set to <SERVICE-ID-1-MAJ-VER+1>

        10. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 9. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Subscribe EventGroup Ack Entry is set to 0
            - Major Version in Subscribe EventGroup Ack Entry is set to <SERVICE-ID-1-MAJ-VER+1>


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_18`_


.. test_spec:: Subscribe Eventgroup Negative Acknowledgment entry type
    :id: SOMEIPSRV_SD_MESSAGE_19
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Subscribe Eventgroup Negative Acknowledgment entry type shall be used to indicate that Subscribe Eventgroup entry was NOT accepted. Subscribe Eventgroup Negative Acknowledgment entries shall set the entry fields in the following way: Type shall be set to 0x07 (SubscribeEventgroupAck). Service ID, Instance ID, Major Version, Eventgroup ID and Reserved shall be the same value as in the subscribe that is being answered. The TTL shall be set to 0x000000. Reasons for sending a Subscribe Eventgroup Negative Acknowledgment include: Combination of Service ID, Instance ID, Eventgroup ID, and Major Version is unknown.
        NOTE: Test For Unknown Event Group ID.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - SOME/IP Subscribe Eventgroup Entry TTL set to 0xFFFFFF
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <UNKNOWN-EVENT-GROUP-ID>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1
            - Major Version in Subscribe EventGroup Entry set to <SERVICE-ID-1-MAJ-VER>
            - Reserved Field in Subscribe EventGroup Ack Entry set to 0

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>

        8. DUT: Sends SOME/IP Notification Message

        9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry is set to <UNKNOWN-EVENT-GROUP-ID>
            - TTL in Subscribe EventGroup Ack Entry is set to 0

        10. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 9. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry is set to <UNKNOWN-EVENT-GROUP-ID>
            - TTL in Subscribe EventGroup Ack Entry is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_SD_MESSAGE_19`_


.. test_spec:: After messages in the Repetition Phase the delay is doubled
    :id: SOMEIPSRV_SD_BEHAVIOR_01
    :status: accecpted
    :tests:

    Test Design
    -----------

        After sending the first message the Repetition Phase of this Service Instance/these Service Instances is entered. After each message sent in the Repetition Phase the delay is doubled.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: <CLIENT-1> Listens (upto <SERVICE-ID-1-REP-BASE-INTV*3+ParamToleranceTime> second) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        5. DUT: Sends 2 SOME/IP Notification Messages

        6. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is greater than (<SERVICE-ID-1-REP-BASE-INTV*2> - <ParamToleranceTimeMillisec>) micro second

        7. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is less than (<SERVICE-ID-1-REP-BASE-INTV*2> + <ParamToleranceTimeMillisec>) micro second

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 5. DUT: Sends 2 SOME/IP Notification Messages
        | 6. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is greater than (<SERVICE-ID-1-REP-BASE-INTV*2> - <ParamToleranceTimeMillisec>) micro second
        | 7. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is less than (<SERVICE-ID-1-REP-BASE-INTV*2> + <ParamToleranceTimeMillisec>) micro second


    Test Result
    ---------------

        `SOMEIPSRV_SD_BEHAVIOR_01`_


.. test_spec:: Main Phase Offer Messages and Publish Messages cyclically
    :id: SOMEIPSRV_SD_BEHAVIOR_02
    :status: accecpted
    :tests:

    Test Design
    -----------

        In the Main Phase Offer Messages and Publish Messages shall be sent cyclically if a CYCLIC_OFFER_DELAY is configured.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Wait till <SERVICE-ID-1-TOTAL-REP-INTV> For DUT to enter Main Phase

        5. TESTER: <CLIENT-1> Listens (upto <SERVICE-ID-1-CYCLE-INTV*2+ParamToleranceTime> second) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        6. DUT: Sends 2 SOME/IP Notification Messages

        7. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is greater than (<SERVICE-ID-1-CYCLE-INTV> - <ParamToleranceTime>) second

        8. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is less than (<SERVICE-ID-1-CYCLE-INTV> + <ParamToleranceTime>) second

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 6. DUT: Sends 2 SOME/IP Notification Messages
        | 7. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is greater than (<SERVICE-ID-1-CYCLE-INTV> - <ParamToleranceTime>) second
        | 8. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is less than (<SERVICE-ID-1-CYCLE-INTV> + <ParamToleranceTime>) second


    Test Result
    ---------------

        `SOMEIPSRV_SD_BEHAVIOR_02`_


.. test_spec:: Response if the last offer was more than half of cyclic offer delay
    :id: SOMEIPSRV_SD_BEHAVIOR_03
    :status: accecpted
    :tests:

    Test Design
    -----------

        Find messages received with the Unicast Flag set to 1, shall be answered with a multicast RESPONSE if the last offer was sent 1/2 CYCLIC_OFFER_DELAY or longer ago.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Wait till <SERVICE-ID-1-TOTAL-REP-INTV> For DUT to enter Main Phase

        5. TESTER: <CLIENT-1> Listens (upto <SERVICE-ID-1-CYCLE-INTV> second) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        6. DUT: Sends SOME/IP Notification Message

        7. TESTER: Wait till (<SERVICE-ID-1-CYCLE-INTV>/2) For DUT to consume 1/2 Cyclic_Offer_Delay

        8. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Message Expected IP Dst Address set to <SOME_IP_MULTICAST_IP_ADDR>

        10. DUT: Sends SOME/IP Notification Message

        11. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 6. DUT: Sends SOME/IP Notification Message
        | 10. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_SD_BEHAVIOR_03`_


.. test_spec:: Response for Find messages with Unicast Flag set to 0
    :id: SOMEIPSRV_SD_BEHAVIOR_04
    :status: accecpted
    :tests:

    Test Design
    -----------

        Find messages received with Unicast Flag set to 0 (multicast), shall be answered with a multicast response.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. DUT: Sends SOME/IP Notification Message

        4. TESTER: Wait till <SERVICE-ID-1-TOTAL-REP-INTV> For DUT to enter Main Phase

        5. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Unicast Flag in Notification Message set to 0
            - Service ID in Entry Array set to <SERVICE-ID-1>

        6. TESTER: <CLIENT-1> Listens (upto <SERVICE-ID-1-CYCLE-INTV> second) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - SOME/IP Message Expected IP Dst Address set to <SOME_IP_MULTICAST_IP_ADDR>

        7. DUT: Sends SOME/IP Notification Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 3. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_SD_BEHAVIOR_04`_


.. test_spec:: Stop offering Service Instances
    :id: SOMEIPSRV_SD_BEHAVIOR_05
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Stop Offer Service entry type shall be used to stop offering Service Instances.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        8. DUT: Sends SOME/IP Notification Message

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>

        10. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        11. DUT: Sends SOME/IP Notification Message

        12. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to 0

        13. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        14. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        15. DUT: Does not send SOME/IP Notification Message

        16. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 11. DUT: Sends SOME/IP Notification Message
        | 12. TESTER: Verify that received SOME/IP Notification Message contains:

            - TTL in Entry Array is set to 0

        | 15. DUT: Does not send SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_SD_BEHAVIOR_05`_


.. test_spec:: Stop subscribing to an Eventgroup
    :id: SOMEIPSRV_SD_BEHAVIOR_06
    :status: accecpted
    :tests:

    Test Design
    -----------

        To stop subscribing to an Eventgroup, the StopSubscribeEventgroup entry shall be used.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        8. DUT: Sends SOME/IP Notification Message

        9. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-1-EG-ID-1>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-1>
            - Service ID : <SERVICE-ID-1>

        10. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-1>

        11. DUT: Sends SOME/IP Notification Message

        12. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_STOP_SUBSCRIBE
            - SOME/IP Subscribe Eventgroup Entry TTL set to 0x000000
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1-INSTANCE-ID>

        13. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-1>

        14. DUT: Does not send SOME/IP Notification Message

        15. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 11. DUT: Sends SOME/IP Notification Message
        | 14. DUT: Does not send SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_SD_BEHAVIOR_06`_


.. test_spec:: Define service using the Service ID
    :id: SOMEIPSRV_BASIC_01
    :status: accecpted
    :tests:

    Test Design
    -----------

        A service shall be identified using the Service-ID.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_BASIC_01`_


.. test_spec:: Reserved values for Service Instance IDs
    :id: SOMEIPSRV_BASIC_02
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Service-Instance-IDs of 0x0000 and 0xFFFF shall not be used for a service, since 0x0000 is reserved and 0xFFFF is used to describe all service instances.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - SOME/IP Find Service Entry Service Instance ID set to 0xFFFF
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Service Instance ID of Offer Service Entry 1 is not set to 0
            - Service Instance ID of Offer Service Entry 1 is not set to 0xFFFF

        6. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - Service Instance ID of Offer Service Entry 1 is not set to 0
            - Service Instance ID of Offer Service Entry 1 is not set to 0xFFFF


    Test Result
    ---------------

        `SOMEIPSRV_BASIC_02`_


.. test_spec:: Method ID of a notification has highest bit set to 1
    :id: SOMEIPSRV_BASIC_03
    :status: accecpted
    :tests:

    Test Design
    -----------

        Methods shall use Method-IDs with the highest bit set to 0, while the Method-IDs highest bit shall be set to 1 for events and notifications of fields.
        NOTE: Checking for notification.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1

        6. TESTER: Extracts the content of SOMEIP IPv4 Endpoint Option Transport Port to <extractedport>

        7. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        8. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        10. DUT: Sends SOME/IP Notification Message

        11. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-1-EG-ID-1>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-1>
            - Service ID : <SERVICE-ID-1>

        12. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Message Expected UDP Dest Port set to extractedport
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-1>

        13. DUT: Sends SOME/IP Notification Message

        14. TESTER: Verify that received SOME/IP Notification Message contains:

            - 0-Bit field of Method/EventID in SOME/IP Packet Header is set to 1

        15. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 5. TESTER: Verify that received SOME/IP Notification Message contains:

            - SOMEIP Expected Number Of IPv4 Endpoint Option is greater than or equal to 1

        | 10. DUT: Sends SOME/IP Notification Message
        | 13. DUT: Sends SOME/IP Notification Message
        | 14. TESTER: Verify that received SOME/IP Notification Message contains:

            - 0-Bit field of Method/EventID in SOME/IP Packet Header is set to 1


    Test Result
    ---------------

        `SOMEIPSRV_BASIC_03`_


.. test_spec:: IP addresses and port number of the Reponse message
    :id: SOMEIPSRV_ONWIRE_01
    :status: accecpted
    :tests:

    Test Design
    -----------

        For the response and error message the IP addresses and port number of the transport protocol shall match the request message.
        NOTE: Checking for Response message.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Message Expected IP Src Address set to <SERVER1-IP-ADDR>
            - SOME/IP Message Expected IP Dst Address set to <CLIENT1-IP-ADDR>
            - SOME/IP Message Expected UDP Src Port set to <SERVICE-ID-1-UDP-PORT>
            - SOME/IP Message Expected UDP Dest Port set to <CLIENT1-UDP-PORT>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_01`_


.. test_spec:: MSB of Method ID in Response Message.
    :id: SOMEIPSRV_ONWIRE_02
    :status: accecpted
    :tests:

    Test Design
    -----------

        With 16 Bit Service-ID and a 16 Bit Method-ID starting with a 0-Bit, this allows for up to 65536 services with up to  32768 methods each.
        NOTE: Checking for 0 bit in MSB of Method ID in Response Message.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. TESTER: Verify that received SOME/IP Response Message contains:

            - 0-Bit field of Method/EventID in SOME/IP Packet Header is set to 0

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message
        | 8. TESTER: Verify that received SOME/IP Response Message contains:

            - 0-Bit field of Method/EventID in SOME/IP Packet Header is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_02`_


.. test_spec:: Copy Request ID from the request to the response message.
    :id: SOMEIPSRV_ONWIRE_03
    :status: accecpted
    :tests:

    Test Design
    -----------

        When generating a response message, the server has to copy the Request ID from the request to the response message.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. TESTER: Verify that received SOME/IP Response Message contains:

            - SOME/IP Packet Expected Header Request ID is set to <CLIENT1-CURR-REQUEST-ID>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message
        | 8. TESTER: Verify that received SOME/IP Response Message contains:

            - SOME/IP Packet Expected Header Request ID is set to <CLIENT1-CURR-REQUEST-ID>


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_03`_


.. test_spec:: Request IDs may be reused if response arrived
    :id: SOMEIPSRV_ONWIRE_04
    :status: accecpted
    :tests:

    Test Design
    -----------

        Request IDs might be reused as soon as the response arrived or is not expected to arrive anymore (timeout).
        NOTE: Testing first condition where response arrived.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        10. DUT: Sends SOME/IP Response Message

        11. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message
        | 10. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_04`_


.. test_spec:: Protocol Version
    :id: SOMEIPSRV_ONWIRE_05
    :status: accecpted
    :tests:

    Test Design
    -----------

        Protocol Version is an 8 Bit field containing the SOME/IP protocol version, which currently shall be set to 0x01.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Protocol Version set to 0x01
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Protocol Version set to 0xFF
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_WRONG_PROTOCOL_VERSION

        7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message

        8. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Protocol Version set to 0x01
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Protocol Version set to 0x01
            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        10. DUT: Sends SOME/IP Response Message

        11. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message
        | 10. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_05`_


.. test_spec:: Interface Version
    :id: SOMEIPSRV_ONWIRE_06
    :status: accecpted
    :tests:

    Test Design
    -----------

        Interface Version is an 8 Bit field that contains the Major Version of the Service Interface.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. TESTER: Verify that received SOME/IP Response Message contains:

            - Interface Version is set to <SERVICE-ID-1-INTF-VER-MAJ>

        9. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <UNKNOWN-INTF-VER-MAJ-SI-1>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        10. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Interface Version set to <UNKNOWN-INTF-VER-MAJ-SI-1>
            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_WRONG_INTERFACE_VERSION

        11. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message

        12. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message
        | 8. TESTER: Verify that received SOME/IP Response Message contains:

            - Interface Version is set to <SERVICE-ID-1-INTF-VER-MAJ>

        | 11. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_06`_


.. test_spec:: Message Type and Response after a Request
    :id: SOMEIPSRV_ONWIRE_07
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Message Type field is used to differentiate different types of messages and shall contain the following values. 0x00 REQUEST A request expecting a response (even void). 0x80 RESPONSE The response message.
        NOTE: Testing Response message after sending a request.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_07`_


.. test_spec:: Message Type and Request no Return
    :id: SOMEIPSRV_ONWIRE_08
    :status: accecpted
    :tests:


    Test Design
    -----------

        The Message Type field is used to differentiate different types of messages and shall contain the following values. 0x01 REQUEST_NO_RETURN A fire&forget request.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOMEIP_MSG_TYPE_REQUEST_NO_RETURN Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Does not send SOME/IP Response Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Does not send SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_08`_


.. test_spec:: Message Type and Request ACK
    :id: SOMEIPSRV_ONWIRE_09
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Message Type field is used to differentiate different types of messages and shall contain the following values. 0x40 REQUEST_ACK Acknowledgment for REQUEST (optional).


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOMEIP_MSG_TYPE_REQUEST_ACK Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOMEIP_MSG_TYPE_REQUEST_ACK Message


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_09`_


.. test_spec:: Message Type and Unkown Service ID
    :id: SOMEIPSRV_ONWIRE_10
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Message Type field is used to differentiate different types of messages and shall contain the following values. 0x81 ERROR The response containing an error.
        NOTE: Checking for error UNKNOWN Service ID.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <UNKNOWN-SERVICE-ID>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <UNKNOWN-SERVICE-ID>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_UNKNOWN_SERVICE

        10. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message

        11. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message
        | 10. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_10`_


.. test_spec:: Return code for normal request response
    :id: SOMEIPSRV_ONWIRE_11
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Return Code is used to signal whether a request was successfully been processed.
        NOTE: Checking for Normal Request Response Communication i.e. Error Code E_OK.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>

        7. DUT: Sends SOME/IP Response Message

        8. TESTER: Verify that received SOME/IP Response Message contains:

            - Return Code is set to SOMEIP_RET_CODE_E_OK

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message
        | 8. TESTER: Verify that received SOME/IP Response Message contains:

            - Return Code is set to SOMEIP_RET_CODE_E_OK


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_11`_


.. test_spec:: Return code for an Unknown Method ID error
    :id: SOMEIPSRV_ONWIRE_12
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Return Code is used to signal whether a request was successfully been processed.
        NOTE: Checking for Error in case of Unknown Method ID in Request Response Communication i.e. Error Code E_UNKNOWN_METHOD.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <UNKNOWN-METHOD-ID-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <UNKNOWN-METHOD-ID-SI-1>

        7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message

        8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - Return Code is set to SOMEIP_RET_CODE_E_UNKNOWN_METHOD

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message
        | 8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - Return Code is set to SOMEIP_RET_CODE_E_UNKNOWN_METHOD


    Test Result
    ---------------

        `SOMEIPSRV_ONWIRE_12`_


.. test_spec:: Use a single TCP connection for all Methods
    :id: SOMEIPSRV_RPC_01
    :status: accecpted
    :tests:

    Test Design
    -----------

        The client and server shall use a single TCP connection for all methods, events, and notifications of a service instance.
        NOTE: This test is for methods.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-2>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-2>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-2>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-2>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-2>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-2>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-2>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-2>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_01`_


.. test_spec:: Use a single TCP connection for all Notifications
    :id: SOMEIPSRV_RPC_02
    :status: accecpted
    :tests:

    Test Design
    -----------

        The client and server shall use a single TCP connection for all methods, events, and notifications of a service instance.
        NOTE: This test is for Notifications.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-2>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-2>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-2>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. 

        7. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-2>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-2>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        8.TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-2>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-2>

        9. DUT: Sends SOME/IP Notification Message

        10. 

        11. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-1-EG-ID-2>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-2>
            - Service ID : <SERVICE-ID-2>

        12. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-2>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-2>

        13. DUT: Sends SOME/IP Notification Message

        14. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-2>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 9. DUT: Sends SOME/IP Notification Message
        | 13. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_02`_


.. test_spec:: Getter of a field method
    :id: SOMEIPSRV_RPC_03
    :status: accecpted
    :tests:

    Test Design
    -----------

        The getter of a field shall be a request/response call that has an empty payload in the request message and the value of the field in the payload of the response message.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-GET-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-GET-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. TESTER: Extracts the content of SOME/IP Packet Length to <extractedPktLen>

        9. TESTER: Verify that received SOME/IP Response Message contains:

            - SOME/IP Expected Response Message Payload is set to <METHOD-ID-GET-SI-1-RESP-PAYLOAD-SERIALIZED>

        10. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message
        | 9. TESTER: Verify that received SOME/IP Response Message contains:

            - SOME/IP Expected Response Message Payload is set to <METHOD-ID-GET-SI-1-RESP-PAYLOAD-SERIALIZED>


    Test Result
    ---------------

        `SOMEIPSRV_RPC_03`_


.. test_spec:: Fire & forget requests
    :id: SOMEIPSRV_RPC_04
    :status: accecpted
    :tests:

    Test Design
    -----------

        Requests without response message are called fire&forget. The implementation is basically the same as for Request/Response with the following differences: There is no response message. The message type is set to REQUEST_NO_RETURN (i.e. 0x01).


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOMEIP_MSG_TYPE_REQUEST_NO_RETURN Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Does not send SOME/IP Response Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Does not send SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_04`_


.. test_spec:: Fire & forget requests shall return no error
    :id: SOMEIPSRV_RPC_05
    :status: accecpted
    :tests:

    Test Design
    -----------

        Fire & Forget messages shall not return an error. The system shall not return an error message for fire&forget methods.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOMEIP_MSG_TYPE_REQUEST_NO_RETURN Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <UNKNOWN-METHOD-ID-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <UNKNOWN-METHOD-ID-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_UNKNOWN_METHOD

        7. DUT: Does not send SOMEIP_MSG_TYPE_ERROR Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Does not send SOMEIP_MSG_TYPE_ERROR Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_05`_


.. test_spec:: Error handling the the bits of the return code
    :id: SOMEIPSRV_RPC_06
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Error Handling is based on an 8 Bit Std_returnType . The two most significant bits are reserved and shall be set to 0.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <UNKNOWN-METHOD-ID-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <UNKNOWN-METHOD-ID-SI-1>

        7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message

        8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - Most Significant 2 bits in Return Code is set to 0

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message
        | 8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - Most Significant 2 bits in Return Code is set to 0


    Test Result
    ---------------

        `SOMEIPSRV_RPC_06`_


.. test_spec:: Ignore the two most significant bits from return code
    :id: SOMEIPSRV_RPC_07
    :status: accecpted
    :tests:

    Test Design
    -----------

        The receiver of a return code shall ignore the values of the two most significant bits.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Packet Header Return Code set to 0xC0
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_07`_


.. test_spec:: Do not reply to messages already carrying an error
    :id: SOMEIPSRV_RPC_08
    :status: accecpted
    :tests:

    Test Design
    -----------

        Implementations shall not answer with errors to SOME/IP message already carrying an error (i.e. return code 0x01 - 0x1f).


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Packet Header Return Code set to 0x01
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>

        7. DUT: Does not send SOMEIP_MSG_TYPE_ERROR Message

        8. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Packet Header Return Code set to 0x1f
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>

        10. DUT: Does not send SOMEIP_MSG_TYPE_ERROR Message

        11. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Does not send SOMEIP_MSG_TYPE_ERROR Message
        | 10. DUT: Does not send SOMEIP_MSG_TYPE_ERROR Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_08`_


.. test_spec:: No payload in Error message
    :id: SOMEIPSRV_RPC_09
    :status: accecpted
    :tests:

    Test Design
    -----------

        For request/response methods the error message shall copy over the fields of the SOME/IP header (i.e. Message ID, Request ID, and Interface Version) but not the payload. In addition Message Type and Return Code have to be set to the appropriate values.
        NOTE: Checking for No Payload in Error message.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <UNKNOWN-METHOD-ID-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <UNKNOWN-METHOD-ID-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_UNKNOWN_METHOD

        7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message

        8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - SOME/IP Packet Header Length is set to 8

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message
        | 8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - SOME/IP Packet Header Length is set to 8


    Test Result
    ---------------

        `SOMEIPSRV_RPC_09`_


.. test_spec:: Do not return an error if Message Type is incorrect
    :id: SOMEIPSRV_RPC_10
    :status: accecpted
    :tests:

    Test Design
    -----------

        The system shall not return an error message for events/notifications and fire&forget methods if the Message Type is set incorrectly to Request or Response.
        NOTE: Checking for Fire and Forget Method.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-FIRE-FORGET-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-FIRE-FORGET-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_NOT_OK

        7. DUT: Does not send SOMEIP_MSG_TYPE_ERROR Message

        8. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Does not send SOMEIP_MSG_TYPE_ERROR Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_10`_


.. test_spec:: Setter of a field and payload
    :id: SOMEIPSRV_RPC_11
    :status: accecpted
    :tests:

    Test Design
    -----------

        The setter of a field shall be a request/response call that has the desired valued of the field in the payload of the request message and the value that was set to field in the payload of the response message.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-2-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-2-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        7. DUT: Sends SOME/IP Response Message

        8. TESTER: Verify that received SOME/IP Response Message contains:

            - SOME/IP Packet Header Length is greater than 8
            - SOME/IP Expected Response Message Payload is set to <METHOD-ID-2-SI-1-RESP-SERIALIZED>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOME/IP Response Message
        | 8. TESTER: Verify that received SOME/IP Response Message contains:

            - SOME/IP Packet Header Length is greater than 8
            - SOME/IP Expected Response Message Payload is set to <METHOD-ID-2-SI-1-RESP-SERIALIZED>


    Test Result
    ---------------

        `SOMEIPSRV_RPC_11`_


.. test_spec:: Notifier and event message on field change
    :id: SOMEIPSRV_RPC_12
    :status: accecpted
    :tests:

    Test Design
    -----------

        The notifier shall send an event message that transports the value of a field on change and follows the rules for events.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        8. DUT: Sends SOME/IP Notification Message

        9. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-1-EG-ID-1>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-1>
            - Service ID : <SERVICE-ID-1>

        10. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-1>

        11. DUT: Sends SOME/IP Notification Message

        12. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 11. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_12`_


.. test_spec:: Different services can share the same port
    :id: SOMEIPSRV_RPC_13
    :status: accecpted
    :tests:

    Test Design
    -----------

        While different Services shall be able to share the same port number of the transport layer protocol used, multiple Service-Instances of the same service on one single ECU shall listen on different ports per Service-Instance.
        NOTE: Checking For case - Different Services same port.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-2>
            - Number Of Instances : 1

        3. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - Service ID in Entry Array set to <SERVICE-ID-2>

        4. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>
            - Service ID in Entry Array set to <SERVICE-ID-2>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 1

        5. DUT: Sends SOME/IP Notification Message

        6. TESTER: Extracts the content of SOMEIP IPv4 Endpoint Option Transport Port to <extractedTransPort>

        7. TESTER: Set Destination Port Of client1 to extractedTransPort

        8. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        9. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        10. DUT: Sends SOME/IP Response Message

        11. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-2-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-2>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-2>

        12. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-2>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-2>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        13. DUT: Sends SOME/IP Response Message

        14. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>

        15. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-2>


    Expected Result
    ---------------

        | 5.DUT: Sends SOME/IP Notification Message
        | 10.DUT: Sends SOME/IP Response Message
        | 13.DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_13`_


.. test_spec:: Different instances of the same service must use different ports
    :id: SOMEIPSRV_RPC_14
    :status: accecpted
    :tests:

    Test Design
    -----------

        While different Services shall be able to share the same port number of the transport layer protocol used, multiple Service-Instances of the same service on one single ECU shall listen on different ports per Service-Instance.
        NOTE: Checking For case - Different instances of same Service different port.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 2

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Expected Offer Services' Service ID set to <SERVICE-ID-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 2
            - Number Of Expected Offer Service Entries set to 2

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 2 to <extractedInstID2>

        6. TESTER: Verify that received SOME/IP Notification Message contains:

            - Service Instance ID of Offer Service Entry 1 is not set to extractedInstID2.

        7. TESTER: Extracts the content of SOMEIP IPv4 Endpoint Option Number 1 Transport Port to <extractedTransPort1>

        8. TESTER: Extracts the content of SOMEIP IPv4 Endpoint Option Number 2 Transport Port to <extractedTransPort2>

        9. TESTER: Set Destination Port Of client1 to extractedTransPort1

        10.TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        11. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        12. DUT: Sends SOME/IP Response Message

        13. TESTER: Set Destination Port Of client1 to extractedTransPort2.

        14. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-2-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        15. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        16. DUT: Sends SOME/IP Response Message

        17. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 6. TESTER: Verify that received SOME/IP Notification Message contains:

            - Service Instance ID of Offer Service Entry 1 is not set to extractedInstID2

        | 12. DUT: Sends SOME/IP Response Message
        | 16. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_14`_


.. test_spec:: Update on change value
    :id: SOMEIPSRV_RPC_15
    :status: accecpted
    :tests:

    Test Design
    -----------

        Update on change - send an update as soon as a "value" changes (e.g. door open)


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        8. DUT: Sends SOME/IP Notification Message

        9. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-1-EG-ID-1>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-1>
            - Service ID : <SERVICE-ID-1>

        10. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-1-EG-ID-1>

        11. DUT: Sends SOME/IP Notification Message

        12. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 11. DUT: Sends SOME/IP Notification Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_15`_


.. test_spec:: Cyclic update of a value
    :id: SOMEIPSRV_RPC_16
    :status: accecpted
    :tests:

    Test Design
    -----------

        Cyclic update - send an updated value in a fixed interval (e.g. every 300 ms)


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 1 to <extractedInstID1>

        6. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE
            - Service ID in Subscribe Eventgroup Entry set to <SERVICE-ID-1>
            - EventGroup ID in Subscribe Eventgroup Entry set to <EVENT-GROUP-ID-1-SI-1>
            - Service Instance ID in Subscribe Eventgroup Entry set to extractedInstID1

        7. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_SUBSCRIBE_ACK
            - SOME/IP Expected Service ID in Subscribe EventGroup Ack Entry set to <SERVICE-ID-1>
            - SOME/IP Expected Service Instance ID in Subscribe EventGroup Ack Entry set to extractedInstID1
            - SOME/IP Expected EventGroup ID in Subscribe EventGroup Ack Entry set to <EVENT-GROUP-ID-1-SI-1>

        8. DUT: Sends SOME/IP Notification Message

        9. DUT CONFIGURE: Trigger Event on <DIface-0> with the following informations

            - Event ID : <EVENT-ID-2-EG-ID-1>
            - Event Group ID : <EVENT-GROUP-ID-1-SI-1>
            - Service ID : <SERVICE-ID-1>

        10. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK
            - SOME/IP Expected Event ID in SOME/IP Header set to <EVENT-ID-2-EG-ID-1>

        11. DUT: Sends 2 SOME/IP Notification Messages

        12. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is greater than (<EVENT-ID-2-EG-ID-1-CYCLIC-TIME> - <ParamToleranceTimeMillisec>) micro second

        13. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 8. DUT: Sends SOME/IP Notification Message
        | 11. DUT: Sends 2 SOME/IP Notification Messages
        | 12. TESTER: Verify that the time interval between reception of 1st SOME/IP Notification Message and 2nd SOME/IP Notification Message is greater than (<EVENT-ID-2-EG-ID-1-CYCLIC-TIME> - <ParamToleranceTimeMillisec>) micro second


    Test Result
    ---------------

        `SOMEIPSRV_RPC_16`_


.. test_spec:: Multiple instances use multiple TCP connections
    :id: SOMEIPSRV_RPC_17
    :status: accecpted
    :tests:

    Test Design
    -----------

        When having more than one instance of a service a TCP connection per services instance is needed.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 2.

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Expected Offer Services' Service ID set to <SERVICE-ID-1>
            - SOMEIP Expected Type of Option set to SOMEIP_OPTION_IPV4_ENDPOINT
            - SOMEIP Expected Number Of IPv4 Endpoint Option set to 2
            - Number Of Expected Offer Service Entries set to 2

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: Extracts the content of Service Instance ID of Offer Service Entry 2 to <extractedInstID2>

        6. TESTER: Verify that received SOME/IP Notification Message contains:

            - Service Instance ID of Offer Service Entry 1 is not set to extractedInstID2.

        7. TESTER: Extracts the content of SOMEIP IPv4 Endpoint Option Number 1 Transport Port to <extractedTransPort1>

        8. TESTER: Extracts the content of SOMEIP IPv4 Endpoint Option Number 2 Transport Port to <extractedTransPort2>

        9. TESTER: Set Destination Port Of client1 to extractedTransPort1

        10. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        11. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        12. DUT: Sends SOME/IP Response Message

        13. TESTER: Set Destination Port Of client1 to extractedTransPort2.

        14. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <METHOD-ID-1-SI-1>

        15. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <METHOD-ID-1-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_OK

        16. DUT: Sends SOME/IP Response Message

        17. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 6. TESTER: Verify that received SOME/IP Notification Message contains:

            - Service Instance ID of Offer Service Entry 1 is not set to extractedInstID2.

        | 12. DUT: Sends SOME/IP Response Message
        | 16. DUT: Sends SOME/IP Response Message


    Test Result
    ---------------

        `SOMEIPSRV_RPC_17`_


.. test_spec:: In Response copy Message ID
    :id: SOMEIPSRV_RPC_18
    :status: accecpted
    :tests:

    Test Design
    -----------

        For request/response methods the error message shall copy over the fields of the SOME/IP header (i.e. Message ID, Request ID, and Interface Version) but not the payload. In addition Message Type and Return Code have to be set to the appropriate values.
        NOTE: Checking For Message ID.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <UNKNOWN-METHOD-ID-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_UNKNOWN_METHOD

        7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message

        8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - SOME/IP Expected Service ID is set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID is set to <UNKNOWN-METHOD-ID-SI-1>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message
        | 8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - SOME/IP Expected Service ID is set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID is set to <UNKNOWN-METHOD-ID-SI-1>


    Test Result
    ---------------

        `SOMEIPSRV_RPC_18`_


.. test_spec:: In Response copy Request ID
    :id: SOMEIPSRV_RPC_19
    :status: accecpted
    :tests:

    Test Design
    -----------

        For request/response methods the error message shall copy over the fields of the SOME/IP header (i.e. Message ID, Request ID, and Interface Version) but not the payload. In addition Message Type and Return Code have to be set to the appropriate values.
        NOTE: Checking For Request ID.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <UNKNOWN-METHOD-ID-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <UNKNOWN-METHOD-ID-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_UNKNOWN_METHOD

        7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message

        8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - SOME/IP Packet Expected Header Request ID is set to <CLIENT1-CURR-REQUEST-ID>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message
        | 8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - SOME/IP Packet Expected Header Request ID is set to <CLIENT1-CURR-REQUEST-ID>


    Test Result
    ---------------

        `SOMEIPSRV_RPC_19`_


.. test_spec:: In Response copy Interface Version
    :id: SOMEIPSRV_RPC_20
    :status: accecpted
    :tests:

    Test Design
    -----------

        For request/response methods the error message shall copy over the fields of the SOME/IP header (i.e. Message ID, Request ID, and Interface Version) but not the payload. In addition Message Type and Return Code have to be set to the appropriate values.
        NOTE: Checking For Interface Version.


    Test Steps
    ----------

        1. DUT CONFIGURE: Start Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>
            - Number Of Instances : 1

        2. TESTER: <CLIENT-1> Sends SOME/IP Notification Message to DUT through <DIface-0> containing :

            - Entry Type set to SOMEIP_ENTRY_FIND_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        3. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - Entry Type set to SOMEIP_ENTRY_OFFER_SERVICE
            - Service ID in Entry Array set to <SERVICE-ID-1>

        4. DUT: Sends SOME/IP Notification Message

        5. TESTER: <CLIENT-1> Sends SOME/IP Request Message to DUT through <DIface-0> containing :

            - SOME/IP Packet Send Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Packet Send Header Interface Version set to <SERVICE-ID-1-INTF-VER-MAJ>
            - SOME/IP Send Request Message Service ID set to <SERVICE-ID-1>
            - SOME/IP Send Request Message Method ID set to <UNKNOWN-METHOD-ID-SI-1>

        6. TESTER: <CLIENT-1> Listens (upto <ParamListenTime>) on <DIface-0>

            - SOME/IP Packet Expected Header Request ID set to <CLIENT1-CURR-REQUEST-ID>
            - SOME/IP Expected Service ID set to <SERVICE-ID-1>
            - SOME/IP Expected Method ID set to <UNKNOWN-METHOD-ID-SI-1>
            - SOME/IP Expected Return Code set to SOMEIP_RET_CODE_E_UNKNOWN_METHOD

        7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message

        8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - Interface Version is set to <SERVICE-ID-1-INTF-VER-MAJ>

        9. DUT CONFIGURE: Stop Service on <DIface-0> with the following informations

            - Service ID : <SERVICE-ID-1>


    Expected Result
    ---------------

        | 4. DUT: Sends SOME/IP Notification Message
        | 7. DUT: Sends SOMEIP_MSG_TYPE_ERROR Message
        | 8. TESTER: Verify that received SOMEIP_MSG_TYPE_ERROR Message contains:

            - Interface Version is set to <SERVICE-ID-1-INTF-VER-MAJ>


    Test Result
    ---------------

        `SOMEIPSRV_RPC_20`_


.. test_spec:: Array_Length_longer_as_message_length_allows_it
    :id: SOMEIP_ETS_01
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message when the array length is longer then the SOMEIP length allows it.


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message with Array Length longer than allowed by message length

        2. TESTER: send SOME/IP Message using method echoUINT8

        3. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        | DUT: returns Error Message MALFORMED_MESSAGE
        | Notes: The test will also pass if the DUT ignores the request.


    Test Result
    ---------------

        `SOMEIP_ETS_01`_


.. test_spec:: Array_Length_too_long
    :id: SOMEIP_ETS_02
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message when the array length is longer than the actual array.


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message with Array Length longer than the actual array

        2. TESTER: send SOME/IP Message using method echoUINT8

        3. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        | DUT: returns Error Message MALFORMED_MESSAGE
        | Notes: The test will also pass if the DUT ignores the request.


    Test Result
    ---------------

        `SOMEIP_ETS_02`_


.. test_spec:: Array_Length_too_short_strips_Payload
    :id: SOMEIP_ETS_03
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT strips the payload of the array to the array length when the array length is shorter then the actual array.


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message with Array Length shorter then the actual array

        2. TESTER: send SOME/IP Message using method echoUINT8

        3. DUT: returns method response Message with stripped Payload


    Expected Result
    ---------------

        DUT: returns method response Message with stripped Payload


    Test Result
    ---------------

        `SOMEIP_ETS_03`_


.. test_spec:: Burst_Test
    :id: SOMEIP_ETS_04
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT can handle a burst of requests in a short time and process them to give back an answer to all of them.


    Test Steps
    ----------

        1. TESTER: create valid SOME/IP Message

        2. TESTER: send burst of SOME/IP Message requests using method echoUINT8

        3. DUT: returns method response Message response to each request


    Expected Result
    ---------------

        DUT: returns method response Message response to each request


    Test Result
    ---------------

        `SOMEIP_ETS_04`_


.. test_spec:: checkByteOrder
    :id: SOMEIP_ETS_05
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check byte order handling of parameters (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message with two parameters UINT8 and UINT16

        2. TESTER: send SOME/IP Message using method checkByteOrder

        3. DUT: returns method response message with valid UINT32 value = sum of the two passed Parameters (UINT8 + UINT16) in the Request


    Expected Result
    ---------------

        DUT: returns method response message with valid UINT32 value = sum of the two passed Parameters (UINT8 + UINT16) in the Request


    Test Result
    ---------------

        `SOMEIP_ETS_05`_


.. test_spec:: echoBitfields
    :id: SOMEIP_ETS_07
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check the bitfields and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoBitfields

        3. DUT: returns method response message with bitfields in reversed order per bitfield compared to the reuquest


    Expected Result
    ---------------

        DUT: returns method response message with bitfields in reversed order per bitfield compared to the reuquest


    Test Result
    ---------------

        `SOMEIP_ETS_07`_


.. test_spec:: echoCommonDatatypes
    :id: SOMEIP_ETS_08
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check Common Datatypes (boolean, UINT8/16/32, INT8/16/32, float32) parameters and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoCommonDatatypes

        3. DUT: returns method response message with same data (values and order) as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same content (values and order) as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_08`_


.. test_spec:: echoENUM
    :id: SOMEIP_ETS_09
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check Enum parameters and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoENUM

        3. DUT: returns method response message with same data (values and order) as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same content (values and order) as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_09`_


.. test_spec:: echoExtDatatypes16BitLength_StructureOfStrings
    :id: SOMEIP_ETS_12
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoExtendedDatatypes16BitLengthAndTypeField parameters and their order (sending and receiving). The method returns the passed parameter with a 16Bit Length and Type field.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoExtendedDatatypes16BitLengthAndTypeField

        2. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_12`_


.. test_spec:: echoExtDatatypes16BitLength_StructureOfStringUnion
    :id: SOMEIP_ETS_13
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoExtendedDatatypes16BitLengthAndTypeField parameters and their order (sending and receiving). The method returns the passed parameter with a 16Bit Length and Type field.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoExtendedDatatypes16BitLengthAndTypeField

        2. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_13`_


.. test_spec:: echoExtDatatypes8BitLength_StructureOfStrings
    :id: SOMEIP_ETS_14
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoExtendedDatatypes8BitLengthAndTypeField parameters and their order (sending and receiving). The method returns the passed parameter with a 8Bit Length and Type field.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoExtendedDatatypes8BitLengthAndTypeField

        2. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_14`_


.. test_spec:: echoExtDatatypes8BitLength_StructureOfStringUnion
    :id: SOMEIP_ETS_15
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoExtendedDatatypes8BitLengthAndTypeField parameters and their order (sending and receiving). The method returns the passed parameter with a 8Bit Length and Type field.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoExtendedDatatypes8BitLengthAndTypeField

        2. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_15`_


.. test_spec:: echoFLOAT64
    :id: SOMEIP_ETS_19
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoFLOAT64 parameters and their order (sending and receiving)


    Test Steps
    ----------

        3. TESTER: create SOME/IP Message

        4. TESTER: send SOME/IP Message using method echoFLOAT64

        5. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_19`_


.. test_spec:: echoINT8
    :id: SOMEIP_ETS_21
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoINT8 parameters and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoINT8

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_21`_


.. test_spec:: echoStaticUINT8Array_One_Dimensional
    :id: SOMEIP_ETS_22
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoStaticUINT8Array_One-Dimensional parameters and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoStaticUINT8Array

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_22`_


.. test_spec:: echoTYPEDEF
    :id: SOMEIP_ETS_25
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoTypedef parameters and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoTypedef

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_25`_


.. test_spec:: echoUINT8
    :id: SOMEIP_ETS_27
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUINT8 parameters and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUINT8

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_27`_


.. test_spec:: echoUINT8Array
    :id: SOMEIP_ETS_28
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUINT8Array parameters and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUINT8Array

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_28`_


.. test_spec:: echoUINT8Array16Bitlength
    :id: SOMEIP_ETS_29
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUINT8Array16BitLength parameters and that the length field is 16 Bit long and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUINT8Array16Bitlength

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_29`_


.. test_spec:: echoUINT8Array2Dim
    :id: SOMEIP_ETS_30
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUINT8Array2Dim parameters and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUINT8Array2Dim

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_30`_


.. test_spec:: echoUINT8Array8Bitlength
    :id: SOMEIP_ETS_31
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUINT8Array8BitLength parameters and that the length field is 8 Bit long and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUINT8Array8Bitlength

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_31`_


.. test_spec:: echoUINT8ArrayMinSize
    :id: SOMEIP_ETS_32
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUINT8ArrayMinSize parameters and their order (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUINT8ArrayMinSize

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_32`_


.. test_spec:: echoUINT8ArrayMinSize_too_short
    :id: SOMEIP_ETS_33
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT can handle an echoUINT8ArrayMinSize which is shorter than 3 elements of the array.


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message with a too short array using method echoUINT8ArrayMinSize

        3. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_33`_


.. test_spec:: echoUINT8E2E
    :id: SOMEIP_ETS_34
    :status: accecpted
    :tests:

    Test Design
    -----------

        The method returns the transferred UINT8 value back to the invoker. The method is E2E protected.


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUINT8E2E

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_34`_


.. test_spec:: echoUINT8RELIABLE
    :id: SOMEIP_ETS_35
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUINT8RELIABLE parameters and their order and check for handling a tcp connection. (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUINT8RELIABLE

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_35`_


.. test_spec:: echoUINT8RELIABLE_Check_Magic_Cookies
    :id: SOMEIP_ETS_36
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT sends out magic cookie messages by sending a lot of SOMEIP messages over TCP


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUINT8RELIABLE

        3. DUT: returns method response message with same value as in the request

        4. DUT: sends Magic cookies


    Expected Result
    ---------------

        | DUT: returns method response message with same value as in the request
        | DUT: sends Magic cookies


    Test Result
    ---------------

        `SOMEIP_ETS_36`_


.. test_spec:: echoUINT8RELIABLE_client_closes_TCP_connection_automatically
    :id: SOMEIP_ETS_37
    :status: accecpted
    :tests:

    Test Design
    -----------

        Client builds up a connection and sends a reset interface message

            - DUT sends a FIN,ACK when the service is stopped
            - Client shall close tcp connection automatically according to FIN,ACK from DUT -> tcp connection successful


    Test Steps
    ----------

        1. TESTER: send a reset interface message

        2. DUT: sends a FIN,ACK when the service is stopped


    Expected Result
    ---------------

        DUT: sends a FIN,ACK when the service is stopped


    Test Result
    ---------------

        `SOMEIP_ETS_37`_


.. test_spec:: echoUNION
    :id: SOMEIP_ETS_38
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUNION parameters and their order. (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUNION

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_38`_


.. test_spec:: echoUTF16DYNAMIC
    :id: SOMEIP_ETS_39
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUNION parameters and their order. (sending and receiving)


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message using method echoUTF16DYNAMIC

        3. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_39`_


.. test_spec:: echoUTF16DYNAMIC_length_too_long_for_String
    :id: SOMEIP_ETS_40
    :status: accecpted
    :tests:

    Test Design
    -----------

        Tester sending out a length which is longer than the actual string and DUT should give back an Error message.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoUTF16DYNAMIC with too big length

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_40`_


.. test_spec:: echoUTF16DYNAMIC_length_too_short_for_malformed_String
    :id: SOMEIP_ETS_41
    :status: accecpted
    :tests:

    Test Design
    -----------

        According to the SOME/IP specification for UTF-16 strings with dynamic length, devices receiving this type of strings shall strip the total amount of bytes received to fit the exact length specified int the string's length field. This test case will request the DUT to reply a echoUTF16DYNAMIC() as defined in the Testability Service, carrying a dynamic UTF-16 string whose specified length forces the DUT to reduce the received string to only 2 bytes , resulting in an invalid payload consisting only of an incomplete BOM.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoUTF16DYNAMIC with

            i. Source MAC set to the tester's MAC address
            ii. destination MAC set to the DUT's MAC address
            iii. Source Port set to 30492
            iv. destination port set to the UDP endpoint option provided by the DUT's OfferService for the Testability Service.
            v. Source IP set to the tester's IP address
            vi. destination IP set to the UDP endpoint option provided by the DUT's OfferService for the Testability Service.
            vii. Service-ID set to 0x0101
            viii. Instance-Id set to 0x01
            ix. Method-ID set to 0x0016
            x. Payload: 0x00 00 00 80 FE FF 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 00

        2. DUT: returns method response message with same value as in the request

        3. TESTER: repeat step 1 but changing the payload of the echoUTF16Dynamic request to:

            xi. 0x00 00 00 02 FE FF 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 48 00 00

        4. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        | DUT: returns method response message with same value as in the request
        | DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_41`_


.. test_spec:: echoUTF16DYNAMIC_length_too_short_for_String
    :id: SOMEIP_ETS_42
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT rejects with a malformed message an echoUTF16DYNAMIC string which has a length that is shorter than the actual string.


    Test Steps
    ----------

        1. TESTER: create SOME/IP Message

        2. TESTER: send SOME/IP Message with a length which is shorter than the actual string using method echoUTF16DYNAMIC

        3. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_42`_


.. test_spec:: echoUTF16DYNAMIC_odd_number_before_termination
    :id: SOMEIP_ETS_43
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT can handle an echoUTF16DYNAMIC string which has an odd number by sending a byte more before the termination and the DUT should give back an error message.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message which has an odd number by sending one additional byte before the termination using method echoUTF16DYNAMIC

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_43`_


.. test_spec:: echoUTF16DYNAMIC_with_odd_number_after_termination
    :id: SOMEIP_ETS_44
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT can handle an echoUTF16DYNAMIC string which has an odd number by sending a byte more after the termination and the DUT should strip this byte away.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message which has an odd number by sending one additional byte after the termination using method echoUTF16DYNAMIC

        2. DUT: returns method response message with odd number after the termination and corrected values


    Expected Result
    ---------------

        DUT: returns method response message with odd number after the termination and corrected values


    Test Result
    ---------------

        `SOMEIP_ETS_44`_


.. test_spec:: echoUTF16DYNAMIC_wrong_BOM
    :id: SOMEIP_ETS_45
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT can handle an echoUTF16DYNAMIC string which has a wrong BOM and the DUT should give back an error.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with a wrong BOM using method echoUTF16DYNAMIC

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_45`_


.. test_spec:: echoUTF16FIXED
    :id: SOMEIP_ETS_46
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUTF16FIXED parameters and their order. (sending and receiving)


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoUTF16FIXED

        2. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_46`_


.. test_spec:: echoUTF16FIXED_with_odd_number
    :id: SOMEIP_ETS_47
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT can handle an echoUTF16FIXED string which has an odd number by sending a byte more after the termination and the DUT should strip this byte away.


    Test Steps
    ----------

        3. TESTER: send SOME/IP Message which has an odd number by sending one additional byte after the termination using method echoUTF16FIXED

        1. DUT: returns method response message with odd number after the termination and without the additional byte


    Expected Result
    ---------------

        DUT: returns method response message with odd number after the termination and without the additional byte


    Test Result
    ---------------

        `SOMEIP_ETS_47`_


.. test_spec:: echoUTF8DYNAMIC
    :id: SOMEIP_ETS_48
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUTF8DYNAMIC parameters and their order. (sending and receiving)


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoUTF8DYNAMIC

        2. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_48`_


.. test_spec:: echoUTF8DYNAMIC_length_too_long_for_String
    :id: SOMEIP_ETS_49
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT can handle an echoUTF8DYNAMIC string which has a length that is longer than the actual string and the DUT should give back an error.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message which has a length that is longer than the actual string using method echoUTF8DYNAMIC

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_49`_


.. test_spec:: echoUTF8DYNAMIC_length_too_short_for_malformed_String
    :id: SOMEIP_ETS_50
    :status: accecpted
    :tests:

    Test Design
    -----------

        According to the SOME/IP specification for UTF-8 strings with dynamic length, ECUs receiving this type of strings shall strip the total amount of bytes received to fit the exact length specified in the string's length field. This test case will request the DUT to reply an echoUTF8DYNAMIC() as defined in the Testability Service, carrying a dynamic UTF-8 string whose specified length forces the DUT to reduce the received string to only 2 bytes , resulting in an invalid payload consisting only of an incomplete BOM.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoUTF16DYNAMIC with

            xii. Source MAC set to the tester's MAC address
            xiii. destination MAC set to the DUT's MAC address
            xiv. Source Port set to        3.492
            xv. destination port set to the UDP endpoint option provided by the DUT's OfferService for the Testability Service.
            xvi. Source IP set to the tester's IP address
            xvii. destination IP set to the UDP endpoint option provided by the DUT's OfferService for the Testability Service.
            xviii. Service-ID set to 0x0101
            xix. Instance-Id set to 0x01
            xx. Method-ID set to 0x0015
            xxi. Payload: 0x00 00 00 80 EF BB BF 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 00

        2. DUT: returns method response message with same value as in the request

        3. TESTER: repeat step 1 but changing the payload of the echoUTF16Dynamic request to:

            xxii. 0x00 00 00 02 EF BB BF 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 48 00

        4. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        | DUT: returns method response message with same value as in the request
        | DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_50`_


.. test_spec:: echoUTF8DYNAMIC_length_too_short_for_String
    :id: SOMEIP_ETS_51
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT can handle an echoUTF8DYNAMIC string which has a length that is shorter than the actual string.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message which has a length that is shorter than the actual string using method echoUTF8DYNAMIC

        2. DUT: returns method response message with data string stripped to the length field value


    Expected Result
    ---------------

        DUT: returns method response message with data string stripped to the length field value


    Test Result
    ---------------

        `SOMEIP_ETS_51`_


.. test_spec:: echoUTF8DYNAMIC_wrong_BOM
    :id: SOMEIP_ETS_52
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT can handle an echoUTF8DYNAMIC string which has a wrong BOM and the DUT should give back an error.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with wrong BOM using method echoUTF8DYNAMIC

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_52`_


.. test_spec:: echoUTF8FIXED
    :id: SOMEIP_ETS_53
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check echoUTF8FIXED parameters and their order. (sending and receiving)


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message using method echoUTF8FIXED

        2. DUT: returns method response message with same value as in the request


    Expected Result
    ---------------

        DUT: returns method response message with same value as in the request


    Test Result
    ---------------

        `SOMEIP_ETS_53`_


.. test_spec:: Length_equals_0_Test
    :id: SOMEIP_ETS_54
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message when the SOMEIP length equals zero.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with length zero using method echoUINT8

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_54`_


.. test_spec:: Length_smaller_than_8_Test
    :id: SOMEIP_ETS_55
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message when the SOMEIP length is less than 8 bytes.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with length less than 8 bytes using method echoUINT8

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_55`_


.. test_spec:: Length_way_too_long
    :id: SOMEIP_ETS_58
    :status: accecpted
    :tests:

    Test Design
    -----------

        Tester sends a much longer SOME/IP length than the current payload with a few requests and DUT should give back an Error message or directly ignore it.


    Test Steps
    ----------

        1. TESTER: send SOMEIP messages with a much longer SOME/IP length than the current payload

        2. DUT: returns Error Message MALFORMED_MESSAGE or ignores the Message


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE or ignores the Message


    Test Result
    ---------------

        `SOMEIP_ETS_58`_


.. test_spec:: ResetInterface_wrong_Fire_and_forget_package_get_No_Error_back
    :id: SOMEIP_ETS_59
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT doesn't answer or send an error message to a wrong Fire&Forget message.


    Test Steps
    ----------

        1. TESTER: use method TestFieldUINT8 with Field Getter method

        2. DUT: returns the requested field value

        3. TESTER: store the returned value and increment it

        4. TESTER: use method TestFieldUINT8 with Setter method and set the incremented value

        5. DUT: return the field value which was set by the Tester

        6. TESTER: trigger a reset of the interface by using method resetInterface

        7. TESTER: use method TestFieldUINT8 with Field Getter method to request the field value again

        8. DUT: returns the incremented value which was set by the Tester in step 4


    Expected Result
    ---------------

        DUT: returns the incremented value which was set by the Tester in step 4


    Test Result
    ---------------

        `SOMEIP_ETS_59`_


.. test_spec:: SD_Discover_Port_and_IP
    :id: SOMEIP_ETS_60
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to answer the Testers Multicast FindService with a Unicast OfferService, stating all IPs and Ports needed to fulfill all sort of possible Comunications with it.


    Test Steps
    ----------

        1. TESTER: send Multicast FindService

        2. DUT: returns Unicast OfferService, stating all IPs and Ports needed to fulfill all sort of possible Comunications with it.


    Expected Result
    ---------------

        DUT: returns Unicast OfferService, stating all IPs and Ports needed to fulfill all sort of possible Comunications with it.


    Test Result
    ---------------

        `SOMEIP_ETS_60`_


.. test_spec:: Sending_two_SOMEIP_Messages_in_a_row
    :id: SOMEIP_ETS_61
    :status: accecpted
    :tests:

    Test Design
    -----------

        Sending three SOMEIP messages in one UDP package. DUT has to reply on all three SOMEIP messages and send the correct response.
        Check the handling when more SOMEIP messages are in one transport protocol frame.


    Test Steps
    ----------

        3. TESTER: send two SOMEIP messages in one UDP frame e.g. using the methods echoUINT8 and echoENUM in combination

        4. DUT: returns the method results of both requests in one message or separate messages


    Expected Result
    ---------------

        DUT: returns the method results of both requests in one message or separate messages


    Test Result
    ---------------

        `SOMEIP_ETS_61`_


.. test_spec:: String_UTF16FIXED_too_long_strips_to_64_Byte
    :id: SOMEIP_ETS_63
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT strips a UTF16FIXED string which is too long to 64 Byte. Check string length handling.


    Test Steps
    ----------

        1. TESTER: send a echoUTF16FIXED message with unrepairable payload.

        2. DUT: returns Error Message MALFORMED_MESSAGE

        3. TESTER: send a echoUTF16FIXED message with repairable payload

        4. DUT: answers with a correctly repaired message


    Expected Result
    ---------------

        | DUT: returns Error Message MALFORMED_MESSAGE
        | DUT: answers with a correctly repaired message


    Test Result
    ---------------

        `SOMEIP_ETS_63`_


.. test_spec:: String_UTF16FIXED_too_short
    :id: SOMEIP_ETS_64
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT which has a UTF16FIXED string which is shorter than 64 Byte gives back an error message


    Test Steps
    ----------

        5. TESTER: send SOME/IP Message with string which is shorter than 64 Byte using method echoUTF16FIXED

        6. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_64`_


.. test_spec:: String_UTF8FIXED_too_long_strips_to_64_Byte
    :id: SOMEIP_ETS_65
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT strips a UTF8FIXED string which is too large (larger than 64 Byte)


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with string which is lager than 64 Byte using method echoUTF16FIXED

        2. DUT: returns method response message with payload stripped to 64 Byte


    Expected Result
    ---------------

        DUT: returns method response message with payload stripped to 64 Byte


    Test Result
    ---------------

        `SOMEIP_ETS_65`_


.. test_spec:: String_UTF8FIXED_too_short
    :id: SOMEIP_ETS_66
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT which has a UTF8FIXED string which is shorter than 64 Byte gives back an error message


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with string which is shorter than 64 Byte using method UTF8FIXED

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_66`_


.. test_spec:: UINT8Array_with_Length_0_strips_Payload
    :id: SOMEIP_ETS_67
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT strips the array to no payload when the array length equals zero.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with array length equal to zero using method UINT8Array

        2. DUT: returns method response message with payload length zero (no payload)


    Expected Result
    ---------------

        DUT: returns method response message with payload length zero (no payload)


    Test Result
    ---------------

        `SOMEIP_ETS_67`_


.. test_spec:: Unaligned_SOMEIP_Messages_overTCP
    :id: SOMEIP_ETS_68
    :status: accecpted
    :tests:

    Test Design
    -----------

        Sending three SOMEIP messages in one TCP package and one SOMEIP message is unaligned. DUT has to reply to all three SOMEIP messages and send the correct response.


    Test Steps
    ----------

        1. TESTER: send three SOME/IP Messages in one TCP package with one unaligned SOMEIP message using method echoUINT8array

        2. DUT: returns method response messages to all three requests


    Expected Result
    ---------------

        DUT: returns method response messages to all three requests


    Test Result
    ---------------

        `SOMEIP_ETS_68`_


.. test_spec:: Unaligned_SOMEIP_Messages_overUDP
    :id: SOMEIP_ETS_69
    :status: accecpted
    :tests:

    Test Design
    -----------

        Sending three SOMEIP messages in one UDP package and one SOMEIP message is unaligned. DUT hast to reply on all three SOMEIP messages and send the correct response.

    Test Steps
    ----------

        1. TESTER: send three SOME/IP Messages in one UDP package with one unaligned SOMEIP message using method echoUINT8array

        2. DUT: returns method response messages to all three requests


    Expected Result
    ---------------

        DUT: returns method response messages to all three requests


    Test Result
    ---------------

        `SOMEIP_ETS_69`_


.. test_spec:: Union_Length_longer_as_mesage_length_allows_it
    :id: SOMEIP_ETS_70
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message when the union length is longer then the SOMEIP length allows it.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message where the union length is longer then the SOMEIP length allows it using method echoUNION

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_70`_


.. test_spec:: Union_Length_too_long
    :id: SOMEIP_ETS_71
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message when the union length is longer than the actual union.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message where the union length is longer than the actual union using method echoUNION

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_71`_


.. test_spec:: Union_Length_too_short
    :id: SOMEIP_ETS_72
    :status: accecpted
    :tests:

    Test Design
    -----------

        Tester sending out a request where the union length is shorter than the actual message length allows it and the DUT should give back an Error message.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message where the union length is is shorter than the actual message length allows it using method echoUNION

        2. DUT: returns Error Message MALFORMED_MESSAGE


    Expected Result
    ---------------

        DUT: returns Error Message MALFORMED_MESSAGE


    Test Result
    ---------------

        `SOMEIP_ETS_72`_


.. test_spec:: Union_with_wrong_type_field_for_union_member_Padding
    :id: SOMEIP_ETS_73
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back the correct Union for the type field (with or without padding) when the union has the wrong type field for the payload.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message where the union has the wrong type field for the payload using method echoUNION

        2. DUT: returns method response messages with the correct union type and adjusted padding


    Expected Result
    ---------------

        DUT: returns method response messages with the correct union type and adjusted padding


    Test Result
    ---------------

        `SOMEIP_ETS_73`_


.. test_spec:: Wrong_Interface_Version
    :id: SOMEIP_ETS_74
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message or ignores it when a wrong interface version arrives in a request.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with wrong Interface Version using method echoUINT8

        2. DUT: returns Error Message WRONG_INTERFACE_VERSION or ignores the request


    Expected Result
    ---------------

        DUT: returns Error Message WRONG_INTERFACE_VERSION or ignores the request


    Test Result
    ---------------

        `SOMEIP_ETS_74`_


.. test_spec:: Wrong_Message_Type
    :id: SOMEIP_ETS_75
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message or ignores it when a wrong Message Type arrives in a request.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with wrong Message Type using method echoUINT8

        2. DUT: returns Error Message WRONG_MESSAGE_TYPE or ignores the request


    Expected Result
    ---------------

        DUT: returns Error Message WRONG_MESSAGE_TYPE or ignores the request


    Test Result
    ---------------

        `SOMEIP_ETS_75`_


.. test_spec:: Wrong_Method_ID
    :id: SOMEIP_ETS_76
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message or ignores it when a wrong Method ID arrives in a request.


    Test Steps
    ----------

        1. TESTER: send SOME/IP Message with wrong Method ID using method echoUINT8

        2. DUT: returns Error Message UNKNOWN_METHOD or ignores the request


    Expected Result
    ---------------

        DUT: returns Error Message UNKNOWN_METHOD or ignores the request


    Test Result
    ---------------

        `SOMEIP_ETS_76`_


.. test_spec:: Wrong_Service_ID
    :id: SOMEIP_ETS_77
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message when a wrong Service ID arrives in a request or the DUT shall ignore the request.


    Test Steps
    ----------

        3. TESTER: send SOME/IP Message with wrong Service ID using method echoUINT8

        4. DUT: returns Error Message UNKNOWN_SERVICE or ignores the request


    Expected Result
    ---------------

        DUT: returns Error Message UNKNOWN_SERVICE or ignores the request


    Test Result
    ---------------

        `SOMEIP_ETS_77`_


.. test_spec:: Wrong_SOMEIP_Protocol_Version
    :id: SOMEIP_ETS_78
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check that the DUT gives back an error message when a wrong Protocol Version arrives in a request or the DUT shall ignore the request.


    Test Steps
    ----------

        5. TESTER: send SOME/IP Message with wrong Protocol Version using method echoU echoUINT8NION

        6. DUT: returns Error Message WRONG_PROTOCOL_VERSIONor ignores the request


    Expected Result
    ---------------

        DUT: returns Error Message WRONG_PROTOCOL_VERSIONor ignores the request


    Test Result
    ---------------

        `SOMEIP_ETS_78`_


.. test_spec:: ClientServiceActivate_Server_reboot
    :id: SOMEIP_ETS_81
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check if the DUT detected a reboot of a server it reacts properly by re-establishing the communication.


    Test Steps
    ----------

        1. TESTER: activate the DUT’s ETS client Service mode by method clientServiceActivate

        2. TESTER: send OfferService to offer the Tester’s ETS with a TCP Endpoint option

        3. DUT: establishes a TCP-connection with the tester based on the offered end point options

        4. DUT: subscribes to the event group clientServiceSubscribeEventgroup (0x0032). The end point option of this subscription shall match the parameters of the TCP-connection (IP-address and port).

        5. TESTER: send SubscribeEventgroupAck to the DUT

        6. TESTER: simulate a reboot by sending OfferService entries in SOME/IP-SD message with lower Session-ID as before

        7. DUT: renews its TCP-connection by closing the old one and opening a new one


    Expected Result
    ---------------

        | DUT: establishes a TCP-connection with the tester based on the offered end point options
        | DUT: subscribes to the event group clientServiceSubscribeEventgroup (0x0032). The end point option of this subscription shall match the parameters of the TCP-connection (IP-address and port).
        | DUT: renews its TCP-connection by closing the old one and opening a new one
        | Notes: No ICMP (port unreachable) message shall be sent from the DUT.


    Test Result
    ---------------

        `SOMEIP_ETS_81`_


.. test_spec:: ClientServiceActivate_Server_reboot_2
    :id: SOMEIP_ETS_82
    :status: accecpted
    :tests:

    Test Design
    -----------

        Check if the DUT detected a reboot of a server it reacts properly by using the newly assigned UDP-Port.


    Test Steps
    ----------

        1. TESTER: activate the DUT’s ETS client Service mode by method clientServiceActivate

        2. TESTER: send OfferService to offer the Tester’s ETS with a UDP Endpoint option

        3. DUT: subscribes to the event group clientServiceSubscribeEventgroup (0x0032)

        4. TESTER: send SubscribeEventgroupAck to the DUT

        5. TESTER: send a SOME/IP Event to the DUT

        6. TESTER: simulate a reboot by sending OfferService entries in SOME/IP-SD message with lower Session-ID as before

        7. TESTER: send OfferService to offer the Tester’s ETS again with another UDP-port in the endpoint option

        8. DUT: subscribes again to the event group clientServiceSubscribeEventgroup (0x0032)

        9. TESTER: send SubscribeEventgroupAck to the DUT

        10. TESTER: send a SOME/IP Event to the DUT from the new UDP-port


    Expected Result
    ---------------

        | DUT: subscribes to the event group clientServiceSubscribeEventgroup (0x0032)
        | DUT: subscribes again to the event group clientServiceSubscribeEventgroup (0x0032)
        | Notes: No ICMP (port unreachable) message shall be sent from the DUT.


    Test Result
    ---------------

        `SOMEIP_ETS_82`_


.. test_spec:: ClientServiceDeactivate
    :id: SOMEIP_ETS_84
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT is expected to stop the Client Mode, halting all reactions to clientService related Requests.


    Test Steps
    ----------

        1. TESTER: activate the DUT’s ETS client Service mode by method clientServiceActivate with a timeout value of 1 Second

        2. DUT: starts the client Start-up Phase

        3. TESTER: trigger the DUT to subscribe to the Tester’s Eventgroup using method clientServiceSubscribeEventgroup

        4. TESTER: send OfferService message with the eventgroup parameterized in step 3

        5. DUT: sends SubscribeEventgroup

        6. TESTER: deactivate the DUT’s ETS client Service mode by method clientServiceDeactivate

        7. DUT: sends StopSubscribeEventgroup to cancel the subscription of step 5


    Expected Result
    ---------------

        | DUT: starts the client Start-up Phase
        | DUT: sends SubscribeEventgroup
        | DUT: sends StopSubscribeEventgroup to cacnel the subscription of step 5


    Test Result
    ---------------

        `SOMEIP_ETS_84`_


.. test_spec:: Eventgroup_EventsAndFieldsAll_2
    :id: SOMEIP_ETS_85
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to send out SubscribeEventgroupAck and all initial Fields regarding the Eventgroup 0x02.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message for Eventgroup 0x02

        2. DUT: sends SubscribeEventgroupAck

        3. DUT: sends all initial Events to the same IP and Port the Tester indicated in the SubscribeEventgroup Message:

            - Interface Version Method-ID: 0x8005
            - TestfieldUINT8 Method-ID: 0x8006
            - TestfieldUINT8Array Method-ID: 0x8007
            - TestfieldUINT8E2E Method-ID: 0x8009.


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends all initial Events to the same IP and Port the Tester indicated in the SubscribeEventgroup Message


    Test Result
    ---------------

        `SOMEIP_ETS_85`_


.. test_spec:: Eventgroup_EventsAndFieldsAll_2_TCP
    :id: SOMEIP_ETS_86
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to send out SubscribeEventgroupAck and all initial Fields regarding the Eventgroup 0x02.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message for Eventgroup 0x02

        2. DUT: sends SubscribeEventgroupAck

        3. DUT: sends all initial Events to the same IP and Port the Tester indicated in the SubscribeEventgroup Message:

            - Interface Version Method-ID: 0x8005
            - TestfieldUINT8 Method-ID: 0x8006
            - TestfieldUINT8Array Method-ID: 0x8007
            - TestfieldUINT8E2E Method-ID: 0x8009.


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends all initial Events to the same IP and Port the Tester indicated in the SubscribeEventgroup Message


    Test Result
    ---------------

        `SOMEIP_ETS_86`_


.. test_spec:: Eventgroup_EventsAndFieldsUnreliable_5
    :id: SOMEIP_ETS_87
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to send out SubscribeEventgroupAck and all initial Fields regarding the Eventgroup 0x05.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message for Eventgroup 0x05

        2. DUT: sends SubscribeEventgroupAck

        3. DUT: sends all initial Events to the same IP and Port the Tester indicated in the SubscribeEventgroup Message:

            - Interface Version Method-ID: 0x8005
            - TestfieldUINT8 Method-ID: 0x8006
            - TestfieldUINT8Array Method-ID: 0x8007
            - TestfieldUINT8E2E Method-ID: 0x8009.


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends all initial Events to the same IP and Port the Tester indicated in the SubscribeEventgroup Message


    Test Result
    ---------------

        `SOMEIP_ETS_87`_


.. test_spec:: SD_Answer_multiple_subscribes_together
    :id: SOMEIP_ETS_88
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to accept each SubscribeEventgroup Entry it receives.


    Test Steps
    ----------

        1. TESTER: send a message with multiple SubscribeEventgroup Entries for the Eventgroups:

            - 0x02
            - 0x05
            - 0x06

        2. DUT: sends SubscribeEventgroupAck for each entry


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupAck for each entry


    Test Result
    ---------------

        `SOMEIP_ETS_88`_


.. test_spec:: SD_Calling_same_ports_before_and_after_suspendInterface
    :id: SOMEIP_ETS_89
    :status: accecpted
    :tests:

    Test Design
    -----------

        A certain amount of method calls are made using specific source ports and all against the same SOME/IP port offered by the DUT. Once the tester has finished one request, it will perform a new request against the DUT's SOME/IP port and therefore the DUT must be able to resume listening and dispatching requests on that port as soon as a previous request has finished.


    Test Steps
    ----------

        1. TESTER: First TesFieldUINT8 Getter and Setter

        2. DUT: responds normally

        3. TESTER: request Interface Version

        4. DUT: tells his Interface Version through another Port

        5. TESTER: Second TestFieldUINT8 Getter and Setter

        6. DUT: Similar to the first Try but using different Ports.

        7. TESTER: First TestFieldUINT8Array

        8. DUT: The DUT has to answer the Getter and Setter on the given Port.

        9. TESTER: SuspendInterface

        10. DUT: suspends the Interface for the given ammount of Time and sends a StopOfferService Message.

        11. TESTER: Third TestFieldUINT8

        12. DUT: has to answer again using the same Ports, thus this must still be available.

        13. TESTER: Second call to InterfaceVersion

        14. DUT: has to be able to answer to the same Ports it did before the SuspendInterface.

        15. TESTER: Fourth TestFieldUINT8

        16. DUT: The same Ports must be open.

        17. TESTER: Second TestFieldUINT8Array

        18. DUT: must have available the same Ports it had for the first call.


    Expected Result
    ---------------

        


    Test Result
    ---------------

        `SOMEIP_ETS_89`_


.. test_spec:: SD_Check_OfferService_Request_ID_incrementation
    :id: SOMEIP_ETS_91
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT's regular OfferService Messages have to increment the Session-ID from one iteration to the next one.


    Test Steps
    ----------

        1. TESTER: observe the DUTs OfferService Messages and analyze the Session-IDs

        2. DUT: increments the Session-IDs of its OfferService Messages


    Expected Result
    ---------------

        DUT: increments the Session-IDs of its OfferService Messages


    Test Result
    ---------------

        `SOMEIP_ETS_91`_


.. test_spec:: SD_Check_Reaction_to_a_Subscribe_with_ttl_0
    :id: SOMEIP_ETS_92
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT shall not respond to a unicast SubscribeEventgroup Request with TTL = 0 (i.e. StopSubscribeEventgroup)


    Test Steps
    ----------

        3. TESTER: send a unicast SubscribeEventgroup message with a TTL set to 0

        4. DUT: does not react to the request


    Expected Result
    ---------------

        DUT: does not react to the request


    Test Result
    ---------------

        `SOMEIP_ETS_92`_


.. test_spec:: SD_Check_Reboot_Detection_separate_multicast_and_unicast
    :id: SOMEIP_ETS_93
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to detect that the Client performed a reboot when sending Multicast and Unicast.


    Test Steps
    ----------

    Test description:
    A: Multicast - Test

        1. TESTER: send FindService (0x0101) with Session-ID: 0x0004

        2. DUT: can answer with a unicast or multicast offer service message

        3. TESTER: subscribes to the Eventgroup 0x5 of the offered ETS by the DUT with Session-ID: 0x0004.

        4. DUT: shall send a SubscribeEventgroupAck to the tester. After the Acknowledge the DUT shall immediately send an initial event (Notify of Field InterfaceVersion: 0x8005) due to the new subscription

        5. TESTER: send a second FindService (0x0101) with Session-ID: 0x0005. (1 second after step 1)

        6. DUT: can answer with a unicast or multicast offer service message

        7. TESTER: subscribe to the Eventgroup 0x5 of the offered ETS by the DUT with Session-ID: 0x0005.

        8. DUT: shall send a SubscribeEventgroupAck to the tester. After the second subscription the DUT is not allowed to send the initial event again

        9. TESTER: send a third FindService (0x0101) with the Session-ID 0x0001 (Client reboot simulation)

        10. DUT: can answer with a unicast or multicast offer service message

        11. TESTER: subscribe to the Eventgroup 0x5 of the offered ETS by the DuT with Session-ID: 0x0001.

        12. DUT: shall send a SubscribeEventgroupAck to the tester. It is expected that the DUT sends the initial event again, which means that it has detected the client reboot

    B: Unicast - Test

        13. TESTER: subscribe to the Eventgroup 0x5 of the offered ETS by the DuT with Session-ID: 0x0004.

        14. DUT: shall send a SubscribeEventgroupAck to the tester. After the Acknowledge the DUT shall immediately send an initial event (Notify of Field InterfaceVersion: 0x8005) due to the new subscription.

        15. TESTER: sends second Subscribe to the Eventgroup 0x5 with a higher Session-ID (0x0005).

        16. DUT: shall send a SubscribeEventgroupAck to the tester. After the second subscription the DUT is not allowed to send the initial event again.

        17. TESTER: send a third Subscribe to the Eventgroup 0x5 with the Session-ID 0x0001 (Client reboot simulation).

        18. DUT: shall send a SubscribeEventgroupAck to the tester. It is expected that the DUT sends the initial event again, which means that it has detected the client reboot.

    C: Unicast and Multicast - Robustness test

        19. Finally, in order to see if the DUT is able to keep the reboot detection separated for multicast (M) and unicast (U) Messages, both types of Messages are cross sent. There is no real reboot since the Session-IDs for each kind of them are always incremented but they are lower for unicast than for multicast. If the DUT is not able to keep them separated, it would believe that a reboot happened and the Test would fail.


    Expected Result
    ---------------

        See expected DUT reactions above


    Test Result
    ---------------

        `SOMEIP_ETS_93`_


.. test_spec:: SD_Check_Reboot_Detection_Server_Side
    :id: SOMEIP_ETS_94
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to detect a reboot of the Tester.


    Test Steps
    ----------

        20. TESTER: send a SubscribeEventgroup message for Eventgroup 0x02

        21. DUT: sends SubscribeEventgroupAck

        22. TESTER: trigger the DUT to send Events by using the method TriggerEventUint8.

        23. DUT: sends TestEventUint8

        24. TESTER: send FindService message with a SessionID of 0x05

        25. DUT: continues sending TestEventUint8

        26. TESTER: send FindService message with a SessionID of 0x05 (to simulated a reboot)

        27. DUT: stops sending TestEventUint8


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends TestEventUint8
        | DUT: continues sending TestEventUint8
        | DUT: stops sending TestEventUint8


    Test Result
    ---------------

        `SOMEIP_ETS_94`_


.. test_spec:: SD_Check_subscribe_eventgroup_ttl_expired
    :id: SOMEIP_ETS_95
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to detect that the Tester's Subscription has expired (ttl = 3) and must not respond to the Trigger that the Tester invokes after the TTL expired.


    Test Steps
    ----------

        1. TESTER: send a SubscribeEventgroup message for Eventgroup 0x02 with a ttl value of 3 seconds

        2. DUT: sends SubscribeEventgroupAck

        3. TESTER: wait for at least 3 seconds (until the subscription has expired)

        4. TESTER: trigger the DUT to send Events by using the method TriggerEventUint8.

        5. DUT: does not send any TestEventUint8


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: does not send any TestEventUint8


    Test Result
    ---------------

        `SOMEIP_ETS_95`_


.. test_spec:: SD_Check_TCP_Connection_before_SubscribeEventgroup
    :id: SOMEIP_ETS_96
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to deny a SubscribeEventgroup request for Eventgroup 0x02 with a SubscribeEventgroupNAck in case the SubscribeEventgroup request includes a TCP Endpoint Option but a TCP connection has not been established in advance.


    Test Steps
    ----------

        1. TESTER: send a SubscribeEventgroup message for Eventgroup 0x02 with a a TCP Endpoint Option (but the corresponding TCP connection is not established)

        2. DUT: sends SubscribeEventgroupNAck


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck


    Test Result
    ---------------

        `SOMEIP_ETS_96`_


.. test_spec:: SD_Client_restarts_tcp_connection
    :id: SOMEIP_ETS_97
    :status: accecpted
    :tests:

    Test Design
    -----------

        On the DUT Client Mode is started and a SubscribeEventgroup attempt is triggered, therefor the DUT will try to establish a TCP Connection which will be refused by the Tester.
        The DUT has to react to this refusal by trying to re-engage the TCP Connection with a second TCP SYN Message as soon as it receives another OfferService Message.
        The Tester will react to this accepting the second TCP SYN and expects that this leads the DUT to finally subscribe.
        After all this, the client Mode is deactivated in order not to interfere with other TestCases.


    Test Steps
    ----------

        1. TESTER: activate the DUTs ETS client Service mode by the method clientServiceActivate and send SubscribeEventgroup

        2. DUT: trys to establish a TCP Connection

        3. TESTER: refuse the TCP Connection

        4. DUT: has to react to this refusal by trying to re-engage the TCP Connection with a second TCP SYN Message as soon as it receives another OfferService Message

        5. TESTER: accept the second TCP SYN


    Expected Result
    ---------------

        | DUT: trys to establish a TCP Connection
        | DUT: has to react to this refusal by trying to re-engage the TCP Connection with a second TCP SYN Message as soon as it receives another OfferService Message


    Test Result
    ---------------

        `SOMEIP_ETS_97`_


.. test_spec:: SD_ClientService_subscribe_without_method_call
    :id: SOMEIP_ETS_98
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester activates the clientService Mode on the DUT and starts sending OfferService Messages. The DUT shall not try to subscribe with each OfferService it receives since the clientServiceSubscribeEventgroup Message that is needed for the DUT to can subscribe is not being sent by the tester.
        At the End of the TestCase, the ClientService Mode is deactivated to prevent it from interfering with other TestCases.


    Test Steps
    ----------

        1. TESTER: activate the DUTs ETS client Service mode by the method clientServiceActivate and start sending OfferService Messages

        2. DUT: shall not try to subscribe with each OfferService it receives


    Expected Result
    ---------------

        DUT: shall not try to subscribe with each OfferService it receives


    Test Result
    ---------------

        `SOMEIP_ETS_98`_


.. test_spec:: SD_ClientServiceActivate
    :id: SOMEIP_ETS_99
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT is triggered to enter the Client Mode without stopping its already running Server Mode.


    Test Steps
    ----------

        1. TESTER: activate the DUTs ETS client Service mode by the method clientServiceActivate

        2. DUT: starts the client Start-Up procedure and stays ready to behave as a client while it keeps running also the Server Mode

        3. TESTER: deactivate the DUTs ETS client Service mode by the method clientServiceDeactivate


    Expected Result
    ---------------

        DUT: starts the client Start-Up procedure and stays ready to behave as a client while it keeps running also the Server Mode


    Test Result
    ---------------

        `SOMEIP_ETS_99`_


.. test_spec:: SD_ClientServiceActivate_no_FindServices_in_Main_Phase
    :id: SOMEIP_ETS_100
    :status: accecpted
    :tests:

    Test Design
    -----------

        The clientService Mode shall only send FindService Messages during the Start-Up Phase, not in the Main Phase


    Test Steps
    ----------

        1. TESTER: activate the DUTs ETS client Service mode by the method clientServiceActivate

        2. DUT: starts sending FindService messages during the Start Phase and stops sending FindService messages when entering the Main Phase

        3. TESTER: deactivate the DUTs ETS client Service mode by the method clientServiceDeactivate


    Expected Result
    ---------------

        DUT: starts sending FindService messages during the Start Phase and stops sending FindService messages when entering the Main Phase


    Test Result
    ---------------

        `SOMEIP_ETS_100`_


.. test_spec:: SD_ClientServiceActivate_send_StopOfferService
    :id: SOMEIP_ETS_101
    :status: accecpted
    :tests:

    Test Design
    -----------

        Client Mode is activated on the DUT and when the DUT starts sending FindService messages the Tester sends StopOfferService. The DUT is expected to understand that the Service and Instance-ID that it is looking for is no longer available. It should stop sending FindService Messages for this Service and Instance-ID.
        Find-ALL FindService Messages are still allowed.


    Test Steps
    ----------

        1. TESTER: activate the DUTs ETS client Service mode by the method clientServiceActivate

        2. DUT: starts sending FindService messages

        3. TESTER: send StopOfferService as soon as the first FindService message from the DUT arrives at the Tester

        4. DUT: stops sending FindService messages

        5. TESTER: deactivate the DUTs ETS client Service mode by the method clientServiceDeactivate


    Expected Result
    ---------------

        | DUT: starts sending FindService messages
        | DUT: stops sending FindService messages


    Test Result
    ---------------

        `SOMEIP_ETS_101`_


.. test_spec:: SD_ClientServiceGetLastValueOfEventTCP
    :id: SOMEIP_ETS_103
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester activates the clietnService Mode on the DUT, checks it's Behaviour and triggers it to subscribe to it.
        After that, it sends it a UINT8 TCP Event, to the IP and Port the DUT indicated with its SubscribeEventgroup Message, valued as 0x08.
        This Value has to be returned by the DUT once the Tester triggers the clientServiceGetLastValueOfEventTCP Method, after this, the clientService Mode is deactivated on the DUT.


    Test Steps
    ----------

        1. TESTER: activate the DUTs ETS client Service mode by the method clientServiceActivate

        2. DUT: starts sending FindService messages

        3. TESTER: Send OfferService Messages

        4. DUT: sends SubscribeEventgroup Message

        5. TESTER: send a UINT8 TCP Event, to the IP and Port the DUT indicated with its SubscribeEventgroup Message, valued as 0x08

        6. TESTER: trigger the clientServiceGetLastValueOfEventTCP Method

        7. DUT: return the value of step 5

        8. TESTER: deactivate the DUTs ETS client Service mode by the method clientServiceDeactivate


    Expected Result
    ---------------

        | DUT: starts sending FindService messages
        | DUT: sends SubscribeEventgroup Message
        | DUT: return the value of step 5


    Test Result
    ---------------

        `SOMEIP_ETS_103`_


.. test_spec:: SD_ClientServiceGetLastValueOfEventUDPMulticast
    :id: SOMEIP_ETS_104
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester activates the clientService Mode on the DUT, checks it's Behaviour and triggers it to subscribe to it. After that, it sends it a UINT8 multicast Event, to the IP and Port the DUT indicated with the Tester's SubscribeEventgroupAck Message, valued as 0x08.
        This Value has to be returned by the DUT once the Tester triggers the clientServiceGetLastValueOfEventUDPMulticast Method, after this, the clientService Mode is deactivated on the DUT.


    Test Steps
    ----------

        1. TESTER: activate the DUTs ETS client Service mode by the method clientServiceActivate

        2. DUT: starts sending FindService messages

        3. TESTER: Send OfferService Messages

        4. DUT: sends SubscribeEventgroup Message

        5. TESTER: send a UINT8 multicast Event, to the IP and Port the DUT indicated with its SubscribeEventgroup Message, valued as 0x08

        6. TESTER: trigger the clientServiceGetLastValueOfEventUDPMulticast Method

        7. DUT: return the value of step 5

        8. TESTER: deactivate the DUTs ETS client Service mode by the method clientServiceDeactivate


    Expected Result
    ---------------

        | DUT: starts sending FindService messages
        | DUT: sends SubscribeEventgroup Message
        | DUT: return the value of step 5


    Test Result
    ---------------

        `SOMEIP_ETS_104`_


.. test_spec:: SD_ClientServiceGetLastValueOfEventUDPUnicast
    :id: SOMEIP_ETS_105
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester activates the clietnService Mode on the DUT, checks it's Behaviour and triggers it to subscribe to it. After that, it sends it a UINT8 UDP unicast Event, to the IP and Port the DUT indicated with his SubscribeEventgroup Message, valued as 0x08.
        This Value has to be returned by the DUT once the Tester triggers the clientServiceGetLastValueOfEventUDPUnicast Method, after this, the clientService Mode is deactivated on the DUT.


    Test Steps
    ----------

        1. TESTER: activate the DUTs ETS client Service mode by the method clientServiceActivate

        2. DUT: starts sending FindService messages

        3. TESTER: Send OfferService Messages

        4. DUT: sends SubscribeEventgroup Message

        5. TESTER: send a UINT8 UDP Event, to the IP and Port the DUT indicated with its SubscribeEventgroup Message, valued as 0x08

        6. TESTER: trigger the clientServiceGetLastValueOfEventUDPUnicast Method

        7. DUT: return the value of step 5

        8. TESTER: deactivate the DUTs ETS client Service mode by the method clientServiceDeactivate


    Expected Result
    ---------------

        | DUT: starts sending FindService messages
        | DUT: sends SubscribeEventgroup Message
        | DUT: return the value of step 5


    Test Result
    ---------------

        `SOMEIP_ETS_105`_


.. test_spec:: SD_ClientServiceSubscribeEventgroup
    :id: SOMEIP_ETS_106
    :status: accecpted
    :tests:

    Test Design
    -----------

        Client Mode is activated on the DUT and it has to subscribe to the Tester.


    Test Steps
    ----------

        1. TESTER: activate the DUTs ETS client Service mode by the method clientServiceActivate

        2. DUT: starts sending FindService messages

        3. TESTER: Send clientServiceSubscribeEventgroup Message

        4. TESTER: send OfferService Messages offering the ETS service

        5. DUT: sends SubscribeEventgroup Message to subscribe to the ETS service

        6. TESTER: deactivate the DUTs ETS client Service mode by the method clientServiceDeactivate


    Expected Result
    ---------------

        | DUT: starts sending FindService messages
        | DUT: sends SubscribeEventgroup Message to subscribe to the ETS service


    Test Result
    ---------------

        `SOMEIP_ETS_106`_


.. test_spec:: SD_Consider_Entries_Order
    :id: SOMEIP_ETS_107
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester initially subscribes to the DUT and then sends a Message containing two Entries: A SubscribeEventgroup with TTL 0 and normal SubscribeEventgroup.
        The Testcases awaits the DUT first to delete the Tester from the List of subscribed Entities and then an SubscribeEventgroupAck (in this order) for the SubscribeEventgroup, this one should be followed by the initial Fields for the subscribed Eventgroup (0x05).


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message to subscribe to Eventgroup 0x05

        2. DUT: sends SubscribeEventgroupAck and the initial Events

        3. TESTER: Send SD Message containing two Entries:

            - StopSubscribeEventgroup Entry (TTL = 0) for Eventgroup 0x05
            - SubscribeEventgroup Entry for Eventgroup 0x05 (to re-subscribe)

        4. DUT: sends SubscribeEventgroupAck and the initial Events again (corresponding to the re-subscription)


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck and the initial Events
        | DUT: sends SubscribeEventgroupAck and the initial Events again (corresponding to the re-subscription)


    Test Result
    ---------------

        `SOMEIP_ETS_107`_


.. test_spec:: SD_Deregister_from_Eventgroup
    :id: SOMEIP_ETS_108
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes and unsubscribes. Right after having received the Initial Events corresponding to the SubscribeEventgroup the Tester tries to trigger the TestEventUINT8 and expects the DUT to ignore the Trigger since the initial Subscription is not active anymore.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message to subscribe to Eventgroup 0x05

        2. DUT: sends SubscribeEventgroupAck and the initial Events

        3. TESTER: Send StopSubscribeEventgroup message for Eventgroup 0x05

        4. TESTER: by using the method TestEventUINT8 trigger the DUT to send a corresponding Event

        5. DUT: does not send the Event as the initial subscription is not active anymore


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck and the initial Events
        | DUT: does not send the Event as the initial subscription is not active anymore


    Test Result
    ---------------

        `SOMEIP_ETS_108`_


.. test_spec:: SD_Do_not_specify_a_port
    :id: SOMEIP_ETS_109
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message without indicating a Port in the Endpoint Options. This should lead the DUT to reject the whole Message.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message without specifying a port in the Endpoint option (port number is 0)

        2. DUT: sends SubscribeEventgroupNack to reject the subscription attempt


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNack to reject the subscription attempt


    Test Result
    ---------------

        `SOMEIP_ETS_109`_


.. test_spec:: SD_Do_not_specify_IPv4_Adress
    :id: SOMEIP_ETS_110
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message which does not indicate IPv4 Addresses in the Endpoint Options (since this is not possible without malforming the message, the transmitted IP is 32.0.0.0), this should lead the DUT to reject the Message and answer with a SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message without specifying a valid IP address in the Endpoint option

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNack to reject the subscription attempt


    Test Result
    ---------------

        `SOMEIP_ETS_110`_


.. test_spec:: SD_Empty_Entries_Array
    :id: SOMEIP_ETS_111
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message which states a total length of Zero for the Entries Array, though it should not be interpreted and completely ignored.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with Entries Array length zero

        2. DUT: ignores the SubscribeEventgroup message (shows no reaction)


    Expected Result
    ---------------

        DUT: ignores the SubscribeEventgroup message (shows no reaction)


    Test Result
    ---------------

        `SOMEIP_ETS_111`_


.. test_spec:: SD_Empty_Option
    :id: SOMEIP_ETS_112
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends SubscribeEventgroup with IPv4Option length = 0. The DUT shall respond SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message for DefaultEventgroup with options array length = 0

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Test Result
    ---------------

        `SOMEIP_ETS_112`_


.. test_spec:: SD_Empty_Options_Array
    :id: SOMEIP_ETS_113
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends SubscribeEventgroup with IPv4Option length = 0. The DUT shall respond SubscribeEventgroupNAck.


    Test Steps
    ----------

        3. TESTER: send SubscribeEventgroup message for DefaultEventgroup with options array length = 0

        4. DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Test Result
    ---------------

        `SOMEIP_ETS_113`_


.. test_spec:: SD_Entries_Length_wrong_combined
    :id: SOMEIP_ETS_114
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends SubscribeEventgroup with two correct Entries but a shortened Entries Array length. The DUT shall respond SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message for DefaultEventgroup with two correct Entries but a shortened Entries Array length

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Test Result
    ---------------

        `SOMEIP_ETS_114`_


.. test_spec:: SD_Entry_references_more_options_than_exist
    :id: SOMEIP_ETS_115
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends SubscribeEventgroup with more option references than existing options. The DUT shall respond SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message for DefaultEventgroup with more option references than existing options

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Test Result
    ---------------

        `SOMEIP_ETS_115`_


.. test_spec:: SD_Entry_references_non_existing_option_type
    :id: SOMEIP_ETS_116
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends SubscribeEventgroup with unknown Option type (0x77). The DUT shall respond SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message for DefaultEventgroup with unknown Option type (0x77).

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription attempt


    Test Result
    ---------------

        `SOMEIP_ETS_116`_


.. test_spec:: SD_Entry_references_options_of_same_kind
    :id: SOMEIP_ETS_117
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends SubscribeEventgroup with two options of the same type. The DUT shall respond SubscribeEventgroupNAck or ignore the request.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message for DefaultEventgroup with two options of the same type

        2. DUT: may send SubscribeEventgroupNAck to reject the subscription attempt or may ignore the request


    Expected Result
    ---------------

        DUT: may send SubscribeEventgroupNAck to reject the subscription attempt or may ignore the request


    Test Result
    ---------------

        `SOMEIP_ETS_117`_


.. test_spec:: SD_Ignore_Options_in_FindService
    :id: SOMEIP_ETS_118
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends 10 FindService messages with IPv4 Endpoint Option. The DUT shall ignore the options and respond with at least one unicast OfferService message.


    Test Steps
    ----------

        1. TESTER: send 10 FindService messages with IPv4 Endpoint Option in 100ms intervals

        2. DUT: sends at least one unicast OfferService message


    Expected Result
    ---------------

        DUT: sends at least one unicast OfferService message


    Test Result
    ---------------

        `SOMEIP_ETS_118`_


.. test_spec:: SD_Indicate_wrong_l4proto_param
    :id: SOMEIP_ETS_119
    :status: accecpted
    :tests:

    Test Design
    -----------

        The SubscribeEventgroup Message sent by the Tester refers to an IPv4Endpoint Option with a wrong l4proto Parameter (neither UDP or TCP), since this way not all needed Endpoint Options are present in a correct way the Message has to be rejected with a SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message referencing an IPv4Endpoint Option with a wrong l4proto Parameter

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends at least one unicast OfferService message


    Test Result
    ---------------

        `SOMEIP_ETS_119`_


.. test_spec:: SD_Initial_Events_after_Subscribe_with_alternate_IPs
    :id: SOMEIP_ETS_120
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to answer the Testers SubscribeEvengroup Message with a SubscribeEventgroupAck and immediatelly after send out the corresponding Initial Fields for the Subscribed Eventgroup to the destination stated in the SubscribeEventgroup Endpoint Option.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message referencing an IPv4Endpoint Option which differs from the Testers IP and Port.

        2. DUT: sends SubscribeEventgroupAck to the DUT’s IP address and Port

        3. DUT: sends the initial fields to the IP address and Port given in the Endpoint option of the request


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck to the DUT’s IP address and Port
        | DUT: sends the initial fields to the IP address and Port given in the Endpoint option of the request


    Test Result
    ---------------

        `SOMEIP_ETS_120`_


.. test_spec:: SD_Initial_Events_after_SubscribeEventgroup
    :id: SOMEIP_ETS_121
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to answer the Testers SubscribeEvengroup Message with a SubscribeEventgroupAck and immediatelly after send out the corresponding Initial Fields for the Subscribed Eventgroup


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message for Eventgroup 0x05.

        2. DUT: sends SubscribeEventgroupAck

        3. DUT: sends the initial fields


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends the initial fields


    Test Result
    ---------------

        `SOMEIP_ETS_121`_


.. test_spec:: SD_Interface_Version
    :id: SOMEIP_ETS_122
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT has to answer indicating its Interface Version in the correct format.


    Test Steps
    ----------

        1. TESTER: trigger the Interface Version Getter method

        2. DUT: returns the method response


    Expected Result
    ---------------

        DUT: returns the method response


    Test Result
    ---------------

        `SOMEIP_ETS_122`_


.. test_spec:: SD_Length_of_Entry_Array_longer_than_message_allows
    :id: SOMEIP_ETS_123
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message whos Entry Array Length exceeds the Message total Length and so the Message should be unrecognizable for the DUT or at least too damaged to be answered with a SubscribeEventgroupAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message with an Entry Array length exceeding the total Length of the message

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_123`_


.. test_spec:: SD_Length_of_Entry_Array_too_long
    :id: SOMEIP_ETS_124
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Message's Entry Array Length does not exceed the Message total Length but goes far beyond its normal Limit and so the Message turns defect and must be rejected by the DUT.


    Test Steps
    ----------

        3. TESTER: send SubscribeEventgroup message with an Entry Array length exceeding the total Length of the message by at least 20 Bytes

        4. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_124`_


.. test_spec:: SD_Length_of_Entry_Array_too_short
    :id: SOMEIP_ETS_125
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message with an Entry Array Length shorter than it should be based on the Length indicated by each Option.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup message with an Entry Array Length less than the sum of the Lengths indicated by each Option

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_125`_


.. test_spec:: SD_Multicast_FindService
    :id: SOMEIP_ETS_127
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT receives 10 Multicast FindService Messages every 100ms asking for a valid Service/Instance-ID (depending on the DUT). The DUT has to answer using a Unicast OfferService for this Service/Instance-ID.


    Test Steps
    ----------

        1. TESTER: send 10 Multicast FindService messages in an interval of 100ms requesting a valid Service/Instance-ID (depending on the DUT).

        2. DUT: responses with at least one unicast OfferService message


    Expected Result
    ---------------

        DUT: responses with at least one unicast OfferService message


    Test Result
    ---------------

        `SOMEIP_ETS_127`_


.. test_spec:: SD_Multicast_FindService_Major_Minor_Version_set_to_all
    :id: SOMEIP_ETS_128
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT receives both 10 multicast FindService Requests with Major Version and later with a Minor Version set to 0xFF (all of them in 100ms intervals) and is expected to answer each one of them with at least one unicast OfferService Message.


    Test Steps
    ----------

        1. TESTER: send 10 Multicast FindService messages in an interval of 100ms with Major Version set to 0xFF (Minor Version set to Default value)

        2. DUT: responses with at least one unicast OfferService message

        3. TESTER: send 10 Multicast FindService messages in an interval of 100ms with Minor Version set to 0xFFFFFFFF (Major Version set to Default value)

        4. DUT: responses with at least one unicast OfferService message


    Expected Result
    ---------------

        | DUT: responses with at least one unicast OfferService message
        | DUT: responses with at least one unicast OfferService message


    Test Result
    ---------------

        `SOMEIP_ETS_128`_


.. test_spec:: SD_Multicast_FindService_with_unicast_Flag_to_0
    :id: SOMEIP_ETS_130
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT receives a multicast FindService Request with its Unicast Flag set to 0 and is expected to ignore this flag and to answer with a unicast OfferService Message.


    Test Steps
    ----------

        1. TESTER: send a Multicast FindService message with Unicast Flag set to 0

        2. DUT: sends a unicast OfferService Message


    Expected Result
    ---------------

        DUT: sends a unicast OfferService Message


    Test Result
    ---------------

        `SOMEIP_ETS_130`_


.. test_spec:: SD_Option_Length_ends_past_Options_Array_Var_A
    :id: SOMEIP_ETS_134
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message whose Option's Length surpasses the total Length indicated for the options Array and so the Message must be answered with an SubscribeEventgroupNAck or not answered at all.
        In Variant A of this testCase, the total length indicated in the SOME/IP Header is slightly shortened from 60 to 48 Bytes in order to cut the Options Array and make this one look shorter than it really is.
        The Length of the Option Array is cut in the same order as in the SOME/IP Header (lossing also 12 Bytes, from 24 to 12), only the Option's individual Length fields are correct.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with an actual Option Length greater than the indicated options Array length.

        2. TESTER: sends SubscribeEventgroupNAck to reject the subscription request or ignores the request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request or ignores the request


    Test Result
    ---------------

        `SOMEIP_ETS_134`_


.. test_spec:: SD_Option_Length_ends_past_Options_Array_Var_B
    :id: SOMEIP_ETS_135
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message whose Options has a Length which surpasses the Length indicated for the Options Array and so the Message must be answered with an SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with an actual Option Length greater than the indicated options Array length.

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request or ignores the request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request or ignores the request


    Test Result
    ---------------

        `SOMEIP_ETS_135`_


.. test_spec:: SD_Option_Length_shorter_GT_0_as_specified_for_type
    :id: SOMEIP_ETS_136
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message with a UDP Option Length less than specified for the Type (4 Bytes instead of 9). The Message must be answered with an SubscribeEventgroupNAck or be fully ignored.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with UDP Option Length less than specified for the Type (4 Bytes instead of 9)

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request or ignores the request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request or ignores the request


    Test Result
    ---------------

        `SOMEIP_ETS_136`_


.. test_spec:: SD_Option_shorter_with_unaligned_next_option
    :id: SOMEIP_ETS_137
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message which first Option has a Length of 14 Bytes and the second one of 4 Bytes, both are wrong sized but the total expected Length for the Options Array is appearantly kept since the missing bytes are deleted from the UDP option and added as dummy bytes at the end of the TCP option.
        The total SOME/IP length is kept at 60 and the missing bytes from the options array are replenished with dummy bytes.
        The DUT has to answer this Message with a SubscribeEventgroupNAck, since this change in the Option Sizes disrupts them and should turn them useless.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - TCP endpoint option length = 14 bytes (append dummy bytes)
            - UDP endpoint option length = 4 bytes (cut to 4 bytes)

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_137`_


.. test_spec:: SD_Options_Array_longer_than_message_allows
    :id: SOMEIP_ETS_138
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message which stated Options Array Length is longer than the Message itself (Option Array Length is 0x28 instead of 0x18).
        The DUT shall return SubscribeEventgroupAck. Due to AUTOSAR compatibility purposes it is also allowed to ignore the message.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - Options Array Length > actual length

        2. DUT: sends SubscribeEventgroupAck message or ignore the reuqest


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupAck message or ignore the reuqest


    Test Result
    ---------------

        `SOMEIP_ETS_138`_


.. test_spec:: SD_Options_Array_too_short
    :id: SOMEIP_ETS_139
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message which Options Array Length is shorter than required (2 Bytes instead of the original 24). The Message must be answered with SubscribeEventgroupNAck since the required Options for this Entry are not accesible anymore.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - Options Array Length < actual length

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_139`_


.. test_spec:: SD_Request_non_existing_EventgroupID
    :id: SOMEIP_ETS_140
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message requesting a non existing Eventgroup-ID. The Message must be answered with SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - non existing Eventgroup-ID

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_140`_


.. test_spec:: SD_Request_non_existing_InstanceID
    :id: SOMEIP_ETS_141
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message requesting a non existing Instance-ID. The Message must be answered with an SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - non existing Instance-ID

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_141`_


.. test_spec:: SD_Request_non_existing_Major_Version
    :id: SOMEIP_ETS_142
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message requesting a non existing Major Version. The Message must be answered with an SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - non existing Major Version

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_142`_


.. test_spec:: SD_Request_non_existing_ServiceID
    :id: SOMEIP_ETS_143
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message requesting a non existing ServiceID. The Message must be answered with an SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - non existing ServiceID

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_143`_


.. test_spec:: SD_Reserved_Field_Endpoint_Option_set
    :id: SOMEIP_ETS_144
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message with the reserved Fields of the Endpoint Options set. The Message must be answered with SubscribeEventgroupAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - reserved Fields of the Endpoint Options set

        2. DUT: ignores the reserved fields and sends SubscribeEventgroupAck


    Expected Result
    ---------------

        DUT: ignores the reserved fields and sends SubscribeEventgroupAck


    Test Result
    ---------------

        `SOMEIP_ETS_144`_


.. test_spec:: SD_ResetInterface
    :id: SOMEIP_ETS_146
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester gets the TestFieldUINT8 Value hold by the DUT and stores it, later it sets a new, different, one. For both Requests the Tester expects an answer which is checked against the SOME/IP Specifications.
        Once this Preparations are taken, the Tester triggers the DUT to reset and after waiting 3 Seconds for the Reset to complete, it asks again for the TestFieldUINT8 Value, expecting it to be at least different from the one he set before the Reset.


    Test Steps
    ----------

        1. TESTER: get the TestFieldUINT8 Value hold by the DUT and store it

        2. DUT: returns the value

        3. TESTER: set a new different value

        4. DUT: returns the value

        5. TESTER: trigger the DUT to reset

        6. TESTER: ask again for the TestFieldUINT8 Value

        7. DUT: returns the value which shall be at least different from the one he set before the Reset


    Expected Result
    ---------------

        | DUT: returns the value
        | DUT: returns the value
        | DUT: returns the value which shall be at least different from the one he set before the Reset


    Test Result
    ---------------

        `SOMEIP_ETS_146`_


.. test_spec:: SD_Send_triggerEventUINT8_Eventgroup_2
    :id: SOMEIP_ETS_147
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup and triggers the DUT to send TestEventUINT8 events afterwards. The DUT shall acknowledge the subscription and send the field events to the IP address und port indicated by the Endpoint Option in the subscription request.


    Test Steps
    ----------

        8. TESTER: send SubscribeEventgroup Message for Eventgroup 0x02

        9. DUT: sends SubscribeEventgroupAck

        10. TESTER: trigger the method triggerEventUINT8

        11. DUT: sends the field TestEventUINT8 to the IP and port indicated in the Endpoint Option of the request


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends the field TestEventUINT8 to the IP and port indicated in the Endpoint Option of the request


    Test Result
    ---------------

        `SOMEIP_ETS_147`_


.. test_spec:: SD_Send_triggerEventUINT8Array_Eventgroup_2
    :id: SOMEIP_ETS_148
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup and triggers the DUT to send TestEventUINT8Array events afterwards. The DUT shall acknowledge the subscription and send the field events to the IP address und port indicated by the Endpoint Option in the subscription request.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message for Eventgroup 0x02

        2. DUT: sends SubscribeEventgroupAck

        3. TESTER: trigger the method triggerEventUINT8Array

        4. DUT: sends the field TestEventUINT8Array to the IP and port indicated in the Endpoint Option of the request


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends the field TestEventUINT8Array to the IP and port indicated in the Endpoint Option of the request


    Test Result
    ---------------

        `SOMEIP_ETS_148`_


.. test_spec:: SD_Send_triggerEventUINT8E2E_Eventgroup_2
    :id: SOMEIP_ETS_149
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup and triggers the DUT to send TestEventUINT8E2E events afterwards. The DUT shall acknowledge the subscription and send the field events to the IP address und port indicated by the Endpoint Option in the subscription request.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message for Eventgroup 0x02

        2. DUT: sends SubscribeEventgroupAck

        3. TESTER: trigger the method triggerEventUINT8E2E

        4. DUT: sends the field TestEventUINT8E2E to the IP and port indicated in the Endpoint Option of the request


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends the field TestEventUINT8E2E to the IP and port indicated in the Endpoint Option of the request


    Test Result
    ---------------

        `SOMEIP_ETS_149`_


.. test_spec:: SD_Send_triggerEventUINT8Multicast_Eventgroup_6
    :id: SOMEIP_ETS_150
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup and triggers the DUT to send TestEventUINT8Multicast events afterwards. The DUT shall acknowledge the subscription and send the field events to the IP address und port indicated by the Endpoint Option in the subscription request.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message for Eventgroup 0x06

        2. DUT: sends SubscribeEventgroupAck

        3. TESTER: trigger the method trigger triggerUINT8Multicast

        4. DUT: sends the field TestEventUINT8Multicast to the IP and port indicated in the Endpoint Option of the request


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends the field TestEventUINT8Multicast to the IP and port indicated in the Endpoint Option of the request


    Test Result
    ---------------

        `SOMEIP_ETS_150`_


.. test_spec:: SD_Send_triggerEventUINT8Reliable_Eventgroup_2
    :id: SOMEIP_ETS_151
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup and triggers the DUT to send TestEventUINT8Reliable events afterwards. The DUT shall acknowledge the subscription and send the field events to the IP address und port indicated by the Endpoint Option in the subscription request.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message for Eventgroup 0x02

        2. DUT: sends SubscribeEventgroupAck

        3. TESTER: trigger the method triggerEventUINT8Reliable

        4. DUT: sends the field TestEventUINT8Reliable to the IP and port indicated in the Endpoint Option of the request


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends the field TestEventUINT8Reliable to the IP and port indicated in the Endpoint Option of the request


    Test Result
    ---------------

        `SOMEIP_ETS_151`_


.. test_spec:: SD_Session_ID_is_one_after_wrapping
    :id: SOMEIP_ETS_152
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends lots of FindService Messages in order to observe the session id incrementation and wrap-around of the OfferService responses. After wrap-around the session id has to start from 1.


    Test Steps
    ----------

        1. TESTER: send lots of FindService Messages

        2. DUT: responses with OfferService messages and starts with session id 1 after wrap-around


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: responses with OfferService messages and starts with session id 1 after wrap-around


    Test Result
    ---------------

        `SOMEIP_ETS_152`_


.. test_spec:: SD_SOMEIP_Length_shorter_as_expected
    :id: SOMEIP_ETS_153
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup with wrong parameters in the request:
        SOME/IP Length is less than the actual length.
        The DUT shall reject the request with SubscribeEventgroupNAck or may ignore the request.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - SOME/IP Length is less than the actual length

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request or ignores the request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request or ignores the request


    Test Result
    ---------------

        `SOMEIP_ETS_153`_


.. test_spec:: SD_Specify_an_unexisting_IPv4_Address
    :id: SOMEIP_ETS_154
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup with wrong parameters in the request:
        Invalid IPv4 Address in the EndpointOption.
        The DUT shall reject the request with SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - Invalid IPv4 Address in the EndpointOption

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_154`_


.. test_spec:: SD_Subscribe_after_StopSubscribe
    :id: SOMEIP_ETS_155
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup, unsubscribes und subscribes again.
        The DUT shall confirm the first subscription, accept the unsubscribe message and react correctly to the re-subscription.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message

        2. DUT: sends SubscribeEventgroupAck

        3. TESTER: send StopSubscribeEventgroup Message

        4. DUT: sends SubscribeEventgroupAck and sends all releated initial fields


    Expected Result
    ---------------

        | DUT: sends SubscribeEventgroupAck
        | DUT: sends SubscribeEventgroupAck and sends all releated initial fields


    Test Result
    ---------------

        `SOMEIP_ETS_155`_


.. test_spec:: SD_SubscribeEventgroup_with_unallowed_option_ip
    :id: SOMEIP_ETS_162
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup with wrong parameters in the request:
        Invalid IPv4 Address in the EndpointOption (IP address = IP address of the DUT).
        The DUT shall reject the request with SubscribeEventgroupNAck.


    Test Steps
    ----------

        1. TESTER: send SubscribeEventgroup Message with

            - Invalid IPv4 Address in the EndpointOption

        2. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_162`_


.. test_spec:: SD_SuspendInterface
    :id: SOMEIP_ETS_163
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester retrieves the TestFieldUINT8 Value the DUT has before the Suspension and sets a new one, for both Requests it expects a valid Answer. After that, the SuspendInterface Request is sent to the DUT and two conditions are expected:

            - First, during the suspension time, which must least as long as the suspendInterface Message stated in his Options, the DUT should not send out any kind of Message. It should notify this by sending out a StopOfferService Message.
            - Second, after the Suspension finished, the Getter is called again and the Value returned must not be the same as set by the Tester before the Suspension since after the suspension Time, the Interface is expected not to reset.


    Test Steps
    ----------

        1. TESTER: trigger the DUT to send the field TestFieldUINT8 by using the method Getter

        2. DUT: returns the field TestFieldUINT8

        3. TESTER: set a new value for the field TestFieldUINT8 by using the method Setter

        4. DUT: returns the field TestFieldUINT8 with the value set by the Tester in step 3

        5. TESTER: send the SuspendInterface Request

        6. DUT: should not send out any kind of Message during the suspension time. It should notify this by sending out a StopOfferService Message.

        7. TESTER: after the Suspension finished call Getter again

        8. DUT: returns the value. Value returned must not be the same as set by the Tester before the Suspension


    Expected Result
    ---------------

        | DUT: returns the field TestFieldUINT8
        | DUT: returns the field TestFieldUINT8 with the value set by the Tester in step 3
        | DUT: should not send out any kind of Message during the suspension time. It should notify this by sending out a StopOfferService Message.
        | DUT: returns the value. Value returned must not be the same as set by the Tester before the Suspension


    Test Result
    ---------------

        `SOMEIP_ETS_163`_


.. test_spec:: SD_SubscribeEventgroup_with_unallowed_option_ip_2
    :id: SOMEIP_ETS_164
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester subscribes to an Eventgroup with wrong parameters in the request:
        Invalid IPv4 Address in the EndpointOption (IP address = 111.111.111.111).
        The DUT shall reject the request with SubscribeEventgroupNAck.


    Test Steps
    ----------

        3. TESTER: send SubscribeEventgroup Message with

            - Invalid IPv4 Address in the EndpointOption

        4. DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Expected Result
    ---------------

        DUT: sends SubscribeEventgroupNAck to reject the subscription request


    Test Result
    ---------------

        `SOMEIP_ETS_164`_


.. test_spec:: SD_TestFieldUINT8
    :id: SOMEIP_ETS_166
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester triggers the DUT to send the field TestFieldUINT8 by using the methods Getter and Setter. The DUT shall respond correctly.


    Test Steps
    ----------

        1. TESTER: trigger the DUT to send the field TestFieldUINT8 by using the method Getter

        2. DUT: returns the field TestFieldUINT8

        3. TESTER: set a new value for the field TestFieldUINT8 by using the method Setter

        4. DUT: returns the field TestFieldUINT8 with the value set by the Tester in step 3


    Expected Result
    ---------------

        | DUT: returns the field TestFieldUINT8
        | DUT: returns the field TestFieldUINT8 with the value set by the Tester in step 3


    Test Result
    ---------------

        `SOMEIP_ETS_166`_


.. test_spec:: SD_TestFieldUINT8Array
    :id: SOMEIP_ETS_167
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester triggers the DUT to send the field TestFieldUINT8Array by using the methods Getter and Setter. The DUT shall respond correctly.


    Test Steps
    ----------

        1. TESTER: trigger the DUT to send the field TestFieldUINT8Array by using the method Getter

        2. DUT: returns the field TestFieldUINT8Array

        3. TESTER: set a new value for the field TestFieldUINT8Array by using the method Setter

        4. DUT: returns the field TestFieldUINT8Array with the value set by the Tester in step 3


    Expected Result
    ---------------

        | DUT: returns the field TestFieldUINT8Array
        | DUT: returns the field TestFieldUINT8Array with the value set by the Tester in step 3


    Test Result
    ---------------

        `SOMEIP_ETS_167`_


.. test_spec:: SD_TestFieldUINT8Reliable
    :id: SOMEIP_ETS_168
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester triggers the DUT to send the field TestFieldUINT8Reliable by using the methods Getter and Setter. The DUT shall respond correctly.


    Test Steps
    ----------

        1. TESTER: trigger the DUT to send the field TestFieldUINT8Reliable by using the method Getter

        2. DUT: returns the field TestFieldUINT8Reliable

        3. TESTER: set a new value for the field TestFieldUINT8Reliable by using the method Setter

        4. DUT: returns the field TestFieldUINT8Reliable with the value set by the Tester in step 3


    Expected Result
    ---------------

        | DUT: returns the field TestFieldUINT8Reliable
        | DUT: returns the field TestFieldUINT8Reliable with the value set by the Tester in step 3


    Test Result
    ---------------

        `SOMEIP_ETS_168`_


.. test_spec:: SD_ Unicast_FindService
    :id: SOMEIP_ETS_171
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester requests a service the DUT offers by sending several unicast FindService messages. The DUT shall respond with at least one unicast OfferService message.


    Test Steps
    ----------

        1. TESTER: send several unicast FindService messages to request a service the DUT offers

        2. DUT: sends at least one unicast OfferService message


    Expected Result
    ---------------

        DUT: sends at least one unicast OfferService message


    Test Result
    ---------------

        `SOMEIP_ETS_171`_


.. test_spec:: SD_Unicast_SubscribeEventgroup
    :id: SOMEIP_ETS_172_SOMEIP_ETS_173
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a unicast subscription request and expects the DUT to send a unicast subscription acknowledgement in response.


    Test Steps
    ----------

        1. TESTER: send unicast subscribeEventgroup indicating the Option settings:

            - index1stOptions = 0
            - index2ndOptions = 1
            - numOfOptions1 = 1
            - numOfOptions2 = 1

        2. DUT: sends unicast subscribeEventgroupAck

        3. TESTER: send subscribeEventgroup indicating a deviating Endpoint Option configuration:

            - index1stOptions = 0
            - index2ndOptions = 0
            - numOfOptions1 = 2
            - numOfOptions2 = 0

        4. DUT: sends unicast subscribeEventgroupAck


    Expected Result
    ---------------

        | DUT: sends unicast subscribeEventgroupAck
        | DUT: sends unicast subscribeEventgroupAck


    Test Result
    ---------------

        `SOMEIP_ETS_173`_


.. test_spec:: SD_Unknown_Option_type
    :id: SOMEIP_ETS_174
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message referencing an unknown Option type, this turns useless one of the two Endpoint Options needed by the DUT (since the unknown one has to be ignored) and so the Message must be answered with a SubscribeEventgroupNAck Message.


    Test Steps
    ----------

        1. TESTER: send subscribeEventgroup with an unknown Option type

        2. DUT: sends subscribeEventgroupNAck


    Expected Result
    ---------------

        DUT: sends subscribeEventgroupNAck


    Test Result
    ---------------

        `SOMEIP_ETS_174`_


.. test_spec:: SD_ Unreferenced_option
    :id: SOMEIP_ETS_175
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message containing all needed Endpoint Options including a not needed Configuration Endpoint Option
        This last Option is not referenced and so the Message must be answered by the DUT with an SubscribeEventgroupAck.


    Test Steps
    ----------

        1. TESTER: send subscribeEventgroup containing all needed Endpoint Options including a not needed Configuration Endpoint Option

        2. DUT: sends subscribeEventgroupAck


    Expected Result
    ---------------

        DUT: sends subscribeEventgroupAck


    Test Result
    ---------------

        `SOMEIP_ETS_175`_


.. test_spec:: SD_Unused_data_after_Options_Array
    :id: SOMEIP_ETS_176
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT receives a unicast SubscribeEventgroup Request with unused Payload Data right after the Options Array (and which is included in the SOME/IP Length Field) and is expected to answer with a SubscribeEventgroupAck Message.
        The extra payload Data is 0x30303a3031.
        After that a second SubscribeEventgroup is sent which also includes the extra bytes at the end but does not count them to the messages's total length.


    Test Steps
    ----------

        1. TESTER: send subscribeEventgroup with unused Payload Data right after the Options Array (and which is included in the SOME/IP Length Field)

        2. DUT: sends subscribeEventgroupAck

        3. TESTER: send subscribeEventgroup with unused Payload Data right after the Options Array but not counted to the messages's total length

        4. DUT: sends subscribeEventgroupAck


    Expected Result
    ---------------

        | DUT: sends subscribeEventgroupAck
        | DUT: sends subscribeEventgroupAck


    Test Result
    ---------------

        `SOMEIP_ETS_176`_


.. test_spec:: SD_ Unused_data_after_Options_Array_wrong_length
    :id: SOMEIP_ETS_177
    :status: accecpted
    :tests:

    Test Design
    -----------

        The DUT receives a unicast SubscribeEventgroup Request with unused Payload Data, whos Length is not included in the SOME/IP Length Field, at the End and is expected to answer with an SubscribeEventgroupAck Message.


    Test Steps
    ----------

        1. TESTER: send subscribeEventgroup Request with unused Payload Data, whos Length is not included in the SOME/IP Length Field, at the end

        2. DUT: sends subscribeEventgroupAck


    Expected Result
    ---------------

        DUT: sends subscribeEventgroupAck


    Test Result
    ---------------

        `SOMEIP_ETS_177`_


.. test_spec:: Subscribe_using_wrong_SOMEIP_MessageID
    :id: SOMEIP_ETS_178
    :status: accecpted
    :tests:

    Test Design
    -----------

        The Tester sends a SubscribeEventgroup Message whose SOME/IP header uses a wrong Message-ID for Service Discovery, this should lead the DUT to reject the Message since it cannot be interpreted as a valid SOME/IP-SD.


    Test Steps
    ----------

        1. TESTER: send subscribeEventgroup Message whose SOME/IP header uses a wrong Message-ID for Service Discovery

        2. DUT: sends subscribeEventgroupNAck


    Expected Result
    ---------------

        DUT: sends subscribeEventgroupNAck


    Test Result
    ---------------

        `SOMEIP_ETS_178`_



TC8 Test Result by External Company
***********************************

.. csv-table::
   :header: "Test No", "Test Result", "Analysis result for failure"

   _`SOMEIPSRV_SETUP_01`, "pass", "  "
   _`SOMEIPSRV_SETUP_02`, "pass", "  "
   _`SOMEIPSRV_FORMAT_01`, "pass", "  "
   _`SOMEIPSRV_FORMAT_02`, "pass", "  "
   _`SOMEIPSRV_FORMAT_03`, "pass", "  "
   _`SOMEIPSRV_FORMAT_04`, "pass", "  "
   _`SOMEIPSRV_FORMAT_05`, "pass", "  "
   _`SOMEIPSRV_FORMAT_06`, "pass", "  "
   _`SOMEIPSRV_FORMAT_07`, "pass", "  "
   _`SOMEIPSRV_FORMAT_08`, "pass", "  "
   _`SOMEIPSRV_FORMAT_09`, "pass", "  "
   _`SOMEIPSRV_FORMAT_10`, "pass", "  "
   _`SOMEIPSRV_FORMAT_11`, "pass", "  "
   _`SOMEIPSRV_FORMAT_12`, "pass", "  "
   _`SOMEIPSRV_FORMAT_13`, "pass", "  "
   _`SOMEIPSRV_FORMAT_14`, "pass", "  "
   _`SOMEIPSRV_FORMAT_15`, "pass", "  "
   _`SOMEIPSRV_FORMAT_16`, "pass", "  "
   _`SOMEIPSRV_FORMAT_17`, "pass", "  "
   _`SOMEIPSRV_FORMAT_18`, "pass", "  "
   _`SOMEIPSRV_FORMAT_19`, "pass", "  "
   _`SOMEIPSRV_FORMAT_20`, "pass", "  "
   _`SOMEIPSRV_FORMAT_21`, "pass", "  "
   _`SOMEIPSRV_FORMAT_22`, "pass", "  "
   _`SOMEIPSRV_FORMAT_23`, "pass", "  "
   _`SOMEIPSRV_FORMAT_24`, "pass", "  "
   _`SOMEIPSRV_FORMAT_25`, "pass", "  "
   _`SOMEIPSRV_FORMAT_26`, "pass", "  "
   _`SOMEIPSRV_FORMAT_27`, "pass", "  "
   _`SOMEIPSRV_FORMAT_28`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_01`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_02`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_03`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_04`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_05`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_06`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_07`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_08`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_09`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_10`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_11`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_12`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_13`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_14`, "pass", "  "
   _`SOMEIPSRV_OPTIONS_15`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_01`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_02`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_03`, "fail", "Inconsistency of specs. (TC-8 test for NO AUTOSAR Spec && Implement specific spec)"
   _`SOMEIPSRV_SD_MESSAGE_04`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_05`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_06`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_07`, "fail", "Inconsistency of specs. (TC-8 test for NO AUTOSAR Spec && Implement specific spec)"
   _`SOMEIPSRV_SD_MESSAGE_08`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_09`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_10`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_11`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_12`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_13`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_14`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_15`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_16`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_17`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_18`, "pass", "  "
   _`SOMEIPSRV_SD_MESSAGE_19`, "pass", "  "
   _`SOMEIPSRV_SD_BEHAVIOR_01`, "pass", "  "
   _`SOMEIPSRV_SD_BEHAVIOR_02`, "pass", "  "
   _`SOMEIPSRV_SD_BEHAVIOR_03`, "fail", "Not supported yet"
   _`SOMEIPSRV_SD_BEHAVIOR_04`, "fail", "Not supported yet"
   _`SOMEIPSRV_SD_BEHAVIOR_05`, "pass", "  "
   _`SOMEIPSRV_SD_BEHAVIOR_06`, "pass", "  "
   _`SOMEIPSRV_BASIC_01`, "pass", "  "
   _`SOMEIPSRV_BASIC_02`, "pass", "  "
   _`SOMEIPSRV_BASIC_03`, "pass", "  "
   _`SOMEIPSRV_ONWIRE_01`, "pass", "  "
   _`SOMEIPSRV_ONWIRE_02`, "pass", "  "
   _`SOMEIPSRV_ONWIRE_03`, "pass", "  "
   _`SOMEIPSRV_ONWIRE_04`, "pass", "  "
   _`SOMEIPSRV_ONWIRE_05`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIPSRV_ONWIRE_06`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIPSRV_ONWIRE_07`, "pass", "  "
   _`SOMEIPSRV_ONWIRE_08`, "pass", "  "
   _`SOMEIPSRV_ONWIRE_09`, "fail", "Inconsistency of specs. (TC-8  != SOMEIP(SD) PRS)"
   _`SOMEIPSRV_ONWIRE_10`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIPSRV_ONWIRE_11`, "pass", "  "
   _`SOMEIPSRV_ONWIRE_12`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIPSRV_RPC_01`, "pass", "  "
   _`SOMEIPSRV_RPC_02`, "pass", "  "
   _`SOMEIPSRV_RPC_03`, "pass", "  "
   _`SOMEIPSRV_RPC_04`, "pass", "  "
   _`SOMEIPSRV_RPC_05`, "pass", "  "
   _`SOMEIPSRV_RPC_06`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIPSRV_RPC_07`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIPSRV_RPC_08`, "pass", "  "
   _`SOMEIPSRV_RPC_09`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIPSRV_RPC_10`, "pass", "  "
   _`SOMEIPSRV_RPC_11`, "pass", "  "
   _`SOMEIPSRV_RPC_12`, "pass", "  "
   _`SOMEIPSRV_RPC_13`, "pass", "  "
   _`SOMEIPSRV_RPC_14`, "pass", "  "
   _`SOMEIPSRV_RPC_15`, "pass", "  "
   _`SOMEIPSRV_RPC_16`, "pass", "  "
   _`SOMEIPSRV_RPC_17`, "pass", "  "
   _`SOMEIPSRV_RPC_18`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIPSRV_RPC_19`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIPSRV_RPC_20`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIP_ETS_01`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIP_ETS_02`, "fail", "Inconsistency of specs. (TC-8  != SOMEIP(SD) PRS)"
   _`SOMEIP_ETS_03`, "pass", "  "
   _`SOMEIP_ETS_04`, "pass", "  "
   _`SOMEIP_ETS_05`, "pass", "  "
   _`SOMEIP_ETS_07`, "pass", "  "
   _`SOMEIP_ETS_08`, "pass", "  "
   _`SOMEIP_ETS_09`, "pass", "  "
   _`SOMEIP_ETS_12`, "fail", "Not supported yet"
   _`SOMEIP_ETS_13`, "pass", "  "
   _`SOMEIP_ETS_14`, "fail", "Not supported yet"
   _`SOMEIP_ETS_15`, "pass", "  "
   _`SOMEIP_ETS_19`, "pass", "  "
   _`SOMEIP_ETS_21`, "pass", "  "
   _`SOMEIP_ETS_22`, "pass", "  "
   _`SOMEIP_ETS_25`, "pass", "  "
   _`SOMEIP_ETS_27`, "pass", "  "
   _`SOMEIP_ETS_28`, "pass", "  "
   _`SOMEIP_ETS_29`, "pass", "  "
   _`SOMEIP_ETS_30`, "pass", "  "
   _`SOMEIP_ETS_31`, "pass", "  "
   _`SOMEIP_ETS_32`, "pass", "  "
   _`SOMEIP_ETS_33`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIP_ETS_34`, "pass", "  "
   _`SOMEIP_ETS_35`, "pass", "  "
   _`SOMEIP_ETS_36`, "fail", "Inconsistency of specs. (TC-8  != SOMEIP(SD) PRS)"
   _`SOMEIP_ETS_37`, "pass", "  "
   _`SOMEIP_ETS_38`, "pass", "  "
   _`SOMEIP_ETS_39`, "fail", "Not supported yet"
   _`SOMEIP_ETS_40`, "fail", "Not supported yet"
   _`SOMEIP_ETS_41`, "fail", "Not supported yet"
   _`SOMEIP_ETS_42`, "fail", "Not supported yet"
   _`SOMEIP_ETS_43`, "fail", "Not supported yet"
   _`SOMEIP_ETS_44`, "fail", "Not supported yet"
   _`SOMEIP_ETS_45`, "fail", "Not supported yet"
   _`SOMEIP_ETS_46`, "fail", "Not supported yet"
   _`SOMEIP_ETS_47`, "fail", "Not supported yet"
   _`SOMEIP_ETS_48`, "pass", "  "
   _`SOMEIP_ETS_49`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIP_ETS_50`, "fail", "Inconsistency of specs. (TC-8  != SOMEIP(SD) PRS)(TC-8  != COM SWS)"
   _`SOMEIP_ETS_51`, "fail", "Inconsistency of specs. (TC-8  != COM SWS)"
   _`SOMEIP_ETS_52`, "fail", "Inconsistency of specs. (TC-8  != COM SWS)"
   _`SOMEIP_ETS_53`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIP_ETS_54`, "fail", "Inconsistency of specs. (TC-8  != COM SWS)"
   _`SOMEIP_ETS_55`, "fail", "Inconsistency of specs. (TC-8  != COM SWS)"
   _`SOMEIP_ETS_58`, "pass", "  "
   _`SOMEIP_ETS_59`, "pass", "  "
   _`SOMEIP_ETS_60`, "pass", "  "
   _`SOMEIP_ETS_61`, "pass", "  "
   _`SOMEIP_ETS_63`, "fail", "Not supported yet"
   _`SOMEIP_ETS_64`, "fail", "Not supported yet"
   _`SOMEIP_ETS_65`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIP_ETS_66`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIP_ETS_67`, "pass", "  "
   _`SOMEIP_ETS_68`, "pass", "  "
   _`SOMEIP_ETS_69`, "pass", "  "
   _`SOMEIP_ETS_70`, "fail", "Inconsistency of specs. (TC-8  != SOMEIP(SD) PRS)(TC-8  != COM SWS)"
   _`SOMEIP_ETS_71`, "fail", "Inconsistency of specs. (TC-8  != SOMEIP(SD) PRS)(TC-8  != COM SWS)"
   _`SOMEIP_ETS_72`, "fail", "Inconsistency of specs. (TC-8 == SOMEIP(SD) PRS != COM SWS))"
   _`SOMEIP_ETS_73`, "fail", "Not supported yet"
   _`SOMEIP_ETS_74`, "pass", "  "
   _`SOMEIP_ETS_75`, "pass", "  "
   _`SOMEIP_ETS_76`, "pass", "  "
   _`SOMEIP_ETS_77`, "pass", "  "
   _`SOMEIP_ETS_78`, "pass", "  "
   _`SOMEIP_ETS_81`, "pass", "  "
   _`SOMEIP_ETS_82`, "pass", "  "
   _`SOMEIP_ETS_84`, "pass", "  "
   _`SOMEIP_ETS_85`, "pass", "  "
   _`SOMEIP_ETS_86`, "pass", "  "
   _`SOMEIP_ETS_87`, "pass", "  "
   _`SOMEIP_ETS_88`, "pass", "  "
   _`SOMEIP_ETS_89`, "pass", "  "
   _`SOMEIP_ETS_91`, "pass", "  "
   _`SOMEIP_ETS_92`, "pass", "  "
   _`SOMEIP_ETS_93`, "pass", "  "
   _`SOMEIP_ETS_94`, "pass", "  "
   _`SOMEIP_ETS_95`, "pass", "  "
   _`SOMEIP_ETS_96`, "pass", "  "
   _`SOMEIP_ETS_97`, "pass", "  "
   _`SOMEIP_ETS_98`, "pass", "  "
   _`SOMEIP_ETS_99`, "pass", "  "
   _`SOMEIP_ETS_100`, "pass", "  "
   _`SOMEIP_ETS_101`, "pass", "  "
   _`SOMEIP_ETS_103`, "pass", "  "
   _`SOMEIP_ETS_104`, "pass", "  "
   _`SOMEIP_ETS_105`, "pass", "  "
   _`SOMEIP_ETS_106`, "pass", "  "
   _`SOMEIP_ETS_107`, "pass", "  "
   _`SOMEIP_ETS_108`, "pass", "  "
   _`SOMEIP_ETS_109`, "pass", "  "
   _`SOMEIP_ETS_110`, "fail", "Inconsistency of specs.(TC-8 != TPS_MANIFEST)"
   _`SOMEIP_ETS_111`, "pass", "  "
   _`SOMEIP_ETS_112`, "pass", "  "
   _`SOMEIP_ETS_113`, "pass", "  "
   _`SOMEIP_ETS_114`, "fail", "Inconsistency of specs. (TC-8  != SOMEIP(SD) PRS)"
   _`SOMEIP_ETS_115`, "pass", "  "
   _`SOMEIP_ETS_116`, "pass", "  "
   _`SOMEIP_ETS_117`, "pass", "  "
   _`SOMEIP_ETS_118`, "pass", "  "
   _`SOMEIP_ETS_119`, "pass", "  "
   _`SOMEIP_ETS_120`, "pass", "  "
   _`SOMEIP_ETS_121`, "pass", "  "
   _`SOMEIP_ETS_122`, "pass", "  "
   _`SOMEIP_ETS_123`, "pass", "  "
   _`SOMEIP_ETS_124`, "fail", "Inconsistency of specs. (TC-8  != SOMEIP(SD) PRS)"
   _`SOMEIP_ETS_125`, "fail", "Inconsistency of specs. (TC-8  != SOMEIP(SD) PRS)"
   _`SOMEIP_ETS_127`, "pass", "  "
   _`SOMEIP_ETS_128`, "fail", "Inconsistency of specs. (TC-8 test for NO AUTOSAR Spec && Implement specific spec)"
   _`SOMEIP_ETS_130`, "pass", "  "
   _`SOMEIP_ETS_134`, "pass", "  "
   _`SOMEIP_ETS_135`, "pass", "  "
   _`SOMEIP_ETS_136`, "pass", "  "
   _`SOMEIP_ETS_137`, "pass", "  "
   _`SOMEIP_ETS_138`, "pass", "  "
   _`SOMEIP_ETS_139`, "pass", "  "
   _`SOMEIP_ETS_140`, "pass", "  "
   _`SOMEIP_ETS_141`, "pass", "  "
   _`SOMEIP_ETS_142`, "pass", "  "
   _`SOMEIP_ETS_143`, "pass", "  "
   _`SOMEIP_ETS_144`, "pass", "  "
   _`SOMEIP_ETS_146`, "pass", "  "
   _`SOMEIP_ETS_147`, "pass", "  "
   _`SOMEIP_ETS_148`, "pass", "  "
   _`SOMEIP_ETS_149`, "pass", "  "
   _`SOMEIP_ETS_150`, "pass", "  "
   _`SOMEIP_ETS_151`, "pass", "  "
   _`SOMEIP_ETS_152`, "pass", "  "
   _`SOMEIP_ETS_153`, "pass", "  "
   _`SOMEIP_ETS_154`, "fail", "Inconsistency of specs.(TC-8 != TPS_MANIFEST)"
   _`SOMEIP_ETS_155`, "pass", "  "
   _`SOMEIP_ETS_162`, "fail", "Inconsistency of specs. (TC-8 test for NO AUTOSAR Spec && Implement specific spec)"
   _`SOMEIP_ETS_163`, "pass", "  "
   _`SOMEIP_ETS_164`, "fail", "Inconsistency of specs. (TC-8 test for NO AUTOSAR Spec && Implement specific spec)"
   _`SOMEIP_ETS_166`, "pass", "  "
   _`SOMEIP_ETS_167`, "pass", "  "
   _`SOMEIP_ETS_168`, "pass", "  "
   _`SOMEIP_ETS_171`, "pass", "  "
   _`SOMEIP_ETS_173`, "pass", "  "
   _`SOMEIP_ETS_174`, "pass", "  "
   _`SOMEIP_ETS_175`, "pass", "  "
   _`SOMEIP_ETS_176`, "pass", "  "
   _`SOMEIP_ETS_177`, "pass", "  "
   _`SOMEIP_ETS_178`, "fail", "Inconsistency of specs. (TC-8 test for NO AUTOSAR Spec && Implement specific spec)"

