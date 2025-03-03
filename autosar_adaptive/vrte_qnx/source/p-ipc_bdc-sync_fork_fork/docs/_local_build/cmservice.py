"""
__author__ = "Stefanie Herbst, Mischa Hoechsmann"
__copyright__ = "© 2021 Robert Bosch GmbH. All rights reserved."
"""
from sphinxcontrib.needs.services.base import BaseService
from sphinxcontrib.needs.api import add_need_type
from sphinxcontrib.needs.api.exceptions import NeedsApiConfigException

import re
import os
import json

WI_FIELD_REQ_IDS: str = 'Custom.RB_Requirements'

class ChangeManagementService(BaseService):

    # mandatory but unneeded, leave empty.
    options = {}
    # ToDo sw_req could be made configurable
    sw_req_needs: set = None


    def __init__(self, app, name, config, **kwargs):
        self.app = app
        
        try:
            add_need_type(self.app, 'work_item', 'Work Item', 'WI_', '#9856a5', 'node')
        except NeedsApiConfigException:
            pass  

        self.need_type = 'work_item'
        super(BaseService, self).__init__()


    @staticmethod
    def read_workitems():
        wi_dir = '.doc_externals/'
        expected_file = 'not found'
        if not os.path.isdir(wi_dir):
            print('[CM-SERVICE] No .doc_external folder')
            return None
        else:
            pattern = re.compile("^AZB_.*json$")
            for filepath in os.listdir(wi_dir):
                if pattern.match(filepath):
                    expected_file = wi_dir + filepath
                    print(filepath)
                    print('[CM-SERVICE] [DEBUG] filepath: ' + expected_file)
                    break
                else:
                    print(filepath)
                    print('[CM-SERVICE] [ERROR] Wrong pattern: ' + expected_file)
                    return None

            try:
                with open(expected_file) as jsonFile:
                    json_object = json.load(jsonFile)
                    return json_object
            except FileNotFoundError as ex:
                print('[CM-SERVICE] [ERROR] Error when opening file: ' + expected_file)
                print(ex)


    def __is_relevant(self, work_item):
        req_ids: list = work_item['fields'].get(WI_FIELD_REQ_IDS, [])
        return not len(list(set(req_ids) & self.sw_req_needs)) <= 0


    def __initSwReqNeeds(self):
        """
        Unfortunately the need objects aren't initialized when this constructor is called, thus lazy initialization is required.
        :return:
        """
        if self.sw_req_needs is None:
            self.sw_req_needs = set()
            for k, v in self.app.env.needs_all_needs.items():
                if v['type'] == 'sw_req':
                    self.sw_req_needs.add(k)


    def request(self, options):
        self.__initSwReqNeeds()
        data_json_array = []
        json_data = self.read_workitems()

        if json_data is None:
            print('[CM-SERVICE] [INFO] No work item JSON. No work item nodes will be created.')
            return data_json_array

        print('[CM-SERVICE] [DEBUG] Creating wi needs objects... Sum: ' + str(len(json_data['workItems'])))
        try:
            for work_item in json_data['workItems']:
                if not self.__is_relevant(work_item):
                    continue

                if work_item['id'] < 10:
                    wi_id = '0' + str(work_item['id'])
                else: 
                    wi_id = str(work_item['id']) 

                wi_url = str(work_item['uri'])
                wi_fields = work_item['fields']
                wi_title = str(wi_fields['System.Title'])
                wi_state = str(wi_fields['System.State'])
                wi_type = str(wi_fields['System.WorkItemType'])
                wi_area_path = str(wi_fields['System.AreaPath'])
                wi_iteration_path = str(wi_fields['System.IterationPath'])
                wi_reqs = wi_fields.get(WI_FIELD_REQ_IDS, [])

                if 'System.Tags' in wi_fields:
                    wi_tags = str(wi_fields['System.Tags'])
                else: 
                    wi_tags = '' 

                data_json = {
                    'wi_id': wi_id,
                    'title': wi_title,
                    'wi_link': wi_url,
                    'status': wi_state,
                    'implemented_by': ','.join(wi_reqs),
                    'wi_type': wi_type, 
                    'area_path': wi_area_path,
                    'iteration_path': wi_iteration_path,
                    'type': 'work_item',
                    'tags': wi_tags,
                    'layout': 'related-info'
                }
                data_json_array.append(data_json)
            
            print('[CM-SERVICE] [INFO] Created relevant work items: ' + str(len(data_json_array)))
            return data_json_array

        except Exception as ex:
            print('[CM-SERVICE] [ERROR] Issue with creating needs from JSON.')
            print(ex)
