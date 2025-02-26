#! /bin/bash

rm -rf build; mkdir build
rm -rf artifact_dir
rm -rf com-someip_artifacts.tar.gz

show_help(){
	echo ""
	echo "Builds com-someip"
	echo "Usage: ./do_build_linux.sh <options>"
	echo ""
	echo "options:"
    echo "    - test       Will also build tests"
	echo ""
	exit 0
}


show_invalid_option(){
	echo ""
	echo "Invalid option $1"
	show_help
}

CMAKE_DEFINES="-DCMAKE_TOOLCHAIN_FILE=$LINUX_TOOLCHAIN_FILE" -Dgcov-coverage=ON 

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
		test) add_define "com-someip-internal_tests" ;;
		*) show_invalid_option "$1" ;;

	esac
	shift
done

echo "$CMAKE_DEFINES"

pushd build
(
	executeAndExitOnFailure cmake $CMAKE_DEFINES ..
	if [ -z "$N_PROC" ] ; then
		executeAndExitOnFailure make VERBOSE=1
	else
		executeAndExitOnFailure make -j $N_PROC VERBOSE=1
	fi
	if [ -n "$CREATE_ARTIFACT" ] ; then
		executeAndExitOnFailure mkdir -p `pwd`/../artifact_dir
		executeAndExitOnFailure make DESTDIR=`pwd`/../artifact_dir install
		executeAndExitOnFailure chmod -R 777 `pwd`/../artifact_dir
		executeAndExitOnFailure tar --directory=`pwd`/.. -acf ../com-someip_artifacts.tar.gz artifact_dir
	fi
)
popd

