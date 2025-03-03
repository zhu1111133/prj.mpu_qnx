#!/bin/bash

sodir=_solibs
rm -rf $sodir
mkdir -p $sodir

libdirs=$(./dn_conan/list_shared_libs.py)
for dir in $libdirs
do
    libs=$(find $dir -name "*.so*")
    for lib in $libs
    do
        cp -f $lib $sodir/
    done
done

echo -e "#!/bin/bash\n\nexport LD_LIBRARY_PATH=$LD_LIBRARY_PATH:$(pwd)/$sodir:$(pwd)/_bin/lib\n" > runtime_env.sh

echo "====Runtime environment START====================================================="
echo "Run 'source runtime_env.sh' to setup env variables needed when running executables"
echo "====Runtime environment END======================================================="
