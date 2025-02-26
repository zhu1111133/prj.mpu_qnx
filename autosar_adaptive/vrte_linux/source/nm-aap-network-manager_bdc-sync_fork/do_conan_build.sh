#!/bin/bash

show_help()
{
   echo "This scripts can be used after running \"./dev/[ut/bt/ct]/build/[ut][bt][ct]_build.sh [linux/qnx]\""
   echo "./do_conan_build.sh <none/clean/rebuild/>"
   echo "<empty/except listed below>   build"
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
   cmake .. -DCMAKE_TOOLCHAIN_FILE=${CONAN_CMAKE_TOOLCHAIN_FILE}
   if [ "$NM_BUILD_TARGET" == "UTs" ]; then
      cmake --build . ${BUILD_CMAKE_BUILDOPTIONS} --target ut --parallel -j 4
   elif [ "$NM_BUILD_TARGET" == "CTs" ]; then
      cmake --build . ${BUILD_CMAKE_BUILDOPTIONS} --target ct --parallel -j 4
   else
      cmake --build . ${BUILD_CMAKE_BUILDOPTIONS} --parallel -j 4
   fi
   if [ "$NM_BUILD_TARGET" == "CTs" ]; then
      cmake --install . --component NM_TEST_CT
   else
      cmake --install .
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
   if [ "$NM_BUILD_TARGET" == "UTs" ]; then
      INSTALL_TGT="UTs/scripts/ut_setup.py"
   elif [ "$NM_BUILD_TARGET" == "BTs" ]; then
      INSTALL_TGT="BTs/scripts/bt_setup.py"
   elif [ "$NM_BUILD_TARGET" == "CTs" ]; then
      INSTALL_TGT="CTs/scripts/ct_setup.py"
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
   conan build ./tests/$NM_BUILD_TARGET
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
    do_build
esac

exit 0

