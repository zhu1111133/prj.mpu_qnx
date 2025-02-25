import ctypes
import os
import signal

from ctypes import c_uint32, c_int32, c_char_p, Structure, POINTER, byref, create_string_buffer

current_directory = os.getcwd()

os.environ['LD_LIBRARY_PATH'] = current_directory
print("LD_LIBRARY_PATH set to:", os.environ.get('LD_LIBRARY_PATH'))

stop_main = False
# Load the shared library
lib = ctypes.CDLL('./libUpgradeRequester.so')

# Define the C struct in Python
class ADM_SYSI4UCL_OEM_ECU_ID_T(Structure):
    _fields_ = [
        ("requestId", c_uint32),
        ("responseId", c_uint32),
        ("functionId", c_uint32),
        ("swDid", c_uint32),
    ]

# Define enum constants
ADM_SYSI4UCL_IMAGE_TYPE_CBF = 0x01
ADM_SYSI4UCL_IMAGE_TYPE_BIN = 0x02
ADM_SYSI4UCL_IMAGE_TYPE_S19 = 0x03
ADM_SYSI4UCL_IMAGE_TYPE_HEX = 0x04
ADM_SYSI4UCL_IMAGE_TYPE_ZIP = 0x05
ADM_SYSI4UCL_IMAGE_TYPE_TGZ = 0x06
ADM_SYSI4UCL_IMAGE_TYPE_RSA = 0x07
ADM_SYSI4UCL_IMAGE_TYPE_OTHER = 0x08

class ADM_SYSI4UCL_IMAGE_INFO_T(ctypes.Structure):
    _fields_ = [
        ("eType", ctypes.c_int),
        ("imagePath", ctypes.c_char_p)
    ]

# Define the callback function type
ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F = ctypes.CFUNCTYPE(
    c_int32,
    POINTER(ADM_SYSI4UCL_OEM_ECU_ID_T),
    c_int32,
)

# Define the callback functions in Python
def upgrade_progress_cb(ecu_id, progress):
    print(f"Upgrade progress for ECU ID {ecu_id.contents.requestId} :, progress : {progress}%, response_id : {ecu_id.contents.responseId}, function_id : {ecu_id.contents.functionId}, sw_did : {ecu_id.contents.swDid}")
    return 0

def upgrade_result_cb(ecu_id, result):
    print(f"Upgrade result for ECU ID {ecu_id.contents.requestId} :, result : {result}, response_id : {ecu_id.contents.responseId}, function_id : {ecu_id.contents.functionId}, sw_did : {ecu_id.contents.swDid}")
    return 0

def signal_handler(signal, frame):
    global stop_main
    print("Enter signal_handler")
    result = lib.lion_ota_oem_deinit()
    print(f"lionOtaOemDeinit result: {result}")
    stop_main = True

# Convert the Python callback to a C callback
upgrade_progress_cb_c = ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F(upgrade_progress_cb)
upgrade_result_cb_c = ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F(upgrade_result_cb)

# Define function prototypes
lib.lionOtaRegisterUpgradeProgressCallback.argtypes = [ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F]
lib.lionOtaRegisterUpgradeProgressCallback.restype = c_int32

lib.lionOtaRegisterUpgradeResultCallback.argtypes = [ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F]
lib.lionOtaRegisterUpgradeResultCallback.restype = c_int32

lib.lionOtaOemInit.restype = c_int32
lib.lionOtaOemDeinit.restype = c_int32

signal.signal(signal.SIGINT, signal_handler)
signal.signal(signal.SIGTERM, signal_handler)

# Additional functions should be defined similarly...

def print_menu():
    menu = """
    1. init
    2. deinit
    3. register progress callback
    4. deregister progress callback
    5. register result callback
    6. deregister result callback
    7. upgrade
    8. get progress
    9. get result
    10. get current boot chain
    11. fail and rollback boot chain
    12. reboot
    13. read did
    0. exit
    """
    print(menu)

def main():
    global stop_main
    while not stop_main:
        print_menu()
        cmd_line = input("> ")

        try:
            if cmd_line in ["1", "/init"]:
                result = lib.lionOtaOemInit()
                print(f"lionOtaOemInit result: {result}")
            elif cmd_line in ["2", "/deinit"]:
                result = lib.lionOtaOemDeinit()
                print(f"lionOtaOemDeinit result: {result}")
            elif cmd_line in ["3", "/registerProgressCb"]:
                result = lib.lionOtaRegisterUpgradeProgressCallback(upgrade_progress_cb_c)
                print(f"lionOtaRegisterUpgradeProgressCallback result: {result}")
            elif cmd_line in ["4", "/unregisterProgressCb"]:
                # You would need to define the unregister function similarly to register
                result = lib.lionOtaUnregisterUpgradeProgressCallback(upgrade_progress_cb_c)
                print(f"lionOtaUnregisterUpgradeProgressCallback result: {result}")
            elif cmd_line in ["5", "/registerResultCb"]:
                result = lib.lionOtaRegisterUpgradeResultCallback(upgrade_result_cb_c)
                print(f"lionOtaRegisterUpgradeResultCallback result: {result}")
            elif cmd_line in ["6", "/unregisterResultCb"]:
                # You would need to define the unregister function similarly to register
                result = lib.lionOtaUnregisterUpgradeResultCallback(upgrade_result_cb_c)
                print(f"lionOtaUnregisterUpgradeResultCallback result: {result}")
            elif cmd_line in ["7", "/upgrade"]:
                ecu_id = ADM_SYSI4UCL_OEM_ECU_ID_T(1, 2, 3, 4)
                zip_path = b"/ota/update.zip"
                rsa_path = b"/ota/update.rsa"
                # You need to define ADM_SYSI4UCL_IMAGE_INFO_T in Python similarly to the struct above
                image_info_array = (ADM_SYSI4UCL_IMAGE_INFO_T * 2)(
                    ADM_SYSI4UCL_IMAGE_INFO_T(ADM_SYSI4UCL_IMAGE_TYPE_ZIP, zip_path),
                    ADM_SYSI4UCL_IMAGE_INFO_T(ADM_SYSI4UCL_IMAGE_TYPE_RSA, rsa_path)
                )
                result = lib.lionOtaDoUpgrade(byref(ecu_id), image_info_array, 2)
                print(f"lionOtaDoUpgrade result: {result}")
            elif cmd_line in ["8", "/progress"]:
                ecu_id = ADM_SYSI4UCL_OEM_ECU_ID_T(1, 2, 3, 4)
                progress = c_int32()
                result = lib.lionOtaGetUpgradeProgress(byref(ecu_id), byref(progress))
                print(f"lionOtaGetUpgradeProgress result: {result}, progress: {progress.value}%")
            elif cmd_line in ["9", "/result"]:
                ecu_id = ADM_SYSI4UCL_OEM_ECU_ID_T(1, 2, 3, 4)
                upgrade_result = c_int32()
                result = lib.lionOtaGetUpgradeResult(byref(ecu_id), byref(upgrade_result))
                print(f"lionOtaGetUpgradeResult result: {result}, upgrade result: {upgrade_result.value}")
            elif cmd_line in ["10", "/getSlot"]:
                result = lib.lionOtaGetCurrentSlot()
                print(f"lionOtaGetCurrentSlot result: {result}")
            elif cmd_line in ["11", "/setSlot"]:
                result = lib.lionOtaSetChangeSectionSlot()
                print(f"lionOtaSetChangeSectionSlot result: {result}")
            elif cmd_line in ["12", "/reboot"]:
                lib.lionOtaUpdateAndReboot()
                print("lionOtaUpdateAndReboot called")
            elif cmd_line in ["13", "/readDID"]:
                ecu_id = ADM_SYSI4UCL_OEM_ECU_ID_T(1, 2, 3, 4)
                data = create_string_buffer(256)
                data_len = c_uint32(256)

                did_str = input("input hex did: ")
                if did_str.startswith("0x"):
                    did_str = did_str[2:]

                try:
                    did = c_int32(int(did_str, 16))
                except ValueError:
                    print("invalid input:", did_str)

                result = lib.lionOtaDidRead(byref(ecu_id), did, data, data_len)
                print(f"lionOtaDidRead result: {result}, data: {data.value.decode('utf-8')}")
            elif cmd_line in ["0", "/exit"]:
                result = lib.lionOtaOemDeinit()
                print(f"lionOtaOemDeinit result: {result}")
                stop_main = True
            else:
                print("Invalid action")
        except Exception as ex:
            print(f"Exception: {ex}")

        print("\n---------------------------------------------------------------")

if __name__ == "__main__":
    main()
