# Introduction
PETE is the **P**ython-based **E**xtensible **T**esting **E**nvironment.

It is a testing framework that can be used to run COM, dsomeip and pipc tests (or maybe more? ;-)).

# Getting Started

## Installation process

```
cd tools/test_runner
pip install -r requirements.txt 
```

## Software dependencies

* paramiko==2.7.2
* cryptography>=2.5
* pynacl>=1.0.1
* bcrypt>=3.1.3

## Latest releases

No standalone PETE releases yet.

## API references

Not applicable yet.

# Build and Test
## Dependencies
### Installed Tools
- Host PC is a Linux machine (Tested on an Ubuntu 20.04.3 LTS)
- pip (Version 20.0.2, python 3.8)
### Obtain sources

```
git clone https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/pete
```

### Obtain dependent packages and libraries

**SW:OSS**
* paramiko==2.7.2
* cryptography>=2.5
* pynacl>=1.0.1
* bcrypt>=3.1.3
  
**Tools**

```
sudo apt install \
    bash \
    bridge-utils \
    uml-utilities \
    net-tools \
    tmux \
    nfs-kernel-server \
    qemu-system-x86
```

**Tools: Commercial** 
* QNX SDK (currently 7.1.0-platform-20210215-v1)

**Misc**

## Packaging

No Python package is provided yet; this may be added in the future.

## Testing

There are a couple of tests available under pete/test. Coverage is not that high yet,
they cover a few lib UTs and some BTs to test basic functionality.

# Contribute
Part of VRTE-Communication project.
