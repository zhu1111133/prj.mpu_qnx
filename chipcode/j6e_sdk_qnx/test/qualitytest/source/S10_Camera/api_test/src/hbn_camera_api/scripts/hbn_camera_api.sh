#!/bin/bash

this_script="$0"
this_path=`dirname $(readlink -f "${this_script}")`
this_name=`basename ${this_script} .sh`
suite_path=`dirname ${this_path}`
S10_path=`dirname ${suite_path}`
bin_path="${S10_path}/bin/${this_name}"

cam_case=
runtime_def=

# j5 rx auto fix.
j5_rxfix=`hostname |grep "j5"`

# env adapt.
if [ -z "${j5_rxfix}" ]; then
	case_path="${suite_path}/cfg/case_api"
else
	case_path="${suite_path}/cfg/case_api"
fi

# $1 - filter
# $? - case num filtered saved to cnum, first cast saved to cfirst
usage_cases()
{
	ci=1
	cnum=0
	cfirst=
	cdir=
	if [ -z "$1" ]; then
		for x in ${cam_cases}; do
			if [ -z "${cdir}" ]; then
				cdir=$(dirname ${x})
				if [ "${cdir}" != "." ]; then
					echo "${cdir} all list:"
				fi
			fi
			echo "      ${ci}  - $(basename ${x})"
			ci=$((${ci} + 1))
			cnum=$((${cnum} + 1))
		done
	elif [ -z "${1//[0-9]/}" ]; then
		for x in ${cam_cases}; do
			if [ -z "${cdir}" ]; then
				cdir=$(dirname ${x})
				if [ "${cdir}" != "." ]; then
					echo "${cdir} $1 select:"
				fi
			fi
			if [ $1 -eq $ci ]; then
				echo "      ${ci}  - $(basename ${x})"
				cnum=$((${cnum} + 1))
				if [ -z "${cfirst}" ]; then
					cfirst=${x}
				fi
				return
			fi
			ci=$((${ci} + 1))
		done
	else
		for x in ${cam_cases}; do
			if [ -z "${cdir}" ]; then
				cdir=$(dirname ${x})
				if [ "${cdir}" != "." ]; then
					echo "${cdir} $1 list:"
				fi
			fi
			xb=$(basename ${x})
			if [ "${xb//$1/}" != "${xb}" ]; then
				echo "      ${ci}  - ${xb}"
				cnum=$((${cnum} + 1))
				if [ -z "${cfirst}" ]; then
					cfirst=${x}
				fi
			fi
			ci=$((${ci} + 1))
		done
	fi
}

# $1 - case index.
# $2 - do not show select info
# $? - case name saved to cname.
select_cname()
{
	cnum=0
	cname=
	if [ -z "$1" ] || [ "$1" == "" ]; then
		return
	fi
	if [ -z "${1//[0-9]/}" ]; then
		# case index.
		ci=1
		for x in ${cam_cases}; do
			if [ ${ci} -eq $1 ]; then
				cname=${x}
				break
			fi
			ci=$((${ci} + 1))
		done
	elif [ "$(dirname $1)" != "." ]; then
		cname=$1
	else
		ci=1
		cdir=
		cfirst=
		clist=
		for x in ${cam_cases}; do
			if [ -z "${cdir}" ]; then
				cdir=$(dirname ${x})
			fi
			xb=$(basename ${x})
			if [ "${xb}" == "$1" ]; then
				cname=${x}
				break
			elif [ "${xb//$1/}" != "${xb}" ]; then
				cnum=$((${cnum} + 1))
				if [ -z "${cfirst}" ]; then
					cfirst=${x}
					clist="      ${ci}  - ${xb}"
				else
					clist="${clist}\n      ${ci}  - ${xb}"
				fi
			fi
			ci=$((${ci} + 1))
		done
		if [ ${cnum} -eq 1 ]; then
			cname=${cfirst}
		elif [ -z "$2" ]; then
			if [ "${cdir}" != "." ]; then
				echo "${cdir} match ${cnum} for $1 to select:"
			fi
			echo -e "${clist}"
		fi
	fi
}

# usage help tips.
usage()
{
	cat <<EOF
`basename ${this_script}` [.case] [#] [r#] [l#] [L#] [k#] [K#] [x] [asg] [n] [-h]
  .case-- case camera test case
  #    -- case select index list
  r#   -- runtime seconds, default as ${runtime_def}
  l#   -- test case loglevel
  L#   -- userspace camera loglevel
  k#   -- userspace alog loglevel
  K#   -- kernel loglevel
  x    -- show all support cases
  a    -- vi edit cam case
  s    -- vi edit ${this_script}
  g    -- go run after vi edit
  n    -- not run, only show info
  -h   -- show this help tips
EOF
}

# run params.
config_sel=1
config_sel2=
config_ed=
runtime=
logparam=
loglevel=
loglevel_cam=
printk=
showcfg=
showfilter=
edit_cam=
edit_sh=
edit_do=
not_run=

# args.
for arg in "$@"; do
	if [ ! -z "${showcfg}" ] && [ -z "${showfilter}" ]; then
		showfilter=${arg}
	elif [ "${arg}" == "-h" ]; then
		usage
		exit 0
	elif [ "${arg:0-5}" == ".case" ]; then
		cam_case="${cam_case} ${arg}"
	elif [ "${arg/[0-9]*/}" == "" ]; then
		if [ -z "${config_ed}" ]; then
			config_sel="${arg}"
			config_ed=y
		else
			config_sel2="${arg}"
		fi
	elif [ "${arg/r[0-9]*/}" == "" ]; then
		runtime="${arg/r/}"
	elif [ "${arg/l[0-9]*/}" == "" ]; then
		logparam="${arg/l/}"
	elif [ "${arg/L[0-9]*/}" == "" ]; then
		loglevel_cam="${arg/L/}"
	elif [ "${arg/k[0-9]*/}" == "" ]; then
		loglevel="${arg/k/}"
	elif [ "${arg/K[0-9]*/}" == "" ]; then
		printk="${arg/K/}"
	elif [ "${arg}" == "x" ]; then
		showcfg=y
		showfilter=
	elif [ "${arg}" == "n" ]; then
		not_run=y
	elif [ ! -z "${arg}" ] && [ -z "${arg/[asg]*/}" ]; then
		if [ "${arg/a/}" != "${arg}" ]; then
			edit_cam=y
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
	elif [ -z "${config_sel2}" ]; then
			config_sel2=${arg}
	else
		echo "${arg} not support"
		exit 1
	fi
done

if [ -z "${cam_case}" ]; then
	# case in sub dirs.
	case_parent=`pwd`
	cam_cases=`find . -maxdepth 2 -type f -name "*.case" |sort`
	if [ -z "${case_cases}" ] && [ ! -z "${case_path}" ]; then
		# case in default path.
		case_parent=${case_path}
		cam_cases=`find ${case_path} -maxdepth 2 -type f -name "*.case" |sort`
	fi
	if [ -z "${cam_cases}" ]; then
		echo "no cam case here ${case_path}"
		exit 1
	fi
fi

if [ -z "${cam_case}" ]; then
	# select sub dir.
	if [ ! -z "${showcfg}" ]; then
		if [ -z "${showfilter}" ] && [ ! -z "${config_ed}"  ]; then
			showfilter=${config_sel}
			select_cname "${config_sel}" y
			config_seled="${config_seled} ${config_sel}"
		else
			select_cname "${showfilter}" y
			config_seled="${config_seled} ${showfilter}"
			config_sel2=${config_sel}
			config_sel=${showfilter}
		fi
		usage_cases ${showfilter}
		showfilter=
		# auto set the cname if filter only 1 case
		if [ ! -z "${cname//[0-9]/}" ] && [ ${cnum} -eq 1 ]; then
			cname=${cfirst}
		fi
	else
		select_cname ${config_sel}
		config_seled="${config_seled} ${config_sel}"
	fi
	if [ ! -z "${cname}" ]; then
		cam_case=${cname}
		cam_cases=
		config_sel=
	elif [ -z "${config_sel}" ]; then
		exit 0
	elif [ -z "${cnum}" ] || [ ${cnum} -eq 0 ]; then
		echo "${case_parent} no case ${config_sel} exist"
		exit 1
	else
		exit 1
	fi
fi

if [ ! -f ${cam_case} ]; then
	if [ ! -z "${showcfg}" ]; then
		exit 0
	fi
	echo "no cam config here ${cam_json}"
	exit 1
elif [ ! -z "${showcfg}" ]; then
	echo "     ---"
fi

# show config x.
if [ ! -z "${showcfg}" ]; then
	if [ -z "${cam_cases}" ]; then
		exit 1
	fi
	if [ -z "${showfilter}" ] && [ ! -z "${config_ed}"  ]; then
		showfilter=${config_sel}
	fi
	usage_cases ${showfilter}
	exit 0
fi

# calib config.
# $1 - case name (dir).
shparam_fix()
{
	run_param="-f ${cam_case}"
	if [ ! -z "${logparam}"  ]; then
		run_param="${run_param} -l ${logparam}"
	fi
	if [ ! -z "${runtime}"  ]; then
		run_param="${run_param} -r ${runtime}"
	elif [ ! -z "${runtime_def}"  ]; then
		run_param="${run_param} -r ${runtime_def}"
	fi

	#echo "${bin_path} ${run_param}"
}

# json edit.
# $1 - empty: drop
json_edit()
{
	if [ -z "$1" ]; then
		return
	fi
	edited=
	if [ ! -z "${edit_cam}" ] && [ ! -z "${cam_case}" ] && [ -f ${cam_case} ]; then
		vi ${cam_case} -c ${config_line}
		edited="${edited} ${cam_case}"
	fi
	if [ ! -z "${edit_sh}" ] && [ ! -z "${this_script}" ] && [ -f ${this_script} ]; then
		vi ${this_script}
		edited="${edited} ${this_script}"
	fi
	if [ ! -z "${edited}" ];then
		echo "** edited: ${edited}"
	fi
}

# select case.
select_cname ${config_sel}
config_seled="${config_seled} ${config_sel}"

# script param.
shparam_fix ${case_dir}

# edit json?
json_edit ${edit_do}

echo "========================================================================="
echo "[$(date '+%Y-%M-%d %H:%m:%S')] run${config_seled} for ${cam_case}:"
echo "${this_script} $*"
if [ ! -z "${printk}"  ]; then
	echo ">> printk: ${printk}"
fi
if [ ! -z "${loglevel}"  ]; then
	echo ">> LOGLEVEL: ${loglevel}"
fi
if [ ! -z "${loglevel_cam}"  ]; then
	echo ">> CAM_LOGLEVEL: ${loglevel_cam}"
fi
if [ ! -z "${not_run}" ]; then
	echo "-------------------------------------------------------------------------"
	if [ ! -z "${cam_json}" ] && [ -f ${cam_json} ]; then
		echo ">> CAM (a): ${cam_json}"
	fi
fi
echo "-------------------------------------------------------------------------"
echo ">> ${bin_path} ${run_param}"
if [ ! -z "${not_run}" ]; then
	exit 0
fi

if [ ! -z "${printk}"  ]; then
	echo ${printk} >/proc/sys/kernel/printk
fi
if [ ! -z "${loglevel}"  ]; then
	export LOGLEVEL=${loglevel}
fi
if [ ! -z "${loglevel_cam}"  ]; then
	export CAM_LOGLEVEL=${loglevel_cam}
fi
if [ ! -x ${bin_path} ]; then
	chmod +x ${bin_path}
fi
${bin_path} ${run_param}
exit $?

