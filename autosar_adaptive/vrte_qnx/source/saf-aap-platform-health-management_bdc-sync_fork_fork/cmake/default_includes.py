
# This script prints out the default compiler include paths which are not explicitly mentioned in compile_commands.json
# Precondition:
#   Need to have activated SDK environment so that $CC points to the right compiler
import subprocess
import sys

compiler = sys.argv[1]
cmd = compiler +" -Wp,-v -x c++ /dev/null -fsyntax-only"
proc = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, shell=True)
start_parsing = False
default_includes=[]
for line in proc.stderr.readlines():
    line = line.decode()
    if line.startswith("#include <...> search starts here:"):
        start_parsing=True
    if start_parsing and line.startswith(" /"):
        default_includes.append(line.strip())

for line in default_includes:
    sys.stdout.write(line +";")