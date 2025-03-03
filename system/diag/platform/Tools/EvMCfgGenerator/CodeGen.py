import json
import os
import datetime
import Config
from typing import Tuple, Dict

class CodeGen(object):
    def __init__(self, current_path, logger):
        self.__event_cfg_file_path = current_path + Config.cfg_json_path + Config.event_cfg_file_name
        self.__asw_interface_path = current_path + Config.ASW_interface_file_path
        self.__bsw_interface_path = current_path + Config.BSW_interface_file_path
        self.__asw_map_path = current_path + Config.ASW_evt_map_file_path
        self.__bsw_map_path = current_path + Config.BSW_evt_map_file_path
        self.__deb_file_path = current_path + Config.debounce_file_path
        self.__logger = logger
        self.__event_config = {}
    
    def gen(self) -> bool:
        """generate needed code

        Returns:
            bool: generate success or not
        """        
        if not self.__file_check():
            self.__logger.error("condition check failed")
            return False
        
        # open previous generated json file of event config
        with open(self.__event_cfg_file_path, 'r') as file:
            self.__event_config = json.load(file)
        if self.__event_config == {}:
            self.__logger.error("config json file is empty")
            return False
        
        # generate each part of code
        ret = True
        if not self.__code_modify("mapping", "BSW", self.__bsw_map_path):
            self.__logger.error("BSW mapping code generate failed")
            ret = False
        if not self.__code_modify("mapping", "ASW", self.__bsw_map_path):
            self.__logger.error("ASW mapping code generate failed")
            ret = False
        if not self.__code_modify("debounce", None, self.__bsw_map_path):
            self.__logger.error("debounce code generate failed")
            ret = False
        if not self.__code_modify("event enum", "BSW", self.__bsw_interface_path):
            self.__logger.error("BSW hadl generate failed")
            ret = False
        if ret:
            self.__logger.info("code generate successful")
        return ret

    def __file_check(self) -> bool:
        """This func is for checking if necessary files are exist

        Returns:
            bool: whether all necessary files are exist
        """        
        if not os.path.exists(self.__event_cfg_file_path):
            self.__logger.error(f"{self.__event_cfg_file_path} is not exist")
            return False
        if not os.path.exists(self.__bsw_interface_path):
            self.__logger.error(f"{self.__bsw_interface_path} is not exist")
            return False
        if not os.path.exists(self.__asw_interface_path):
            self.__logger.error(f"{self.__asw_interface_path} is not exist")
            return False
        if not os.path.exists(self.__asw_map_path):
            self.__logger.error(f"{self.__asw_map_path} is not exist")
            return False
        if not os.path.exists(self.__bsw_map_path):
            self.__logger.error(f"{self.__bsw_map_path} is not exist")
            return False
        if not os.path.exists(self.__deb_file_path):
            self.__logger.error(f"{self.__deb_file_path} is not exist")
            return False
        return True
    
    def __code_modify(self, code_type, scope, file_path) -> bool:
        """read code file and modify code according to event code file

        Args:
            code_type (string): three kind of modification: "mapping"/"debounce"/"event enum"
            scope (string): BSW/ASW
            file_path (string): absolute path of code file

        Returns:
            bool: code modify success or not
        """        
        ret = False
        with open(file_path, 'r') as file:
            lines = file.readlines()
        ret = False
        tmp_lines = []
        if code_type == "mapping":
            self.__logger.info(f"mapping of {scope} generate start...")
            ret, tmp_lines = self.__code_insert(lines, scope, Config.code_marker[code_type][scope], self.__event_mapping)
        elif code_type == "debounce":
            self.__logger.info(f"debounce generate start...")
            ret, tmp_lines = self.__code_insert(lines, scope, Config.code_marker[code_type], self.__event_debounce)
        elif code_type == "event enum":
            self.__logger.info(f"enum of {scope} interface generate start...")
            ret, tmp_lines = self.__code_insert(lines, scope, Config.code_marker[code_type][scope], self.__event_enum)
        else:
            self.__logger.error(f"unrecognized code_type of {code_type} and scope of {scope}")

        if ret and tmp_lines is not None:
            lines = tmp_lines
        else:
            self.__logger.error(f"previous action is failed or lines return is empty")
        self.__logger.info(f"generate outcome: {ret}")
        with open(file_path, 'w') as file:
            file.writelines(lines)
        return ret

    def __find_index(self, content, block_marker) -> Tuple[bool, int, int]:
        # find index of start and end of marker
        ret = False
        start_index = -1
        end_index = -1
        found_start_marker = False
        stack = []
        find_complete = False
        for i, line in enumerate(content):
            if not found_start_marker and block_marker in line:
                found_start_marker = True
            if found_start_marker:
                for char in line:
                    if char == "{" and not stack:
                        # find the first {
                        stack.append(char)
                        if line.strip()[-1] == "{":
                            # start index is next line of top "{", content should not in the same line
                            start_index = i + 1
                        else:
                            self.__logger.error(f"format of {block_marker} start is incorrent")
                    elif char == "{":
                        # the rest of {
                        stack.append(char)
                    elif char == "}":
                        # pop a "{" if there is a "}"
                        stack.pop()
                        if not stack:
                            find_complete = True
                            # if all stack elment is poped then the top "}" index is found
                            if line.strip().startswith("}"):
                                # end index is previous line of top "}", content should not in the same line
                                end_index = i
                            else:
                                self.__logger.error(f"format of {block_marker} end is incorrent")
                            # terminate for line
                            break
            if find_complete:
                # terminate for whole content
                break
        if start_index == -1 or end_index == -1 or start_index > end_index:
            self.__logger.error(f"could not find marker of {block_marker} or the sequence is not right")
            self.__logger.error(f"start_index = {start_index} and end_index = {end_index}")
        else:
            ret = True
        return ret, start_index, end_index

    def __code_insert(self, origin_lines, key, block_marker, process_func) -> Tuple[bool, list]:
        """insert/replace the original content between start and end markers

        Args:
            origin_lines (list): whole content of code file need to modify
            key (string): "BSW"/"ASW"
            block_marker (string): block marker defined in Config.code_marker, enum or list name etc.
            process_func (function): function to process origin part needed modification and generate target code

        Returns:
            Tuple[bool, list]: generate success or not, generated whole content of file
        """

        ret, start_index, end_index = self.__find_index(origin_lines, block_marker)        

        # if start_index == -1 or end_index == -1 or start_index > end_index:
        #     self.__logger.error(f"could not find marker of {block_marker} or the sequence is not right")
        #     self.__logger.error(f"start_index = {start_index} and end_index = {end_index}")
        #     return False, []
        if not ret:
            return False, ""
        
        origin_part = origin_lines[start_index:end_index]       # cut out content between marker (not include marker line)

        # generate code of corresponding part
        ret, modified_part = process_func(origin_part, key)
        if not ret:
            self.__logger.error("content process error")
            return False, []

        # replace origin part between marks with generated part
        modified_lines = origin_lines[:start_index]
        modified_lines.extend(modified_part)
        modified_lines.extend(origin_lines[end_index:])

        return ret, modified_lines

    def __get_asw_event_enum(self, file_path) -> [bool, list]:
        ret = False
        with open(file_path, 'r') as file:
            lines = file.readlines()
        if len(lines) == 0:
            self.__logger.error(f"{file_path} read failed")
            return ret, []
        if Config.code_marker["event enum"]["ASW"] is None:
            self.__logger.error("ASW enum marker does not exist")
            return ret, []
        ret, start_index, end_index = self.__find_index(lines, Config.code_marker["event enum"]["ASW"])
        if not ret:
            return ret, []
        enum_part = lines[start_index:end_index]
        i = 0
        while i < len(enum_part):
            if "//" in enum_part[i]:
                del enum_part[i]
                continue
            elif all(not char.isalpha() and not char.isdigit() for char in enum_part[i]):
                # check whether str do not include letters and numbers
                del enum_part[i]
                continue
            else:
                enum_part[i] = enum_part[i].strip(" \n\t,")
            i += 1
        if len(enum_part) > 0:
            ret = True
        else:
            temp_str = Config.code_marker["event enum"]["ASW"]  # fixing SyntaxError
            self.__logger.warning(f"ASW event enum list from ASW is empty, please check hadl content of {temp_str}")
        return ret, enum_part
    
    def __check_str_list_contine(self, str_list, string) -> [bool, str, int]:
        """find if string is contained in str_list, regardless of letter is capital or not

        Args:
            str_list (list): list for checking
            string (string): str sample

        Returns:
            [bool, str, int]: if it is contained and original string in str_list and index of str in str_list
        """        
        ret = False
        ret_str = ""
        index = -1
        i = 0
        # for line in str_list:
        while i < len(str_list):
            if string.upper() == str_list[i].upper():
                ret = True
                ret_str = str_list[i]
                break
            i += 1
        if ret:
            index = i
        else:
            self.__logger.warning(f"could not find {string} in list")
        return ret, ret_str, index

    def __check_asw_enum_missing(self, enum_list, check_list):
        i = 0
        while(i < len(check_list)):
            if not check_list[i]:
                self.__logger.warning(f"ASW event enum of {enum_list[i]} is missing")
            i += 1

    def __event_mapping(self, origin_part, event_src):
        """generate mapping code of event, just generate complete new mapping regardless of previous code

        Args:
            origin_part (list): origin part need modification (no use)
            event_src (string): "BSW"/"ASW"

        Returns:
            Tuple[bool, list]: always true/target code
        """        
        ret = True
        modified_part = []

        if event_src == "ASW":
            # read ASW defined event
            get_ret, asw_evt_enum = self.__get_asw_event_enum(self.__asw_interface_path)
            asw_evt_enum_check_list = [False] * len(asw_evt_enum)
        for feature, event_dict in self.__event_config[event_src].items():
            # go through all features of BSW or ASW
            modified_part.append("    // " + feature + "\n")    # feature comment
            for event in event_dict:
                # generate mapping of each event
                if event_src == "BSW":
                    add_line = "    {EventID_type::" + event + ",        " + Config.evt_prefix + event + "},\n"
                elif event_src == "ASW":
                    check_ret, enum_str, index = self.__check_str_list_contine(asw_evt_enum, event)
                    if check_ret:
                        add_line = "    {EFaultEventId::" + enum_str + ",        " + Config.evt_prefix + event + "},\n"
                        asw_evt_enum_check_list[index] = True
                modified_part.append(add_line)
        if event_src == "ASW":
            self.__check_asw_enum_missing(asw_evt_enum, asw_evt_enum_check_list)
        # remove ',' of last line
        if modified_part and isinstance(modified_part[-1], str):
            modified_part[-1] = modified_part[-1].rstrip(',\n') + '\n'
        return ret, modified_part

    def __event_debounce(self, origin_part, unused):
        """generate debounce code of event, just generate complete new debounce regardless of previous code

        Args:
            origin_part (list): origin part need modification (no use)
            unused (_type_): no used

        Returns:
            Tuple[bool, list]: always true/target code
        """        
        ret = True
        modified_part = []
        for src, feature_dict in self.__event_config.items():
            # go through BSW and ASW
            if feature_dict == None:
                self.__logger.error(f"feature_dict of {src} is empty")
                continue
            for feature, event_dict in feature_dict.items():
                # go through all features
                modified_part.append("    // " + feature + "\n")
                for event, config in event_dict.items():
                    # generate debounce of each event
                    add_line = "    {" + Config.evt_prefix + event + ",        std::make_tuple(" + str(config["heal"]) + ", " + str(config["error"]) + ", EventType::" + config["debounce"] + ", nullptr)},\n"
                    modified_part.append(add_line)
        # remove ',' of last line
        if modified_part and isinstance(modified_part[-1], str):
            modified_part[-1] = modified_part[-1].rstrip(',\n') + '\n'
        return ret, modified_part
    
    def __event_enum(self, origin_part, event_src):
        """generate event enum for hadl interface, new add event will be appended in the end of previous enum

        Args:
            origin_part (list): origin part need modification
            event_src (string): "BSW"/"ASW"

        Returns:
            Tuple[bool, list]: always true/target code
        """        
        ret = True
        # store all event enum code in a set for compare
        requirement_event_set = set()
        for feature, event_dict in self.__event_config[event_src].items():
            for event in event_dict:
                requirement_event_set.add(event)
        
        # generate base part according to origin content
        modified_part = []
        if Config.evt_enum_delete:
            # delete the event current not in requirement
            for item in origin_part:
                name = item.split("=")[0].strip()
                if name in requirement_event_set or "//" in item.lower():   # // has upper and lower char diff
                    modified_part.append(item)
        else:
            # use origin part as base if no need to check and delete unused event in requirement
            modified_part = origin_part
        # modified_part_set = set(modified_part)  # use set to improve time consumption
        modified_part_set = {s.split("=")[0].strip() for s in modified_part if "//" not in s.lower()}
        # date comment in case there are events need to add
        date_comment = "        // " + datetime.datetime.today().strftime("%Y-%m-%d %H:%M") + "\n"
        date_comment_flag = False
        
        if len(modified_part) != 0 and Config.bsw_evt_last_value in modified_part[-1]:
            enum_val = modified_part[-1].split("=")[1].strip(" \n\t,")
            del(modified_part[-1])
            if enum_val.isdigit():
                enum_val = int(enum_val)
            else:
                # enum value parse failed
                return False, origin_part
        else:
            enum_val = 0
        
        for feature, event_dict in self.__event_config[event_src].items():
            # go through all features of BSW or ASW
            # date comment in case there are events need to add
            feature_comment = "        // " + feature + "\n"
            feature_comment_flag = False
            for event in event_dict:
                # go through all event in feature
                if event not in modified_part_set:
                    # add event if it is not exist
                    if not date_comment_flag:
                        modified_part.append(date_comment)
                        date_comment_flag = True
                    if not feature_comment_flag:
                        modified_part.append(feature_comment)
                        feature_comment_flag = True
                    add_line = "        " + event + " = " + str(enum_val) + ",\n"
                    enum_val += 1
                    modified_part.append(add_line)
        # add last lines
        # modified_part.append("\n")
        modified_part.append("        " + Config.bsw_evt_last_value + " = " + str(enum_val) + "\n")
        return ret, modified_part
