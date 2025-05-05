# Architecture description



## Machines

Machine is a launcher + environment, where qualification binary can be executed.

### Local machine

This machine executes qualification binaries locally, on the same host as python runs.

### Remote machine 

This machine connects to remote host by ssh, uploads and runs qualification binaries, and downloades result by ssh.
We use this machine for QNX target. At the begining of the target, we start Qemu virtual machine with QNX image.

### Trace32 machine

This machine executes qualification binary with help of trace32 simulator on local host. This machine doesn't
support specifying arguments or environment variables for qualification binary, so option tests are impossible for
this machine.

There is some difference between trace32 machine and qemu remote machine. In both cases we have emulation of different CPU. But QNX Qemu machine can run for a long time, and Trace32 simulator cannot run without exact binary
and finishes when qualification binary ends.

## [Qualification profiles](cfg)

In profile we have info about how to run target - locally, remotely or with trace32. And extension of executable (`.exe`, `.elf` or empty)

This is specified with "machine" and "binary_extension" fields. Other fields depends on "machine"

## Run on "local" machine

No extra info required

## Run on "remote" machine

* "host" - address of remote machine
* "port" - port where ssh server listens
* "username" - username
* "password" - password. Yes, now we store passwords in a plain text in config, because we only use qemu with qnx image.

## Run on "trace32" machine

* "cpu" - target cpu
* "simulator" - target simulator - one of available simulators in `configs.json`, because different CPU requieres different trace32 executable

# Launching qualification

```
GTB\test_package\scripts\<target>.bat
```

Where `<target>` - one of the supported targets
