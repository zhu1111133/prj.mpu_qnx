import pathlib
import sys
import textwrap
from datetime import datetime


bt_to_convert = ['BT_Dynamic_1_1_RequestResponse_UDP']
destination_folder = 'tests/VRTE_CT/Test_Spec/'

temp = [pathlib.Path('tests/BTs_DSOMEIP') / folder for folder in bt_to_convert]
path_list = []

for path in temp:
    rst_files = path.rglob('*.rst')
    for file in rst_files:
        updated_path = path / file.relative_to(path)
        path_list.append(updated_path)

for file in path_list:
    if file.is_file():
        file_name_str = str(file)
        tname = file_name_str.split('/')[2]
        print(f'Converting {tname} to CT spec')
        with open(file, 'r') as f:
            lines = f.readlines()
            n = len(lines)
            modified_lines = []
            for line in lines:
                current = line.replace('TS_BT', 'TS_CT')
                current = current.replace('test-file:: BT_', 'test-file:: CT_')
                current = current.replace(':id: BT_', ':id: CT_')
                current = current.replace(':tags: BT', ':tags: CT')
                modified_lines.append(current)
            destination_file = ''
            if 'fusion' in file_name_str:
                destination_file = destination_folder + tname + "_fusion.rst"
            elif 'radar' in file_name_str:
                destination_file = destination_folder + tname + "_radar.rst"
            if destination_file:
                pathlib.Path(destination_file).parent.mkdir(parents=True, exist_ok=True)
                with open(destination_file, 'w') as d:
                    # remove test-file from end of CT spec
                    for line in modified_lines:
                        d.write(line)
        print(f'{tname} => Done')
 

