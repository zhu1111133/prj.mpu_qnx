//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/sd/Runtime.hpp"

#include "FlatBufferStructs.hpp"
#include "ClientFlatConfig.cpp"

#include "gtest/gtest.h"

using namespace ::testing;

/// @page CT_ClientFlatbufferReader_app1
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_ClientFlatbufferReader_app1
///     :id: TS_CT_ClientFlatbufferReader_app1
///     :status: accepted
///     :tests: SWS_CM_EXT_00205, SWS_CM_EXT_00206, SWS_CM_EXT_00212, SWS_CM_EXT_00213, SWS_CM_EXT_00214,
///             SWS_CM_EXT_00215,
///             SWS_CM_EXT_00217, SWS_CM_EXT_00218, SWS_CM_EXT_00403, SWS_CM_EXT_00404, SWS_CM_EXT_00405,
///             SWS_CM_EXT_00211, SWS_CM_EXT_10240, SC_COM_CONFIG_CLIENT_FLATCFG
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Test that Client flatcfg.bin contains the correct information.
///
///
///     **Test Design**
///
///         Call com::config::ClientFlatConfig API to get the IPC/SOMEIP instances.
///         Compare the Flatbuffer instances with the expected instance.
///
///     .. doxygenpage:: CT_ClientFlatbufferReader_app1_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

// clang-format off
/// @page CT_ClientFlatbufferReader_app1_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ===================================== ========================================================================================
/// Case      Test Case                             Expected result
/// ========= ===================================== ========================================================================================
///     1     Compare Client flatcfg.bin instance   The Client flatcfg.bin contains the same Instance information as configured in .arxmls
/// ========= ===================================== ========================================================================================
///
/// **Test Steps**
///     1. Call com::config::ClientFlatConfig API to get the IPC/SOMEIP instances.
///     2. Construct the expected information.
///     3. Compare the expected information with the one from flatbuffer.
///    
/// @endverbatim
/// @ID{[SWS_CM_EXT_00205, SWS_CM_EXT_00206, SWS_CM_EXT_00212, SWS_CM_EXT_00213, SWS_CM_EXT_00214, SWS_CM_EXT_00215, SWS_CM_EXT_00217, SWS_CM_EXT_00218, SWS_CM_EXT_00405, SWS_CM_EXT_10240]}
/// @}
// clang-format on
namespace clientflatbuffer
{
TEST(CT_ClientFlatbufferReader_app1, TestClientFlatBuffer)
{
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize(25U)).Times(1);
    auto instance = com::config::ClientFlatConfig::GetInstance();
    ara::com::InstanceIdentifier someipProvided("someip:17:11");
    ara::com::InstanceIdentifier someipRequired("someip:29:12");
    ara::com::InstanceIdentifier s2sProvided("someip:18:12");
    ara::com::InstanceIdentifier s2sRequired("someip:19:12");
    ara::com::InstanceIdentifier ipcProvided("ipc:67:111");
    ara::com::InstanceIdentifier ipcRequired("ipc:68:111");
    auto someipProvidedInstance = instance.getSomeipProvidedInstance(someipProvided, "ara.com.testing.TestInterface1");
    auto someipRequiredInstance = instance.getSomeipRequiredInstance(someipRequired, "ara.com.testing.TestInterface2");
    auto s2sProvidedInstance    = instance.getSomeipProvidedInstance(s2sProvided, "ara.com.testing.TestS2S");
    auto s2sRequiredInstance    = instance.getSomeipRequiredInstance(s2sRequired, "ara.com.testing.TestS2S");
    auto ipcProvidedInstance    = instance.getIpcProvidedInstance(ipcProvided, "ara.com.testing.TestInterface1");
    auto ipcRequiredInstance    = instance.getIpcRequiredInstance(ipcRequired, "ara.com.testing.TestInterface1");

    ASSERT_TRUE(someipProvidedInstance);
    ASSERT_TRUE(someipRequiredInstance);
    ASSERT_TRUE(s2sProvidedInstance);
    ASSERT_TRUE(s2sRequiredInstance);
    ASSERT_TRUE(ipcProvidedInstance);
    ASSERT_TRUE(ipcRequiredInstance);

    ara::com::InstanceIdentifier someipAnyProvided("someip:17");
    ara::com::InstanceIdentifier someipNullPointerProvided("someip:17:11");
    ara::com::InstanceIdentifier s2sAnyProvided("someip:18");
    ara::com::InstanceIdentifier s2sNullPointerProvided("someip:18:12");
    ara::com::InstanceIdentifier ipcAnyProvided("ipc:67");
    ara::com::InstanceIdentifier ipcNullPointerProvided("ipc:67:111");

    auto someipAnyProvidedInstance         = instance.getSomeipProvidedInstance(someipAnyProvided,
                                                                        "ara.com.testing.TestInterface1");
    auto someipNullPointerProvidedInstance = instance.getSomeipProvidedInstance(someipNullPointerProvided,
                                                                                "ara.com.testing.NonExistent");
    auto s2sAnyProvidedInstance         = instance.getSomeipProvidedInstance(s2sAnyProvided, "ara.com.testing.TestS2S");
    auto s2sNullPointerProvidedInstance = instance.getSomeipProvidedInstance(s2sNullPointerProvided,
                                                                             "ara.com.testing.NonExistent");
    auto ipcAnyProvidedInstance = instance.getIpcProvidedInstance(ipcAnyProvided, "ara.com.testing.TestInterface1");
    auto ipcNullPointerProvidedInstance = instance.getIpcProvidedInstance(ipcNullPointerProvided,
                                                                          "ara.com.testing.NonExistent");

    ASSERT_TRUE(someipAnyProvidedInstance);
    ASSERT_FALSE(someipNullPointerProvidedInstance);
    ASSERT_TRUE(s2sAnyProvidedInstance);
    ASSERT_FALSE(s2sNullPointerProvidedInstance);
    ASSERT_TRUE(ipcAnyProvidedInstance);
    ASSERT_FALSE(ipcNullPointerProvidedInstance);

    SomeipDeployment someipDeployment{
        11,
        2,
        15,
        {{"Event1", 1, 908, 13, 9, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp, 1000, false, false},
         {"E2Eevent", 6, 10240, 20, 10, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Tcp, 1404, true, false},
         {"E2Eevent_P11_1", 14, 10240, 20, 10, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Tcp, 1404, true, false},
         {"E2Eevent_P11_2", 15, 10240, 20, 10, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Tcp, 1404, true, false},
         {"E2Eevent_P11_3", 16, 10240, 20, 10, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Tcp, 1404, true, false}},
        {{"MethodRR_NoInNoOut", 2, 1123, 32, 22},
         {"MethodRR_E2E_NoInNoOut", 7, 10240, 32, 20},
         {"MethodFF_In", 8, 10240, 0, 20},
         {"MethodFF_NoIn", 9, 0, 0, 20},
         {"MethodRR_OnlyIn", 10, 10240, 32, 20},
         {"MethodRR_OnlyOut", 11, 10240, 10240, 20},
         {"MethodRR_InAndOut", 12, 20480, 20480, 20},
         {"MethodFF_CustomSize", 13, 100000, 0, 20}},
        {{"Field1",
          true,
          true,
          true,
          {"Field1_event", 3, 1122, 14, 8, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp, 1404, true, false},
          {"Field1_setter", 5, 1122, 1122, 11},
          {"Field1_getter", 4, 1122, 1122, 11}}}};

    SomeipDeployment someipDeployment2{
        12,
        2,
        15,
        {{"Event2", 1, 908, 13, 9, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp, 1000, false, false},
         {"E2Eevent2", 6, 10240, 20, 10, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Tcp, 1404, true, false}},
        {{"MethodRR_NoInNoOut2", 2, 1123, 32, 22},
         {"MethodRR_E2E_NoInNoOut2", 7, 10240, 32, 20},
         {"MethodFF_In2", 8, 10240, 0, 20},
         {"MethodFF_NoIn2", 9, 0, 0, 20},
         {"MethodRR_OnlyIn2", 10, 10240, 32, 20},
         {"MethodRR_OnlyOut2", 11, 10240, 10240, 20},
         {"MethodRR_InAndOut2", 12, 20480, 20480, 20},
         {"MethodFF_CustomSize2", 13, 100000, 0, 20}},
        {{"Field2",
          true,
          true,
          true,
          {"Field2_event", 3, 1122, 14, 8, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp, 1404, true, false},
          {"Field2_setter", 5, 1122, 1122, 11},
          {"Field2_getter", 4, 1122, 1122, 11}}}};

    SomeipDeployment s2sDeployment{
        12,
        2,
        3,
        {{"EventS2S", 1, 10240, 20, 10, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp, 1404, false, true},
         {"EventS2SE2E", 2, 10240, 20, 10, COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp, 1404, false, true}},
        {},
        {}};

    IpcDeployment ipcDeployment{111,
                                1,
                                0,
                                {{"Event1", 101, 908, 13, 9}},
                                {{"MethodRR_NoInNoOut", 102, 1123, 32, 22},
                                 {"MethodFF_In", 202, 10240, 0, 20},
                                 {"MethodFF_NoIn", 203, 0, 0, 20},
                                 {"MethodRR_OnlyIn", 204, 10240, 32, 20},
                                 {"MethodRR_OnlyOut", 205, 10240, 10240, 20},
                                 {"MethodRR_InAndOut", 206, 20480, 20480, 20},
                                 {"MethodFF_CustomSize", 207, 100000, 0, 20}},
                                {{"Field1",
                                  true,
                                  true,
                                  true,
                                  {"NotifierIpc1", 103, 1122, 14, 8},
                                  {"SetterIpc1", 105, 1122, 1122, 11},
                                  {"GetterIpc1", 104, 1122, 1122, 11}}}};

    E2EProtectionProps providedEventProtectionProps{
        6,
        45,
        522,
        528,
        0,
        0,
        {"PROFILE_06", true, 5, COMCLIENTFlatBuffer::DataIdModeEnum::All16Bit, 5, 5, 5, 5, 5, 5, 5, 5, 5}};

    E2EProtectionProps providedEventP11ProtectionProps1{
        14,
        46,
        0,
        0,
        0,
        0,
        {"PROFILE_11", true, 5, COMCLIENTFlatBuffer::DataIdModeEnum::Lower8Bit, 5, 5, 5, 5, 5, 5, 5, 5, 5}};

    E2EProtectionProps providedEventP11ProtectionProps2{
        15,
        47,
        0,
        0,
        0,
        0,
        {"PROFILE_11", true, 5, COMCLIENTFlatBuffer::DataIdModeEnum::Lower12Bit, 5, 5, 5, 5, 5, 5, 5, 5, 5}};

    E2EProtectionProps providedEventP11ProtectionProps3{
        16,
        48,
        0,
        0,
        0,
        0,
        {"PROFILE_11", true, 5, COMCLIENTFlatBuffer::DataIdModeEnum::Alternating8Bit, 5, 5, 5, 5, 5, 5, 5, 5, 5}};

    E2EProtectionProps providedMethodProtectionProps{
        7,
        123,
        18,
        20,
        0,
        13,
        {"PROFILE_04m", false, 6, COMCLIENTFlatBuffer::DataIdModeEnum::All16Bit, 6, 6, 6, 6, 6, 6, 6, 6, 6}};

    E2EProtectionProps requiredEventProtectionProps{
        6,
        101,
        0,
        0,
        128,
        0,
        {"PROFILE_05", true, 1, COMCLIENTFlatBuffer::DataIdModeEnum::All16Bit, 2, 3, 4, 5, 6, 7, 8, 9, 10}};

    E2EProtectionProps requiredMethodProtectionProps{
        7,
        222,
        256,
        512,
        0,
        14,
        {"PROFILE_04m", false, 9, COMCLIENTFlatBuffer::DataIdModeEnum::All16Bit, 8, 7, 6, 5, 4, 3, 1, 2, 3}};

    E2EProtectionProps group1Protection{
        0,
        101,
        96,
        256,
        104,
        0,
        {"PROFILE_04", false, 1, COMCLIENTFlatBuffer::DataIdModeEnum::All16Bit, 0, 0, 0, 1, 1, 1, 1, 1, 1}};

    E2EProtectionProps group2Protection{
        0,
        102,
        8,
        256,
        56,
        0,
        {"PROFILE_05", true, 2, COMCLIENTFlatBuffer::DataIdModeEnum::All16Bit, 2, 2, 2, 2, 2, 2, 2, 2, 4}};

    E2EProtectionProps group3Protection{
        0,
        103,
        40,
        256,
        48,
        0,
        {"PROFILE_06", true, 3, COMCLIENTFlatBuffer::DataIdModeEnum::All16Bit, 3, 3, 3, 3, 3, 3, 3, 3, 6}};

    E2EProtectionProps group4Protection{
        0,
        104,
        224,
        256,
        224,
        0,
        {"PROFILE_07", true, 4, COMCLIENTFlatBuffer::DataIdModeEnum::All16Bit, 4, 4, 4, 4, 4, 4, 4, 4, 8}};

    E2EProtectionProps group5Protection{
        0,
        105,
        8,
        24,
        24,
        0,
        {"PROFILE_11", true, 3, COMCLIENTFlatBuffer::DataIdModeEnum::Lower12Bit, 3, 3, 3, 3, 3, 3, 5, 5, 10}};

    ISignalIPdu pdu1{100, 128};
    ISignalIPdu pduE2E{70, 85};

    ISignalIPduMapping Pdu1Signal1{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 7, pdu1};
    ISignalIPduMapping Pdu1Signal11E2ELength{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 0, pduE2E};
    ISignalIPduMapping Pdu1Signal11E2ECounter{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 16, pduE2E};
    ISignalIPduMapping Pdu1Signal11E2EDataId{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 32, pduE2E};
    ISignalIPduMapping Pdu1Signal11E2ECRC{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 64, pduE2E};
    ISignalIPduMapping Pdu1Signal11A{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 96, pduE2E};
    ISignalIPduMapping Pdu1Signal12E2ECRC{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 112, pduE2E};
    ISignalIPduMapping Pdu1Signal12E1ECounter{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 128, pduE2E};
    ISignalIPduMapping Pdu1Signal12A{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 144, pduE2E};
    ISignalIPduMapping Pdu1Signal12B{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 152, pduE2E};
    ISignalIPduMapping Pdu1Signal13E2ECRC{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 184, pduE2E};
    ISignalIPduMapping Pdu1Signal13E2ELength{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 200, pduE2E};
    ISignalIPduMapping Pdu1Signal13E2ECounter{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 208, pduE2E};
    ISignalIPduMapping Pdu1Signal13A{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 224, pduE2E};
    ISignalIPduMapping Pdu1Signal14E2ECRC{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 248, pduE2E};
    ISignalIPduMapping Pdu1Signal14E2ELength{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 280, pduE2E};
    ISignalIPduMapping Pdu1Signal14E2ECounter{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 312, pduE2E};
    ISignalIPduMapping Pdu1Signal14E2EDataId{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 344, pduE2E};
    ISignalIPduMapping Pdu1Signal14A{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 408, pduE2E};
    ISignalIPduMapping Pdu1Signal15E2ECRC{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 472, pduE2E};
    ISignalIPduMapping Pdu1Signal15E2EDataIDNibble{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast,
                                                   480,
                                                   pduE2E};
    ISignalIPduMapping Pdu1Signal15E2ECounter{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 484, pduE2E};
    ISignalIPduMapping Pdu1Signal15A{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 488, pduE2E};
    ISignalIPduMapping Pdu1Signal16{COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast, 496, pduE2E};

    ISignal Signal1{"Signal1", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 7, Pdu1Signal1};
    ISignal Signal11E2ELength{"Signal11E2ELength",
                              COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                              16,
                              Pdu1Signal11E2ELength};
    ISignal Signal11E2ECounter{"Signal11E2ECounter",
                               COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                               16,
                               Pdu1Signal11E2ECounter};
    ISignal Signal11E2EDataId{"Signal11E2EDataId",
                              COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                              32,
                              Pdu1Signal11E2EDataId};
    ISignal Signal11E2ECRC{"Signal11E2ECRC", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 32, Pdu1Signal11E2ECRC};
    ISignal Signal11A{"Signal11A", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 8, Pdu1Signal11A};
    ISignal Signal12E2ECRC{"Signal12E2ECRC", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 16, Pdu1Signal12E2ECRC};
    ISignal Signal12E2ECounter{"Signal12E2ECounter",
                               COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                               8,
                               Pdu1Signal12E1ECounter};
    ISignal Signal12A{"Signal12A", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 8, Pdu1Signal12A};
    ISignal Signal12B{"Signal12B", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 16, Pdu1Signal12B};
    ISignal Signal13E2ECRC{"Signal13E2ECRC", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 16, Pdu1Signal13E2ECRC};
    ISignal Signal13E2ELength{"Signal13E2ELength",
                              COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                              16,
                              Pdu1Signal13E2ELength};
    ISignal Signal13E2ECounter{"Signal13E2ECounter",
                               COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                               8,
                               Pdu1Signal13E2ECounter};
    ISignal Signal13A{"Signal13A", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 8, Pdu1Signal13A};
    ISignal Signal14E2ECRC{"Signal14E2ECRC", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 32, Pdu1Signal14E2ECRC};
    ISignal Signal14E2ELength{"Signal14E2ELength",
                              COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                              32,
                              Pdu1Signal14E2ELength};
    ISignal Signal14E2ECounter{"Signal14E2ECounter",
                               COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                               32,
                               Pdu1Signal14E2ECounter};
    ISignal Signal14E2EDataId{"Signal14E2EDataId",
                              COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                              32,
                              Pdu1Signal14E2EDataId};
    ISignal Signal14A{"Signal14A", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 64, Pdu1Signal14A};
    ISignal Signal15E2ECRC{"Signal15E2ECRC", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 8, Pdu1Signal15E2ECRC};
    ISignal Signal15E2EDataIDNibble{"Signal15E2EDataIDNibble",
                                    COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                                    4,
                                    Pdu1Signal15E2EDataIDNibble};
    ISignal Signal15E2ECounter{"Signal15E2ECounter",
                               COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive,
                               4,
                               Pdu1Signal15E2ECounter};
    ISignal Signal15A{"Signal15A", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 8, Pdu1Signal15A};
    ISignal Signal16{"Signal16", COMCLIENTFlatBuffer::ISignalTypeEnum::Primitive, 8, Pdu1Signal16};

    ISignalGroup SignalGroup11{{Signal11E2ELength, Signal11E2ECounter, Signal11E2EDataId, Signal11E2ECRC, Signal11A},
                               {group1Protection}};
    ISignalGroup SignalGroup12{{Signal12E2ECRC, Signal12E2ECounter, Signal12A, Signal12B}, {group2Protection}};
    ISignalGroup SignalGroup13{{Signal13E2ECRC, Signal13E2ELength, Signal13E2ECounter, Signal13A}, {group3Protection}};
    ISignalGroup SignalGroup14{{Signal14E2ECRC, Signal14E2ELength, Signal14E2ECounter, Signal14E2EDataId, Signal14A},
                               {group4Protection}};
    ISignalGroup SignalGroup15{{Signal15E2ECRC, Signal15E2EDataIDNibble, Signal15E2ECounter, Signal15A},
                               {group5Protection}};

    std::vector<SignalTriggeringToEventMap> expectedProvidedTriggers
        = {{"Signal1EventMappingProvided", "EventS2S", {true, false, Signal1, {}}},
           {"SignalGroup11EventE2EMappingProvided", "EventS2SE2E", {false, true, {}, SignalGroup11}},
           {"SignalGroup12EventE2EMappingProvided", "EventS2SE2E", {false, true, {}, SignalGroup12}},
           {"SignalGroup13EventE2EMappingProvided", "EventS2SE2E", {false, true, {}, SignalGroup13}},
           {"SignalGroup14EventE2EMappingProvided", "EventS2SE2E", {false, true, {}, SignalGroup14}},
           {"SignalGroup15EventE2EMappingProvided", "EventS2SE2E", {false, true, {}, SignalGroup15}},
           {"Signal11AEventE2EMappingProvided", "EventS2SE2E", {true, false, Signal11A, {}}},
           {"Signal12AEventE2EMappingProvided", "EventS2SE2E", {true, false, Signal12A, {}}},
           {"Signal12BEventE2EMappingProvided", "EventS2SE2E", {true, false, Signal12B, {}}},
           {"Signal13AEventE2EMappingProvided", "EventS2SE2E", {true, false, Signal13A, {}}},
           {"Signal14AEventE2EMappingProvided", "EventS2SE2E", {true, false, Signal14A, {}}},
           {"Signal15AEventE2EMappingProvided", "EventS2SE2E", {true, false, Signal15A, {}}},
           {"Signal16EventE2EMappingProvided", "EventS2SE2E", {true, false, Signal16, {}}}};

    std::vector<SignalTriggeringToEventMap> expectedRequiredTriggers
        = {{"Signal1EventMappingRequired", "EventS2S", {true, false, Signal1, {}}},
           {"SignalGroup11EventE2EMappingRequired", "EventS2SE2E", {false, true, {}, SignalGroup11}},
           {"SignalGroup12EventE2EMappingRequired", "EventS2SE2E", {false, true, {}, SignalGroup12}},
           {"SignalGroup13EventE2EMappingRequired", "EventS2SE2E", {false, true, {}, SignalGroup13}},
           {"SignalGroup14EventE2EMappingRequired", "EventS2SE2E", {false, true, {}, SignalGroup14}},
           {"SignalGroup15EventE2EMappingRequired", "EventS2SE2E", {false, true, {}, SignalGroup15}},
           {"Signal11AEventE2EMappingRequired", "EventS2SE2E", {true, false, Signal11A, {}}},
           {"Signal12AEventE2EMappingRequired", "EventS2SE2E", {true, false, Signal12A, {}}},
           {"Signal12BEventE2EMappingRequired", "EventS2SE2E", {true, false, Signal12B, {}}},
           {"Signal13AEventE2EMappingRequired", "EventS2SE2E", {true, false, Signal13A, {}}},
           {"Signal14AEventE2EMappingRequired", "EventS2SE2E", {true, false, Signal14A, {}}},
           {"Signal15AEventE2EMappingRequired", "EventS2SE2E", {true, false, Signal15A, {}}},
           {"Signal16EventE2EMappingRequired", "EventS2SE2E", {true, false, Signal16, {}}}};

    ProvidedSomeipInstance expectedProvidedSomeipInstance{"SomeipProvidedInstance1",
                                                          17,
                                                          someipDeployment,
                                                          {providedEventProtectionProps,
                                                           providedEventP11ProtectionProps1,
                                                           providedEventP11ProtectionProps2,
                                                           providedEventP11ProtectionProps3},
                                                          {providedMethodProtectionProps},
                                                          {}};

    RequiredSomeipInstance expectedRequiredSomeipInstance{"SomeipRequiredInstance2",
                                                          29,
                                                          39,
                                                          true,
                                                          someipDeployment2,
                                                          {2, 3},
                                                          {requiredEventProtectionProps},
                                                          {requiredMethodProtectionProps},
                                                          {}};

    ProvidedSomeipInstance expectedProvidedS2SInstance{"S2SProvidedInstance",
                                                       18,
                                                       s2sDeployment,
                                                       {},
                                                       {},
                                                       expectedProvidedTriggers};

    RequiredSomeipInstance expectedRequiredS2SInstance{"S2SRequiredInstance",
                                                       19,
                                                       20,
                                                       false,
                                                       s2sDeployment,
                                                       {},
                                                       {},
                                                       {},
                                                       expectedRequiredTriggers};

    ProvidedIpcInstance expectedProvidedIpcInstance{"IpcProvidedInstance1", 67, ipcDeployment};
    RequiredIpcInstance expectedRequiredIpcInstance{"IpcRequiredInstance1", 68, 4294967295, false, ipcDeployment, {}};

    EXPECT_TRUE((expectedProvidedSomeipInstance == *someipProvidedInstance));
    EXPECT_TRUE((expectedRequiredSomeipInstance == *someipRequiredInstance));
    EXPECT_TRUE((expectedProvidedS2SInstance == *s2sProvidedInstance));
    EXPECT_TRUE((expectedRequiredS2SInstance == *s2sRequiredInstance));
    EXPECT_TRUE((expectedProvidedIpcInstance == *ipcProvidedInstance));
    EXPECT_TRUE((expectedRequiredIpcInstance == *ipcRequiredInstance));

    uint8_t expectedThreadPoolSize = 25;
    EXPECT_EQ(instance.getThreadPoolSize(), expectedThreadPoolSize);
} // namespace clientflatbuffer

// clang-format off
/// @page CT_ClientFlatbufferReader_app1_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ======================================== ========================================================================================
/// Case      Test Case                                Expected result
/// ========= ======================================== ========================================================================================
///     1     Compare InstanceSpecifier information.   The Client flatcfg.bin contains the same InstanceSpecifiers as configured in .arxmls
/// ========= ======================================== ========================================================================================
///
/// **Test Steps**
///     1. Call com::config::ClientFlatConfig::ResolveInstanceIDs().
///     2. Compare that the return is correct.
///    
/// @endverbatim
/// @}
// clang-format on
TEST(CT_ClientFlatbufferReader_app1, TestResolveInstanceId)
{
    auto instance = com::config::ClientFlatConfig::GetInstance();
    auto resolveProvided
        = instance.ResolveInstanceIDs(ara::core::InstanceSpecifier("exec1/app1_rootSwComp/pp_TestInterface1")).Value();
    auto resolveRequired
        = instance.ResolveInstanceIDs(ara::core::InstanceSpecifier("exec1/app1_rootSwComp/rp_TestInterface1")).Value();
    auto resolveRequired2
        = instance.ResolveInstanceIDs(ara::core::InstanceSpecifier("exec1/app1_rootSwComp/rp_TestInterface2")).Value();
    auto resolveS2sProvided
        = instance.ResolveInstanceIDs(ara::core::InstanceSpecifier("exec1/app1_rootSwComp/pp_TestS2S")).Value();
    auto resolveS2SRequired
        = instance.ResolveInstanceIDs(ara::core::InstanceSpecifier("exec1/app1_rootSwComp/rp_TestS2S")).Value();
    ASSERT_EQ(resolveProvided.size(), 2);
    ASSERT_EQ(resolveRequired.size(), 1);
    ASSERT_EQ(resolveRequired2.size(), 1);
    ASSERT_EQ(resolveS2sProvided.size(), 1);
    ASSERT_EQ(resolveS2SRequired.size(), 1);

    ara::com::InstanceIdentifier someipProvided("someip:17:11");
    ara::com::InstanceIdentifier someipRequired("someip:29:12");
    ara::com::InstanceIdentifier s2sProvided("someip:18:12");
    ara::com::InstanceIdentifier s2sRequired("someip:19:12");
    ara::com::InstanceIdentifier ipcProvided("ipc:67:111");
    ara::com::InstanceIdentifier ipcRequired("ipc:68:111");

    EXPECT_EQ(resolveProvided[0], ipcProvided);
    EXPECT_EQ(resolveProvided[1], someipProvided);
    EXPECT_EQ(resolveRequired[0], ipcRequired);
    EXPECT_EQ(resolveRequired2[0], someipRequired);
    EXPECT_EQ(resolveS2sProvided[0], s2sProvided);
    EXPECT_EQ(resolveS2SRequired[0], s2sRequired);
}
} // namespace clientflatbuffer
