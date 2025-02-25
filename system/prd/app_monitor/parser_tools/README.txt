Scripts to auto-generated files from slm to prd when prd taking place of slm at the first place.

run.sh:
    byd:
        run slm2prd.sh byd
    chery:
        run slm2prd.sh chery
    zeekr:
        run slm2prd.sh zeekr

    get generated xml files in output/

copy_prd-config-files_2_repos.sh:
    used to copy generated prd files which is based on slm files to configure repos(3rdparty and oem)

generate_build_files.sh:
    used to generate bosch.prd.build / bosch.prd_recovery.build / oem.prd.system.build based on slm files
