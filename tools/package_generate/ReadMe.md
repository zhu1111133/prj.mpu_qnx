# 工具说明
# The pyinstaller should be version PyInstaller: 5.13.0
# Python: 3.8.10

├── bsw_pkg_generate.py
├── delta_pkg_generate
├── delta_pkg_generate.py
├── deploy_python.sh
├── dupkg
├── generate_firmware_image.py
├── __init__.py
├── load_partition_table.py
├── manifest
├── nvdia_pkg_generate.py
├── nvdiff
├── package_generate
├── package_generate.py
├── package_rsa_generate.py
├── ReadMe.md
├── requirements.txt
├── testdata
├── package
└── vrte_pkg_generate.py

# This parition table is copy from 
https://sourcecode01.de.bosch.com/projects/PJW3/repos/w3-up1-bsw-ccr/browse/CHERY_WAVE3_Storage_Parition_Table.xlsx

##  ESA should response for this table.

# use pyinstaller to pack .py files

### install pyinstaller by:
```
    pip install pyinstaller
```
cd to file directory

### then use this commond to pack:

```
pyinstaller -F package_generate.py -p ./
```

then open file "package_generate.spec" and modify line 8 datas to  
```
    datas=[("manifest","manifest"),("horizon", "horizon")],  
```
above are resourses needed  
then package by commond:
```
    pyinstaller package_generate.spec  
```  
finally we get executable binary file in ./dist/package_generate  

do the same with delta_pkg_generate  
```
    pyinstaller -F delta_pkg_generate.py -p ./  
```
then open file "delta_pkg_generate.spec" and modify line 11 datas to  
```
    datas=[("nvdiff","nvdiff"),("manifest","manifest"),("dupkg","dupkg")],  
```
then package by commond:  
```
    pyinstaller delta_pkg_generate.spec     
```
finally we get executable binary file in ./dist/delta_pkg_generate  

## delta_auth is copy from manifest/delta_auth