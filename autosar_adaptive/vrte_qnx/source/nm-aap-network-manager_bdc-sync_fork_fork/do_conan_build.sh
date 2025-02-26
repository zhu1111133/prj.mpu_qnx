#!/bin/bash

show_help()
{
   echo "This scripts can be used after running \"./dev/[ut/bt/ct]/build/[ut][bt][ct]_build.sh [linux/qnx]\""
   echo "./do_conan_build.sh <none/clean/rebuild/>"
   echo "<empty/except listed below>   build"
   echo "<cfg>                         build with add_vrte_flatcfg_config"
   echo "<clean>                       remove _bin,_build"
   echo "<rebuild>                     clean and build"
   echo "<createImage>                 image+assembly"
   echo "<allClean>                    remove _bin,_build,_bt*,_ut*,_ct*. You needs run \"./dev/[ut/bt/ct]/build/[ut][bt][ct]_build.sh [linux/qnx]\""
}

do_build()
{
   if [ ! -f .build_info ]; then
      show_help
      exit 1
   fi
   source .build_info

   source activate.sh
   if [ ! -d _build ]
   then
      mkdir _build
   fi
   cd _build
   if [ "$1" == "cfg" ]; then
      cmake .. -DCMAKE_TOOLCHAIN_FILE=${CONAN_CMAKE_TOOLCHAIN_FILE} -DNOT_BUILD_NM_FLATCFG=OFF
   else
      cmake .. -DCMAKE_TOOLCHAIN_FILE=${CONAN_CMAKE_TOOLCHAIN_FILE} -DNOT_BUILD_NM_FLATCFG=ON
   fi
   if [ "$NM_BUILD_TARGET" == "VRTE_UT" ]; then
      cmake --build . ${BUILD_CMAKE_BUILDOPTIONS} --target ut --parallel -j 4
      cmake --install . --component NM_TEST_UT
   elif [ "$NM_BUILD_TARGET" == "VRTE_CT" ]; then
      cmake --build . ${BUILD_CMAKE_BUILDOPTIONS} --target ct --parallel -j 4
      cmake --install . --component NM_TEST_CT
   elif [ "$NM_BUILD_TARGET" == "VRTE_BT" ]; then
      cmake --build . ${BUILD_CMAKE_BUILDOPTIONS} --target bt --parallel -j 4
      cmake --install . --component NM_TEST_BT
   elif [ "$NM_BUILD_TARGET" == "RB_NM" ]; then
      cmake --build . ${BUILD_CMAKE_BUILDOPTIONS} --target SW_BIN --parallel -j 4
      cmake --install . --component daemon.runtime
      cmake --install . --component lib.dev
   else
      show_help
      exit 1
   fi
   source ../deactivate.sh
}

do_clean()
{
   echo "Remove _bin, _build directories."
   rm -fr _bin
   rm -fr _build
}

do_allClean()
{
   do_clean
   echo "Remove _ut*, _bt*, _ct* directories."
   rm -fr _ut*
   rm -fr _bt*
   rm -fr _ct*
}
do_createImage()
{
   if [ ! -f .build_info ]; then
      show_help
      exit 1
   fi
   source .build_info
   if [ "$NM_BUILD_TARGET" == "VRTE_UT" ]; then
      INSTALL_TGT="VRTE_UT/scripts/ut_setup.py"
   elif [ "$NM_BUILD_TARGET" == "VRTE_BT" ]; then
      INSTALL_TGT="VRTE_BT/scripts/bt_setup.py"
   elif [ "$NM_BUILD_TARGET" == "VRTE_CT" ]; then
      INSTALL_TGT="VRTE_CT/scripts/ct_setup.py"
   else
      show_help
      exit 1
   fi
   python3 tests/$INSTALL_TGT image+assembly -p $VARIANTDATAPACKAGENAME -d $DOMAIN -v $VARIANT_ID
}

do_rebuild()
{
   if [ ! -f .build_info ]; then
      show_help
      exit 1
   fi
   do_clean
   source .build_info
   if [ "$NM_BUILD_TARGET" == "RB_NM" ]; then
      conan build conanfile-nm-network-manager.py
      cp -r _bin _bin_sw
      exit 0
   elif [ "$NM_BUILD_TARGET" == "VRTE_UT" ]; then
      INSTALL_TGT="VRTE_UT/scripts/ut_setup.py"
   elif [ "$NM_BUILD_TARGET" == "VRTE_BT" ]; then
      INSTALL_TGT="VRTE_BT/scripts/bt_setup.py"
   elif [ "$NM_BUILD_TARGET" == "VRTE_CT" ]; then
      INSTALL_TGT="VRTE_CT/scripts/ct_setup.py"
   else
      show_help
      exit 1
   fi

   conan build ./tests/$NM_BUILD_TARGET
   python3 -u tests/$INSTALL_TGT -p $VARIANTDATAPACKAGENAME -d $DOMAIN -v $VARIANT_ID
}

case "$1" in
    "clean")
    do_clean
    ;;

    "allClean")
    do_allClean
    ;;

    "rebuild")
    do_rebuild
    ;;

    "createImage")
    do_createImage
    ;;

    *)
    do_build $1
esac

exit 0

