#!/bin/bash

# Init script might not required, e.g. linux target
if [ ! -z ${VRTEB_INIT_SCRIPT+x} ]; then
    echo "Call init script: $VRTEB_INIT_SCRIPT"
    source $VRTEB_INIT_SCRIPT 
fi

VRTEB_CMAKE_CMD="$VRTE_CMAKE_HOME/bin/cmake"

echo "call cmake:"
echo $VRTEB_CMAKE_CMD "$@"
echo cmake: >> $VRTEB_CURRENT_LOG_VRTEB_DIR/buildCommands.log
echo $VRTEB_CMAKE_CMD "$@" >> $VRTEB_CURRENT_LOG_VRTEB_DIR/buildCommands.log
$VRTEB_CMAKE_CMD "$@"