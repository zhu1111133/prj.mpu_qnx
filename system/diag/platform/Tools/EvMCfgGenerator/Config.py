from enum import Enum

event_file_relative_path = "../../../ppj_fvg4/EvM/Requirement/events_3.1.xlsx"
baseline_sheet = "Overview"
baseline_field = "Baseline Version"
baseline = "current 3.1"

cfg_json_path = "./cfg/"
event_cfg_file_name = "event.json"

code_path = "../../../ppj_fvg4/EvM/Executable/inc/"
#hadl_path = "../../../../../com/vrte_r2408/interfaces/"
#ASW_interface_file_path = hadl_path + "mwgw_event_interface.hadl"
#BSW_interface_file_path = hadl_path + "Svi_EvM_Event.hadl"
events_path = "../../../../../customers/ppj_fvg4/vrte_cfg/j6b_single_machine/specific_interfaces/evm_types.hadl"
ASW_evt_map_file_path = code_path + "eventConfig.h"
BSW_evt_map_file_path = code_path + "eventConfig.h"
debounce_file_path = code_path + "eventConfig.h"

export_sheet = "EXPORT"
event_head_row = 2      # row num of head of DOORS Excel
event_name_col = "Fault Event Name (Object Text)"
event_type_col = "DA_Object_Type"
event_type = "Requirement"
event_status_col = "DA_Status_J6E"
event_status = "Agreed"
event_feature_col = "DA_Feature_Name"
event_debounce_col = "debounce type"
event_debounce = "evm"
event_monitor_feq_col = "Monitor Frequency"
event_error_time_col = "Monitoring Error Debouncing Time"
event_heal_time_col = "Monitoring Healing Debouncing Time [ms]"

class DebounceType(Enum):
    COUNT = 0
    TIMER = 1
    INVALID = 2

# feature only include letters space and number
event_feature = \
{
    "BSW" : \
    {
        "A CORE NETCOM" : {},
        "A CORE NETCOME" : {},
        "A CORE VALIN" : {},
        "ESME" : {},
        "ARACOMGATEWAY" : {}
    },
    "ASW" : \
    {
        "A CORE CAMERA" : {},
        "A CORE CAMERA SERVICE" : {},
        "A CORE CAMERA&CAMERA SERVICE" : {},
        "A CORE GNSS" : {},
        "A CORE VMPS GATEWAY" : {},
        "EOL-CALIBRATION ONLINE-CALIBRATION" : {},
        "M_SOC DYNAMIC FUSION" : {},
        "M-SOC WR PLANNER" : {},
        "ONLINE-CALIBRATION" : {},
        "SOC DRIVING VIPER" : {},
        "SOC LOCAL_MSF" : {},
        "SOC LOCMAPPROXY" : {},
        "SOC MOTION CONTROL" : {},
        "SOC ODOM" : {},
        "SOC PARKING VIPER" : {},
        "SOC PLANNING" : {}
    }
}
single_event_config = \
{
    "debounce" : DebounceType.INVALID.name, 
    "error" : 0, 
    "heal" : 0
}

evt_prefix = "DemConf_DemEventParameter_"
code_marker = \
{
    "event enum" : \
    {
        "BSW" : "enum EventID_type of uint16_t",
        "ASW" : "enum EFaultEventId of uint16_t"
    },
    "mapping" : \
    {
        "BSW" : "const std::map<EventID_type, uint16_t> evtSoc2McuMap",
        "ASW" : "const std::map<EFaultEventId,uint16_t> evtAsw2McuMap"
    },
    "debounce" : "const std::map<uint16_t, EventSetting> evtDebounceMap"
}
bsw_evt_last_value = "EVNET_MAXVALUE"

evt_enum_delete = False  # delete event enum if it is not in current requirement
