#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "EventHelper.hpp"
#include "inc/Messages.h"
#include "inc/msg_router/MessageRouter.h"
#include "MsgHandlerDummy.hpp"
#include "inc/messages/EINCMsgCfg.hpp"


#include "global_config.hpp"



namespace stm
{
namespace testing
{

// for msg which has no data, if add data in future, test case must be re-written
// use template to guarantee that
template <typename T, std::enable_if_t<std::is_base_of<ipc::InEIncMessage, T>::value, bool> = true>
class has_data_members
{
private:
    template <typename C>
    static constexpr bool check_size(const C*)
    {
        return sizeof(C) != sizeof(ipc::InEIncMessage);
    }

public:
    static constexpr bool value = check_size(static_cast<const T*>(nullptr));
};

// not work if subclass is not big enough
template <typename T>
void assure_subclass_has_no_data_members(T&)
{
    static_assert(!has_data_members<T>::value, "parse binary stream to pass the test case, as old structure has no data");
}

TEST(Message, CreateAllIPCMsg)
{
    {
        CFdbRawMsgBuilder builder;
        ipc::SocHeartMsg msg{};
        msg.serialize(builder);
    }

    {
        CFdbRawMsgBuilder builder;
        ipc::ForwardPeerEcuModeReqMsg msg{};
        msg.serialize(builder);
    }

    {
        CFdbRawMsgParser parser;

        ipc::PeerEcuModeReqMsg msg{};
        std::cout << "sizeof(ipc::InEIncMessage): " << sizeof(ipc::InEIncMessage) << std::endl;
        std::cout << "sizeof(ipc::PeerEcuModeReqMsg): " << sizeof(ipc::PeerEcuModeReqMsg) << std::endl;
        assure_subclass_has_no_data_members(msg);
        msg.deserialize(parser);

        EXPECT_EQ(msg.getMsgHandler(), ipc::EMsgHandler::EINC);
        EXPECT_EQ(msg.getMessageId(), ipc::MessageId::PEER_ECU_MODE_GET_REQ);
    }

#ifdef ECU_MODE_HAS_SLAVE
    {
        CFdbRawMsgParser parser;
        uint8_t sub_id{0xFC};
        std::vector<uint8_t> raw_data{sub_id};
        parser.parse(raw_data.data(), raw_data.size());

        ipc::ForwardFromMMcuMsg msg{};
        assure_subclass_has_no_data_members(msg);
        msg.deserialize(parser);
        EXPECT_EQ(msg.GetSubId(), static_cast<ipc::MessageId>(sub_id));
    }
#endif

    {
        CFdbRawMsgParser parser;
        ipc::McuHeartbeatMsg msg{};
        std::cout << "sizeof(ipc::McuHeartbeatMsg): " << sizeof(ipc::McuHeartbeatMsg) << std::endl;

        assure_subclass_has_no_data_members(msg);
        msg.deserialize(parser);
    }

    {
        CFdbRawMsgParser parser;
        ipc::McuPowerCntMsg msg{};

        uint8_t power_cycle{0x5};
        uint8_t app_cycle{0x1};
        uint8_t boot_cycle{0x4};
        std::vector<uint8_t> raw_data{power_cycle, app_cycle, boot_cycle};
        parser.parse(raw_data.data(), raw_data.size());
        
        msg.deserialize(parser);
        EXPECT_EQ(msg.GetPowerCycle(), power_cycle);
    }

    {
        // CFdbRawMsgParser parser;
        // ipc::ResetRspMsg msg{};
        // assure_subclass_has_no_data_members(msg);
        // msg.deserialize(parser);
    }
    {
        CFdbRawMsgParser parser;
        ipc::ShutdownP1DoneRspMsg msg{};
        assure_subclass_has_no_data_members(msg);
        msg.deserialize(parser);
    }        
    {
        CFdbRawMsgParser parser;
        ipc::ShutdownP1ReqMsg msg{};

        uint8_t sub_id{0xFC};
        std::vector<uint8_t> raw_data{sub_id};
        parser.parse(raw_data.data(), raw_data.size());

        msg.deserialize(parser);
        EXPECT_EQ(msg._sub_id, sub_id);
    }
    {
        CFdbRawMsgParser parser;
        ipc::ShutdownP2DoneRspMsg msg{};
        assure_subclass_has_no_data_members(msg);
        msg.deserialize(parser);
    }
    {
        CFdbRawMsgParser parser;
        ipc::SysModeSetRspMsg msg{};
        assure_subclass_has_no_data_members(msg);
        msg.deserialize(parser);
    }
    {
        CFdbRawMsgParser parser;
        ipc::UpdatingProvidedSocModeReqMsg msg{};

        uint8_t index{0x5};
        uint8_t sys_mode{0x1};
        std::vector<uint8_t> raw_data{index, sys_mode};
        parser.parse(raw_data.data(), raw_data.size());

        msg.deserialize(parser);
        EXPECT_EQ(msg.GetIndex(), index);
        EXPECT_EQ(msg.GetSocMode(), static_cast<ecu::SysModeType>(sys_mode));

    }

#ifdef ECU_MODE_HAS_SLAVE
    {
        CFdbRawMsgParser parser;
        ipc::PeerEcuModeRspMsg msg{};

        uint8_t index{0x5};
        uint8_t sys_mode{0x1};
        std::vector<uint8_t> raw_data{index, sys_mode};
        parser.parse(raw_data.data(), raw_data.size());

        msg.deserialize(parser);
        EXPECT_EQ(msg.GetIndex(), index);
        EXPECT_EQ(msg.GetSocMode(), static_cast<ecu::SysModeType>(sys_mode));

    }
#endif
    {
        CFdbRawMsgBuilder builder;

        ipc::DiagActiveMsg msg{};
        msg.serialize(builder);
    }

    // {
    //     CFdbRawMsgBuilder builder;

    //     ipc::RcmReqMsg msg{};
    //     msg.serialize(builder);
    // }

    {
        CFdbRawMsgBuilder builder;

        uint8_t reset_type{0x1};
        ipc::ResetReqMsg msg{reset_type};
        msg.serialize(builder);
    }

    {
        CFdbRawMsgBuilder builder;

        ipc::ShutdownP1DoneReqMsg msg{};
        msg.serialize(builder);
    }

    {
        CFdbRawMsgBuilder builder;

        ipc::ShutdownP1DoneReqMsg msg{};
        msg.serialize(builder);
    }

    {
        CFdbRawMsgBuilder builder;
        ipc::ShutdownP1RspMsg msg{};
        msg.serialize(builder);
    }

    {
        CFdbRawMsgBuilder builder;

        ipc::ShutdownP2DoneReqMsg msg{};
        msg.serialize(builder);
    }

    {
        CFdbRawMsgParser parser;
        ipc::ShutdownP2ReqMsg msg{};
        msg.deserialize(parser);
    }

    {
        CFdbRawMsgBuilder builder;
        ipc::ShutdownP2RspMsg msg{};
        msg.serialize(builder);
    }

    {
        CFdbRawMsgBuilder builder;
        ecu::SysModeType sys_mode{ecu::SysModeType::On};
        ipc::SysModeSetReqMsg msg{sys_mode};
        msg.serialize(builder);
    }

    // {
    //     CFdbRawMsgBuilder builder;
    //     uint8_t sys_sts{0xFC};
    //     ipc::SysStsMsg msg{sys_sts};
    //     msg.serialize(builder);
    // }
#ifdef ECU_MODE_HAS_SLAVE
    {
        CFdbRawMsgBuilder builder;
        uint8_t index{0};
        stm::ecu::SysModeType sys_mode{ecu::SysModeType::On};
        ipc::ForwardUpdatingProvidedSocModeReqMsg msg{index, sys_mode};
        msg.getDomain();
        msg.serialize(builder);
    }

    {
        CFdbRawMsgBuilder builder;
        uint8_t index{0};
        stm::ecu::SysModeType sys_mode{ecu::SysModeType::On};
        ipc::ForwardPeerEcuModeRspMsg msg{index, sys_mode};
        msg.serialize(builder);
    }
#endif
}

TEST(MessageRouter, Register)
{
    ipc::MessageRouter router{};
    router.RegisterMsgCreateFactory<ipc::McuHeartbeatMsg>(ipc::EMsgID::GEL_MCU_HEART_BEAT);
#ifdef ECU_EP_MASTER
    router.RegisterEincSubMsgCreateFactory<ipc::UpdatingProvidedSocModeReqMsg>(ipc::MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ);
#endif

    ipc::MessageId out_of_range{static_cast<ipc::MessageId>(0xFF)};
    EXPECT_EQ(ipc::toString(out_of_range), "UNKNOWN");

    ipc::MsgHandlerDummy dummy_handler{router};
    router.RegisterHandler(dummy_handler);
    router.RegisterHandler(dummy_handler);
}

TEST(MessageRouter, SendMessage)
{
    ipc::MessageRouter router{};
    ipc::MsgHandlerDummy dummy_handler{router};

    ipc::DiagActiveMsg msg{};

    dummy_handler._id = static_cast<uint8_t>(msg.getMsgHandler());

    router.RegisterHandler(dummy_handler);
    router.SendMessage(msg);
}


TEST(RawDataProtocol, ParseGeneric)
{
    // ipc::MessageRouter router{};
    // ipc::RawDataProtocol protocol{router};
    // uint8_t msg_id{static_cast<uint8_t>(ipc::EMsgID::RSP_RESET)};

    // std::vector<uint8_t> raw_data{}; // no payload
    // protocol.Parse(msg_id, raw_data);
}

TEST(MessageRouter, ParseMcuHeartbeatMsg)
{
    ipc::MessageRouter router{};

    router.RegisterMsgCreateFactory<ipc::McuHeartbeatMsg>(ipc::EMsgID::GEL_MCU_HEART_BEAT);

    ipc::RawDataProtocol protocol{router};
    uint8_t msg_id{static_cast<uint8_t>(ipc::EMsgID::GEL_MCU_HEART_BEAT)};

    std::vector<uint8_t> raw_data{}; // no payload
    protocol.Parse(msg_id, raw_data);
}

TEST(MessageRouter, ParseMMcuForwardingMsg)
{
    ipc::MessageRouter router{};
#ifdef ECU_EP_MASTER
#ifdef ECU_MODE_HAS_SLAVE
    router.RegisterMsgCreateFactory<ipc::ForwardFromMMcuMsg>(ipc::g_forward_2_soc_sub_id);
#endif
    router.RegisterEincSubMsgCreateFactory<ipc::UpdatingProvidedSocModeReqMsg>(ipc::MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ);
#endif
    router.RegisterMsgCbk(ipc::MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ, [](ipc::IInMessage&){});
    router.RegisterMsgCbk(ipc::MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ, [](ipc::IInMessage&){});


    router.Run();

#ifdef ECU_MODE_HAS_SLAVE
    ipc::RawDataProtocol protocol{router};
    uint8_t msg_id{static_cast<uint8_t>(ipc::g_forward_2_soc_sub_id)};

    uint8_t sub_id{static_cast<uint8_t>(ipc::MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ)};
    uint8_t index{0x5};
    uint8_t sys_mode{0x1};
    std::vector<uint8_t> raw_data{sub_id, index, sys_mode};

    EXPECT_TRUE(protocol.Parse(msg_id, raw_data));
#endif
    router.Stop();
}

TEST(MessageRouter, HandleUnregisteredIPCMsg)
{
    ipc::MessageRouter router{};

    std::shared_ptr<ipc::IInMessage> msg = std::make_shared<ipc::UpdatingProvidedSocModeReqMsg>();
    router.handleIPCMsg(msg);
}

TEST(MessageRouter, ParseMMcuForwardingMsgButSubIdDoesNotExist)
{
    ipc::MessageRouter router{};
#ifdef ECU_MODE_HAS_SLAVE

    router.RegisterMsgCreateFactory<ipc::ForwardFromMMcuMsg>(ipc::g_forward_2_soc_sub_id);
    router.Run();

    ipc::RawDataProtocol protocol{router};
    uint8_t msg_id{static_cast<uint8_t>(ipc::g_forward_2_soc_sub_id)};

    uint8_t sub_id{static_cast<uint8_t>(ipc::MessageId::UPDATEING_PROVIDED_SOC_MODE_REQ)};
    uint8_t index{0x5};
    uint8_t sys_mode{0x1};
    std::vector<uint8_t> raw_data{sub_id, index, sys_mode};

    EXPECT_FALSE(protocol.Parse(msg_id, raw_data));
#endif
    router.Stop();
}



TEST(RawDataProtocol, SerializeGeneric)
{
    ipc::MessageRouter router{};
    ipc::RawDataProtocol protocol{router};
    ipc::DiagActiveMsg msg{};

    std::vector<uint8_t> out_raw_data{};
    bool result = protocol.Serialize(msg, out_raw_data);

    ASSERT_TRUE(result);
    ASSERT_FALSE(out_raw_data.empty());
    EXPECT_EQ(out_raw_data[0], static_cast<uint8_t>(ipc::EMsgID::GEL_DIAG_ACTIVE));
}



class EmptyMessage : public ipc::IOutMessage
{
public:
    EmptyMessage()
    : IOutMessage()
    {
    }

    ~EmptyMessage() noexcept override = default;
    ipc::EMsgHandler getMsgHandler() const override
    {
        return ipc::EMsgHandler::EINC;
    }

    ipc::MessageId getMessageId() const override
    {
        return static_cast<ipc::MessageId>(0xFF);
    }

    ipc::EDomain getDomain() const override
    {
        return ipc::EDomain::MASTER_MCU;
    }

    void serialize(IFdbMsgBuilder &builder) override
    {
    }
};
TEST(RawDataProtocol, SerializeNoPayload)
{
    ipc::MessageRouter router{};
    ipc::RawDataProtocol protocol{router};
    EmptyMessage msg{};

    std::vector<uint8_t> out_raw_data{};
    bool result = protocol.Serialize(msg, out_raw_data);

    ASSERT_FALSE(result);
}

}
}
