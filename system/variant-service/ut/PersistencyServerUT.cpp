
#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include "PersistencyServer.hpp"
#include "com/bosch/wave3/sysinfo/sysinfointerface_proxy.h"
#include "json/json.h"
#include "stub.h"

int mock_value_error = 0;
int mock_psis_RemoveKey_flag = 0;

extern int mock_psis_SetValue_flag;

extern int mock_psis_open_key_flag;

extern int mock_psis_open_key_flag;
extern int mock_psis_open_key_2_flag;
extern int mock_psis_recovery_key_flag;
extern int mock_psis_reset_key_flag;

class PersistencyServer_UT :public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {

    }
};

TEST_F(PersistencyServer_UT, init){
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);
    persistencyServer.Init();
    std::string key;
    std::string val;
    persistencyServer.set_string(key, val);
    persistencyServer.get_string(key, val);
    persistencyServer.delete_string(key);

    mock_psis_SetValue_flag = 1;
    mock_getValueResult_flag = 1;
    mock_psis_RemoveKey_flag = 1;
    persistencyServer.set_string(key, val);
    persistencyServer.get_string(key, val);
    persistencyServer.delete_string(key);
    mock_psis_RemoveKey_flag = 0;
    mock_getValueResult_flag = 0;
    mock_psis_SetValue_flag = 0;

    persistencyServer.Run();
    sleep(2);
    persistencyServer.Run();    // Run again
    persistencyServer.Shutdown();
    persistencyServer.Shutdown();//shutdown again

    std::string str_get = R"json(
    {
    "module": "FCT",
    "response": "NO",
    "result": "",
    "block":{
        "cmd":"get",
        "keys":[
            "key7",
            "key8",
            "key9"
        ]
    }
    }
    )json";

    persistencyServer.persistencyOperation(str_get);
}

TEST_F(PersistencyServer_UT, init_1)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);
    mock_psis_open_key_flag = 1;
    persistencyServer.Init();
    mock_psis_open_key_flag = 0;


    mock_psis_open_key_flag = 1;
    mock_psis_recovery_key_flag = 1;
    mock_psis_reset_key_flag = 1;
    persistencyServer.Init();
    mock_psis_reset_key_flag = 0;
    mock_psis_recovery_key_flag = 0;
    mock_psis_open_key_flag = 0;
    mock_psis_open_key_2_flag = 0;

    mock_psis_open_key_flag = 1;
    mock_psis_recovery_key_flag = 1;
    mock_psis_reset_key_flag = 0;
    persistencyServer.Init();
    mock_psis_reset_key_flag = 0;
    mock_psis_recovery_key_flag = 0;
    mock_psis_open_key_flag = 0;
    mock_psis_open_key_2_flag = 0;
}

int delete_string_stub(const string& key){return 0;}
int delete_string_stub2(const string& key){return 1;}
int get_string_stub(const string& key, string& val){return -1;}

TEST_F(PersistencyServer_UT, prepareSystemInfo)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);
    proxy_mock_flag_1 = 1;
    persistencyServer.prepareSystemInfo();

    proxy_mock_flag_1 = 2;
    persistencyServer.prepareSystemInfo();
    proxy_mock_flag_1 = 0;
}

TEST_F(PersistencyServer_UT, processDeleteCmd)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);

    persistencyServer.m_kvsHandle = ara::per::SharedHandle<ara::per::KeyValueStorage>(new ara::per::KeyValueStorage());

    std::string response;
    std::string module;
    std::string cmd;
    std::vector<std::string> keys;
    persistencyServer.processDeleteCmd(response, module, cmd, keys);
    persistencyServer.processGetCmd(response, module, cmd, keys);

    std::cout << "------------ delete cmd 0------------" << std::endl;
    std::map<std::string, std::string> kvs;
    persistencyServer.processSetCmd(response, module, cmd, kvs);
    keys.emplace_back("hello");
    persistencyServer.processDeleteCmd(response, module, cmd, keys);
    keys.emplace_back("hello");
    persistencyServer.processGetCmd(response, module, cmd, keys);
    kvs["hello"] = "world";
    persistencyServer.processSetCmd(response, module, cmd, kvs);

    std::cout << "------------ delete cmd 1------------" << std::endl;
    std::vector<std::string> keys2;
    keys2.push_back("test1");
    keys2.push_back("test2");
    Stub stub;
    stub.set(ADDR(rb::vrte::PersistencyServer,delete_string),delete_string_stub);
    stub.set(ADDR(rb::vrte::PersistencyServer,get_string),get_string_stub);
    persistencyServer.processDeleteCmd(response, module, cmd, keys2);
    persistencyServer.processGetCmd(response, module, cmd, keys);
    stub.reset(ADDR(rb::vrte::PersistencyServer,delete_string));
    stub.reset(ADDR(rb::vrte::PersistencyServer,get_string));

    stub.set(ADDR(rb::vrte::PersistencyServer,delete_string),delete_string_stub2);
    keys2[0] = "test1";
    keys2[1] = "test1";
    persistencyServer.processDeleteCmd(response, module, cmd, keys2);
    stub.reset(ADDR(rb::vrte::PersistencyServer,delete_string));
}

TEST_F(PersistencyServer_UT, persistencyOperation)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);

    mock_reader_parse = 1;
    std::string str_get = R"json(
    {
    "module": "FCT",
    "response": "NO",
    "result": "",
    "block":{
        "cmd":"get",
        "keys":[
            "key7",
            "key8",
            "key9"
        ]
    }
    }
    )json";

    persistencyServer.persistencyOperation(str_get);
    mock_reader_parse = 0;

    //mock
    mock_is_null = 1;
    persistencyServer.persistencyOperation(str_get);
    mock_is_null = 0;

    mock_is_Object = 0;
    persistencyServer.persistencyOperation(str_get);
    mock_is_Object = 1;

    mock_as_String_delete = 1;
    persistencyServer.persistencyOperation(str_get);

    mock_is_Array = 0;
    persistencyServer.persistencyOperation(str_get);
    mock_as_String_delete = 0;
    mock_is_Array = 1;

    persistencyServer.persistencyOperation(str_get);
    mock_is_String = 0;
    persistencyServer.persistencyOperation(str_get);
    mock_is_String = 1;

    mock_count = 1;
    persistencyServer.persistencyOperation(str_get);
    mock_count = 2;
    persistencyServer.persistencyOperation(str_get);
    mock_count = 0;

    persistencyServer.persistencyOperation(str_get);
    mock_is_String = 0;
    persistencyServer.persistencyOperation(str_get);
    mock_as_String_add = 1;
    persistencyServer.persistencyOperation(str_get);
    mock_as_String_add = 0;
    mock_as_String_get = 1;
    persistencyServer.persistencyOperation(str_get);
    mock_is_String = 1;
    mock_count_1 = 1;
    persistencyServer.persistencyOperation(str_get);
    mock_count_1 = 0;
    mock_as_String_get = 0;
    mock_as_String_add = 1;
    persistencyServer.persistencyOperation(str_get);
}

TEST_F(PersistencyServer_UT, parseJson)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);
    const std::string root;
    std::string module;
    std::string cmd;
    std::map<string, string> kvs;
    std::vector<string> keys;
    mock_reader_parse = 2;
    persistencyServer.parseJson(root, module, cmd, kvs, keys);
    mock_reader_parse = 0;
}

TEST_F(PersistencyServer_UT, init_2)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);
    // // mock_psis_open_key_flag = 1;
    // mock_psis_recovery_key_flag = 1;
    printf(":%s:%d\n", __func__, __LINE__);
    // mock_psis_reset_key_flag = 1;
    persistencyServer.Init();
    // mock_psis_reset_key_flag = 0;
    // mock_psis_recovery_key_flag = 0;
    // // mock_psis_open_key_flag = 0;

    // // mock_psis_open_key_flag = 1;
    // mock_psis_recovery_key_flag = 1;
    printf(":%s:%d\n", __func__, __LINE__);
    // mock_psis_reset_key_flag = 0;
    persistencyServer.Init();
    // mock_psis_reset_key_flag = 0;
    // mock_psis_recovery_key_flag = 0;
    // // mock_psis_open_key_flag = 0;

    // // mock_psis_open_key_flag = 2;
    printf(":%s:%d\n", __func__, __LINE__);
    persistencyServer.Init();
    // // mock_psis_open_key_flag = 0;
}

TEST_F(PersistencyServer_UT, psisSetVal)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);
    mock_psis_SetValue_flag = 1;
    persistencyServer.psisSetVal("key1", "val1");
    mock_psis_SetValue_flag = 0;

    persistencyServer.psisSetVal("key1", "val1");
}

TEST_F(PersistencyServer_UT, psisGetVal)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);

    persistencyServer.psisGetVal("key1");
    persistencyServer.psisGetVal("key1");
}


TEST_F(PersistencyServer_UT, psisSetbytes)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);

    ara::core::Vector<uint8_t> set_value{1, 2, 3, 4};
    persistencyServer.set_bytes("key1", set_value);
    mock_psis_SetValue_flag = 1;
    persistencyServer.set_bytes("key1", set_value);
    mock_psis_SetValue_flag = 0;

    ara::core::Vector<uint8_t> get_value;
    persistencyServer.get_bytes("key1", get_value);
    mock_getValueResult_flag = 1;
    persistencyServer.get_bytes("key1", get_value);
    mock_getValueResult_flag = 0;

}


TEST_F(PersistencyServer_UT, psisSetByteArray)
{
    ara::com::InstanceIdentifier instanceId_persist("19");
    rb::vrte::PersistencyServer persistencyServer(instanceId_persist);

    vector_uint8_t array{1,2,3,4,5};
    persistencyServer.psisSetByteArray("key1", array);
    mock_psis_SetValue_flag = 1;
    persistencyServer.psisSetByteArray("key1", array);
    mock_psis_SetValue_flag = 0;

    persistencyServer.psisGetByteArray("key1");
    mock_getValueResult_flag = 1;
    persistencyServer.psisGetByteArray("key1");
    mock_getValueResult_flag = 0;

}

