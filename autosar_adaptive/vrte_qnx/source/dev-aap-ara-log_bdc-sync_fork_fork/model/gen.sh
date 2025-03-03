#!/bin/sh
set -exu

VRTE_FS=${VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs

$VRTE_FS -v -b . -fp config.arxml flatbuffers -fc LOG -o .
