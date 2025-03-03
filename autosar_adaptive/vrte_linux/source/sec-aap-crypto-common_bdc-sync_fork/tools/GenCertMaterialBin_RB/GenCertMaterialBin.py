# *********************************************************************************************************************
#   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#  | | / / _ \/_  __/ __/
#  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
#  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
#                                Offenders will be held liable for the payment of damages.
#                                All rights reserved in the event of the grant of a patent, utility model or design.

# *********************************************************************************************************************
# / @file      vrte_sec_resource_gen.py
# / @brief     main file of utility generating import key format
# / @author    VRTE security team
# / @copyright 2021
# /


import os
import json
import yaml
from jsonschema import validate, RefResolver
import re
from MetadataV0 import jsonbinmap_v0

# The x86 architecture is little-endian
endianess = 'little'

# change to current directory to enable the use of relative paths
abspath = os.path.abspath(__file__)
dname = os.path.dirname(abspath)
os.chdir(dname)

with open('MetadataV0/vrte_sec_certificate_schema_v0.json', 'r') as f:
    schema_data = f.read()
schema = json.loads(schema_data)

resolver = RefResolver('MetadataV0/vrte_sec_certificate_schema_v0.json', schema)

for jsonfile in os.listdir('inputs'):
    filename = os.path.splitext(jsonfile)

    if filename[1] != '.json':
        print('Ignore non json file:' + jsonfile)
    else:
        print('Serializing json file:' + jsonfile)
        with open('inputs/' + jsonfile, 'r') as f:
            resource = json.load(f)

            # Check if the json file is valid under the schema
            # Raises jsonschema.exceptions.ValidationError if the instance is invalid
            validate(instance=resource, schema=schema, resolver=resolver)

            if not os.path.exists('_gen'):
                os.makedirs('_gen')

            print('Creating bin file for resource ' + filename[0])

            # rename existing resource files
            if os.path.exists('_gen/'+filename[0]+'.bin'):
                if os.path.exists('_gen/'+filename[0]+'.bin.old'):
                    os.remove('_gen/'+filename[0]+'.bin.old')
                os.rename('_gen/'+filename[0]+'.bin',
                        '_gen/'+filename[0]+'.bin.old')

            startaddress = 0
            # each property to be written in bin file
            for propertyName in schema['properties']:

                print('    adding property ' + propertyName + ' to bin file')

                # check whether property exists in schema, and get its description from schema
                if propertyName in schema['properties']:
                    propertyObject = schema['properties'][propertyName]

                else:
                    raise ValueError('Unexpected property ' +
                                    propertyName + ' in resource ' + filename[0])

                # extract type of the property from schema
                type = re.search("#/\$defs/(.+)", propertyObject['$ref']).group(1)

                # call serialization function for property. take endianness and address (for alignment) into account
                bin = jsonbinmap_v0.FUNC_MAP[type](
                    resource, endianess, startaddress)

                # write byte array to file
                with open('_gen/'+filename[0]+'.bin', 'ab') as f:
                    f.write(bin[0])
                # increase start address (value includes padding)
                startaddress += bin[1]
