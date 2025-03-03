#!/usr/bin/python3
# *****************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
# The reproduction, distribution and utilization of this document as well as
# the communication of its contents to others without explicit authorization is
# prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or
# design.
# *****************************************************************************
import pexpect
import argparse
import sys
import os
import pathlib


class SshNode:
    def __init__(self, host, port, pw):
        self.host = host
        self.port = port
        self.pw = pw
        self.child = pexpect.spawn(f"/usr/bin/ssh -p {port} root@{host}")
        self.child.logfile = sys.stdout.buffer
        self.child.expect('password:')
        self.child.sendline("{}".format(pw))
        self.child.expect('# ')

    def interact(self):
        self.child.logfile = None
        self.child.interact()

    def command(self, cmd):
        self.child.sendline(cmd)
        self.child.expect('# ')

    def getReturn(self):
        self.child.sendline("echo $?")
        self.child.readline()
        rt = int(self.child.readline())
        self.child.expect('# ')
        return rt

    def copy(self, src, dest="/tmp/"):
        scp = pexpect.spawn(f"/usr/bin/scp -P {self.port} {src} root@{self.host}:{dest}")
        scp.logfile = sys.stdout.buffer
        scp.expect('password:')
        scp.sendline("{}".format(self.pw))
        scp.wait()

    def setupEnv(self, env):
        cmd = "export"
        for k, v in env.items():
            cmd += f" {k}={v}"
        self.command(cmd)

    def close(self):
        self.child.sendcontrol('d')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("host")
    parser.add_argument("port")
    parser.add_argument("password")
    parser.add_argument("executable")
    parser.add_argument('--env', action='store_true')
    parser.add_argument('--libs')
    parser.add_argument('--args')
    args = parser.parse_args()

    rn = SshNode(args.host, args.port, args.password)
    rn.copy(args.executable, "/tmp/")
    rn.command(f"uname -a")
    if args.env:
        rn.setupEnv({k: v for k, v in filter(
            lambda t: "LOGTRACE" in t[0], os.environ.items())})

    if args.libs:
        libs = pathlib.Path(args.libs)
        for p in libs.glob("*.so"):
            rn.command(f"rm -f /opt/vrte/lib/{p.name}")
            rn.copy(f"{p}", "/opt/vrte/lib/")

    if args.args:
        rn.command(f"/tmp/{args.executable} {args.args}")
    else:
        rn.command(f"/tmp/{args.executable}")

    return rn.getReturn()


if __name__ == '__main__':
    sys.exit(main())
