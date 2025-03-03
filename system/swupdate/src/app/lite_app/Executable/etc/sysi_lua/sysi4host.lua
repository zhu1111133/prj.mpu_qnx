package.cpath = "/data/fota/etc/?.so";
local cjson_sysi4host = require "cjson"

local cjsonSysi4host = cjson_sysi4host.new()

package.path = "/data/fota/etc/sysi_lua/?.lua";
local timer = require("timer")

bigVersion = ""

function adm_sysi4host_timer_update()
    timer.update()
end

function adm_sysi4host_init()
    lua_trace_log(3, "-------------adm_sysi4host_init")
    dis_sys4host_filePointer = io.open("/data/fota/etc/sysi_data/sysi4host.json","r")
    if nil == dis_sys4host_filePointer then
        lua_trace_log(3, "read main_dpo.cfg failed\r\n")
        return
    end

    lua_trace_log(3, "-------------")

    dis_sysi4host_strJson = dis_sys4host_filePointer:read("*a")

    io.close(dis_sys4host_filePointer)

    lua_trace_log(3, "-------------adm_sysi4host_init read file finish")

    host_Configure = cjsonSysi4host.decode(dis_sysi4host_strJson)

    lua_trace_log(3, "-------------adm_sysi4host_init json decode finish")

    events = host_Configure["eventNotify"]
    -- 如果没有配置eventNotify,则不用设置timer
    if events == nil then
        return 0
    end

--[[
    for k, v in pairs(events["signalEventNotify"]) do
        timer.timeout(v["timeout"], adm_sysi4host_SignalEventNotify, v["eSignalEventType"])
    end

    for k, v in pairs(events["triggerEventNotify"]) do
        timer.timeout(v["timeout"], adm_sysi4host_TriggerEventNotify, v["eTriggerEventType"])
    end
--]]
    lua_trace_log(3, "-------------adm_sysi4host_init init success!")
    return 0
end

function adm_sysi4host_SignalEventNotify(eSignalEventType)
    lua_trace_log(3, string.format("-----------adm_sysi4host_SignalEventNotify eSignalEventType=%d", eSignalEventType))
    signalEventNotify(eSignalEventType)
end

function adm_sysi4host_TriggerEventNotify(eTriggerEventType)
    lua_trace_log(3, string.format("-----------adm_sysi4host_TriggerEventNotify eTriggerEventType=%d", eTriggerEventType))
    triggerEventNotify(eTriggerEventType)
end

function adm_sysi4host_getVin()
    lua_trace_log(3, "-------------adm_sysi4host_getVin")
    getVin_str = host_Configure["adm_sysi4host_getVin"]
    return getVin_str["vin"], getVin_str["errorCode"]
end

function adm_sysi4host_readVehicleStatus(msgId)
    lua_trace_log(3, string.format("-------------adm_sysi4host_readVehicleStatus msgId=%d", msgId))
    msgIds = host_Configure["adm_sysi4host_readVehicleStatus"]["msgIdArray"]
    dataType = 0
    dataLength = 1
    v = 0
    for key, value in pairs(msgIds) do
        if value.msgId == msgId then 
            dataType = value["msgIdData"]["dataType"]
            dataLength = value["msgIdData"]["dataLength"]
            v = value["msgIdData"]["v"]
        end
    end

    lua_trace_log(3, string.format("-------------adm_sysi4host_readVehicleStatus dataType=%d dataLength=%d",
         dataType, dataLength))
    
    print("-------------msgIdData v:", v)
    return dataType, dataLength, v
end

function adm_sysi4host_setVehicleStatus(msgId)
    lua_trace_log(3, string.format("-------------adm_sysi4host_setVehicleStatus msgId=%u", msgId))
    setLogLevel_str = host_Configure["adm_sysi4host_setVehicleStatus"]
    return setLogLevel_str["errorCode"]
end

function adm_sysi4host_setLogLevel(logLevel)
    lua_trace_log(3, string.format("-------------adm_sysi4host_setLogLevel logLevel=%d", logLevel))
    setLogLevel_str = host_Configure["adm_sysi4host_setLogLevel"]
    return setLogLevel_str["errorCode"]
end

function adm_sysi4host_getsdkVersion()
    lua_trace_log(3, string.format("-------------adm_sysi4host_getsdkVersion"))
    getsdkVersion_str = host_Configure["adm_sysi4host_getsdkVersion"]
    return getsdkVersion_str["sdkVersion"], getsdkVersion_str["errorCode"]
end

function adm_sysi4host_verifySignature(signedData, signedDataLength, orignalData, orignalDataLength)
    lua_trace_log(3, string.format("-------------adm_sysi4host_verifySignature signedData=%s signedDataLength=%d orignalData=%s orignalDataLength=%d" , 
            signedData, signedDataLength, orignalData, orignalDataLength))
    verifySignature_str = host_Configure["adm_sysi4host_verifySignature"]
    return verifySignature_str["errorCode"]
end

function adm_sysi4host_execOtaTask(eOtaTaskType)
    lua_trace_log(3, string.format("-------------adm_sysi4host_execOtaTask eOtaTaskType=%d", eOtaTaskType))
    execOtaTask_str = host_Configure["adm_sysi4host_execOtaTask"]
    return execOtaTask_str["errorCode"]
end

function adm_sysi4host_setSchduleWakeuptime(schduleTime)
    lua_trace_log(3, string.format("-------------adm_sysi4host_setSchduleWakeuptime schduleTime=%d", schduleTime))
    setSchduleWakeuptime_str = host_Configure["adm_sysi4host_setSchduleWakeuptime"]
    return setSchduleWakeuptime_str["errorCode"]
end

function adm_sysi4host_setVehicleBigVersion(vehicleBigVersion)
    lua_trace_log(3, string.format("-------------adm_sysi4host_setVehicleBigVersion vehicleBigVersion=%s", vehicleBigVersion))
    setVehicleBigVersion_str = host_Configure["adm_sysi4host_setVehicleBigVersion"]

    bigVersion = vehicleBigVersion

    return setVehicleBigVersion_str["errorCode"]
end

function adm_sysi4host_getVehicleBigVersion()
    lua_trace_log(3, string.format("-------------adm_sysi4host_getVehicleBigVersion"))
    if bigVersion == nil or bigVersion == "" then
        getVehicleBigVersion_str = host_Configure["adm_sysi4host_getVehicleBigVersion"]
        return getVehicleBigVersion_str["vehicleBigVersion"], getVehicleBigVersion_str["errorCode"]
    else
        return bigVersion, 0
    end
end

function adm_sysi4host_verifySpaceIsEnough(needSize)
    lua_trace_log(3, string.format("-------------adm_sysi4host_verifySpaceIsEnough needSize=%d", needSize))
    verifySpaceIsEnough_str = host_Configure["adm_sysi4host_verifySpaceIsEnough"]
    return verifySpaceIsEnough_str["realSize"], verifySpaceIsEnough_str["errorCode"]
end


function adm_sysi4host_setDtc(code, snapshot)
    lua_trace_log(3, string.format("-------------adm_sysi4host_setDtc code=%d snapshot=%s", code, snapshot))
    setDtc_str = host_Configure["adm_sysi4host_setDtc"]
    return setDtc_str["errorCode"]
end

function adm_sysi4host_clearDtc(code)
    lua_trace_log(3, string.format("-------------adm_sysi4host_clearDtc code=%d", code))
    clearDtc_str = host_Configure["adm_sysi4host_clearDtc"]
    return clearDtc_str["errorCode"]
end

function adm_sysi4host_getCertAbsolutePath(eCertType)
    lua_trace_log(3, string.format("-------------adm_sysi4host_getCertAbsolutePath eCertType=%d", eCertType))
    getCertAbsolutePath_str = host_Configure["adm_sysi4host_getCertAbsolutePath"]
    return getCertAbsolutePath_str["certPath"], getCertAbsolutePath_str["errorCode"]
end

function adm_sysi4host_getNetworkType()
    lua_trace_log(3, string.format("-------------adm_sysi4host_getNetworkType"))
    
    local getNetworkTypeJson = host_Configure["adm_sysi4host_getNetworkType"]
    
    if getNetworkTypeJson == nil then
        return 1, 0
    else
        return getNetworkTypeJson["networkType"], getNetworkTypeJson["errorCode"]
    end
end

function adm_sysi4host_setWifiLink()
    lua_trace_log(3, string.format("-------------adm_sysi4host_setWifiLink"))

    setWifiLink_str = host_Configure["adm_sysi4host_setWifiLink"]
    return setWifiLink_str["errorCode"]
end


