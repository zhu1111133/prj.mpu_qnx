#include <stdio.h>
#include <gtest/gtest.h>
#include <limits.h>
#include <syslog.h>

extern "C"
{
#include "dlt-control-common.h"
#include "dlt_client.h"
}

#define xstr(s) ystr(s)
#define ystr(s) #s

bool IsExistingFile (const std::string file)
{
    FILE* f = fopen(std::string(file).c_str(), "r");
    bool ret = (f != NULL);
    if (f != NULL)
    {
        fclose(f);
    }
    return ret;
}

/* Begin Method: dlt_control_common::dlt_parse_config_param */
TEST(t_dlt_parse_config_param, normal_with_conf_file_available)
{
    DltClient client;
    char file_name[DLT_MOUNT_PATH_MAX] = xstr(DLTPATH) "/test_dlt.conf";
    char config_socket[DLT_MOUNT_PATH_MAX] = "ControlSocketPath";
    char socket_path[DLT_MOUNT_PATH_MAX] = "/test/dlt-ctrl.sock";
    char config_ecuid[DLT_CTRL_ECUID_LEN] = "ECUId";
    char ecu_id[DLT_CTRL_ECUID_LEN] = "ECU2";
    char *ecu = NULL;
    memset(&client, 0, sizeof(client));
    set_conf(file_name);
    EXPECT_EQ(0, dlt_parse_config_param(config_socket, &client.socketPath));
    EXPECT_EQ(0, dlt_parse_config_param(config_ecuid, &ecu));
    ASSERT_STREQ(socket_path, client.socketPath);
    ASSERT_STREQ(ecu_id, ecu);
}

TEST(t_dlt_parse_config_param, abnormal_with_conf_file_unavailable_then_get_default)
{
    DltClient client;
    char file_name[DLT_MOUNT_PATH_MAX] = {0};
    char config_socket[DLT_MOUNT_PATH_MAX] = "ControlSocketPath";
    char socket_path[DLT_MOUNT_PATH_MAX] = "/tmp/dev-aap-dlt/data/dlt-ctrl.sock";
    char config_ecuid[DLT_CTRL_ECUID_LEN] = "ECUId";
    char ecu_id[DLT_CTRL_ECUID_LEN] = "ECU1";
    char *ecu = NULL;
    memset(&client, 0, sizeof(client));
    set_conf(file_name);
    set_ecuid(ecu_id);
    // Check if default dlt.conf is installed, otherwise skip
    if (IsExistingFile(xstr(CONFIGURATION_FILES_DIR) "/dlt.conf"))
    {
        EXPECT_EQ(0, dlt_parse_config_param(config_socket, &client.socketPath));
        EXPECT_EQ(0, dlt_parse_config_param(config_ecuid, &ecu));
        ASSERT_STREQ(socket_path, client.socketPath);
        ASSERT_STREQ(ecu_id, ecu);
    }
}
/* End Method: dlt_control_common::dlt_parse_config_param */

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    ::testing::FLAGS_gtest_break_on_failure = true;
    return RUN_ALL_TESTS();
}
