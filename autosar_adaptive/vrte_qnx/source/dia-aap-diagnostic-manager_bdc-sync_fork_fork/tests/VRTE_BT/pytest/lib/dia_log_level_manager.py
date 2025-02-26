########################################################################################################################
#
# \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
helper for managing the DM log level
"""
from enum import IntEnum
#from lib.dia_debug import ScopeTrace
import lib.utils as utils

class LogLevel(IntEnum):
    """
    Represents the LogLevel which can be set via Service 0xBA (SetTraceContext)
    """
    FATAL   =  0,
    ERROR   =  1,
    WARNING =  2,
    MINIMAL =  3,
    INFO1   =  4,
    INFO2   =  5,
    INFO3   =  6,
    INFO4   =  7,
    INFO    =  8,
    DEBUG1  =  9,
    DEBUG2  = 10,
    DEBUG3  = 11,
    DEBUG4  = 12,
    DEBUG   = 13 

class LogLevelManager:
    """
    Class for managing the current log level of DM which works with LogLevel enum.
    It remembers on construction the current log level from DM and allows to restore
    it at any time.
    """

    # member variables
    __current_log_level  = LogLevel.FATAL
    __initial_log_level  = LogLevel.FATAL
    __doip_client        = None # stores a reference to the doip client

    def __init__(self, f_dc):
        """
        Constructor. Remembers the initial log level
        """
        self.__doip_client        = f_dc
        self.__current_log_level  = LogLevel(utils.get_tracelevel(self.__doip_client))
        self.__initial_log_level  = self.__current_log_level
        
    
    def set_log_level(self, f_new_log_level):
        """
        Set the log level to 'f_new_log_level'' (from type LogLevel).
        Returns True on success and False on any error.
        """
        if utils.set_tracelevel(self.__doip_client, "{:02X}".format(f_new_log_level)):
            self.__current_log_level = f_new_log_level
            print('Log level after setting it: ', self.__current_log_level)
            return True
        print('setting log level did not succeed')
        return False
    
    def get_log_level(self):
        """
        Returns the current log level which is stored in member '__current_log_level'.
        """
        return self.__current_log_level
    
    def restore_log_level(self):
        """
        Restore the log level to the initial state which was remembered on construction.
        """
        if utils.set_tracelevel(self.__doip_client, "{:02X}".format(self.__initial_log_level)):
            self.__current_log_level = self.__initial_log_level
            print('Log level after restoring it: ', self.__current_log_level)
            return True
        print('restoring log level did not succeed')
        return False
