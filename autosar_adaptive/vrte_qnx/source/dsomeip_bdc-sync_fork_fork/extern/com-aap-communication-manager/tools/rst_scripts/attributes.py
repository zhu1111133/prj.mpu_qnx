import os
from typing import List

def check_requirement_field(fields: List[str], required: str):
	for field in fields:
		if field.startswith(required):
			return True
	return False


script_path = os.path.dirname(os.path.abspath(__file__))
requirements_folders_relative = "../../docs/requirements"
requirements_folders = os.path.normpath(os.path.join(script_path, requirements_folders_relative))

if not os.path.exists(requirements_folders):
	print("Requirements folders not found!")
	exit(1)

for root, _, files in os.walk(requirements_folders): 
	for file_name in files:

		if not file_name.endswith("rst") and not file_name.endswith("rst.inc"):
			continue
	
		rst_path = os.path.join(root, file_name)
		tmp_path = rst_path + ".tmp"
		
		with open(rst_path, "r") as rst, open(tmp_path, "w") as tmp_rst:

			in_requirement_body = False
			requirement_fields = []

			for line in rst:
				if in_requirement_body:

					if line == "   \n":
						if not check_requirement_field(requirement_fields, "   :safety_level:"):
							tmp_rst.write("   :safety_level: QM\n")
						if not check_requirement_field(requirement_fields, "   :securityrelevant:"):
							tmp_rst.write("   :securityrelevant: False\n")
						in_requirement_body = False
						requirement_fields = []
					else:
						requirement_fields.append(line)

				elif line.startswith(".. sw_req::"):
					in_requirement_body = True

				tmp_rst.write(line)

		os.rename(tmp_path, rst_path)
		print(f"{file_name} finished")
		