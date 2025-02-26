#!/bin/bash
IFS='
'
for i in $( cat ../architecture/all_sc.csv ); do
	N=`echo $i|cut -d "," -f 1`
	DESC=`echo $i|cut -d "," -f 2-`
	cat base_dd_rst.txt|sed "s/XXX/${N}/g"|sed "s/YYY/${DESC}/g" > Detailed_Design_of_${N}.rst
done
