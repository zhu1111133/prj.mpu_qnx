#CHANGE_TO_PROJECT_ROOT
if [[ -z $PROJECT_ROOT ]]
then
    cd ..
fi

#CLEAN PREVIOUS BUILD OUTPUT
./do_build_qnx.sh clean


#BUILD ONLY ARCH_X86_64
./do_build_qnx_x86_64.sh
