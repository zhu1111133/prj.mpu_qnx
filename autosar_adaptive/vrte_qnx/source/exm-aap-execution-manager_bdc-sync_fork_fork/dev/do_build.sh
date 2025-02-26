#!/usr/bin/bash

# Simple helper script to launch a build and redirect
# output so any compiler errors can easily be seen.

# GTEST generates some warnings, so these need to be filtered out.

dobuild_thisdir=`dirname $0`
dobuild_domain=
dobuild_type=
dobuild_scope=
dobuild_lock=
dobuild_operation=

if [[ $1 == bt ]] ; then
	dobuild_type=binary
elif [[ $1 == ct ]] ; then
	dobuild_type=component
elif [[ $1 == ut ]] ; then
	dobuild_type=unit
fi

if [[ $2 == linux ]] ; then
	dobuild_domain=Linux
elif [[ $2 == qnx ]] ; then
	dobuild_domain=QNX
fi

dobuild_operation=build
if [[ $3 == setup ]] ; then
	dobuild_scope=setup
elif [[ $3 == all ]] ; then
	dobuild_scope=all
elif [[ $3 == packages ]] ; then
	dobuild_scope=packages
elif [[ $3 == tests ]] ; then
	dobuild_scope=tests
elif [[ $3 == qemu ]] ; then
	dobuild_scope=qemu
elif [[ $3 == execute ]] ; then
	dobuild_scope=execute
	dobuild_operation=execute
fi

if [[ $4 == lock ]] ; then
	dobuild_lock=-l conan.lock
fi

if ( [[ $dobuild_domain ]] && [[ $dobuild_type ]] && [[ $dobuild_scope ]] ) ; then
	clear
	logfile=$dobuild_thisdir/${dobuild_operation}_$1_$2.log
	echo Performing a $1 $dobuild_operation on $2
	echo Writing \(compiler\) errors and warnings to the console and the complete log to $logfile
	echo `date` > $logfile

	# Always do the setup commands. If setup was requested, none of the other calls will take place.
	echo Setting up the environment...
	# You might need to do this next command (only) as sudo...
	python3 -m pip install --upgrade pip 1>> $logfile 2>&1
	pip install -r $dobuild_thisdir/../requirements.txt 1>> $logfile 2>&1
	ara-dev variants install --version [^2.0.0]@vrte-ci/stable 1>> $logfile 2>&1
	ara-dev setup -b $dobuild_thisdir/../ara-dev-config.yml -p exm-daemon -v prp_class1_$2_qemu_x86 -d VRTEon$dobuild_domain $dobuild_lock 1>> $logfile 2>&1

	if [[ $dobuild_scope == all ]] ; then
		echo Building everything...
		ara-dev build -t $dobuild_type --install 2>&1 | tee -a $logfile | grep -v "warning: \"GTEST_\|warning: \"_MSC_VER" | grep -C 5 "error:\|warning:"
	fi

	if [[ $dobuild_scope == packages ]] ; then
		echo Retrieving packages only...
		ara-dev install-deps --dependency-type ${dobuild_type}test 1>> $logfile 2>&1
	fi

	if [[ $dobuild_scope == tests ]] ; then
		echo Building the tests only...
		ara-dev build-test-binaries --test-type $dobuild_type 2>&1 | tee -a $logfile | grep -v "warning: \"GTEST_\|warning: \"_MSC_VER" | grep -C 5 "error:\|warning:"
	fi

	if [[ $dobuild_scope == qemu ]] ; then
		echo Create the QEMU only...
		ara-dev build-test-environment --test-type $dobuild_type 1>> $logfile 2>&1
	fi

	if [[ $dobuild_scope == execute ]] ; then
		echo Executing the tests...
		ara-dev run-tests --test-type $dobuild_type 1>> $logfile 2>&1
	fi

	echo Show the end of the log...
	tail -n 20 $logfile
else
	echo Usage: $0 { bt \| ut \| ct } { linux \| qnx } { setup \| all \| packages \| tests \| qemu \| execute } \[ lock \]
fi
