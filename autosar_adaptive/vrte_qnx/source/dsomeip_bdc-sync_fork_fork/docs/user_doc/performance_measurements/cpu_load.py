import pandas as pd
import re
from datetime import datetime
import os
import textwrap
import json

def get_results_lists(file_path):
    with open(file_path, 'r') as file:
        data = file.readlines()
    
    time_pattern = re.compile(r'\b\d{2}:\d{2}:\d{2}\b')
    usr_percentages_list = []
    sys_percentages_list = []
    idle_percentages_list = []
    used_mem_list = []
    free_mem_list = []

    start_timestamp = data[0]
    time_match = time_pattern.search(start_timestamp)
    if time_match:
        start_timestamp = time_match.group()
    else:
        print("Original string:", start_timestamp)
        raise ValueError("Time not found in the string.")
    end_timestamp = data[-4]
    time_match = time_pattern.search(end_timestamp)
    if time_match:
        end_timestamp = time_match.group()
    else:
        print("Original string:", end_timestamp)
        raise ValueError("Time not found in the string.")
    start_timestamp = datetime.strptime(start_timestamp, '%H:%M:%S')
    end_timestamp = datetime.strptime(end_timestamp, '%H:%M:%S')

    # Calculate the time difference
    exec_time = end_timestamp - start_timestamp

    for line in data:
        if 'CPU:' in line:
            cpu_line = re.search(r'CPU:(.*)', line).group(1)
            cpu_percentages = pd.Series(re.findall(r'(\d+)%', cpu_line)).astype(float)
            usr_percentages_list.append(cpu_percentages[0])  # 'usr' percentage
            sys_percentages_list.append(cpu_percentages[1])  # 'sys' percentage
            idle_percentages_list.append(cpu_percentages[3])  # 'idle' percentage
        elif 'Mem:' in line:
            mem_line = re.search(r'Mem:(.*)', line).group(1)
            mem = pd.Series(re.findall(r'(\d+)K', mem_line)).astype(int)
            used_mem_list.append(mem[0]) # used memory
            free_mem_list.append(mem[1]) # free memory

    return usr_percentages_list, sys_percentages_list, idle_percentages_list, used_mem_list, free_mem_list, exec_time



if __name__ == '__main__':


    paths = ['single_core/dsomeip/multiple_messages', 
             'single_core/dsomeip/single_message',
             'single_core/vsomeip/multiple_messages',
             'single_core/vsomeip/single_message',
             'single_core/iperf', 
             'two_cores/dsomeip/multiple_messages', 
             'two_cores/dsomeip/single_message',
             'two_cores/vsomeip/multiple_messages',
             'two_cores/vsomeip/single_message',
             'two_cores/iperf',
            ]

    #clear results file
    path_to_results = 'results.txt'
    with open(path_to_results, "w", newline='\n') as f:
        pass

    data = {
        'single_core': {
            'single_message': {
                'dsomeip': {},
                'vsomeip': {},
            },
            'multiple_messages' : {
                'dsomeip': {},
                'vsomeip': {},
            },
            'iperf' : {}
        },
        'two_cores': {
            'single_message': {
                'dsomeip': {},
                'vsomeip': {},
            },
            'multiple_messages': {
                'dsomeip': {},
                'vsomeip': {},
            },
            'iperf' : {}
        }
    }

    for path_to_file in paths:
        files = os.listdir(path_to_file)
        sender_files = [file for file in files if '2210' in file]
        receiver_files = [file for file in files if '2211' in file]
        loss = 0

        # this was calculated based on the output found in two_cores/iperf/iperf_output.xml
        if 'two_cores/iperf'  in path_to_file:
            loss = 30976

        usr_list_snd = []
        sys_list_snd = []
        idle_list_snd = []
        used_mem_list_snd = []
        free_mem_list_snd = []
        exec_list_snd = []

        usr_list_rcv = []
        sys_list_rcv = []
        idle_list_rcv = []
        used_mem_list_rcv = []
        free_mem_list_rcv = []
        exec_list_rcv = []

        for sender in sender_files:
            sender_path = os.path.join(path_to_file, sender)
            usr, sys, idle, used_mem, free_mem, exec_time = get_results_lists(sender_path)
            usr_list_snd += usr
            sys_list_snd += sys
            idle_list_snd += idle
            used_mem_list_snd += used_mem
            free_mem_list_snd += free_mem
            exec_list_snd.append(exec_time)

        for receiver in receiver_files:
            receiver_path = os.path.join(path_to_file, receiver)
            usr, sys, idle, used_mem, free_mem, exec_time = get_results_lists(receiver_path)
            usr_list_rcv += usr
            sys_list_rcv += sys
            idle_list_rcv += idle
            used_mem_list_rcv += used_mem
            free_mem_list_rcv += free_mem
            exec_list_rcv.append(exec_time)

        mean_usr_snd = pd.Series(usr_list_snd).mean()
        mean_sys_snd = pd.Series(sys_list_snd).mean()
        mean_idle_snd = pd.Series(idle_list_snd).mean()
        mean_total_snd = mean_sys_snd + mean_usr_snd
        mean_used_memory_snd = pd.Series(used_mem_list_snd).mean()
        mean_used_memory_snd = mean_used_memory_snd * 0.001024
        mean_free_memory_snd = pd.Series(free_mem_list_snd).mean()
        mean_free_memory_snd = mean_free_memory_snd * 0.001024
        mean_exec_time_snd = pd.Series(exec_list_snd).mean()
        mean_exec_time_snd = mean_exec_time_snd.total_seconds()


        mean_usr_rcv = pd.Series(usr_list_rcv).mean()
        mean_sys_rcv = pd.Series(sys_list_rcv).mean()
        mean_idle_rcv = pd.Series(idle_list_rcv).mean()
        mean_total_rcv = mean_sys_rcv + mean_usr_rcv
        mean_used_memory_rcv = pd.Series(used_mem_list_rcv).mean()
        mean_used_memory_rcv = mean_used_memory_rcv * 0.001024
        mean_free_memory_rcv = pd.Series(free_mem_list_rcv).mean()
        mean_free_memory_rcv = mean_free_memory_rcv * 0.001024
        mean_exec_time_rcv = pd.Series(exec_list_rcv).mean()
        mean_exec_time_rcv = mean_exec_time_rcv.total_seconds()

        tmp = path_to_file.split('/')
        if 'iperf' in path_to_file:
            # iperf has different path
            # also for iperf the sender is actually the client that is running 
            # on second machine with port 2211
            data[tmp[0]][tmp[1]]['SENDER'] = {
                "usr" : f'{mean_usr_rcv:.2f}%',
                "sys" : f'{mean_sys_rcv:.2f}%',
                "idle" : f'{mean_idle_rcv:.2f}%',
                "total" : f'{mean_total_rcv:.2f}%',
                "used" : f'{mean_used_memory_rcv:.2f}MB',
                "free" : f'{mean_free_memory_rcv:.2f}MB',
                "time" : f'{mean_exec_time_rcv} sec',
                "loss" : f'{loss}/640000, {(loss/640000)*100}% packets lost'
            }
            data[tmp[0]][tmp[1]]['RECEIVER'] = {
                "usr" : f'{mean_usr_snd:.2f}%',
                "sys" : f'{mean_sys_snd:.2f}%',
                "idle" : f'{mean_idle_snd:.2f}%',
                "total" : f'{mean_total_snd:.2f}%',
                "used" : f'{mean_used_memory_snd:.2f}MB',
                "free" : f'{mean_free_memory_snd:.2f}MB',
                "time" : f'{mean_exec_time_snd} sec'
            }
        else:
            data[tmp[0]][tmp[2]][tmp[1]]['SENDER'] = {
                "usr" : f'{mean_usr_snd:.2f}%',
                "sys" : f'{mean_sys_snd:.2f}%',
                "idle" : f'{mean_idle_snd:.2f}%',
                "total" : f'{mean_total_snd:.2f}%',
                "used" : f'{mean_used_memory_snd:.2f}MB',
                "free" : f'{mean_free_memory_snd:.2f}MB',
                "time" : f'{mean_exec_time_snd} sec'
            }

            data[tmp[0]][tmp[2]][tmp[1]]['RECEIVER'] = {
                "usr" : f'{mean_usr_rcv:.2f}%',
                "sys" : f'{mean_sys_rcv:.2f}%',
                "idle" : f'{mean_idle_rcv:.2f}%',
                "total" : f'{mean_total_rcv:.2f}%',
                "used" : f'{mean_used_memory_rcv:.2f}MB',
                "free" : f'{mean_free_memory_rcv:.2f}MB',
                "time" : f'{mean_exec_time_rcv} sec'
            }
    
    with open(path_to_results, "w") as f:
        json.dump(data,f, indent=4)

    