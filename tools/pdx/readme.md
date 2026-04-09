Please update the configuration file in the tools/pdx/cfg as below:
- PDX_FORMAT=DFL or NISSAN
    + With the format NISSAN, the file structure of PDX will be as below:
        PK2C_MPC4_BL02_RC01.pdx
        ├──479520023N.odx-f
        ├──index.xml
        └──update.bin
    + with the format of DFL, the file structure of PDX will be as below:
        PK2C_MPC4_BL02_RC01.pdx
            ├──ODX_Data
            |   ├──update.bin
            |   └──479520023N.odx-f
            ├──index.xml

- OTA_PACKAGE_PATH : the path of the OTA package
- OTA_PACKAGE_NAME : name of the OTA package
- OTA_PACKAGE_BLOCK : the block is updated by PDX, ask OTA developer if you don't know.
- OTA_PACKAGE_START_ADDRESS: the start address of OTA package should be downloaded into the ECU
- DID_F012_OperationalReference : the value of DID F012 in logistic file, it will be the name of PDX file
- DID_F191_VehicleManufacturerECUHardwareNumber: the value of DID F191 in logistic file, it will be the name of odx-f file

After updating the configuration file done, please run the script as below:
tools/pdx/pdx_generator.sh VAR

with VAR is your variant that you want to run, ex: PK2C, L42P,..
Please check it in the first lines of pdx_generator.sh

Then the PDX will be generated in the tools/pdx/out
