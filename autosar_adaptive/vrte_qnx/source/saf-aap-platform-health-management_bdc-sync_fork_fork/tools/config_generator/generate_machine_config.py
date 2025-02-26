import argparse
from pathlib import Path
import json

def generate_machine_config(cycle_time : int, wdg_max : [int], wdg_file : str, version_major:int, version_minor:int, supervision_buffer_size: int):
    """
    Generate the json content of a machine configuration with given values
    Args:
        :param cycletime: The phmd cycle time in ms
        :param wdg_max: The watchdog max timeout in ms (or 0 if no watchdog configured)
        :param wdg_file: The watchdog device file name (or "" if no watchdog configured)
        :param version_major: DSL file major version
        :param version_minor: DSL file minor version
        :param supervision_buffer_size: Buffer size value for supervisions (or None if not configured)
    :return: The json content of the machine configuration
    """
    machine_config = json.loads(
    '''
    {
        "functionCluster" : "PHMCORE",
        "versionMajor" : '''+str(version_major)+''',
        "versionMinor" : '''+str(version_minor)+''',
        "watchdogs" : [],
        "config" : [ {
            "enableTerminationRequest" : true,
            "hasValueEnableTerminationRequest" : true,
            "periodicity" : '''+str(cycle_time)+'''
        } ]
    }
    ''')

    if supervision_buffer_size != None:
        machine_config["config"][0]["bufferSizeAliveSupervision"] = supervision_buffer_size
        machine_config["config"][0]["bufferSizeDeadlineSupervision"] = supervision_buffer_size
        machine_config["config"][0]["bufferSizeLogicalSupervision"] = supervision_buffer_size

    if len(wdg_max) == 1:
        wdg_config = json.loads(
            '''
            {
                "shortName" : "Watchdog",
                "deviceFilePath" : "'''+wdg_file+'''",
                "maxTimeout" : '''+str(wdg_max[0])+''',
                "hasValueDeactivateOnShutdown" : false,
                "hasValueRequireMagicClose" : false
            }
            ''')
        machine_config["watchdogs"].append(wdg_config)
    if len(wdg_max) > 1:
        num_watchdog = 0
        for max_timeout in wdg_max:
            wdg_config = json.loads(
                '''
                {
                    "shortName" : "Watchdog'''+str(num_watchdog)+'''",
                    "deviceFilePath" : "'''+wdg_file+str(num_watchdog)+'''",
                    "maxTimeout" : '''+str(max_timeout)+''',
                    "hasValueDeactivateOnShutdown" : false,
                    "hasValueRequireMagicClose" : false
                }
                ''')
            machine_config["watchdogs"].append(wdg_config)
            num_watchdog += 1
    return machine_config

if __name__ == '__main__':
    # Version that will be used when generated flatcfg file
    defaultMajorVersion = 2
    defaultMinorVersion = 0

    my_parser = argparse.ArgumentParser()
    my_parser.add_argument("--cycle-time", action='store', type=int, required=True, help="PHM Daemon cycle time in ms")
    my_parser.add_argument("--wdg-max-timeout", nargs='*', action='store', type=int, default=[], required=False, help="Watchdog maximum timeout in ms")
    my_parser.add_argument("--wdg-file", action='store', type=str, default="", required=False, help="Watchdog device file path")
    my_parser.add_argument("--version-major", action='store',type=int, default=defaultMajorVersion, required=False, help="Major version of the generated flatcfg file")
    my_parser.add_argument("--version-minor", action='store',type=int, default=defaultMinorVersion, required=False, help="Minor version of the generated flatcfg file")
    my_parser.add_argument("--output", action='store',type=Path, required=True, help="Output dir")
    my_parser.add_argument("--supervision-buffer-size", action='store',type=int, required=False, help="Buffer size for all supervision types")

    args=my_parser.parse_args()
    machine_config = generate_machine_config(args.cycle_time, args.wdg_max_timeout, args.wdg_file, args.version_major, args.version_minor, args.supervision_buffer_size)

    # Store json PHM Daemon config
    Path(args.output).parent.mkdir(parents=True, exist_ok=True)
    with open(args.output, 'w') as f:
        json.dump(machine_config, f, indent=4)
