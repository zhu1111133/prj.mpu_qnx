scp -P 2210 %~dp0measure_cpuload.sh root@localhost:/opt/vrte/
plink -P 2210 root@localhost "chmod u+x /opt/vrte/measure_cpuload.sh && export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib && /opt/vrte/measure_cpuload.sh"
mkdir %~dp0\measure
scp -r -P 2210 root@localhost:/tmp/measure/measure_cpuload.log %~dp0\measure\