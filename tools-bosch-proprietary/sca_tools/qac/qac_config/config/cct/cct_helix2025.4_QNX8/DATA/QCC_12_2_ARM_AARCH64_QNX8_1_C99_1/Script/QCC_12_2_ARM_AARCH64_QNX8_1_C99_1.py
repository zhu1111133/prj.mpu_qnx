import os
import sys
import re
import json


class CCipFileGenerator:
    def __init__(self,cct_file,path_config,additional_include_option='-si'):
        self._path_config = path_config
        self._cct_file = os.path.abspath(cct_file)
        self._cct_data_dir = None        
        self._cct_cfg_name = None
        self._cct_file_data = None
        self._cct_additonal_include_dir = None
        self._cct_additonal_include_option = additional_include_option
        self._qac_quiet_option = '-q'
        self._qac_include_option = '-si'
        self._config_root = None
        self.__cfg_name = None
        self._path_list = []
        self._error_list = []
        self._cip_content = []
        self._p_valid = True

    def _add_include_path(self,include_path,config_source,qac_include_option):
        if include_path.startswith('${') or os.path.isdir(include_path):
            include_path = os.path.normpath(include_path).replace('\\','/')
            self._cct_additonal_include_dir = include_path
            self._path_list.append(include_path)
            self._cip_content.append(f'* "{config_source}" directory')
            self._cip_content.append(f'{self._qac_quiet_option} "{include_path}"')
            self._cip_content.append(f'{qac_include_option} "{include_path}"')
        else:
            include_path = os.path.normpath(include_path).replace('\\','/')
            self._error_list.append(f'* ERROR "{config_source}" directory "{include_path}" does not exist')
            self._p_valid = False

    def _get_cct_stub_cfg(self):
        self._parse_cct()
        if self._p_valid:
            if 'ADDITIONAL_INCLUDES' in self._cct_file_data and self._cct_file_data['ADDITIONAL_INCLUDES'] != '':
                additional_include_dir = os.path.join(os.path.dirname(self._cct_file),self._cct_file_data['ADDITIONAL_INCLUDES'])
                self._add_include_path(additional_include_dir,'CCT.ADDITIONAL_INCLUDES',self._cct_additonal_include_option)
            
    def _parse_cct(self):
        try:
            with open(self._cct_file) as cct_file:
                header_string = ''
                for line in cct_file:
                    line = line.strip()
                    if line and line[0] == '*':
                        header_string += line[1:]
                    else:
                        break
            self._cct_file_data = json.loads(header_string)
        except (IOError, json.JSONDecodeError) as cause:
            self._error_list.append(f'* ERROR evaluating cct cfg data from "{self._cct_file}"\n*\t{cause}')
            self._p_valid = False


    def _eval_path_config(self):
        path_prefix_pattern = re.compile(r'^::([^ :]+)::(.*)')
        prefix_cache = {'CCT_DATA_DIR':self._cfg_data_dir}
        qac_search_path = None
        for search_path_cfg in self._path_config:
            include_option = self._qac_include_option
            search_path = None
            if type(search_path_cfg) == type(()):
                include_option, search_path = search_path_cfg
            else:
                search_path = search_path_cfg
            pp_match = path_prefix_pattern.match(search_path)
            if pp_match is not None:
                prefix_ref,path = pp_match.groups()
                if prefix_ref not in prefix_cache:
                    prefix_cache[prefix_ref] = os.getenv(prefix_ref)
                prefix = prefix_cache[prefix_ref]
                if prefix is None:
                    self._error_list.append(f'* Error: environment variable "{prefix_ref}" not defined')
                    self._p_valid = False
                else:
                    qac_search_path = f'{prefix}{path}'
            else:
                qac_search_path = search_path
            if qac_search_path is not None:
                self._add_include_path(qac_search_path,f'LOCAL_CFG.{search_path}',include_option)
        
    def init(self):
        self._cct_cfg_name = os.path.splitext(os.path.basename(self._cct_file))[0]
        self._cfg_basedir = os.path.dirname(os.path.dirname(self._cct_file))
        self._cfg_name = os.path.basename(self._cfg_basedir)
        self._cfg_data_dir = os.path.join(os.path.dirname(self._cct_file),'DATA',self._cct_cfg_name)
        self._get_cct_stub_cfg()
        self._eval_path_config()
    
    def generate_cip_file(self):
        file_content = self._error_list
        file_extention = '.err'
        if self._p_valid:
            file_content = self._cip_content
            file_extention = '.cip'
        cip_filename = os.path.join(self._cfg_basedir,'cip',f'{self._cct_cfg_name}{file_extention}')
        try:
            cip_file_handle = open(cip_filename, 'w')
            for line in file_content:
                print(f'{line}', file=cip_file_handle)
            cip_file_handle.close()
        except IOError:
            pass
            
    def p_valid_cfg(self):
        return self._p_valid



if __name__=="__main__":
    local_path_cfg = [
        os.path.join('::QNX_TARGET::','usr','include'), 
        os.path.join('::QNX_HOST::','usr','lib','gcc','aarch64-unknown-nto-qnx8.0.0','12.2.0','include'), 
    ]
    # CCipFileGenerator(cct_file,path_config,additional_include_option='-si')
    cip_generator = CCipFileGenerator(sys.argv[1],local_path_cfg)
    cip_generator.init()
    cip_generator.generate_cip_file()
    cip_state = cip_generator.p_valid_cfg()
    sys.exit(0 if cip_state else 1)
