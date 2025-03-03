#!/bin/sh
echo "VRTE: user startup running"

export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/vrte//lib:/opt/vrte//usr/lib:/opt/vrte//exm-aap-execution-manager/config
export PROCESSIDENTIFIER=rb_exmd
export ECUCFG_ENV_VAR_ROOTFOLDER="/opt/vrte//exm-aap-execution-manager/etc/ecu-cfg"
echo "VRTE: EXM: PROCESSIDENTIFIER=$PROCESSIDENTIFIER ECUCFG_ENV_VAR_ROOTFOLDER=$ECUCFG_ENV_VAR_ROOTFOLDER"

echo "VRTE: PATH=${PATH}"
echo "VRTE: LD_LIBRARY_PATH=${LD_LIBRARY_PATH}"

echo "VRTE: starting mqueue"
on -T allpower_t /opt/vrte//prp-os-addons/bin/mqueue &
if [ $? -ne 0 ]; then
    echo "VRTE: failed to start mqueue"
    exit
fi

echo "VRTE: setting multicast route"
route add -net 224.0.0.0/4 192.168.62.11

echo "VRTE: cleaning up /dev/shmem and dlt fifos"
rm -f /dev/shmem/roudi.pid
rm -f /dev/shmem/vsomeip
rm -rf /opt/vrte//tmp/dlt/*

echo "Changing permissions for vrte-root folder"
chmod +x /opt
chmod +x /opt/vrte/

if [ ! -d /opt/vrte//apps ]; then
	mkdir /opt/vrte//apps
	chmod 0755 /opt/vrte//apps
fi
if [ ! -d /opt/vrte//apps/data ]; then
	mkdir /opt/vrte//apps/data
	chmod 0755 /opt/vrte//apps/data
fi
if [ ! -d /opt/vrte//apps/per ]; then
	mkdir /opt/vrte//apps/per
	chmod 0755 /opt/vrte//apps/per
fi

# umask must me set to 007 to enable "rw-rw----" permission before launching EXM 
umask 007

# DLT custom IPC path

if [ ! -d /opt/vrte//tmp/dlt ]; then
	mkdir -p /opt/vrte//tmp/dlt
	chmod -R 0777 /opt/vrte//tmp
fi


if [ ! -d /opt/vrte//rb-com/per ]; then
	mkdir -pm 0700 /opt/vrte//rb-com/per
	chown 2004:2004 /opt/vrte//rb-com/per
fi

if [ ! -d /opt/vrte//crypto_daemon/per ]; then
	mkdir -pm 0700 /opt/vrte//crypto_daemon/per
	chown 2001:2001 /opt/vrte//crypto_daemon/per
fi

if [ ! -d /opt/vrte//dev-aap-dlt/per ]; then
	mkdir -pm 0700 /opt/vrte//dev-aap-dlt/per
	chown 2002:2002 /opt/vrte//dev-aap-dlt/per
fi

if [ ! -d /opt/vrte//idsm/per ]; then
	mkdir -pm 0700 /opt/vrte//idsm/per
	chown 2013:2013 /opt/vrte//idsm/per
fi

if [ ! -d /opt/vrte//stm-project/per ]; then
	mkdir -pm 0700 /opt/vrte//stm-project/per
	chown 2005:2005 /opt/vrte//stm-project/per
fi

if [ ! -d /opt/vrte//dia-diagnostic-manager/per ]; then
	mkdir -pm 0700 /opt/vrte//dia-diagnostic-manager/per
	chown 2009:2009 /opt/vrte//dia-diagnostic-manager/per
fi

if [ ! -d /opt/vrte//saf-aap-platform-health-management/per ]; then
	mkdir -pm 0700 /opt/vrte//saf-aap-platform-health-management/per
	chown 2014:2014 /opt/vrte//saf-aap-platform-health-management/per
fi

if [ ! -d /opt/vrte//ucm-vpkgmanager/per ]; then
	mkdir -pm 0700 /opt/vrte//ucm-vpkgmanager/per
	chown 2016:2016 /opt/vrte//ucm-vpkgmanager/per
fi

if [ ! -d /opt/vrte//ucm-pkgmanager/per ]; then
	mkdir -pm 0700 /opt/vrte//ucm-pkgmanager/per
	chown 2000:2000 /opt/vrte//ucm-pkgmanager/per
fi

# path_swc_db_folder as defined in machinemanifest 
if [ ! -d /opt/vrte//ucm-pkgmanager/ucmdb ]; then
	mkdir -pm 0700 /opt/vrte//ucm-pkgmanager/ucmdb
	chown 2000:2000 /opt/vrte//ucm-pkgmanager/ucmdb
fi

# execute test configurations before launching exm
if [ -f /opt/vrte//etc/ecu_test.sh ]; then
	echo "VRTE: ecu_test.sh found, executing..."
	/opt/vrte//etc/ecu_test.sh
fi

if [ -f /opt/vrte//etc/startup_test.sh ]; then
	echo "VRTE: startup_test.sh found, executing..."
	/opt/vrte//etc/startup_test.sh
else
	echo "VRTE: starting execution manager"
	on -T allpower_t -u 2006:2006,500,600,2002 /opt/vrte//exm-aap-execution-manager/bin/rb-exmd -t 60000 2> /tmp/exm-err.log > /tmp/exm.log &
	# /opt/vrte//exm-aap-execution-manager/bin/rb-exmd -t 60000 > /dev/slog2/stdout 2> /dev/slog2/stderr
	# /opt/vrte//exm-aap-execution-manager/bin/rb-exmd -t 60000 > /dev/null 2> /dev/null
fi
