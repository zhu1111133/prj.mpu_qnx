#!/usr/bin/env python3

import argparse
import pathlib
import subprocess
import shlex
import time
import os
import sys
import signal


start_epilog = '''
Runs the daemon as specified by -d and the test app as specified by -t.
More instances of the test app can be run in parallel by specifing -n flag.
All subprocesses will have their stdout/stderr redirected to a file in the directory specified by -l.
A delay can be added, with -w, before starting the test app(s) to give the daemon time to start.
The PIDs of the test app instances will be written to the file sepcified by -i.

Example:

$ ./test-driver.py start -l /tmp/logs -d './bin/crypto_daemon -c json' -w 2 -t './bin/crypto_qtapp --gtest-filter=Cryp* --gtest-repeat=2' -n 2

- run the daemon with json config parser:
-d './bin/crypto_daemon -c json'

- wait 2 seconds for the daemon to start:
-w 2

- run all the tests that start with Cryp and repeat them two times:
-t './bin/crypto_qtapp --gtest-filter=Cryp* --gtest-repeat=2'

- run two instances of the test app in parallel:
-n 2

- write the logs in the '/tmp/logs':
-l /tmp/logs
'''

stop_epilog = '''
Sends SIGTERM(15) to all PIDs found in the file specified by -i.
That file is writen when the tests are started(via the 'start' subcommand).

Example:

$ ./test-driver.py start -d './bin/crypto_daemon -c json' -t './bin/crypto_qtapp'
$ ./test-driver.py stop

or

$ ./test-driver.py start -d './bin/crypto_daemon -c json' -t './bin/crypto_qtapp' -i ~/tmp/apps
$ ./test-driver.py stop -i ~/tmp/apps
'''

class Process:
    def __init__(self, cmd_str):
        self.args = shlex.split(cmd_str)
        self.args[0] = os.path.realpath(self.args[0])
        self.exe_name = os.path.basename(self.args[0])
        self.cwd = os.path.realpath(os.path.dirname(self.args[0]))

    def run(self, logfile_path):
        self.logfile = open(logfile_path, 'w')
        self.proc = subprocess.Popen(self.args, stdout=self.logfile, stderr=self.logfile, cwd=self.cwd)


def create_logfile_path(log_base_dir, exe_name, i=-1):
    if i == -1:
        return os.path.join(log_base_dir, exe_name + '.log')
    else:
        return os.path.join(log_base_dir, exe_name + '.' + str(i) + '.log')


def print_exit_status(status):
    if status < 0:
        return 'killed by signal %d' % (status*(-1))
    else:
        return 'exited with code %d' % (status)


def start_cmd(args):
    args.log_base_dir = os.path.realpath(args.log_base_dir)

    print('==args:')
    print('==  daemon_command:', args.daemon_command)
    print('==  testapp_command:', args.testapp_command)
    print('==  testapp_instances:', args.testapp_instances)
    print('==  log_base_dir:', args.log_base_dir)
    print('==  wait_for_daemon:', args.wait_for_daemon)
    print('==  instance_file:', args.instance_file)

    os.makedirs(args.log_base_dir, exist_ok=True)

    print('==starting daemon...')
    daemon_process = Process(args.daemon_command)
    daemon_process.run(create_logfile_path(args.log_base_dir, daemon_process.exe_name))
    print('==started with pid %d' % daemon_process.proc.pid)

    if args.wait_for_daemon:
        print('==waiting {} seconds for daemon to start...'.format(args.wait_for_daemon))
        time.sleep(args.wait_for_daemon)
        print('==done')

    testapp_processes = []

    with open(os.path.join(args.instance_file), 'w') as f:
        for i in range(args.testapp_instances):
            print('==starting testapp %d...' % i)
            p = Process(args.testapp_command)
            p.run(create_logfile_path(args.log_base_dir, p.exe_name, i))
            testapp_processes.append(p)
            f.write(str(p.proc.pid) + '\n')
            print('==started with pid %d' % p.proc.pid)

    for p in testapp_processes:
        p.proc.wait()

    if daemon_process.proc.poll() == None:
        daemon_process.proc.terminate()
    daemon_process.proc.wait()

    ok = True

    print('==RESULTS:')
    print('==daemon(%d): %s' %
          (daemon_process.proc.pid,
           print_exit_status(daemon_process.proc.returncode)))
    ok &= (daemon_process.proc.returncode == 0 or daemon_process.proc.returncode == -15)

    for i in range(len(testapp_processes)):
        print('==testapp %d(%d): %s' %
              (i,
               testapp_processes[i].proc.pid,
               print_exit_status(testapp_processes[i].proc.returncode)))
        ok &= (testapp_processes[i].proc.returncode == 0)

    sys.exit(0 if ok else 1)


def stop_cmd(args):
    try:
        with open(args.instance_file, 'r') as f:
            pids = f.readlines()
            for pid in pids:
                try:
                    os.kill(int(pid), signal.SIGTERM)
                except ProcessLookupError:
                    print('no process with PID %d' % int(pid))
            sys.exit(0)
    except FileNotFoundError:
        print('the file %s does not exists' % args.instance_file)
        sys.exit(1)


default_testapp_instances = 1
default_log_base_dir = 'logs'
default_wait_for_daemon = 1
default_instance_file = 'test-driver.instance'


def main():
    parser = argparse.ArgumentParser(
        description='Crypto test driver. Helper script for running the daemon and test apps.'
    )
    subparsers = parser.add_subparsers(title='Commands', required=True, dest='command')

    subparser_start = subparsers.add_parser(
        'start',
        description='Start the tests.',
        epilog=start_epilog,
        formatter_class=argparse.RawTextHelpFormatter
    )
    subparser_start.add_argument(
        '-d', '--daemon-command',
        help='specify command to start the daemon',
        type=str,
        required=True
    )
    subparser_start.add_argument(
        '-t', '--testapp-command',
        help='specify command to start the test app',
        type=str,
        required=True
    )
    subparser_start.add_argument(
        '-n', '--testapp-instances',
        help='number of test app instances to start; default=%d' % (default_testapp_instances),
        default=default_testapp_instances,
        type=int
    )
    subparser_start.add_argument(
        '-l', '--log-base-dir',
        help='base directory for logs; default=%s' % default_log_base_dir,
        default=default_log_base_dir,
        type=str
    )
    subparser_start.add_argument(
        '-w', '--wait-for-daemon',
        help='wait some seconds for daemon to start before starting test app(s); default=%d' % (default_wait_for_daemon),
        default=default_wait_for_daemon,
        type=int
    )
    subparser_start.add_argument(
        '-i', '--instance-file',
        help='path to instance file; default=%s' % (default_instance_file), default=default_instance_file,
        type=str
    )
    subparser_start.set_defaults(func=start_cmd)

    subparser_stop = subparsers.add_parser(
        'stop',
        description='Stop the tests.',
        epilog=stop_epilog,
        formatter_class=argparse.RawTextHelpFormatter
    )
    subparser_stop.add_argument(
        '-i', '--instance-file',
        help='path to instance file; default=%s' % (default_instance_file), default=default_instance_file,
        type=str
    )
    subparser_stop.set_defaults(func=stop_cmd)

    args = parser.parse_args()

    args.func(args)


if __name__ == '__main__':
    main()
