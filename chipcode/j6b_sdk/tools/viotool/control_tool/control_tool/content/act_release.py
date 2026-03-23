from lxml import etree
import shutil
import json
import os
import sys

XML_INPUT = 'ApicalControl_full.xml'
XML_OUTPUT = 'ApicalControl.xml'
JSON_INPUT = 'command_full.json'
JSON_OUTPUT = 'command.json'


def json_remove_key_recursion(data, key):
    found = False
    if key in data:
        del data[key]
        found = True

    for value in data.values():
        if isinstance(value, dict):
            found = json_remove_key_recursion(value, key) or found
        elif isinstance(value, list):
            for item in value:
                if isinstance(item, dict):
                    found = json_remove_key_recursion(item, key) or found

    return found


def json_remove_key(key):
    with open(JSON_OUTPUT, 'r', encoding='utf-8') as file:
        data = json.load(file)
    found = json_remove_key_recursion(data, key)
    if not found:
        print(f'[json] check {key}')
    with open(JSON_OUTPUT, 'w', encoding='utf-8') as file:
        json.dump(data, file, ensure_ascii=False, indent=4)


def json_copy_src_to_dst():
    shutil.copy(JSON_INPUT, JSON_OUTPUT)


def xml_copy_src_to_dst():
    shutil.copy(XML_INPUT, XML_OUTPUT)


def xml_remove_device(device_name):
    tree = etree.parse(XML_OUTPUT)
    root = tree.getroot()
    device_found = False
    for layout in root.findall('layout'):
        devices = layout.findall('device')
        for device in devices:
            if device_name in device.get('name', ''):
                device_found = True
                layout.remove(device)
                # print(f'delete device {device.get("name", "未知名称")}')
                break
    if not device_found:
        print(f'[xml] check: {device_name}')
    xml_save(tree)


def xml_remove_element(device_name, name_to_remove):
    tree = etree.parse(XML_OUTPUT)
    root = tree.getroot()

    device_found = False
    element_found = False

    for layout in root.findall('layout'):
        devices = layout.findall('device')
        for device in devices:
            if device.get('name') == device_name:
                device_found = True
                for element_type in ['byte', 'bit', 'array']:
                    elements_to_delete = []
                    for element in device.findall(element_type):
                        if ':' in element.get('name', ''):
                            if name_to_remove in element.get('name', ''):
                                elements_to_delete.append(element)
                        else:
                            if name_to_remove == element.get('name', ''):
                                elements_to_delete.append(element)

                    for element in elements_to_delete:
                        element_found = True
                        device.remove(element)
                break

    if not device_found:
        print(f'[xml] check: {device_name}')
    if not element_found:
        print(f'[xml] check: {name_to_remove}')

    xml_save(tree)


def xml_change_element_mode(device_name, name_to_change):
    tree = etree.parse(XML_OUTPUT)
    root = tree.getroot()
    device_found = False
    element_found = False

    for layout in root.findall('layout'):
        devices = layout.findall('device')
        for device in devices:
            if device.get('name') == device_name:
                device_found = True
                for element_type in ['byte', 'bit', 'array']:
                    for element in device.findall(element_type):
                        if name_to_change == element.get('name', ''):
                            element_found = True
                            element.set('mode', 'RO')
                break

    if not device_found:
        print(f'[xml] check {device_name}')
    if not element_found:
        print(f'[xml]check {name_to_change}')
    xml_save(tree)


def xml_save(tree):
    xml_bytes = etree.tostring(
        tree,
        pretty_print=True,
        encoding='utf-8',
        xml_declaration=True
    )
    with open(XML_OUTPUT, 'wb') as f:
        f.write(xml_bytes)


def check_input_files_exist(files):
    for file in files:
        if not os.path.isfile(file):
            print(f"error: can't find {file}")
            sys.exit(1)


if __name__ == "__main__":
    check_input_files_exist([XML_INPUT, JSON_INPUT])
    xml_copy_src_to_dst()
    xml_remove_device('(frontend) Stream crossbar')
    xml_remove_device('(frontend) Pipeline frontend')
    xml_remove_element('Top', 'Dual Line Mode')
    xml_remove_device('Test mode')
    xml_remove_element('Pipeline', 'fs channel1 select')
    xml_remove_element('Pipeline', 'fs channel2 select')
    xml_remove_element('Pipeline', 'fs channel3 select')
    xml_remove_element('Pipeline', 'fs channel4 select')
    xml_remove_element('Pipeline', 'channel1 select')
    xml_remove_element('Pipeline', 'channel2 select')
    xml_remove_element('Pipeline', 'channel3 select')
    xml_remove_element('Pipeline', 'channel4 select')
    xml_remove_element('Pipeline', 'Flush hblank')
    xml_remove_element('Pipeline', 'Config Buffer Mode')
    xml_remove_element('Pipeline', 'Bypass scaler RAW')
    xml_remove_element('Pipeline', 'Bypass FS channel switch')
    xml_remove_element('Pipeline', 'Bypass frame stitch')
    xml_remove_element('Pipeline', 'Bypass scaler RGB')
    xml_remove_element('Pipeline', 'Bypass crop PC')
    xml_remove_element('Pipeline', 'ISP RAW bypass')
    xml_remove_device('PC FIFO')
    xml_remove_element('Input Formatter', 'factor ML')
    xml_remove_element('Input Formatter', 'factor MS')
    xml_remove_device('Sensor Offset WDR 1')
    xml_remove_device('Sensor Offset WDR 2')
    xml_remove_device('Sensor Offset WDR 3')
    xml_remove_device('Sensor Offset WDR 4')
    xml_remove_device('WDR Gain')
    xml_remove_element('Noise Profile RAW frontend', 'Exp Thresh')
    xml_remove_element('Noise Profile RAW frontend', 'Short Ratio')
    xml_remove_element('Noise Profile RAW frontend', 'Long Ratio')
    xml_remove_element('RAW Frontend', 'RFE disable L2')
    xml_remove_element('RAW Frontend', 'Thresh Short')
    xml_remove_element('RAW Frontend', 'Thresh Long')
    xml_remove_device('WDR stitching')
    xml_remove_device('out format lut l')
    xml_remove_device('(out_format_lut_luv) out format lut')
    xml_remove_device('(out_format_lut_ir) out format lut')
    xml_change_element_mode('Pipeline', "Bypass crop")
    xml_change_element_mode('Pipeline', "Bypass crop RCCB")
    xml_change_element_mode('Pipeline', "Linear data source")
    xml_change_element_mode('Pipeline', "Output tag")
    xml_change_element_mode('Pipeline', "Context no")
    xml_remove_element('Pipeline', "Frame sync mode")

    json_copy_src_to_dst()
    json_remove_key('SYSTEM_EXPOSURE_RATIO')
    json_remove_key('SYSTEM_MAX_EXPOSURE_RATIO')
    json_remove_key('SYSTEM_LONG_INTEGRATION_TIME')
    json_remove_key('SYSTEM_MIDDLE2_INTEGRATION_TIME')
    json_remove_key('SYSTEM_MIDDLE_INTEGRATION_TIME')
    json_remove_key('SYSTEM_SHORT_INTEGRATION_TIME')
    json_remove_key('SYSTEM_MANUAL_DIRECTIONAL_SHARPENING')
    json_remove_key('SYSTEM_MANUAL_UN_DIRECTIONAL_SHARPENING')
    json_remove_key('ISP_MODULES_MANUAL_FRAME_STITCH')
    json_remove_key('ISP_MODULES_FORCE_BIST_MISMATCH')
    json_remove_key('CALIBRATION_WDR_NP_LUT')
    json_remove_key('CALIBRATION_SINTER_STRENGTH_MC_CONTRAST')
    json_remove_key('CALIBRATION_EXPOSURE_RATIO_ADJUSTMENT')
    json_remove_key('CALIBRATION_RGB2RGB_HS_CONVERSION')
    json_remove_key('CALIBRATION_RGB2RGB_HS_CONVERSION_B')
    json_remove_key('CALIBRATION_RGB2RGB_S2_CONVERSION')
    json_remove_key('CALIBRATION_RGB2RGB_S2_CONVERSION_B')
    json_remove_key('CALIBRATION_COLOR_MATRIX_LUV_PRESETS')
    json_remove_key('CALIBRATION_COLOR_MATRIX_B_LUV_PRESETS')
