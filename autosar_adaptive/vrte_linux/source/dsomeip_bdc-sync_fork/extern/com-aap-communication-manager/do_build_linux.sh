#! /bin/bash

sudo rm -rf build; mkdir build; mkdir build/CoverageReports
sudo rm -rf artifact_dir
sudo rm -rf com_aap_com_manager_artifacts.tar.gz

# Remove sdk COM headers to prevent conflicts
if [ -n "${SDK_PATH}" ] ; then
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/ara/com
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/carma
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/iceoryx_introspection
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/iceoryx_posh
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/iceoryx_utils
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/someip
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/ara/runtime.h
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/service_deployment
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/iceoryx_versions.hpp
    sudo rm -rf ${SDK_PATH}/opt/vrte/include/e2e
	sudo rm -rf ${SDK_PATH}/opt/vrte/include/pipc
fi

show_help(){
	echo ""
	echo "Builds binaries for VRTE delivery"
	echo "Usage: ./do_build_linux.sh <options>"
	echo ""
	echo "options:"
	echo "    - skip_int_test      Will skip build tests"
	echo ""
	exit 0
}


show_invalid_option(){
	echo ""
	echo "Invalid option $1"
	show_help
}

CMAKE_DEFINES="-DCMAKE_BUILD_TYPE=Debug -Dgcov-coverage=ON -DAR_VERSION=R1911 -DTARGET=Linux -Dbuild_iceoryx_tests=OFF"

add_define(){
	while [ $# -ge 1 ] ; do
		CMAKE_DEFINES="$CMAKE_DEFINES -D$1=ON"
		shift
	done
}

executeAndExitOnFailure(){
	$@
	local RET_CODE=$?
	if [ ${RET_CODE} -ne 0 ] ; then
		exit ${RET_CODE}
	fi
}

while [ $# -ge 1 ] ; do
	case $1 in
		help) show_help ;;
		skip_int_test) CMAKE_DEFINES="$CMAKE_DEFINES -Dbuild_int_tests=OFF" ;;
		*) show_invalid_option "$1" ;;
	esac
	shift
done

echo "$CMAKE_DEFINES"

pushd build
(
	executeAndExitOnFailure cmake -DCMAKE_TOOLCHAIN_FILE=$LINUX_TOOLCHAIN_FILE $CMAKE_DEFINES ..
	if [ -z "$N_PROC" ] ; then
		executeAndExitOnFailure make 2>&1 | tee CompilerWarnings.txt
	else
		executeAndExitOnFailure make -j $N_PROC 2>&1 | tee CompilerWarnings.txt
	fi
	
	if [ -n "$CREATE_ARTIFACT" ] ; then
		executeAndExitOnFailure mkdir -p `pwd`/../artifact_dir/opt/vrte/share/com_templates
		executeAndExitOnFailure cp `pwd`/../com-aap-generator-templates/*.ftl `pwd`/../artifact_dir/opt/vrte/share/com_templates/
		executeAndExitOnFailure sudo make DESTDIR=`pwd`/../artifact_dir install
		executeAndExitOnFailure sudo chmod -R 777 `pwd`/../artifact_dir
		executeAndExitOnFailure tar --directory=`pwd`/.. -acf ../com_aap_com_manager_artifacts.tar.gz artifact_dir
	fi
)
popd

echo -e "\n\nCompiler warnings related to files changed. Files must not be commited!"
MODIFIED_FILES=$(git status | grep -P \\.hpp\$\|\\.h\$\|\\.cpp\$\|\\.c\$)
for MODIFIED_FILE in $MODIFIED_FILES 
do
    if [ -f `pwd`/$MODIFIED_FILE ] ; then
        echo "Printing warnings related to: $MODIFIED_FILE"
        grep -E "$MODIFIED_FILE:[[:digit:]]{0,}:" build/CompilerWarnings.txt
    fi
done
