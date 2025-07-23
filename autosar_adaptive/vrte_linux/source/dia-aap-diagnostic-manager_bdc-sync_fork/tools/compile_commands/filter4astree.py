import json

with open("_build/compile_commands.json") as input_file:
   compile_commands_list = json.load(input_file)

# filter out dir "_build/tests"
compile_commands_list = [item for item in compile_commands_list if "_build/tests" not in item["directory"]]

# filter out dir "/utest"
compile_commands_list = [item for item in compile_commands_list if "/utests" not in item["directory"]]

with open("_build/compile_commands_astree.json", 'w') as out_file:
   out_file.write(json.dumps(compile_commands_list, indent=2))
