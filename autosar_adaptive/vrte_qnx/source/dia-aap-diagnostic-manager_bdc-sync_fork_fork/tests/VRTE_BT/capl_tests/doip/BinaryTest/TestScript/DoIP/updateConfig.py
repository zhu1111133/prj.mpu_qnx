# @copyright 2023-2024 ETAS GmbH. All rights reserved.

from argparse import ArgumentParser
from pytatoo import ConnectionDetails, SshClient
import socket
import os
import struct
from pathlib import Path

########################################################################################################################

## Parse the command line
#  --updateFlatcfg      -- Option to update flatcfg.bin
#  --inputPath       -- Folder containing the new version of flatcfg.bin in case of updateFlagcfg; Folder containing the new version of TestAppData.json in case of updateTestAppDataConfig
#  --updateTestAppDataConfig        -- Option to update TestAppData.json
#  --stopUdsServicesTestApp         -- Option to stop  RbdiagUdsservicesTestApp
#  --startUdsServicesTestApp        -- Option to start RbdiagUdsservicesTestApp
# @return parsed command line object
def __parse_arguments( ):
    parser = ArgumentParser()
    parser.add_argument("--updateFlatcfg",
                       dest="UPDATE_FLATCFG",
                       help="Update flatcfg.bin",
                       action='store_true')
    parser.add_argument("--updateTestAppDataConfig",
                       dest="UPDATE_TESTAPPDATA",
                       help="Update TestAppData.json",
                       action='store_true')
    parser.add_argument("--stopUdsServicesTestApp",
                       dest="STOP_UDSSERVICESTESTAPP",
                       help="Shutdown RbdiagUdsservicesTestApp",
                       action='store_true')
    parser.add_argument("--startUdsServicesTestApp",
                       dest="START_UDSSERVICESTESTAPP",
                       help="Startup RbdiagUdsservicesTestApp",
                       action='store_true')
    parser.add_argument("--inputPath",
                       dest="INPUT_PATH",
                       help="Folder containing the new version of flatcfg.bin in case of updateFlagcfg; Folder containing the new version of TestAppData.json in case of updateTestAppDataConfig",)
    return parser


def create_connection(ipAddress, sshPort):
    ssh_client = SshClient(connection_details=ConnectionDetails(name='SSH client', hostname=ipAddress, port=sshPort, username="root", password="root"), timeout=60)
    return ssh_client


def update_ConfigFile(ssh_client, oldFileName, newFileName):
    with ssh_client:
        # check if file exists
        exit_status, _, _ = ssh_client.exec_command_blocking(f'test -e {oldFileName}')
        if (exit_status != 0):
            print(f'rename {oldFileName} failed')
            return False

        # file exists, rename
        exit_status, _, _ = ssh_client.exec_command_blocking(f'cp {oldFileName} {newFileName}')
        if (exit_status != 0):
            print(f'command rename {oldFileName} failed')
            return False

    print(f'renamed {oldFileName} successfully')
    return True

def restartDaemon(ssh_client):
    # Restart daemon (soft reset).
    print("\n=> Restart daemon (soft reset)")
    with ssh_client:
        exit_status, stdout, stderr = ssh_client.exec_command_blocking('/opt/vrte/etc/runtime_manager.sh -d')
        print("Restarting diagnostic daemon")
        print("\n" + stdout)
        if exit_status != 0:
            print(f'"restartDaemon failed!')
            return False
    print(f'restartDaemon successfully!')
    return True

def restartUdsServiceTestAppAndDaemon(ssh_client):
    print("\n=> Restart RbdiagUdsservicesTestApp and daemon")
    with ssh_client:
        ssh_cmd = '/opt/vrte/etc/runtime_manager.sh -u -d'
        exit_status, stdout, stderr = ssh_client.exec_command_blocking(ssh_cmd)
        print("Restarting UdsServiceTestApp and daemon")
        print("\n" + stdout)
        if exit_status != 0:
            print(f'Restarting RbdiagUdsservicesTestApp failed!')
            return False
    print(f'Restarting RbdiagUdsservicesTestApp successfully!')
    return True

def stopUdsServiceTestApp(ssh_client):
    print("\n=> Stop RbdiagUdsservicesTestApp")
    with ssh_client:
        ssh_cmd = '/opt/vrte/etc/runtime_manager.sh -su'
        exit_status, stdout, stderr = ssh_client.exec_command_blocking(ssh_cmd)
        print("Stopping RbdiagUdsservicesTestApp")
        print("\n" + stdout)
        if exit_status != 0:
            print(f'Stopping RbdiagUdsservicesTestApp failed!')
            return False
    print(f'Stopping RbdiagUdsservicesTestApp successfully!')
    return True

def startUdsServiceTestApp(ssh_client):
    print("\n=> Start RbdiagUdsservicesTestApp")
    with ssh_client:
        ssh_cmd = '/opt/vrte/etc/runtime_manager.sh -u'
        exit_status, stdout, stderr = ssh_client.exec_command_blocking(ssh_cmd)
        print("Starting RbdiagUdsservicesTestApp")
        print("\n" + stdout)
        if exit_status != 0:
            print(f'Starting RbdiagUdsservicesTestApp failed!')
            return False
    print(f'Starting RbdiagUdsservicesTestApp successfully!')
    return True

# copied over from "tests/VRTE_BT/pytest/lib/test_app_manager/ConfigUpdater.py"
def SendJsonFileTCP(hostname, port, filename):
    json_file = Path(filename)
    bin_file = json_file.with_suffix('.bin')

    if not json_file.exists():
        print ("filename: " + filename + " does not exist")
        return False

    # convert json file to flatbuffer bin file
    flatc_cmd = './flatc'
    if os.name == 'nt':
        flatc_cmd = 'flatc'
    command = f'{flatc_cmd} -o {str(json_file.parent)} --binary TestAppData.fbs {str(json_file)}'
    if os.system(command) != 0:
        print(f'"{command}" failed!')
        return False

    # Create a TCP/IP socket
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)

    sock.settimeout(5)

    msg = "\n- Sending JSON File through TCP to GenericTestApp"

    try:
        # Connect the socket to the port where the server is listening
        server_address = (hostname, int(port))
        msg += '\n- Connecting to '+ str(server_address)
        print (msg)
        sock.connect(server_address)
    except OSError as err:
        msg += "\n- Exception caught : " + str(err)
        print (msg)
        return False

    try:
        ret = False
        with open(bin_file, 'rb') as f:
            bin_data = f.read(-1)

        packet = struct.pack('II', 0x02, len(bin_data))
        packet += bin_data
        sock.send(packet)

        message = 'C'
        # Look for the response
        amount_received = 0
        amount_expected = len(message)
        while amount_received < amount_expected:
            data = sock.recv(1)
            amount_received += len(data)
            if (len(data) == 0):
                msg = '\n- Error: Received empty data'
            elif (data[0] == 0x01):
                msg = '\n- Received POS ACK '
                print (msg)
                ret = True
            elif (data[0] == 0xFF):
                msg = '\n- Received NEG ACK '
                print (msg)
            else:
                msg = '\n- Received error value' + str(data)
                print (msg)

    finally:
        msg = '\n- Closing socket'
        print (msg)
        sock.close()

    return ret

if __name__ == '__main__':
    # check arguments
    parser = __parse_arguments( )
    args = parser.parse_args( )

    # create ssh connection to target
    ssh_client = create_connection('192.168.115.20', 22)

    # Update flatcfg.bin
    if args.UPDATE_FLATCFG:
        _flatcfg_bin_src_filename = '/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/' + args.INPUT_PATH + '/aradiagd__prp_class1_SWCL_flatcfg.bin'
        _flatcfg_bin_dest_filename = '/opt/vrte/dia-diagnostic-manager/etc/ecu-cfg/aradiagd__prp_class1_SWCL_flatcfg.bin'

        print("=> Update target " + _flatcfg_bin_dest_filename + " with " + _flatcfg_bin_src_filename)
        if not update_ConfigFile(ssh_client, _flatcfg_bin_src_filename, _flatcfg_bin_dest_filename):
            raise RuntimeError(f'update aradiagd__prp_class1_SWCL_flatcfg.bin failed!')
        print("=> Update target " + _flatcfg_bin_dest_filename + " with " + _flatcfg_bin_src_filename + " successfully.")
        restartDaemon(ssh_client)
    # Update TestAppData.bin under RbdiagUdsservicesTestApp
    elif args.UPDATE_TESTAPPDATA:
        print("=> Update target RbdiagUdsservicesTestApp with " + args.INPUT_PATH)
        if not SendJsonFileTCP(ssh_client.connection_details.hostname, 14000, args.INPUT_PATH):
            raise RuntimeError(f'update target RbdiagUdsservicesTestApp failed!')
        print("=> Update target RbdiagUdsservicesTestApp with " + args.INPUT_PATH + " successfully.")
    # Stop RbdiagUdsservicesTestApp
    elif args.STOP_UDSSERVICESTESTAPP:
        print("=> Stop RbdiagUdsservicesTestApp")
        if not stopUdsServiceTestApp(ssh_client):
            raise RuntimeError(f'Stopping RbdiagUdsservicesTestApp failed!')
        print("Stopping RbdiagUdsservicesTestApp successfully!")
    # Start RbdiagUdsservicesTestApp
    elif args.START_UDSSERVICESTESTAPP:
        print("=> Start RbdiagUdsservicesTestApp")
        if not startUdsServiceTestApp(ssh_client):
            raise RuntimeError(f'Starting RbdiagUdsservicesTestApp failed!')
        print("Starting RbdiagUdsservicesTestApp successfully!")
