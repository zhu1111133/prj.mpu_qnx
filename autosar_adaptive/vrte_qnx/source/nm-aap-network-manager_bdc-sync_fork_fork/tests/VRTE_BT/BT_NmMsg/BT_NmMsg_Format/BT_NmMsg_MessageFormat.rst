BT_NmMsg_MessageFormat
**********************

.. test_spec:: BT_NmMsg_MessageFormat
    :id: BT_NmMsg_MessageFormat_Code_Review
    :status: accepted
    :tests: PRS_NM_00076

    | This test is covered by code review. 
    | This is because Because the MTU depends on the environment.

    | PRS_NM_00076 is implemented in "source/nm_message/include/NmMessage.h", "source/nm_message/src/NmMessage.cpp" and "source/udp/src/UdpServer.cpp".
    | In "source/nm_message/include/NmMessage.h", the max size of a NM message processed is defined as 64 bytes by the UDPNM_PDU_LENGTH_MAX.
    | When processing a NM message, do not access the buffer beyond UDPNM_PDU_LENGTH_MAX in below method:

    - In CNmMessageConfig::CNmMessageConfig()
    - In CNmMessageParser::parse()
    - In CNmMessageParser::parsePniBit()
    - In CNmMessageParser::parseRequestedPncidentifiers()
    - In CNmMessage::onMessageReceived()
    - In CNmMessage::getLength()
    - In CUdpServer::receivingThread()

Test Results
------------

.. test-file:: BT_NmMsg_MessageFormat Results
   :file: data/BT_NmMsg_MessageFormat_BT_test_result.xml
   :id: BT_NmMsg_MessageFormat_RESULTS
   :auto_suites:
   :auto_cases:
