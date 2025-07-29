# Introduction
The tool applies metadata to a key object. the inputs are provided in json format, and the tool will append the metadata inside a bin file. 

This is the folder structure
```
project
│   gen_import_format.md                    this file
│   vrte_sec_resource_gen.py                main python file
│   gen_import_format.bat                   batch file to lauch the tool
│
└───MetadataV0                              Describes metadata version 0 
│   │   jsonbinmap_v0.py                    serializing functions for v0
│   │   vrte_sec_resource_schema_v0.json    schema for v0
│   
└───inputs                                  Container for key object metadata
    │   xyz.json                            Metadata for a key object
    │   ...
    │   
└───_gen                                    Output folder for bin files        
    │   xyz.bin                             bin file for a key object
    │   ...
    │   
```

# How to use
the tool is written in python. a previous installation of python is not needed, but toolbase needs to be present on the computer. the batch file will check whether python 3.8.1.0.5 is available in the computer. if not, it will download it from toolbase. this can take some time. 

To generate bin files, add json files describing key objects into inputs folder. Follow the schema to figure out the name and type of each field. 
If the json file does not follow the schema, an error will be returned. 
for each json file, a bin file will be created in _gen folder. 

The tool can handle endianness. As of now, little endian is assumed and hard coded in file vrte_sec_resource_gen.py, because  Intel CPU's are little endian. The variable **_endianness_** can be set at the beginning of the file to change this behavior. 

The tool handles padding. As specified in [QNX documentation](http://www.qnx.com/developers/docs/qnxcar2/index.jsp?topic=%2Fcom.qnx.doc.neutrino.prog%2Ftopic%2Ffreedom_Alignment_packing.html), one can access only N-byte objects on an N-byte boundary

# How to create new metadata versions 
For now only V0 exits. when newer versions are available, a schema and a file describing how to serialize the data have to be added. As of now the logic to handle several versions has not been introduced. Schema and serializer will be taken from **_MetadataV0_** folder.  

