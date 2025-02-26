#include "message_component_impl.h"
#include "message_sd_impl.h"

#include "gtest/gtest.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MessageComponentImpl
///     :id: MessageComponentImpl
///
///         .. doxygengroup:: MessageComponentImpl_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class MessageComponentImplTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

/// @addtogroup MessageComponentImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MessageComponentImplTest
///     :id: TS_UT_MessageComponentImpl_GetParentMessageSet
///     :status: accepted
///     :tests: SC_DSOMEIP_SD_LIB, SC_DSOMEIP_LIB
///
///     **Test Case:**
///
///     Tests that the parent message can be assigned
///
///     **Expected Result:**
///
///     - get_reboot_flag() will return false
///     - get_unicast_flag() will return true
///     - get_length_of_entries() will return expected_len_of_entries(16)
///     - get_length_of_options() will return expected_len_of_options(12)
///
/// @endverbatim
TEST_F(MessageComponentImplTest, GetParentMessageSet)
{
    uint32_t expected_len_of_entries = 16;
    uint32_t expected_len_of_options = 12;

    std::shared_ptr<message_sd_impl> parent_message = std::make_shared<message_sd_impl>();
    std::shared_ptr<message_component_impl> message = std::make_shared<message_component_impl>();

    parent_message->set_reboot_flag(false);
    parent_message->set_unicast_flag(true);
    parent_message->set_length_of_entries(expected_len_of_entries);
    parent_message->set_length_of_options(expected_len_of_options);

    message->set_parent_message(parent_message);

    std::shared_ptr<message_sd_impl> ret_message = message->get_parent_message().lock();

    bool reboot_enabled = ret_message->get_reboot_flag();
    bool unicast_enabled = ret_message->get_unicast_flag();
    uint32_t length_of_entries = ret_message->get_length_of_entries();
    uint32_t length_of_options = ret_message->get_length_of_options();

    EXPECT_FALSE(reboot_enabled);
    EXPECT_TRUE(unicast_enabled);
    EXPECT_EQ(expected_len_of_entries, length_of_entries);
    EXPECT_EQ(expected_len_of_options, length_of_options);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
