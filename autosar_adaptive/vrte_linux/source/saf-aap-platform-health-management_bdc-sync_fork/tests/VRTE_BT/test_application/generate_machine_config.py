import argparse
from pathlib import Path
import json

def generate_machine_config(cycle_time : int, wdg_max : int, wdg_file : str):
    """
    Generate the json content of a machine configuration with given values
    Args:
        :param cycletime: The phmd cycle time in ms
        :param wdg_max: The watchdog max timeout in ms (or 0 if no watchdog configured)
        :param wdg_file: The watchdog device file name (or "" if no watchdog configured)
    :return: The json content of the machine configuration
    """
    machine_config = json.loads(
    '''
    {
        "functionCluster" : "PHMCORE",
        "versionMajor" : 1,
        "versionMinor" : 0,
        "watchdogs" : [],
        "config" : [ {
            "enableTerminationRequest" : true,
            "hasValueEnableTerminationRequest" : true,
            "periodicity" : '''+str(cycle_time)+'''
        } ]
    }
    ''')

    if wdg_max != 0:
        wdg_config = json.loads(
            '''
            {
                "shortName" : "Watchdog",
                "deviceFilePath" : "'''+wdg_file+'''",
                "maxTimeout" : '''+str(wdg_max)+''',
                "hasValueDeactivateOnShutdown" : false,
                "hasValueRequireMagicClose" : false
            }
            ''')
        machine_config["watchdogs"].append(wdg_config)
    return machine_config

if __name__ == '__main__':
    my_parser = argparse.ArgumentParser()
    my_parser.add_argument("--cycle-time", action='store', type=int, required=True, help="PHM Daemon cycle time in ms")
    my_parser.add_argument("--wdg-max-timeout", action='store', type=int, default=0, required=False, help="Maximum watchdog timeout in ms")
    my_parser.add_argument("--wdg-file", action='store', type=str, default="", required=False, help="Watchdog device file path")
    my_parser.add_argument("--output", action='store',type=Path, required=True, help="Output dir")
    args=my_parser.parse_args()
    print(args)
    machine_config = generate_machine_config(args.cycle_time, args.wdg_max_timeout, args.wdg_file)

    # Store json PHM Daemon config
    Path(args.output).parent.mkdir(parents=True, exist_ok=True)
    with open(args.output, 'w') as f:
        json.dump(machine_config, f, indent=4)
