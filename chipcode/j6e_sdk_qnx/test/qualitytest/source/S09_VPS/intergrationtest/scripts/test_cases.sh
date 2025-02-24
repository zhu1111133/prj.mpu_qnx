#!/bin/bash

vio_script=
vio_script_path="/app/testcase/S09_VPS/testsuite/scripts"
vio_script_def="${vio_script_path}/j6x_scenario_test_case.sh"
calibs_path="/usr/hobot/lib/sensor"

# $1 - filter
usage_cases()
{
	ci=1
	if [ -z "$1" ]; then
		for x in ${vio_cases}; do
			echo "      ${ci}  - ${x}"
			ci=$((${ci} + 1))
		done
	elif [ -z "${1//[0-9]/}" ]; then
		for x in ${vio_cases}; do
			if [ $1 -eq $ci ]; then
				echo "      ${ci}  - ${x}"
				return
			fi
			ci=$((${ci} + 1))
		done
	else
		for x in ${vio_cases}; do
			if [ "${x//$1/}" != "${x}" ]; then
				echo "      ${ci}  - ${x}"
			fi
			ci=$((${ci} + 1))
		done
	fi
}

# $1 - case index.
# $? - case name saved to cname.
select_cname()
{
	cname=
	if [ -z "$1" ] || [ "$1" == "" ]; then
		return
	fi
	if [ -z "${1//[0-9]/}" ]; then
		# case index.
		ci=1
		for x in ${vio_cases}; do
			if [ ${ci} -eq $1 ]; then
				cname=$x
				break
			fi
			ci=$((${ci} + 1))
		done
	else
		cname=$1
	fi
}

calibs=`find ${calibs_path} -name "*.so" -exec basename {} .so \;`
calib=
usage_calibs()
{
	ci=1
	for x in ${calibs}; do
		echo "    ${ci}  - ${x}"
		ci=$((${ci} + 1))
	done
}

# $1 - calib index / name / path.
# $? - calib so path saved to $calib.
select_calib()
{
	calib=
	if [ -z "$1"  ] || [ "$1" == ""  ]; then
		return
	fi
	if [ -z "${1//[0-9]/}"  ]; then
		# calib index.
		ci=1
		for x in ${calibs}; do
			if [ ${ci} -eq $1  ]; then
				calib=${calibs_path}/$x.so
				break
			fi
			ci=$((${ci} + 1))
		done
	else
		if [ "${1:0-3}" == ".so"  ]; then
			cso=$1
		else
			cso=$1.so
		fi
		if [ -f "${cso}"  ]; then
			calib=${cso}
		elif [ -f "${calibs_path}/${cso}"  ]; then
			calib=${calibs_path}/${cso}
		else
			echo "** calib $1 not support"
		fi
	fi
}

# usage help tips.
usage()
{
	cat <<EOF
`basename $0` [.sh] [#] [r#] [l#] [L#] [S#] [M#] [C#] [R#] [x] [v] [c] [amipsg] [n] [-h]
  .sh  -- case script files, default as ${vio_script}
  #    -- case select index list
  r#   -- runtime seconds
  l#   -- userspace loglevel
  L#   -- kernel loglevel
  S#   -- hobotplayer show with layer #
  M#   -- vpm pipe mask #
  C#   -- select calibration so index #
  R#   -- do mipi config sed fix rx#
  v    -- not do vpm config sed fix
  c    -- not do cim config sed fix
  x    -- show all support cases
  a    -- vi edit cam json
  m    -- vi edit mipi json
  i    -- vi edit cim json
  p    -- vi edit vpm json
  s    -- vi edit ${vio_script}
  g    -- go run after vi edit
  n    -- not run, only show info
  -h   -- show this help tips
EOF
	echo "  calib so as follow:"
	usage_calibs
}

# run params.
config_sel=
config_sel2=
config_ed=
runtime=
loglevel=
printk=
hpshow=
hplayer=
pipemask=
hpcalib=
mipiidx=
not_cim=
not_vpm=
showcfg=
showfilter=
edit_cam=
edit_mipi=
edit_cim=
edit_vpm=
edit_sh=
edit_do=
not_run=

# args.
for arg in $@; do
	if [ ! -z "${showcfg}" ] && [ -z "${showfilter}" ]; then
		showfilter=${arg}
	elif [ "${arg}" == "-h" ]; then
		usage
		exit 0
	elif [ "${arg:0-3}" == ".sh" ]; then
		vio_script=${arg}
	elif [ "${arg/[0-9]*/}" == "" ]; then
		if [ -z "${config_sel}" ]; then
			config_sel="${arg}"
		else
			config_sel2="${arg}"
		fi
		config_ed=y
	elif [ "${arg/r[0-9]*/}" == "" ]; then
		runtime="${arg/r/}"
	elif [ "${arg/l[0-9]*/}" == "" ]; then
		loglevel="${arg/l/}"
	elif [ "${arg/L[0-9]*/}" == "" ]; then
		printk="${arg/L/}"
	elif [ "${arg/S[0-9]*/}" == "" ]; then
		hpshow=y
		hplayer="${arg/S/}"
	elif [ "${arg}" == "S" ]; then
		hpshow=y
	elif [ "${arg/M[0-9]*/}" == "" ]; then
		pipemask="${arg/M/}"
	elif [ "${arg/C[0-9]*/}" == "" ]; then
		hpcalib="${arg/C/}"
	elif [ "${arg/R[0-9]*/}" == "" ]; then
		mipiidx="${arg/R/}"
	elif [ "${arg}" == "x" ]; then
		showcfg=y
		showfilter=
	elif [ "${arg}" == "X" ]; then
		showcfg=Y
		showfilter=
	elif [ "${arg}" == "v" ]; then
		do_vpm=y
	elif [ "${arg}" == "c" ]; then
		do_cim=y
	elif [ "${arg}" == "n" ]; then
		not_run=y
	elif [ "${arg/m[0-9]*/}" == "" ]; then
		edit_mipi="${arg/m/}"
		edit_do=y
		not_run=y
	elif [ "${arg/i[0-9]*/}" == "" ]; then
		edit_cim="${arg/i/}"
		edit_do=y
		not_run=y
	elif [ ! -z "${arg}" ] && [ -z "${arg//[amipsg]/}" ]; then
		if [ "${arg/a/}" != "${arg}" ]; then
			edit_cam=y
			edit_do=y
		fi
		if [ "${arg/m/}" != "${arg}" ]; then
			edit_mipi=0
			edit_do=y
		fi
		if [ "${arg/i/}" != "${arg}" ]; then
			edit_cim=0
			edit_do=y
		fi
		if [ "${arg/p/}" != "${arg}" ]; then
			edit_vpm=y
			edit_do=y
		fi
		if [ "${arg/s/}" != "${arg}" ]; then
			edit_sh=y
			edit_do=y
		fi
		if [ "${arg/g/}" == "${arg}" ]; then
			not_run=y
		fi
	elif [ -z "${config_ed}" ]; then
		config_sel=${arg}
		config_ed=y
	else
		echo "${arg} not support"
		exit 1
	fi
done

# not set case .sh?
if [ -z "${vio_script}" ]; then
	if [ ! -z "${showcfg}" ]; then
		if [ ! -z "${config_sel}" ]; then
			vio_cases=$(find ${vio_script_path} -name "*test[a-z_]*.sh" -exec basename {} \; |grep "j6x\|vio" |grep -v "j6x_vio_test_case.sh\|test_j5vio.sh")
			# select case .sh.
			select_cname ${config_sel}
			vio_script=${vio_script_path}/${cname}
			config_sel=${config_sel2}
		elif [ "${showcfg}" == "y" ]; then
			vio_script=$vio_script_def
		else
			vio_cases=$(find ${vio_script_path} -name "*test[a-z_]*.sh" -exec basename {} \; |grep "j6x\|vio" |grep -v "j6x_vio_test_case.sh\|test_j5vio.sh")
		fi
	elif [ ! -z "${config_sel2}" ]; then
		vio_cases=$(find ${vio_script_path} -name "*test[a-z_]*.sh" -exec basename {} \; |grep "j6x\|vio" |grep -v "j6x_vio_test_case.sh\|test_j5vio.sh")
		# select case .sh.
		select_cname ${config_sel}
		vio_script=${vio_script_path}/${cname}
		config_sel=${config_sel2}
	else
		vio_script=$vio_script_def
	fi
fi
if [ ! -z "${vio_script}" ]; then
	vio_cases=`cat ${vio_script} |grep 'test "'| awk -F '"' '{print $4}'`
fi

# show config x.
if [ ! -z "${showcfg}" ]; then
	if [ -z "${vio_cases}" ]; then
		echo "no vio cases exist"
		exit 1
	fi
	if [ -z "${showfilter}" ] && [ ! -z "${config_ed}"  ]; then
		showfilter=${config_sel}
	fi
	usage_cases ${showfilter}
	exit 0
fi

# replace json value.
# $1 - json file path.
# $2 - key name
# $3 - key value
# $4 - not g?
# $5 - location
# $6 - value is string?
json_setval()
{
	#echo $1 $2 $3 $4 $5 $6
	if [ -z "$1" ] || [ -z "$2" ] || [ -z "$3" ]; then
		echo "json_replace error: $1-$2-$3"
		exit 1
	fi
	if [ ! -f $1 ]; then
		echo "file $1 not exist"
		exit 1
	fi
	if [ -z "${json_comm}" ]; then
		echo "-------------------------------------------------------------------------"
		json_comm=y
	fi

	echo "** $1: $2=$3"
	if [ -z "$4" ]; then
		if [ -z "$6" ]; then
			sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": $3#g" -i $1
		else
			sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": \"$3\"#g" -i $1
		fi
	else
		if [ -z "$6" ]; then
			sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": $3#" -i $1
		else
			sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": \"$3\"#" -i $1
		fi
	fi
}

# mipi index config.
# $1 - case name.
mipi_cfg()
{
	case_json=`cat ${vio_script} |grep "\"$1\"" -n -A 15 |grep '.json' |grep -v "cp /app" |head -n 1`
	case_line=`echo "${case_json}" |head -n 1 |awk -F '-' '{print $1}'`
	vpm_json=`echo "${case_json}" |awk -F "\-v" '{print $2}' |awk -F '"' '{print $2}'`
	cam_json=`echo "${case_json}" |awk -F "\-c" '{print $2}' |awk -F '"' '{print $2}'`

	if [ -z "${cam_json}" ]; then
		return
	fi

	if [ ! -z "${edit_cim}" ]; then
		index=$((${edit_cim} + 1))
	else
		index=1
	fi
	cim_json=`cat ${cam_json} |grep "\"data_path\"" |sed -n "${index}p" |awk -F ':' '{print $2}' |awk -F '"' '{print $2}'`
	if [ ! -z "${edit_mipi}" ]; then
		index=$((${edit_mipi} + 1))
	else
		index=1
	fi
	cfg_fps=`cat ${cam_json} |grep "\"fps\"" |sed -n "${index}p" |awk -F '[:,]' '{print $2}'`
	cfg_res=`cat ${cam_json} |grep "\"resolution\"" |sed -n "${index}p" |awk -F '[:,]' '{print $2}'`
	cfg_path=`cat ${cam_json} |grep "\"config_path\"" |sed -n "${index}p" |awk -F '[:,]' '{print $2}' |awk -F '"' '{print $2}'`
	if [ ! -z "${cfg_fps}" ] && [ ! -z "${cfg_res}" ] && [ ! -z "${cfg_path}" ] ; then
		mipi_json=`printf ${cfg_path} ${cfg_fps} ${cfg_res}`
	fi

	# echo $case_json
	if [ -z "${mipiidx}" ]; then
		return
	fi

	pipe_mask=`echo "${case_json}" |awk -F "\-M" '{print $2}' |awk -F ' ' '{print $1}'`

	if [ -z "${pipe_mask}" ] || [ ${pipe_mask} -gt 1 ]; then
		echo "mipi=rx${mipiidx} fix not support for M=${pipe_mask}"
		exit 1
	fi

	echo "$1 mipi=rx${mipiidx}:"
	if [ ! -z "${cam_json}" ] && [ -f ${cam_json} ]; then
		json_setval ${cam_json} bus_num ${mipiidx}
		json_setval ${cam_json} entry_num ${mipiidx}
	fi
	if [ ${mipiidx} -lt 2 ]; then
		# RX0/RX1 -> CIM -> ...
		if [ ! -z "${cim_json}" ] && [ -f ${cim_json} ]; then
			json_setval ${cim_json} rx_index ${mipiidx} n
		fi
		# vpm for cim -> isp0
		if [ -z "${not_vpm}" ] && [ ! -z "${vpm_json}" ] && [ -f ${vpm_json} ]; then
			json_setval ${vpm_json} ctx_id 0
			json_setval ${vpm_json} sched_mode 2
			json_setval ${vpm_json} pym_mode 1
		fi
	else
		# RX2/RX3 -> CIMDMA -> ...
		if [ -z "${not_cim}" ] && [ ! -z "${cim_json}" ] && [ -f ${cim_json} ]; then
			json_setval ${cim_json} rx_index ${mipiidx} n "48,$"
			# cim for sensor.
			if [ -z "${not_cim}" ]; then
				json_setval ${cim_json} pack_mode 1 n "48,$"
				json_setval ${cim_json} use_ispbuf 1 n "48,$"
			fi
		fi
		if [ -z "${not_vpm}" ] && [ ! -z "${vpm_json}" ] && [ -f ${vpm_json} ]; then
			# vpm for cimdma -> isp0
			json_setval ${vpm_json} ctx_id 4
			json_setval ${vpm_json} sched_mode 1
			json_setval ${vpm_json} pym_mode 4
		fi
	fi
}

# calib config.
# $1 - case name.
calib_cfg()
{
	if [ -z "${calib}" ]; then
		return
	fi
	case_json=`cat ${vio_script} |grep "\"$1\"" -A 15 |grep '.json' |grep -v "cp /app" |head -n 1`
	vpm_json=`echo "${case_json}" |awk -F "\-v" '{print $2}' |awk -F '"' '{print $2}'`

	if [ -z "${not_vpm}" ] && [ ! -z "${vpm_json}" ] && [ -f ${vpm_json} ]; then
		json_setval ${vpm_json} calib_lname "${calib}" "" "" y
	fi
}

# calib config.
# $1 - case name.
shparam_fix()
{
	if [ -z "${runtime}" ] && [ -z "${hpshow}"  ]; then
		return
	fi
	if [ -z "${case_line}" ]; then
		return
	fi

	if [ -z "${json_comm}" ]; then
		echo "-------------------------------------------------------------------------"
		json_comm=y
	fi

	if [ ! -z "${runtime}"  ]; then
		echo "** ${vio_script} $1: -r ${runtime} -l $((${runtime} * 30))"
		sed -e "${case_line},+1s/ -r [0-9]*//g" -e "${case_line},+1s/ -l [0-9]*//g" -i ${vio_script}
		sed -e "${case_line},+1s/-v/-r ${runtime} -l $((${runtime} * 30)) -v/" -i ${vio_script}
	fi
	if [ ! -z "${hpshow}"  ]; then
		if [ ! -z "${hplayer}"  ]; then
			echo "** ${vio_script} $1: -S 1 -e ${hplayer}"
			sed -e "${case_line},+1s/ -S [0-9]*//g" -e "${case_line},+1s/ -e [0-9]*//g" -i ${vio_script}
			sed -e "${case_line},+1s/-v/-S 1 -e ${hplayer} -v/" -i ${vio_script}
		else
			echo "** ${vio_script} $1: no show"
			sed -e "${case_line},+1s/ -S [0-9]*//g" -i ${vio_script}
		fi
	fi
	if [ ! -z "${pipemask}"  ]; then
		echo "** ${vio_script} $1: -M ${pipemask}"
		sed -e "${case_line},+1s/ -M [0-9]*/ -M ${pipemask}/g" -i ${vio_script}
	fi
}

# json edit.
# $1 - empty: drop
json_edit()
{
	if [ -z "$1" ]; then
		return
	fi
	edited=
	if [ ! -z "${edit_cam}" ] && [ ! -z "${cam_json}" ] && [ -f ${cam_json} ]; then
		vi ${cam_json} -c 15
		edited="${edited} ${cam_json}"
	fi
	if [ ! -z "${edit_mipi}" ] && [ ! -z "${mipi_json}" ] && [ -f ${mipi_json} ]; then
		vi ${mipi_json} -c 20
		edited="${edited} ${mipi_json}"
	fi
	if [ ! -z "${edit_cim}" ] && [ ! -z "${cim_json}" ] && [ -f ${cim_json} ]; then
		vi ${cim_json} -c 11
		edited="${edited} ${cim_json}"
	fi
	if [ ! -z "${edit_vpm}" ] && [ ! -z "${vpm_json}" ] && [ -f ${vpm_json} ]; then
		vi ${vpm_json} -c 4
		edited="${edited} ${vpm_json}"
	fi
	if [ ! -z "${edit_sh}" ] && [ ! -z "${vio_script}" ] && [ -f ${vio_script} ]; then
		vi ${vio_script} -c ${case_line}
		edited="${edited} ${vio_script}"
	fi
	if [ ! -z "${edited}" ];then
		echo "** edited: ${edited}"
	fi
}

# select case.
select_cname ${config_sel}

# modify mipi index for case.
mipi_cfg ${cname}

# calib select.
select_calib ${hpcalib}
calib_cfg ${cname}

# script param.
shparam_fix ${cname}

# edit json?
json_edit ${edit_do}

echo "========================================================================="
echo "[$(date '+%Y-%M-%d %H:%m:%S')] run ${config_sel} for ${cname}(${case_line}):"
echo "${vio_script} ${cname}"
if [ ! -z "${calib}"  ]; then
	echo ">> raw calib: ${calib}"
fi
if [ ! -z "${hplayer}"  ]; then
	echo ">> hobotplayer: ${hplayer}"
fi
if [ ! -z "${printk}"  ]; then
	echo ">> printk: ${printk}"
fi
if [ ! -z "${loglevel}"  ]; then
	echo ">> LOGLEVEL: ${loglevel}"
fi
if [ ! -z "${not_run}" ]; then
	echo "-------------------------------------------------------------------------"
	echo ">> VPM (p): ${vpm_json}"
	echo ">> CAM (a): ${cam_json}"
	echo ">> CIM (i): ${cim_json}"
	echo ">> MIPI(m): ${mipi_json}"
fi
echo "-------------------------------------------------------------------------"
if [ ! -z "${not_run}" ]; then
	exit 0
fi

if [ ! -z "${printk}"  ]; then
	echo ${printk} >/proc/sys/kernel/printk
fi
if [ ! -z "${loglevel}"  ]; then
	export LOGLEVEL=${loglevel}
fi
if [ ! -x ${vio_script} ]; then
	chmod +x ${vio_script}
fi
${vio_script} ${cname}
exit $?

