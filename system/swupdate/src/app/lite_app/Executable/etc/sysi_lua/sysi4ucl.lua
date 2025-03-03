package.cpath = "/data/fota/etc/?.so";
local cjson_sysi4ucl = require "cjson"

local cjsonSysi4ucl = cjson_sysi4ucl.new()

package.path = "/data/fota/etc/sysi_lua/?.lua";
local timer = require("timer")


verifyHash_fildID = ""


local upgrade_finished = 0
local upgraded_file = '/data/fota/etc/sysi_data/upgraded'

function adm_sysi4ucl_timer_update()
    timer.update()
end

function adm_sysi4ucl_init()
    lua_trace_log(3, "-------------adm_sysi4ucl_init")
    dis_sys4ucl_filePointer = io.open("/data/fota/etc/sysi_data/sysi4ucl.json","r")
    if nil == dis_sys4ucl_filePointer then
        lua_trace_log(3, "read main_dpo.cfg failed\r\n")
        return
    end

    lua_trace_log(3, "-------------")

    dis_sysi4ucl_strJson = dis_sys4ucl_filePointer:read("*a")

    lua_trace_log(3, "-------------adm_sysi4ucl_init read file finish")

    io.close(dis_sys4ucl_filePointer)

    ucl_Configure = cjsonSysi4ucl.decode(dis_sysi4ucl_strJson)

    lua_trace_log(3, "-------------adm_sysi4ucl_init json decode finish")
    lua_trace_log(3, "-------------adm_sysi4ucl_init init success!")

end

function adm_sysi4ucl_get_sdkVersion()
    lua_trace_log(3, "-------------adm_sysi4ucl_get_sdkVersion")
    get_sdkVersion_str = ucl_Configure["adm_sysi4ucl_get_sdkVersion"]
    return get_sdkVersion_str["sdkVersion"], get_sdkVersion_str["errorCode"]
end

function adm_sysi4ucl_set_log_level(logLevel)
    lua_trace_log(3, string.format("-------------adm_sysi4ucl_set_log_level logLevel=%d", logLevel))
    set_log_level_str = ucl_Configure["adm_sysi4ucl_set_log_level"]
    return set_log_level_str["errorCode"]
end

function adm_sysi4ucl_verifySpaceIsEnough(needSize)
    lua_trace_log(3, string.format("-------------adm_sysi4ucl_verifySpaceIsEnough needSize=%d", needSize))
    verifySpaceIsEnough_str = ucl_Configure["adm_sysi4ucl_verifySpaceIsEnough"]
    return verifySpaceIsEnough_str["realSize"], verifySpaceIsEnough_str["errorCode"]
end

function adm_sysi4ucl_requestVerifyHash(fileID, filePath, eHashType, hash)
    lua_trace_log(3, string.format("-------------adm_sysi4ucl_requestVerifyHash fileID=%s, filePath=%s, eHashType=%d, hash=%s", 
                                    fileID, filePath, eHashType, hash))
                                    
    requestVerifyHash_str = ucl_Configure["adm_sysi4ucl_requestVerifyHash"]
    return requestVerifyHash_str["errorCode"]
end

function adm_sysi4ucl_requestVerifyHash_ProgressCallback(fileID)
    lua_trace_log(3, "adm_sysi4ucl_requestVerifyHash_ProgressCallback")

    local progressJson = ucl_Configure["adm_sysi4ucl_requestVerifyHash"]["progress"]
    verifyHash_progress_length = #ucl_Configure["adm_sysi4ucl_requestVerifyHash"]["progress"]
    
    for VerifyHash_process_index=1, verifyHash_progress_length
    do
        lua_sleep(1)
        sysi4ucl_verifyHashProgressNotify(fileID, progressJson[VerifyHash_process_index])
    end
    
    lua_sleep(1)
    resultJson = ucl_Configure["sysi4ucl_verifyHashResultNotify"]
    sysi4ucl_verifyHashResultNotify(fileID, resultJson["result"], 
                                        resultJson["expectVal"], resultJson["realVal"])
end

function adm_sysi4ucl_request_Verify_Sign(fileID, filePath, pfileMetasList, isUnpick)
    lua_trace_log(3, string.format("adm_sysi4ucl_request_Verify_Sign fileID=%s, filePath=%s, pfileMetasList=%s, isUnpick=%d", 
                        fileID, filePath, pfileMetasList, isUnpick))
end

function adm_sysi4ucl_verify_Sign_Progress_NotifyCallback(fileID)
    lua_trace_log(3, "adm_sysi4ucl_verify_Sign_Progress_NotifyCallback")

    local progressJson = ucl_Configure["adm_sysi4ucl_request_Verify_Sign"]["progress"]
    local process_length = #ucl_Configure["adm_sysi4ucl_request_Verify_Sign"]["progress"]
    
    for verifySign_process_index=1, process_length
    do
        lua_sleep(1)
        sysi4ucl_verify_Sign_Progress_Notify(fileID, progressJson[verifySign_process_index])
    end
    
    lua_sleep(1)
    signResultJson = ucl_Configure["sysi4ucl_verify_Sign_Result_Notify"]
    sysi4ucl_verify_Sign_Result_Notify(fileID, signResultJson["result"], signResultJson["signature"],
                                        signResultJson["signatureLen"], signResultJson["filePath"])
end

function adm_sysi4ucl_doUpgradeTrigger(upgradeInfoList)
    lua_trace_log(3, string.format("adm_sysi4ucl_doUpgradeTrigger upgradeInfoList=%s", upgradeInfoList))

    upgradeInfo = cjsonSysi4ucl.decode(upgradeInfoList)
end

function adm_sysi4ucl_upgradeProgressNotify_NotifyCallback()
    lua_trace_log(3, "adm_sysi4ucl_upgradeProgressNotify_NotifyCallback")

    -- 升级的每个零件都要抛出升级进度
    for k, v in pairs(upgradeInfo["upgradeInfoArray"]) do
        ecuinfo = v["pstEcuIdenInfo"]
        
        local progressJson = ucl_Configure["adm_sysi4ucl_doUpgradeTrigger"]["progress"]
        doUpgrade_progress_length = #ucl_Configure["adm_sysi4ucl_doUpgradeTrigger"]["progress"]
        
        for upgrade_process_index = 1, doUpgrade_progress_length
        do
            lua_sleep(1)
            sysi4ucl_upgradeProgressNotify(ecuinfo["requestId"], ecuinfo["responseId"], 
                        ecuinfo["functionId"], ecuinfo["swDid"], progressJson[upgrade_process_index])
        end

        -- 升级成功后写一个文件，如果重启机器后可根据此文件判断是否已升级完成
        f = io.open(upgraded_file, 'w')
        f:write("upgraded success!!!")
        f:close()
        upgrade_finished = 1
        upgraderesultJson = ucl_Configure["sysi4ucl_upgradeResultNotify"]
        sysi4ucl_upgradeResultNotify(ecuinfo["requestId"], ecuinfo["responseId"], ecuinfo["functionId"], 
                                        ecuinfo["swDid"], upgraderesultJson["result"], 
                                        upgraderesultJson["expectVal"], upgraderesultJson["realVal"])
    end
end

function adm_sysi4ucl_queryUpgradeProgress(requestId, responseId, functionId, swDid)
    lua_trace_log(3, "adm_sysi4ucl_queryUpgradeProgress, requestId=%d, responseId=%d, functionId=%d, swDid=%d",
                    requestId, responseId, functionId, swDid)

    local progressJson = ucl_Configure["adm_sysi4ucl_doUpgradeTrigger"]["progress"]
    errorCode = ucl_Configure["adm_sysi4ucl_queryUpgradeProgress"]["errorCode"]

    return errorCode, progressJson[1]
end


function adm_sysi4ucl_queryUpgraderesult(requestId, responseId, functionId, swDid)
    lua_trace_log(3, "adm_sysi4ucl_queryUpgraderesult, requestId=%d, responseId=%d, functionId=%d, swDid=%d",
                    requestId, responseId, functionId, swDid)

    resultJson = ucl_Configure["adm_sysi4ucl_queryUpgraderesult"]

    return resultJson["errorCode"], resultJson["realVal"], resultJson["expectVal"], resultJson["result"]
end

function adm_sysi4ucl_requestDecryptPackage(fileID, filePath, decryptKey, decryptSegLength, hash)
    lua_trace_log(3, string.format("adm_sysi4ucl_requestDecryptPackage, fileID=%s, filePath=%s, decryptKey=%s, decryptSegLength=%d, hash=%s",
                fileID, filePath, decryptKey, decryptSegLength, hash))
                
    return ucl_Configure["adm_sysi4ucl_requestDecryptPackage"]["errorCode"]
end

function adm_sysi4ucl_decryptProgressNotify_NotifyCallback(fileID)
    lua_trace_log(3, "adm_sysi4ucl_decryptProgressNotify_NotifyCallback")

    requestDecryptPackagesJson = ucl_Configure["adm_sysi4ucl_requestDecryptPackage"]
    requestDecrypt_progress_length = #requestDecryptPackagesJson["progress"]
    local progressJsonAll = requestDecryptPackagesJson["progress"]
    
    for decrypt_process_index=1, requestDecrypt_progress_length
    do
        lua_sleep(1)
        sysi4ucl_decryptProgressNotify(fileID, progressJsonAll[decrypt_process_index]["savedSize"], progressJsonAll[decrypt_process_index]["totalSize"],
                                    progressJsonAll[decrypt_process_index]["speed"], progressJsonAll[decrypt_process_index]["remainTime"])
    end
    
    lua_sleep(1)
    decryptResultJson = ucl_Configure["adm_sysi4ucl_getDecryptResult"]
    sysi4ucl_decryptResultNotify(fileID, decryptResultJson["storagePath"], decryptResultJson["result"], 
                                     decryptResultJson["expectVal"], decryptResultJson["realVal"])
end

function adm_sysi4ucl_getDecryptProgress(fileID)
    lua_trace_log(3, string.format("adm_sysi4ucl_getDecryptProgress fileID=%s", fileID))
    local progressJson = ucl_Configure["adm_sysi4ucl_requestDecryptPackage"]["progress"][1]

    return progressJson["savedSize"], progressJson["totalSize"], progressJson["speed"], progressJson["remainTime"], 0
end

function adm_sysi4ucl_getDecryptResult(fileID)
    lua_trace_log(3, string.format("adm_sysi4ucl_getDecryptResult fileID=%s", fileID))
    decryptResultJson = ucl_Configure["adm_sysi4ucl_getDecryptResult"]
    
    return decryptResultJson["storagePath"], decryptResultJson["result"], decryptResultJson["expectVal"], 
            decryptResultJson["realVal"], decryptResultJson["errorCode"]
end

function adm_sysi4ucl_readPartInfo(pstEcuIdenInfo, didArrayRequest)
    lua_trace_log(3, string.format("adm_sysi4ucl_readPartInfo pstEcuIdenInfo = %s, didArrayRequest=%s", 
                                    pstEcuIdenInfo, didArrayRequest))
    
    --timer.timeout(1, adm_sysi4ucl_readPartInfoNotify_NotifyCallback, pstEcuIdenInfo)
    adm_sysi4ucl_readPartInfoNotify_NotifyCallback(pstEcuIdenInfo)

    readPartInfoJson = ucl_Configure["adm_sysi4ucl_readPartInfo"]
    lua_trace_log(3, string.format("readPartInfoJson=%s ", cjsonSysi4ucl.encode(readPartInfoJson)))
    return readPartInfoJson["errorCode"]
end

function adm_sysi4ucl_readSnInfo()
    lua_trace_log(3, string.format("adm_sysi4ucl_readSnInfo"))

    readSnInfoJson = ucl_Configure["adm_sysi4ucl_readSnInfo"]
    lua_trace_log(3, string.format("readSnInfoJson=%s ", cjsonSysi4ucl.encode(readSnInfoJson)))
    return readSnInfoJson["errorCode"], readSnInfoJson["sn"]
end

function adm_sysi4ucl_readPartInfoNotify_NotifyCallback(pstEcuIdenInfo)
    lua_trace_log(1, "adm_sysi4ucl_readPartInfoNotify_NotifyCallback")

    -- 如果存在升级成功的文件，则返回升级后数据，并删除此文件
    local is_upgraded_file = io.open(upgraded_file, "rb")
    if is_upgraded_file ~= nil then
        upgrade_finished = 1
        is_upgraded_file:close()
        os.remove(upgraded_file)
    end

    if upgrade_finished == 0 then
        didListJson = ucl_Configure["adm_sysi4ucl_readPartInfo"]["didListResponse"]
    else
        didListJson = ucl_Configure["adm_sysi4ucl_readPartInfo"]["didListResponseUpgraded"]
    end
    didListStr = cjsonSysi4ucl.encode(didListJson)
    lua_trace_log(3, string.format("didListStr=%s", didListStr))
    sysi4ucl_readPartInfoNotify(pstEcuIdenInfo, didListStr)
end