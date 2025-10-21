#!/usr/bin/bash -e

# Copyright (C) 2025 Robert Bosch GmbH.
# The reproduction, distribution and utilization of this file as well
# as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of
# a patent, utility model or design.

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

# Local usage, not required when package is installed
export PYTHONPATH=${SCRIPT_DIR}/ippc_gen/src

set -x

# Interfaces
python3 -m ippc_gen -i ippc_cfg_mpc/cfg/mpc.yml .
# python3 -m ippc_gen -i ippc_cfg_common/cfg/common.yml .
# python3 -m ippc_gen -i ippc_cfg_ford/cfg/ford.yml .

# Documentation
# python3 -m ippc_gen -v -d ippc_cfg_mpc/cfg/mpc.yml .
#python3 -m ippc_gen -v -d ippc_cfg_common/cfg/common.yml .
#python3 -m ippc_gen -v -d ippc_cfg_ford/cfg/ford.yml .

# java -jar /opt/plantuml/plantuml.jar ippc_cfg_bosch/doc/puml/ -tsvg
# java -jar /opt/plantuml/plantuml.jar ippc_cfg_common/doc/puml/ -tsvg
# java -jar /opt/plantuml/plantuml.jar ippc_cfg_ford/doc/puml/ -tsvg

# pushd ippc_cfg_mpc/doc/
# make
# popd

# pushd ippc_cfg_common/doc/
# make
# popd

# pushd ippc_cfg_ford/doc/
# make
# popd
