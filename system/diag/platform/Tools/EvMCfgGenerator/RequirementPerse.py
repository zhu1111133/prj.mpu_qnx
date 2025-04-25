import openpyxl
import logging
from enum import Enum
import Config
import json
import os
import re
from typing import Tuple, Dict

class RequirementPerse(object):
    def __init__(self, current_path, logger):
        self.__event_file_name = current_path + Config.event_file_relative_path
        self.__event_cfg_file_name = current_path + Config.cfg_json_path + Config.event_cfg_file_name
        self.__hadl_file_path = ""
        self.__event_config = Config.event_feature
        self.__event_column = \
        {
            Config.event_name_col : None,
            Config.event_type_col : None,
            Config.event_status_col : None,
            Config.event_feature_col : None,
            Config.event_debounce_col : None,
            Config.event_monitor_feq_col : None,
            Config.event_error_time_col : None,
            Config.event_heal_time_col : None
        }
        self.__event_sheet = None
        self.__logger = logger
        if not os.path.exists(current_path + Config.cfg_json_path):
            self.__logger.info('make cfg dir')
            os.makedirs(current_path + Config.cfg_json_path)

    def parse_config(self) -> bool:
        """generate a json config file according to DOORS excel

        Returns:
            bool: _description_
        """        
        ret = False
        self.__work_book = openpyxl.load_workbook(self.__event_file_name, read_only=True)
        self.__logger.info(f"filename is {self.__event_file_name}")
        if self._check_baseline():
            self.__logger.info(f"baseline check pass: {Config.baseline}")
            self.__event_sheet = self.__work_book[Config.export_sheet]
            if self._get_column(Config.event_head_row):
                self.__logger.info("column num read successful")
                self._parse_require(Config.event_head_row)
            else:
                self.__logger.error("column num read failed")
        else:
            self.__logger.error(f"baseline check failed, it is not {Config.baseline}")
        self.__work_book.close()
        # write config to a json file
        with open(self.__event_cfg_file_name, 'w') as file:
            json.dump(self.__event_config, file, indent=4, sort_keys=True)
            file.close()
        return ret

    def _check_baseline(self) -> bool:
        """check if base line is expected

        Returns:
            bool: check pass or not
        """        
        check_result = False
        overview_sheet = self.__work_book[Config.baseline_sheet]
        for row in overview_sheet.iter_rows(values_only=True):
            # find row of base line
            if Config.baseline_field in row and Config.baseline in row:
                check_result = True
        return check_result
    
    def _get_column(self, row) -> bool:
        """get key colum num

        Args:
            row (int): row num of column header

        Returns:
            bool: success or not
        """        
        ret = True
        head_row = next(self.__event_sheet.iter_rows(min_row=row, max_row=row, values_only=True))

        for key in self.__event_column.keys():
            if key in head_row:
                self.__event_column[key] = head_row.index(key)
            else:
                self.__logger.error(f"head row missing {key}")
                ret = False
        return ret

    def _parse_require(self, row) -> bool:
        """parse excel row by row and generate config dict

        Args:
            row (int): row num of requirement content start

        Returns:
            bool: success or not
        """        
        file_parse_ret = True
        self.__logger.info("start parse requirements")
        for row in self.__event_sheet.iter_rows(min_row=row+1, values_only=True):
            row_parse = True
            if self._process_cell_str(row[self.__event_column[Config.event_type_col]]) == Config.event_type and \
               self._process_cell_str(row[self.__event_column[Config.event_status_col]]) == Config.event_status:
                # This is a valid requirement
                feature = self._process_cell_str(row[self.__event_column[Config.event_feature_col]], Config.event_feature_col)  # read feature
                if feature == None:
                    row_parse = False
                    self.__logger.warning(f"{Config.event_feature_col} dose not exist")
                    self.__logger.warning(f"row is invalid: {row}")
                    continue
                evt_name = self._process_cell_str(row[self.__event_column[Config.event_name_col]], Config.event_name_col)   # read event name
                if evt_name == None:
                    self.__logger.error(f"{Config.event_name_col} dose not exist")
                    self.__logger.error(f"row is invalid: {row}")
                    continue
                debounce_type = self._process_cell_str(row[self.__event_column[Config.event_debounce_col]])
                error_deb = self._process_cell_str(row[self.__event_column[Config.event_error_time_col]])
                heal_deb = self._process_cell_str(row[self.__event_column[Config.event_heal_time_col]])
                # parse config for this event
                row_parse = self._add_evt_list(evt_name, feature, debounce_type, error_deb, heal_deb)
            if not row_parse:
                file_parse_ret = False
        self.__logger.info(f"parse requirements outcome: {file_parse_ret}")
        return file_parse_ret

    def _process_cell_str(self, str, column = None):
        temp_str = None
        if str != None:
            temp_str = str.strip()
            if column == Config.event_name_col:
                # event name: first str after \n
                temp_str = temp_str.split("\n")[1]
        return temp_str

    def remove_non_alphanumeric(self, s):
        # only keep num and letters and turn all letters to capital
        return re.sub(r'[^a-zA-Z0-9]', '', s).upper()

    def _add_evt_list(self, evt_name, feature, debounce_type, error_deb, heal_deb) -> bool:
        """add a event config into dict

        Args:
            evt_name (string): name of event
            feature (string): monitor of event
            debounce_type (string): indicate debounce by evm or not
            error_deb (int): debounce time of report error
            heal_deb (int): debounce time of report pass

        Returns:
            bool: success or not
        """        
        ret = False
        feature_find_success = False
        for key, value in self.__event_config.items():
            # process feature read in excel
            clean_feature = self.remove_non_alphanumeric(feature)
            # process feature of Config and define a new dict for mapping processed feature and previous feature
            clean_features = {self.remove_non_alphanumeric(key) : key for key in value.keys()}
            if clean_feature in clean_features:
                # event's feature is exist
                feature_find_success = True
                if evt_name in value[clean_features[clean_feature]]:
                    self.__logger.error(f"event {evt_name} is duplicated")
                else:
                    # find position of current evt
                    cfg_ret, evt_cfg = self._get_evt_config(evt_name, debounce_type.lower(), error_deb, heal_deb)
                    if cfg_ret:
                        value[clean_features[clean_feature]][evt_name] = evt_cfg
                        ret = True
                break
        # comment out when all features are added
        # if not feature_find_success:
        #     self.__logger.error(f"feature {feature} is not in config list")
        return ret

    def _get_evt_config(self, evt_name, debounce_type, error_deb, heal_deb) -> Tuple[bool, dict]:
        """_summary_

        Args:
            evt_name (string): name of event
            debounce_type (string): indicate debounce by evm or not
            error_deb (int): debounce time of report error
            heal_deb (int): debounce time of report pass

        Returns:
            Tuple[bool, dict]: successful or not, dict of single event config
        """        
        ret = False
        cfg = {}
        if debounce_type == "evm":
            if error_deb != None and error_deb.isdigit() and heal_deb != None and heal_deb.isdigit():
                cfg["debounce"] = Config.DebounceType.TIMER.name
                cfg["error"] = int(error_deb)
                cfg["heal"] = int(heal_deb)
                ret = True
            else:
                self.__logger.error(f"format of {Config.event_error_time_col} or {Config.event_heal_time_col} of {evt_name} is not correct")
        else:
            cfg["debounce"] = Config.DebounceType.COUNT.name
            cfg["error"] = 1
            cfg["heal"] = 1
            ret = True
        return ret, cfg
