########################################################################################################################
#
# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
#
########################################################################################################################
"""
helper for debugging / developing python test scripts
"""

class ScopeTrace:
    """
    A ScopeTrace class which prints out function start and
    function end automatically for debugging purposes. 
    Especially useful if you have multiple 'returns' in 
    your function.
    
    Example usage:
        dummy = ScopeTrace('my_function_name')
        (dummy)
        
    Hints: 
        - To get the name of your function automatically, you can write
             import sys
             ...
             dummy = ScopeTrace(sys._getframe().f_code.co_name)
             (dummy)
        
        - Assignment to the variable dummy is necessary that the destructor will
          be called when the function returns. Without the assignment to a variable
          the destructor will be called immediately.
        
        - The statement '(dummy)' is necessary to suppress a warning that dummy 
          is not used in the function.
    """
    m_functionName = ''
    def __init__(self,f_functionName):
        self.m_functionName = f_functionName
        print(">>>> %s()"%self.m_functionName)
    def __del__(self):
        print("<<<< %s()"%self.m_functionName)