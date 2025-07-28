"""
Analyze heap
"""
import logging
import os
import subprocess

def verify_heap_log(testname: str) -> bool:
    """
    Analyze heap measurements from heap logs 

    Params:
        :param testname: testcase name
        :return: True if heap allocation does not exist, else False
    """
    is_success = False
    logger = logging.getLogger()
    local_path="./_bt/logs/" + testname

    if os.path.exists(local_path):
        counter_log_files = 0
        counter_suffix = 0
        flag_heap_found = False
        log_path = local_path + '/phm_heap.log'
        log_path_last_heap_found = log_path
        while True:
            if os.path.exists(log_path):
                logger.info("Analyzing " + log_path)
                counter_log_files += 1
                translate_heap_log(log_path)
                if is_heap_found(log_path):
                    flag_heap_found = True
                    log_path_last_heap_found = log_path
                # update next log file
                log_path = local_path + '/phm_heap.log.{cf:03}'.format(cf=counter_suffix)
                counter_suffix += 1
            else:
                break
        if counter_suffix >= 1000:
            logger.error("High number(>=1000) of PHM heap logs are detected. Adjust storage capacity in tools/heap_trace/ldpreload.c.")
        elif counter_log_files == 0:
            logger.error("PHM heap logs are not found.")
        elif flag_heap_found == True:
            logger.error("Heap allocation is detected in rb-phmd during kRunning. See log file " + \
                         log_path_last_heap_found.replace('phm_heap','phm_heap_translated') + " (last occurrence)")
        else:
            logger.info("No heap allocation is detected in rb-phmd during kRunning.")
            is_success = True
    else:
        logger.error("Test/log folder is not found.")

    return is_success


def is_heap_found(log_path: str) -> bool:
    """
    Detect if heap is found for rb-phmd in a single log file

    Params:
        :param log_path: heap log
        :return: True if heap allocation exists, else False
    """
    with open(log_path, 'r') as fp:
        log_lines = fp.readlines()
        for row in log_lines:
            if row.startswith("====#"):
                return True
    return False


def translate_heap_log(log_path: str):
    """
    Translate heap log into readable log (phm_heap.log.x -> phm_heap_translated.log.x)

    Params:
        :param log_path: heap log
    """
    output_path = log_path.replace('phm_heap','phm_heap_translated')
    with open(output_path, 'w') as fp: 
        subprocess.run(['./tools/heap_trace/heap_convert.py', log_path, '.'], stdout=fp)  

