import json,sys,os
newEntries = []
desiredPaths = sys.argv[1:]

# If paths are relative, make them absolute
for i in range(0, len(desiredPaths)):
    if not desiredPaths[i].startswith("/"):
        desiredPaths[i] = os.getcwd() + "/" + desiredPaths[i]

with open("compile_commands.json", "r") as f:
    content = json.load(f)
    for entry in content:
        for fileToAnalyse in desiredPaths:
            if entry["file"].startswith(fileToAnalyse):
                newEntries.append(entry)
                break

if len(newEntries) == 0:
    # Erase content - Nothing left in scope
    # The empty file will be noticed by bash script and any further processing is skipped
    open("compile_commands.json", 'w').close()
else:
    with open("compile_commands.json", "w") as f:
        json.dump(newEntries, f, ensure_ascii=False, indent=4)