#!/bin/bash
pacakge_path="none"
sig_path="none"
SmartCartPin="none"
rsa_file_needed=false
retries=3
#opt
while getopts i:o:P:r opt
do
   case $opt in
       h) echo -en "Use -i set the input file that need to be signed\n"
	  echo -en "Use -o to define the signature file\n"
      echo -en "Use -P to define the SmartCardPin. This option is enforced with -S kms  (default: none)\n"
	  #echo -en "Use -p to chose the app to build\n"
           exit 0
           ;; 
       i) pacakge_path=($OPTARG);;
       o) sig_path=($OPTARG);;
       P) SmartCartPin=($OPTARG);;
       r) rsa_file_needed=true;;
   esac
done

#check the build option
if [[ "${SmartCartPin}" == "none" || "${pacakge_path}" == "none" || "${sig_path}" == "none" ]] ; then
        echo -e "please set the parameters, ./signature_generation.sh -i <path to the file that need to be signed> -o <path to the signature file> -P <smart card pincode>, for example: ./signature_generation.sh -i swupdate.zip -o swupdat.rsa -P 123456"
        exit 1;
fi
if [ -e "$pacakge_path" ]; then
    echo "find the package: "$pacakge_path", begin to calculate the hash of the package."
else
    echo "the package "$pacakge_path" not exist"
    exit 1
fi
for ((i=1; i<=$retries; i++))
do
  ./kms_sign.sh $pacakge_path "${sig_path}"_tmp $SmartCartPin

  if [ $? -eq 0 ]; then
    echo "kms generate the signature succeeded."
    break
  elif [ $i -eq $retries ]; then
    echo "kms generate the signature failed after $retries retries. Exiting..."
    exit 1
  else
    echo "kms generate the signature failed. Retrying..."
  fi
done

if [[ "${rsa_file_needed}" == "true" ]] ; then
    echo -e "need to convert the signature file to rsa file."
    python3 read_bin.py "${sig_path}"_tmp  "${sig_path}"
    rm "${sig_path}"_tmp
else
    mv "${sig_path}"_tmp "${sig_path}"
fi
