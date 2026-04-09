#!/bin/bash

# Source your envsetup.sh script
source envsetup.sh

# Execute the Python debugger with the provided arguments
# "$@" passes all arguments from the VS Code launch configuration to this script
exec python "$@"