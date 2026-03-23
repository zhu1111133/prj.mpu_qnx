#!/bin/bash

# Check if an input file is provided
if [[ $# -ne 1 ]]; then
    echo "Usage: $0 <interrupt_defs.h>"
    exit 1
fi

input_file="$1"                     # Input header file
output_file="interrupt_map.sh"       # Generated Bash script

# Check if the input file exists
if [[ ! -f "$input_file" ]]; then
    echo "Error: File $input_file does not exist!"
    exit 1
fi

# Create or clear the target file
echo "#!/bin/bash" > "$output_file"
echo "# Interrupt ID to name mapping table" >> "$output_file"
echo "declare -A INTR_MAP" >> "$output_file"

# Read the definition file and parse it
echo "INTR_MAP=(" >> "$output_file"
while IFS= read -r line; do
    # Regular expression to match: #define <NAME> <ID>
    if [[ $line =~ ^#define[[:space:]]+([A-Za-z0-9_]+)[[:space:]]+([0-9]+)$ ]]; then
        intr_name="${BASH_REMATCH[1]}"   # Extract interrupt name
        intr_id="${BASH_REMATCH[2]}"     # Extract interrupt ID
        intr_id=$((intr_id + 32)) 
        echo "    [$intr_id]=\"$intr_name\"" >> "$output_file"
    fi
done < "$input_file"

echo ")" >> "$output_file"

# Grant execute permission to the script
chmod +x "$output_file"

echo "Mapping table has been generated in $output_file"