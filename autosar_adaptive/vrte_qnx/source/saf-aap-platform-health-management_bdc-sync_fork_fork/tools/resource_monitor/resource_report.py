"""
Generate a resource consumption report, combining the results of individual stress tests
"""
import logging
import csv
from pathlib import Path

def import_requirements():
    """
    Check whether the required modules are available or not
    """
    has_requirements = False
    try:
        import matplotlib.pyplot as plt
        import numpy as np
        has_requirements = True
    except ModuleNotFoundError:
        pass
    return has_requirements

def generate_report(root_folder: str):
    """
    Entrypoint for generating plots.
    precondition: numpy and matplotlib modules need to be available, otherwise plotting is skipped

    :param root_folder: The root path to the measurement results, example: ./_bt/pytest/Performance/stress_test
    """
    if not import_requirements():
        logger = logging.getLogger()
        logger.warning("Skipping plot generation. matplotlib or numpy module is not available")
        return

    rootdir = Path(root_folder)
    # Return a list of subdirectories
    dir_list = [f for f in rootdir.glob('test_stress_scenario*') if f.is_dir()]
    dir_list.sort()
    for dir in dir_list:
        _generate_scenario_report(str(dir))
    _generate_overarching_report(dir_list)

def _generate_overarching_report(dir_list : list):
    """
    Generate plots to visualize the results across different stress test scenarios
    :param dir_list: The list of paths pointing to result files of each scenario
    """
    _generate_overarching_report_cpu(dir_list)
    _generate_overarching_report_mem(dir_list)

def _generate_overarching_report_cpu(dir_list : list):
    """
    Generate plot to visualize the CPU load across all stress test scenarios
    :param dir_list: The list of paths pointing to result files of each scenario
    """
    if len(dir_list) == 0:
        return

    import numpy as np
    scenario_statistics = {}
    for scneario_dir in dir_list:
        rootdir = Path(scneario_dir)
        scenario_name = rootdir.stem
        scenario_statistics[scenario_name] = []
        cpu_files = [f for f in rootdir.glob('*cpu_load_result.csv') if f.is_file()]
        data = _read_scenario_cpu_data(cpu_files)
        avg = np.average([entry["average"] for entry in data])
        minimum = min([entry["min"] for entry in data])
        peak = max([entry["peak"] for entry in data])
        scenario_statistics[scenario_name] = {"min":minimum, "peak":peak, "average":avg}
    
    import matplotlib.pyplot as plt
    scenario_names = list(scenario_statistics.keys())
    scenario_names.sort()

    plt.clf()
    plt.title("CPU util comparison across stress test scenarios")
    plt.xlabel("Scenario")
    plt.ylabel("CPU Util (%)")
    x_values=[]
    y_values=[]
    yerr_lower = []
    yerr_upper = []
    for scenario in scenario_names:
        entry = scenario_statistics[scenario]
        minimum = entry["min"]
        peak = entry["peak"]
        average = entry["average"]
        x_values.append(scenario)
        y_values.append(average)
        yerr_lower.append(average-minimum)
        yerr_upper.append(peak-average)

    yerr = [yerr_lower, yerr_upper]
    # do the plotting
    plt.errorbar(x_values, y_values, yerr=yerr, fmt='o', alpha=.75, capsize=5, capthick=2)
    plt.tick_params(axis='x', labelsize=4)

    #plt.legend(loc="upper right")
    plt.savefig(str(dir_list[0])+"/../cpu_overall.png", dpi=600)


def _generate_overarching_report_mem(dir_list : list):
    """
    Generate plot to visualize the Memory load across all stress test scenarios
    :param dir_list: The list of paths pointing to result files of each scenario
    """
    if len(dir_list) == 0:
        return

    scenarios = []
    heap = []
    stack = []
    lib = []
    shmem = []
    other = []
    code = []
    data = []
    for scenario_dir in dir_list:
        rootdir = Path(scenario_dir)
        scenario_name = rootdir.stem
        scenarios.append(scenario_name)
        mem_files = [f for f in rootdir.glob('*memory_data_result.csv') if f.is_file()]
        scenario_data=_read_scenario_mem_data(mem_files)
        heap.append(scenario_data["heap"][0])
        stack.append(scenario_data["stack"][0])
        lib.append(scenario_data["lib"][0])
        shmem.append(scenario_data["shmem"][0])
        other.append(scenario_data["other"][0])
        code.append(scenario_data["code"][0])
        data.append(scenario_data["data"][0])

    import matplotlib.pyplot as plt
    fig, ax = plt.subplots(2)
    ax[0].set_title("Memory Util")
    ax[0].set_xlabel("Scenario")
    ax[0].set_ylabel("Memory [kB]")
    ax[0].plot(scenarios, heap, color="green", label="Heap")
    ax[0].plot(scenarios, stack, color="red", label="Stack")
    ax[0].plot(scenarios, lib, color="blue", label="Lib")
    ax[0].plot(scenarios, shmem, color="pink", label="Shmem")
    ax[0].plot(scenarios, other, color="brown", label="Other")
    ax[0].plot(scenarios, code, color="black", label="Code")
    ax[0].plot(scenarios, data, color="violet", label="Data")
    ax[0].tick_params(axis='x', labelsize=4)
    ax[0].legend(loc="upper left", fontsize=6)

    ax[1].set_title("Memory Util without Shmem and lib")
    ax[1].set_xlabel("Scenario")
    ax[1].set_ylabel("Memory [kB]")
    ax[1].plot(scenarios, heap, color="green", label="Heap")
    ax[1].plot(scenarios, stack, color="red", label="Stack")
    ax[1].plot(scenarios, other, color="brown", label="Other")
    ax[1].plot(scenarios, code, color="black", label="Code")
    ax[1].plot(scenarios, data, color="violet", label="Data")
    ax[1].legend(loc="upper left", fontsize=6)
    fig.tight_layout()
    ax[1].tick_params(axis='x', labelsize=4)
    plt.savefig(str(dir_list[0])+"/../memory.png", dpi=600)


def _generate_scenario_report(scenario_folder : str):
    """
    Generate plot to visualize the Memory load and CPU load of a single scenario
    :param scenario_folder: The path pointing to result files of one individual scenario
    """
    rootdir = Path(scenario_folder)
    scenario_name = rootdir.stem
    cpu_files = [f for f in rootdir.glob('*cpu_load_result.csv') if f.is_file()]
    mem_files = [f for f in rootdir.glob('*memory_data_result.csv') if f.is_file()]
    _generate_scenario_cpu_report(scenario_name, scenario_folder, cpu_files)
    _generate_scenario_mem_report(scenario_name, scenario_folder, mem_files)

def _generate_scenario_cpu_report(scenario_name : str, scenario_folder: str, cpu_files : list):
    """
    Generate plot to visualize the CPU load of a single scenario
    :param scenario_name: The name of the scenario
    :param scenario_folder: The path pointing to result files of one individual scenario
    :param cpu_files: The list of paths pointing to the cpu load results of this scenario
    """
    if len(cpu_files) == 0:
        return

    data = _read_scenario_cpu_data(cpu_files)
    _plot_cpu_per_phm_cycle(scenario_folder, data)

def _read_scenario_cpu_data(cpu_files : list):
    """
    Parse the cpu load result files and return the parsed results
    :param cpu_files: The list of paths pointing to the cpu load results of this scenario
    :return: List of dictionaries containing the parsed results of each file
    """
    data = []
    for file in cpu_files:
        cycle_time, report_cycle, measurement_interval = _get_test_properties(str(file))
        with open(file) as f:
            sample = {"file": file, "cycle_time": cycle_time, "report_cycle" : report_cycle, "cpu":[], "time":[], "average":0, "peak":0, "min":0}
            timestamps=[]
            reader = csv.DictReader(f, delimiter=",")
            for line in reader:
                sample["cpu"].append(float(line["CpuUtil(%)"]))
                timestamps.append(int(line["Timestamp(ms)"]) // 1000)
            # Make timestamps relative to start time point
            # For the first measurement we have already taken 2 measurements, so the 
            # measurement interval has already passed once.
            sample["time"] = [ (t-min(timestamps)) + measurement_interval for t in timestamps]
            
            import numpy as np
            sample["average"] = np.average(sample["cpu"])
            sample["peak"] = max(sample["cpu"])
            sample["min"] = min(sample["cpu"])
        data.append(sample)
    return data

def _read_scenario_mem_data(mem_files:list):
    """
    Parse the memory load result files and return the parsed results.
    Note: We assume that the memory consumption is the same for all files,
    therefore we only read and parse the first file.

    :param mem_files: The list of paths pointing to the memory consumption results of this scenario
    :return: Dictionary containing the parsed results
    """
    import numpy as np
    if len(mem_files) == 0:
        return {}
    
    lines = []
    with open(mem_files[0]) as f:
        reader = csv.DictReader(f, delimiter=',')
        for line in reader:
            lines.append(line)
    result = {}
    result["timestamps"] = [int(line["Timestamp(ms)"]) for line in lines]
    result["heap"] = np.array([int(line["Heap(kB)"]) for line in lines])
    result["stack"] = np.array([int(line["Stack(kB)"]) for line in lines])
    result["lib"] = np.array([int(line["Lib(kB)"]) for line in lines])
    result["shmem"] = np.array([int(line["Shmem(kB)"]) for line in lines])
    result["other"] = np.array([int(line["Other(kB)"]) for line in lines])
    result["code"] = np.array([int(line["Code(kB)"]) for line in lines])
    result["data"] = np.array([int(line["Data(kB)"]) for line in lines])
    return result

def _generate_scenario_mem_report(scenario_name : str, scenario_folder: str, mem_files : list):
    """
    Generate the plot for memory utilization of a single scenario

    :param scenario_name: The name of the scenario
    :param scenario_folder: The path pointing to result files of one individual scenario
    :param mem_files: The list of paths pointing to the memory consumption results of this scenario
    """
    if len(mem_files) == 0:
        return

    import matplotlib.pyplot as plt
    data = _read_scenario_mem_data(mem_files)
    xlabels = [ (time - min(data["timestamps"])) / 1000 for time in data["timestamps"]]
    width = 0.30
    fig, ax = plt.subplots(2)
    ax[0].bar(xlabels, data["code"], width=width, label='Code(kB)')
    ax[0].bar(xlabels, data["data"], width=width,bottom=data["code"], label='Data(kB)')
    ax[0].bar(xlabels, data["heap"], width=width, bottom=data["data"]+data["code"], label='Heap(kB)')
    ax[0].bar(xlabels, data["stack"], width=width, bottom=data["heap"]+data["data"]+data["code"], label='Stack(kB)')
    ax[0].bar(xlabels, data["lib"], width=width,bottom=data["stack"]+data["heap"]+data["data"]+data["code"], label='Lib(kB)')
    ax[0].bar(xlabels, data["shmem"],width=width, bottom=data["lib"]+data["stack"]+data["heap"]+data["data"]+data["code"],label='Shmem(kB)')
    ax[0].bar(xlabels, data["other"], width=width, bottom=data["shmem"]+data["lib"]+data["stack"]+data["heap"]+data["data"]+data["code"],label='Other(kB)')
    ax[0].set_ylabel('Memory [kB]')
    ax[0].set_xlabel('Timestamp [sec]')
    ax[0].set_title('Memory Consumption')
    ax[0].legend(loc='upper right')
    ax[1].bar(xlabels, data["code"], width=width, label='Code(kB)')
    ax[1].bar(xlabels, data["data"], width=width,bottom=data["code"], label='Data(kB)')
    ax[1].bar(xlabels, data["heap"], width=width, bottom=data["data"]+data["code"], label='Heap(kB)')
    ax[1].bar(xlabels, data["stack"], width=width, bottom=data["heap"]+data["data"]+data["code"], label='Stack(kB)')
    ax[1].bar(xlabels, data["other"], width=width, bottom=data["stack"]+data["heap"]+data["data"]+data["code"],label='Other(kB)')
    ax[1].set_ylabel('Memory [kB]')
    ax[1].set_xlabel('Timestamp [sec]')
    ax[1].set_title('Memory Consumption (without shared libraries and shmem)')
    ax[1].legend(loc='upper right')
    fig.tight_layout()
    plt.savefig(scenario_folder+"/memory.png", dpi=600)

def _plot_cpu_per_phm_cycle(scenario_folder : str, data : list):
    """
    Generate the plot for cpu utilization of a single scenario

    :param scenario_folder: The path pointing to result files of one individual scenario
    :param data: The parsed CPU load results for this scenario
    """
    import matplotlib.pyplot as plt
    # Obtain unique list of all used phmd cylce times
    phmd_cycles = set([entry["cycle_time"] for entry in data])

    # Used for sorting by report_cycle so that the graphs the same report_cycle lines
    # get the same color across different images
    def get_report_cycle(entry):
        return entry["report_cycle"]

    # Generate a separate plot for each different phmd cycle time
    for cycle_time in phmd_cycles:
        entries = [entry for entry in data if entry["cycle_time"] == cycle_time]
        entries.sort(key=get_report_cycle)

        plt.clf()
        plt.title("CPU Util with " + str(cycle_time) +"ms phmd cycle time")
        plt.xlabel("Test Execution (sec)")
        plt.ylabel("CPU Util (%)")
        for sample in entries:
            plt.plot(sample["time"], sample["cpu"], label="report " + str(sample["report_cycle"]) + "ms")
        plt.legend(loc="upper right")
        plt.ylim(bottom=0)
        plt.savefig(scenario_folder+"/cpu_"+str(cycle_time)+"ms_cycle"+".png", dpi=600)

def _get_test_properties(file : str):
    """
    Extract the PHM cycle time and the checkpoint reporting cycle from the file name.
    This information is encoded in the file name as "*_ct_<phmd cycle time>_*" and "*_rc_<reporting cycle>_*"
    and "*_meas_<measurement interval>*"
    Numbers are in ms.

    :param file: Path of a single file with measurement results
    :return: (PHM Cycle Time, Checkpoint reporting cycle time, Measurement interval)
    """
    cycle_time = 0
    report_cycle = 0
    measurement_interval = 0
    parts = file.split("_")
    for i in range(0, len(parts)):
        if parts[i] == "ct":
            cycle_time = int(parts[i+1])
        elif parts[i] == "rc":
            report_cycle = int(parts[i+1])
        elif parts[i] == "meas":
            measurement_interval = int(parts[i+1])
    return cycle_time, report_cycle, measurement_interval
