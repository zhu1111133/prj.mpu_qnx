from pathlib import Path
import yaml
import glob
 
files = glob.glob(("*/*.cpp"))
files.sort()
testType = Path.cwd().parts[-1]

data = {
    'configuration': {
        'prefix-path': '/opt/vrte/'+testType,
        'ld-library-path': '/opt/vrte/lib:/lib'
    },
    'tests': []
}
 
tests = []
 
for file in files:
    file = file.strip('/').split('.')[0]
    name = file.split('/')[-1]

    if name.lower().startswith("stub_"):
        continue
    
    print('Adding', file)
    key = {
        'name': name,
        'executable': name + '/' + name,
        'google-test': True,
    }
    if testType == 'VRTE_UT':
        key['unit-test'] = True 

    tests.append(key)
 
data['tests'] = tests
 
with open('test-list.yaml', 'w') as outfile:
    yaml.dump(data, outfile, default_flow_style=False)