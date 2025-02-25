#! /bin/bash
slm_files=(bosch.slm.build oem.slm.system.build bosch.slm_recovery.build)
files=(bosch.prd.build oem.prd.system.build bosch.prd_recovery.build)
root_dir=`pwd`
filesets_path=(../../../../qcom_qnx/apps/qnx_ap/target/filesets/ ../../../qcom_qnx/oem/filesets)

for filesets in ${filesets_path[@]};do
    cd $root_dir
    cd $filesets
    for file in ${files[@]};do
        if [ ! -f $file ];then
            slm_file=`echo $file | sed 's/prd/slm/g'`
            if [ ! -f $slm_file ];then
                # echo $slm_file is not exist, pls check..
                continue
            fi
            cp $slm_file $file
            sed -i "s#/SLM#/PRD#g" $file
            sed -i "s#/slm/#/prd/#g" $file
            sed -i "s/slm.xml/prd.xml/g" $file
            sed -i "s/slm_recovery.xml/prd_recovery.xml/g" $file
            sed -i "s/oem.slm.system.build/oem.prd.system.build/" $file
            sed -i '/\/sbin\/slm/d' $file
            sed -i 's#/.*/\(PRD.*\.xml\)=aarch64le\(/.*/\)PRD.*\.xml#\2\1=aarch64le\2\1#' $file
            sed -i 's#/.*/\(prd[_.].*xml\)=aarch64le\(/.*/\)prd.*\.xml#\2prd.xml=aarch64le\2\1#' $file
            if [ $file != "oem.prd.system.build" ];then
                sed -i '1i [uid=0 gid=0 perms=0700] /bin/rb-exmd=aarch64le/bin/rb-exmd' $file
                # delete Ham line here
                sed '\#/etc/system/config/prd/PRD_Ham.xml=#d' $file
            fi
            printf "%-24s | \tIS gernated..\n" $file
        else
            printf "%-24s | \tNOT updated..\n" $file
        fi

    done
done

cd $root_dir
cd ../../../../qcom_qnx/apps/qnx_ap/target/hypervisor/host/build_files
for file in ${files[@]};do
    slm_file=`echo $file | sed 's/prd/slm/g'`
    # echo "slm_file: $slm_file"
    tmpl_file=`grep -Rn $slm_file ./ | head -1 | cut -d : -f1`
    if [ -z "$tmpl_file" ];then
        continue
    fi
    line=`grep -Rn $slm_file ./ | head -1 | cut -d : -f2`
    line=$(($line+1))
    # echo $tmpl_file
    exist=`cat $tmpl_file | grep $file`
    if [ -z "$exist" ];then
        sed -i "${line}i #include \"$file\"" $tmpl_file
    fi
done

