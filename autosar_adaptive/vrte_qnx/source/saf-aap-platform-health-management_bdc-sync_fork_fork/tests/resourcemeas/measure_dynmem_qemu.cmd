scp -P 2210 %~dp0measure_dynmem.sh root@localhost:/opt/vrte/
plink -P 2210 root@localhost "chmod u+x /opt/vrte/measure_dynmem.sh && export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte/lib && /opt/vrte/measure_dynmem.sh rb-phmd"
scp -r -P 2210 root@localhost:/tmp/measure %~dp0\