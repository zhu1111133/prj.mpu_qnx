########################################################################################################################
#
# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
helper for handling of rb_dm log file
"""

import os
import subprocess

class RbDmLogFile:
    """
    Supports helper methods to work with the rb_dm log file
    """
    __file_name = ''
    def __init__(self, f_fileName):
        self.__file_name =  f_fileName

    #public
    def determine_num_of_occurrences_in_file(self, f_netConfig, f_search_string):
        """
        Grep for 'f_search_string' in rb_dm.log
        Return the count for 'f_search_string' or 0 in any error case (i.e. string not found or error reading file)
        """
        ret_val = 0
        command = f"ssh -o StrictHostKeyChecking=no -o LogLevel=ERROR -o UserKnownHostsFile=/dev/null -p {f_netConfig.sshPort} root@{f_netConfig.ipAddress} \"grep -c '{f_search_string}' /tmp/{self.__file_name} 2>/dev/null\""
        try:
            ret_val = subprocess.check_output(command, shell=True, universal_newlines=True)
        except:
            ret_val = 0
        #print(f'ret_val for "{f_search_string}"": {ret_val}')
        # with universal_newlines=True b'0\n' is changed to b'0'. With int(b'0'), we get a 0, i.e. the number of occurrences
        return int(ret_val)

    def determine_num_of_occurrences_of_padding_traces(self, f_netConfig):
        """
        Only if os.system call succeeded, i.e. if it is != 256 the string has been found.
        And only then the subprocess call must be made to determine the exact number of strings in the file.
        otherwise the program will crash.

        Returns the grep result on success, otherwise b'0\n'
        """
        search_string = 'Fill the missing data with the padding value 0xFF'
        return self.determine_num_of_occurrences_in_file(f_netConfig, search_string)