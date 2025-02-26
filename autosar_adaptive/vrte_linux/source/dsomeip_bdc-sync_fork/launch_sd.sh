docker run --rm -it \
    -v `pwd`/_bin:/debug \
    -p 2000:2000 \
    --cap-add=SYS_PTRACE --security-opt seccomp=unconfined \
    -v `pwd`/JSON:/json com_test /bin/bash \
    -c "export DSOMEIP_CONFIGURATION_SD=/json/MachineDesign_MA1_sd.json 
        export DSOMEIP_CONFIGURATION_SD2=/json/test_sd.json
        export LD_LIBRARY_PATH=/debug/lib:/opt/vrte/lib
        export PATH=/debug/rb-com/bin:\$PATH
        /bin/bash"
