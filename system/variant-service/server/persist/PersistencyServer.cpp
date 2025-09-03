#include "PersistencyServer.hpp"
#include <ara/core/initialization.h>     /*PRQA S 1012 EOF*/
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>

#include "com/bosch/wave3/sysinfo/sysinfointerface_proxy.h"

#include "json/json.h"



// namespace rb
// {
// namespace vrte
// {
//  /*PRQA S 4050,4052 EOF*/
//  using namespace ara::core; /*PRQA S 2519 EOF*/
// using namespace ara::per;
// using namespace com::bosch::wave3::sysinfo;
// using namespace com::bosch::wave3::persistency; /*PRQA S 2522, 2519, 2521 EOF*/


// PersistencyServer::PersistencyServer(const ara::com::InstanceIdentifier &f_instance, const ara::com::MethodCallProcessingMode& mode)
//     : com::bosch::wave3::persistency::skeleton::PersistencyInterfaceSkeleton(f_instance, mode) /*PRQA S 4050 EOF*/
//     , m_logger(ara::log::CreateLogger("VAR", "PersistencyServer SoftwareComponent",
//                                   ara::log::LogLevel::kVerbose))
//     , m_thread{}
//     , m_timer_thread{}
//     , m_promise{}
//     , m_timerRunning{}
//     , mymutex{}
//     , m_kvsHandle{}
//     , m_keys_to_deleteV{}
// {
//     m_logger.LogInfo() << "PersistencyServer::PersistencyServer";
// }

// void PersistencyServer::ThreadTx(std::future<std::int32_t> &&future)    // TODO: MISRA A8-4-8
// {
//     while (true)
//     {
//         // Get a timestamp for the beginning of this iteration
//         const auto start = std::chrono::high_resolution_clock::now();   /*PRQA S 2325 EOF*/
//         if (future.wait_until(start + std::chrono::milliseconds(1000)) == std::future_status::ready)
//         {
//             m_logger.LogInfo() << "[PersistencyServer] ThreadTx(): reason for stopping: " << future.get();
//             break;
//         }

//         // publishBuildInfo();
//     }
//     m_logger.LogInfo() << "[PersistencyServer] ThreadTx(): Event tx thread stopping...";
// }

// int32_t PersistencyServer::set_string(const string& key, const string& val)
// {
//     const auto res = m_kvsHandle->SetValue<string>(key, val);
//     if(!res.HasValue())     /*PRQA S 3145 EOF*/
//     {
//         m_logger.LogError() << "error set value to db: " << key << " due to " << res.Error().Message().data();
//         return -1;
//     }else
//     {
//         m_logger.LogInfo() << "success set value to db " << key;
//     }
//     std::ignore = m_kvsHandle->SyncToStorage();
//     return 0;
// }
// int32_t PersistencyServer::get_string(const string& key, string& val)
// {
//     const auto res = m_kvsHandle->GetValue<string>(key);
//     if(!res.HasValue())
//     {
//         m_logger.LogError() << "error get value from db: " << key << " due to " << res.Error().Message().data();
//         return -1;
//     }
//     val = res.Value();
//     return 0;
// }
// int32_t PersistencyServer::delete_string(const string& key)
// {
//     const auto res = m_kvsHandle->RemoveKey(key);
//     if(!res.HasValue())
//     {
//         m_logger.LogError() << "error delete key from db: " << key << " due to " << res.Error().Message().data();
//         return -1;
//     }
//     return 0;
// }

// int32_t PersistencyServer::set_bytes(const string& key, const ara::core::Vector<uint8_t>& val)
// {
//     const auto res = m_kvsHandle->SetValue< ara::core::Vector<uint8_t> >(key, val);
//     if(!res.HasValue())     /*PRQA S 3145 EOF*/
//     {
//         m_logger.LogError() << "error set value to db: " << key << " due to " << res.Error().Message().data();
//         return -1;
//     }else
//     {
//         m_logger.LogInfo() << "success set value to db " << key;
//     }
//     std::ignore = m_kvsHandle->SyncToStorage();
//     return 0;
// }
// int32_t PersistencyServer::get_bytes(const string& key, ara::core::Vector<uint8_t>& val)
// {
//     const auto res = m_kvsHandle->GetValue< ara::core::Vector<uint8_t> >(key);
//     if(!res.HasValue())
//     {
//         m_logger.LogError() << "error get value from db: " << key << " due to " << res.Error().Message().data();
//         return -1;
//     }
//     val = res.Value();
//     return 0;
// }
// int32_t PersistencyServer::processDeleteCmd(string& response, const string& module, const string& cmd, const std::vector<string>& keys)
// {
//     std::vector<string> keysCmd;
//     m_logger.LogInfo() << "processDeleteCmd, keys are:";
//     for(const auto& i : keys)
//     {
//         m_logger.LogInfo() << i;
//     }
//     for(const auto& key : keys)
//     {
//         if(0 == delete_string(key))
//         {
//             keysCmd.push_back(key);
//         }
//     }
//     std::ignore = makeResponse_keys(response, module, cmd, keysCmd);
//     return 0;
// }
// int32_t PersistencyServer::processGetCmd(string& response, const string& module, const string& cmd, const std::vector<string>& keys)
// {
//     m_logger.LogInfo() << "processGetCmd, keys are:";
//     for(const auto& i : keys)
//     {
//         m_logger.LogInfo() << i;
//     }

//     std::map<string, string> kvs;
//     for(auto i : keys)
//     {
//         string val;
//         if(0 == get_string(i, val))
//         {
//             std::ignore = kvs.insert(std::make_pair(i, val));
//         }
//     }
//     std::ignore = makeResponse_kvs(response, module, cmd, kvs);
//     return 0;
// }
// int32_t PersistencyServer::processSetCmd(string& response, const string& module, const string& cmd,const std::map<string, string>& kvs)
// {
//     m_logger.LogInfo() << "processSetCmd, key-values are:";
//     for(const auto& i : kvs)
//     {
//         m_logger.LogInfo() << i.first << ", " << i.second;
//     }

//     for(const auto& i : kvs)
//     {
//         std::ignore = set_string(i.first, i.second);
//     }
//     std::ignore = makeResponse_kvs(response, module, cmd, kvs);
//     return 0;
// }
// int32_t PersistencyServer::makeResponse_keys(string& response, const string& module, const string& cmd, const std::vector<string>& keys)
// {
//     Json::Value root;
//     root["module"] = module.c_str();
//     root["response"] = "YES";
//     root["result"] = "OK";
//     //block
//     Json::Value block;
//     block["cmd"] = cmd.c_str();
//     //block-keys
//     if(!keys.empty())
//     {
//         Json::Value keys_obj;
//         for(const auto& i : keys)
//         {
//             std::ignore = keys_obj.append(i.c_str());
//         }
//         block["keys"] = keys_obj;
//     }
//     root["block"] = block;

//     Json::StreamWriterBuilder writerbuilder;
//     response = Json::writeString(writerbuilder, root);
//     return 0;
// }
// int32_t PersistencyServer::makeResponse_kvs(string& response, const string& module, const string& cmd, const std::map<string, string>& kvs)
// {

//     Json::Value root;
//     root["module"] = module.c_str();
//     root["response"] = "YES";
//     root["result"] = "OK";
//     //block
//     Json::Value block;
//     block["cmd"] = cmd.c_str();
//     //block-keys
//     if(!kvs.empty())
//     {
//         Json::Value kvs_obj;
//         for(const auto& i: kvs)
//         {
//             kvs_obj[i.first.c_str()] = i.second.c_str();
//         }
//         block["key-values"] = kvs_obj;
//     }
//     root["block"] = block;

//     Json::StreamWriterBuilder writerbuilder;
//     response = Json::writeString(writerbuilder, root);
//     return 0;

// }

// //if cmd is delete or get, use keys
// //else. use kvs
// int32_t PersistencyServer::parseJson(const string& root, string& module, string& cmd, std::map<string, string>& kvs, std::vector<string>& keys)
// {

//     Json::Reader reader;
//     Json::Value json_root;
//     const std::string str = root.c_str();

//     try {
//         if(!reader.parse(str, json_root, true))
//         {
//             m_logger.LogError() << "Failed to parse json";
//             return -1;
//         }
// //module
//         const Json::Value module_obj = json_root["module"];
//         if(!module_obj.isNull())
//         {
//             //m_logger.LogInfo() << "module is " << module_obj.asString();
//             module = module_obj.asString();
//         }
//         else
//         {
//             m_logger.LogError() << "no module name";
//             return -1;
//         }
// //response
//         const Json::Value response_obj = json_root["response"];
//         if(response_obj.isNull())
//         {
//             m_logger.LogError() << "no response in json";
//             return -1;
//         }
// //block
//         Json::Value block_obj = json_root["block"];
//         if(!block_obj.isObject())
//         {
//             m_logger.LogError() << "block check fail";
//             return -1;
//         }
//     //cmd
//         const Json::Value cmd_obj = block_obj["cmd"];
//         if(!cmd_obj.isNull())
//         {
//             //m_logger.LogError() << "cmd is " << cmd_obj.asString();
//             cmd = cmd_obj.asString();
//         }
//         else
//         {
//             m_logger.LogInfo() << "no cmd";
//             return -1;
//         }
//     //keys
//         if("delete" == cmd_obj.asString() || "get" == cmd_obj.asString())
//         {
//             Json::Value keys_obj = block_obj["keys"];
//             if(!keys_obj.isArray())
//             {
//                 m_logger.LogError() << "delete|get: keys check fail";
//                 return -1;
//             }
//             keys.clear();
//             for(const auto& i:keys_obj)
//             {
//                 keys.push_back(i.asString()); //todo
//                 //m_logger.LogInfo() << "key to delete|get: " << i.asString();
//             }
//         }
//     //key-values
//         else
//         {
//             kvs.clear();
//             Json::Value key_values_obj = block_obj["key-values"];
//             auto kv_names = key_values_obj.getMemberNames();
//             for(auto i:kv_names)
//             {
//                 //m_logger.LogInfo() << i;
//                 const Json::Value val = key_values_obj[i];
//                 if(!val.isString())
//                 {
//                     m_logger.LogError() << "kvs check fail, not a string";
//                     return -1;
//                 }else
//                 {
//                     //m_logger.LogInfo() << val.asString();
//                     std::ignore = kvs.insert(std::make_pair(i, val.asString()));
//                 }
//             }
//         }
//     }
//     catch(const Json::LogicError &ex)
//     {
//         m_logger.LogInfo() << "Parse json string error!";
//         return -1;
//     }
//     return 0;
// }

// //this string is ara::core::String
// /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
// ara::core::Future<OutputpersistencyOperation> PersistencyServer::persistencyOperation(const string input0)
// {
//     m_logger.LogInfo() << "receive KV request: " << input0;
//     ara::core::Promise<OutputpersistencyOperation> promise;
//     OutputpersistencyOperation output;
//     string module = "";
//     string cmd = "";
//     std::vector<string> keys;
//     std::map<string, string> kvs;
//     string response = "{}";
//     if(0 != parseJson(input0, module, cmd, kvs, keys))
//     {
//         m_logger.LogError() << "json parse fail";
//         output.res = response;
//         promise.set_value(output);
//         return promise.get_future();
//     }
//     m_logger.LogInfo() << "module: " << module << ", cmd: " << cmd;
//     if("delete" == cmd)
//     {
//         std::ignore = processDeleteCmd(response, module, cmd, keys);
//     }
//     else if("get" == cmd)
//     {
//         std::ignore = processGetCmd(response, module, cmd, keys);
//     }
//     else if("add" == cmd || "set" == cmd)
//     {
//         std::ignore = processSetCmd(response, module, cmd, kvs);
//     }else
//     {
//         m_logger.LogError() << "unknown cmd " << cmd;
//     }
//     output.res = response;
//     promise.set_value(output);
//     m_logger.LogInfo() << "response: " << response;
//     return promise.get_future();
// }


// ara::core::Future<OutputpsisSetVal> PersistencyServer::psisSetVal(const string input0, const string input1) /*PRQA S 2009 EOF*/
// {
//     m_logger.LogInfo() << "psisSetVal, key:" << input0 << ", val:" << input1;
//     ara::core::Promise<OutputpsisSetVal> promise;
//     OutputpsisSetVal output;
//     if(0 == set_string(input0, input1))
//     {
//         output.res = opresult::kSuccess;
//     }else
//     {
//         output.res = opresult::kError;
//     }
    
//     promise.set_value(output);
//     return promise.get_future();
// }
// ara::core::Future<OutputpsisGetVal> PersistencyServer::psisGetVal(const string input0)
// {
//     m_logger.LogInfo() << "psisGetVal, key:" << input0;
//     ara::core::Promise<OutputpsisGetVal> promise;
//     string val = "";
//     OutputpsisGetVal output;
//     get_string(input0, val); /*PRQA S 3804 EOF*/

//     output.val = val;
    
//     promise.set_value(output);
//     return promise.get_future();
// }

// ara::core::Future<OutputpsisSetByteArray> PersistencyServer::psisSetByteArray(const string key,  const vector_uint8_t val)
// {
//     m_logger.LogInfo() << "psisSetByteArray, key:" << key;
//     ara::core::Promise<OutputpsisSetByteArray> promise;
//     OutputpsisSetByteArray output;
//     if(0 == set_bytes(key, val))
//     {
//         output.res = opresult::kSuccess;
//     }else
//     {
//         output.res = opresult::kError;
//     }
    
//     promise.set_value(output);
//     return promise.get_future();
// }

// ara::core::Future<OutputpsisGetByteArray> PersistencyServer::psisGetByteArray(const string key)
// {
//     m_logger.LogInfo() << "psisGetByteArray, key:" << key;
//     ara::core::Promise<OutputpsisGetByteArray> promise;
//     ara::core::Vector<uint8_t> val;
//     OutputpsisGetByteArray output;
//     if(0 == get_bytes(key, val)) /*PRQA S 3804 EOF*/
//     {
//         output.ret.res = opresult::kSuccess;
//     }else
//     {
//         output.ret.res = opresult::kError;
//     }
    
//     output.ret.data = val;
    
//     promise.set_value(output);
//     return promise.get_future();
// }

// int32_t PersistencyServer::Init()
// {
//     m_logger.LogInfo() << "PersistencyServer::Init";
//     const std::string APP_NAME{"/PersistencyServer"};    // unique identifier
//     static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

//     const auto openResult = OpenKeyValueStorage(InstanceSpecifier("aswInfo"));
//     if (openResult.HasValue())
//     {
//         m_logger.LogInfo() << "OpenKeyValueStorage aswInfo success";
//         m_kvsHandle = openResult.Value();
//     }
//     else
//     {
//         const auto openErmsg = openResult.Error().Message();      /*PRQA S 2325 EOF*/
//         m_logger.LogError() << "Failed to open key-value-storage due to: "
//                             << openErmsg.data();
//         // recovery data
//         const auto recoverResult = RecoverKeyValueStorage(InstanceSpecifier("aswInfo"));
//         if (!recoverResult.HasValue()) { /*PRQA S 3145 EOF*/
//             //  If Persistency is not able to recover using the redundancy, it shall report kValidationFailed
//             const auto recoverErmsg = recoverResult.Error().Message();
//             m_logger.LogError() << "Failed to recovery key-value-storage due to: "
//                                 << recoverErmsg.data();

//             const auto resetResult = ResetKeyValueStorage(InstanceSpecifier("aswInfo"));
//             if (!resetResult.HasValue()) {
//                 const auto resetErmsg = resetResult.Error().Message();
//                 m_logger.LogError() << "Failed to reset key-value-storage due to: "
//                                     << resetErmsg.data();
//                 return -1;
//             }
//         }
//         m_logger.LogInfo() << "aswInfo recovery complete";
//         const auto openResult2 = OpenKeyValueStorage(InstanceSpecifier("aswInfo"));
//         if (openResult2.HasValue())
//         {
//             m_kvsHandle = openResult2.Value();
//         }else
//         {
//             m_logger.LogError() << "after recover, failed to open key-value-storage due to: "
//                             << openErmsg.data();
//             return -1;
//         }

//     }
//     //request vin data and sn from system info
//     std::ignore = prepareSystemInfo();
//     std::ignore = this->OfferService();
//     return 0;
// }

// int32_t PersistencyServer::Run()
// {
//     m_logger.LogInfo() << "PersistencyServer::Run";
//         // start thread
//     if (m_thread.joinable() == false)
//     {
//         m_thread = std::thread(&PersistencyServer::ThreadTx, this, std::move(m_promise.get_future()));
//         m_logger.LogInfo() << "[PersistencyServer] Run(): ThreadTx created";
//     }
//     return 0;
// }

// int32_t PersistencyServer::Shutdown()
// {
//     // Stop offer server
//     m_logger.LogInfo() << "[PersistencyServer] Shutdown(): Stop offering Service";
//     this->StopOfferService();
//     // join thread // Wait for shutdown
//     //#todo: add reason for shutdown
//     if (m_thread.joinable() == true)
//     {
//         m_promise.set_value(1U);    // will cause MISRA errors
//         m_thread.join();
//     }
//     return 0;
// }

// int32_t PersistencyServer::prepareSystemInfo()
// {
//     std::unique_ptr<proxy::SysInfoInterfaceProxy> systemInfo_Proxy;
//     const ara::com::InstanceIdentifier l_instance("17");

//     const auto serviceHandlesResult = proxy::SysInfoInterfaceProxy::FindService(l_instance);
//     int32_t retry = 0;
//     while (!serviceHandlesResult.HasValue())
//     {
//         m_logger.LogInfo() << "[PersistencyServer] Init():Busy waiting for systemInfo Service";
//         std::this_thread::sleep_for(std::chrono::milliseconds(1000));
//         retry += 1;
//         if(retry > 3)
//         {
//             m_logger.LogError() << "error request for systemInfo";
//             return -1;
//         }
//     }
//     auto serviceHandles = serviceHandlesResult.Value();
//     if (0 != serviceHandles.size())
//     {
//         systemInfo_Proxy = std::make_unique<proxy::SysInfoInterfaceProxy>(serviceHandles[0U]);

//         {

//             auto result2 = systemInfo_Proxy->GetEcuSerialNumber();
//             const auto res2 = result2.get(); /*PRQA S 0469 EOF*/
//             std::ignore = set_string("ecuSerialNumber", res2.ecuSerialNumber);

//             auto result3 = systemInfo_Proxy->GetVinDataIdentifier();
//             const auto res3 = result3.get();
//             std::ignore = set_string("vinDataIdentifier", res3.vinDataIdentifier);
//             return 0;
//         }
//     }
//     else
//     {
//         m_logger.LogInfo() << "error request for systemInfo, size 0";
//         return -1;
//     }
// }


// }   // namespace vrte
// }   // namespace rb
