#!/bin/ksh

this_script="$0"

# pdksh does not support readlink -f; use fallback
if command -v realpath >/dev/null 2>&1; then
    this_real=$(realpath "$this_script")
else
    # Simple path: assume no symlink or use dirname/basename only
    case "$this_script" in
        /*) this_real="$this_script" ;;
        *)  this_real="$(pwd)/$this_script" ;;
    esac
fi

this_path=$(dirname "$this_real")
this_name=$(basename "$this_script" .sh)
suite_path=$(dirname "$this_path")
S10_path=$(dirname "$suite_path")
bin_path="${S10_path}/${this_name}/bin/${this_name}"

cam_json="hb_j6dev.json"
vpm_json="vpm_config.json"
runtime_def=10

# j5 rx auto fix.
j5_rxfix=$(hostname | grep "j5")
j5_rxfix_path="/tmp/camera_sample_casefix"

# env adapt.
case_path="${suite_path}/cfg/case"
if [ -d "/system/lib/sensorlib" ]; then
	calibs_path="/system/lib/sensorlib"
else
	calibs_path="/usr/hobot/lib/sensor"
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
		for x in $cam_cases; do
			if [ -z "$cdir" ]; then
				cdir=$(dirname "$x")
				if [ "$cdir" != "." ]; then
					printf "%s all list:\n" "$cdir"
				fi
			fi
			printf "      %d  - %s\n" $ci "$(basename "$x")"
			ci=$((ci + 1))
			cnum=$((cnum + 1))
		done
	elif expr "$1" : '[0-9][0-9]*$' >/dev/null; then
		for x in $cam_cases; do
			if [ -z "$cdir" ]; then
				cdir=$(dirname "$x")
				if [ "$cdir" != "." ]; then
					printf "%s %s select:\n" "$cdir" "$1"
				fi
			fi
			if [ "$1" -eq "$ci" ]; then
				printf "      %d  - %s\n" $ci "$(basename "$x")"
				cnum=$((cnum + 1))
				if [ -z "$cfirst" ]; then
					cfirst="$x"
				fi
				return
			fi
			ci=$((ci + 1))
		done
	else
		for x in $cam_cases; do
			if [ -z "$cdir" ]; then
				cdir=$(dirname "$x")
				if [ "$cdir" != "." ]; then
					printf "%s %s list:\n" "$cdir" "$1"
				fi
			fi
			xb=$(basename "$x")
			# Check if $1 is substring of $xb
			case "$xb" in
				*$1*) match=1 ;;
				*) match=0 ;;
			esac
			if [ "$match" = "1" ]; then
				printf "      %d  - %s\n" $ci "$xb"
				cnum=$((cnum + 1))
				if [ -z "$cfirst" ]; then
					cfirst="$x"
				fi
			fi
			ci=$((ci + 1))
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
	if [ -z "$1" ] || [ "$1" = "" ]; then
		return
	fi
	if expr "$1" : '[0-9][0-9]*$' >/dev/null; then
		# case index.
		ci=1
		for x in $cam_cases; do
			if [ "$ci" -eq "$1" ]; then
				cname="$x"
				break
			fi
			ci=$((ci + 1))
		done
	elif [ "$(dirname "$1")" != "." ]; then
		cname="$1"
	else
		ci=1
		cdir=
		cfirst=
		clist=
		for x in $cam_cases; do
			if [ -z "$cdir" ]; then
				cdir=$(dirname "$x")
			fi
			xb=$(basename "$x")
			if [ "$xb" = "$1" ]; then
				cname="$x"
				break
			else
				case "$xb" in
					*$1*) match=1 ;;
					*) match=0 ;;
				esac
				if [ "$match" = "1" ]; then
					cnum=$((cnum + 1))
					if [ -z "$cfirst" ]; then
						cfirst="$x"
						clist="      $ci  - $xb"
					else
						clist="$clist\\n      $ci  - $xb"
					fi
				fi
			fi
			ci=$((ci + 1))
		done
		if [ "$cnum" -eq 1 ]; then
			cname="$cfirst"
		elif [ -z "$2" ]; then
			if [ "$cdir" != "." ]; then
				printf "%s match %d for %s to select:\n" "$cdir" "$cnum" "$1"
			fi
			printf "%b\n" "$clist"
		fi
	fi
}

calibs=$(find "$calibs_path" -name "lib_*.so" -exec basename {} .so \;)
calib=

usage_calibs()
{
	ci=1
	for x in $calibs; do
		printf "    %d  - %s\n" $ci "$x"
		ci=$((ci + 1))
	done
}

# $1 - calib index / name / path.
# $? - calib so path saved to $calib.
select_calib()
{
	calib=
	if [ -z "$1" ] || [ "$1" = "" ]; then
		return
	fi
	if [ "$1" = "0" ]; then
		calib="disable"
	elif expr "$1" : '[0-9][0-9]*$' >/dev/null; then
		# calib index.
		ci=1
		for x in $calibs; do
			if [ "$ci" -eq "$1" ]; then
				calib="${calibs_path}/$x.so"
				break
			fi
			ci=$((ci + 1))
		done
	else
		# Check if ends with .so
		case "$1" in
			*.so) cso="$1" ;;
			*) cso="$1.so" ;;
		esac
		if [ -f "$cso" ]; then
			calib="$cso"
		elif [ -f "${calibs_path}/$cso" ]; then
			calib="${calibs_path}/$cso"
		else
			printf "** calib %s not support\n" "$1"
		fi
	fi
}

# usage help tips.
usage()
{
	cat <<EOF
$(basename "$this_script") [case] [.json] [#] [r#] [e#] [d#] [t#] [l#] [L#] [k#] [K#] [S#] [M#] [C#] [R#] [E] [x] [amipsg] [n] [-h/-H]
  case -- case path, default as ${case_path}
  .json-- case camera json, default as ${cam_json}
  #    -- case select index list
  r#   -- runtime seconds, default as ${runtime_def}
  e#   -- cam reset enable mask #,reset_time,reset_max
  d#   -- dump # frame enable
  t#   -- type mask # for vio data get
  l#   -- test case loglevel
  L#   -- userspace camera loglevel
  k#   -- userspace alog loglevel
  K#   -- kernel loglevel
  S#   -- hobotplayer show with frame #
  M#   -- vpm pipe mask #
  C#   -- select calibration so index #
  R#   -- do mipi config sed fix rx#
  x    -- show all support cases
  a    -- vi edit cam json
  m    -- vi edit mipi json
  i    -- vi edit cim json
  p    -- vi edit vpm json
  s    -- vi edit ${this_script}
  g    -- go run after vi edit
  n    -- not run, only show info
  E    -- enable diag event callback
  -h   -- show this help tips
  -H   -- show this help tips and bin help
EOF
	echo "  calib so as follow:"
	usage_calibs
}

# run params.
config_sel=1
config_sel2=
config_sel3=
config_ed=
runtime=
resetmask=
dump=
type=
logparam=
loglevel=
loglevel_cam=
printk=
hplayer=
pipemask=
hpcalib=
mipiidx=
not_cim=
showcfg=
showfilter=
edit_cam=
edit_mipi=
edit_cim=
edit_vpm=
edit_sh=
edit_do=
not_run=
diag_event=
help=

# args.
for arg in "$@"; do
	case "$arg" in
		*/*)
			if [ -d "$arg" ]; then
				case_path="$arg"
			else
				echo "$arg not exist"
				exit 1
			fi
			;;
		*)
			if [ ! -z "$showcfg" ] && [ -z "$showfilter" ]; then
				showfilter="$arg"
			elif [ "$arg" = "-h" ]; then
				usage
				exit 0
			elif [ "$arg" = "-H" ]; then
				help=y
			elif expr "$arg" : '.*\.json$' >/dev/null; then
				cam_json="$arg"
			elif expr "$arg" : '[0-9][0-9]*$' >/dev/null; then
				if [ -z "$config_ed" ]; then
					config_sel="$arg"
					config_ed=y
				elif [ -z "$config_sel2" ]; then
					config_sel2="$arg"
				else
					config_sel3="$arg"
				fi
			elif expr "$arg" : 'r[0-9][0-9]*$' >/dev/null; then
				runtime=$(echo "$arg" | sed 's/r//')
			elif [ "$arg" = "e" ]; then
				resetmask="-1"
			elif expr "$arg" : 'e[-0-9,:][-0-9,:]*$' >/dev/null; then
				resetmask=$(echo "$arg" | sed 's/e//')
			elif expr "$arg" : 'd[-0-9][-0-9]*$' >/dev/null; then
				dump=$(echo "$arg" | sed 's/d//')
			elif expr "$arg" : 't[0-9a-z][0-9a-z]*$' >/dev/null; then
				type="$type $(echo "$arg" | sed 's/t//')"
			elif expr "$arg" : 'l[0-9][0-9]*$' >/dev/null; then
				logparam=$(echo "$arg" | sed 's/l//')
			elif expr "$arg" : 'L[0-9][0-9]*$' >/dev/null; then
				loglevel_cam=$(echo "$arg" | sed 's/L//')
			elif expr "$arg" : 'k[0-9][0-9]*$' >/dev/null; then
				loglevel=$(echo "$arg" | sed 's/k//')
			elif expr "$arg" : 'K[0-9][0-9]*$' >/dev/null; then
				printk=$(echo "$arg" | sed 's/K//')
			elif [ "$arg" = "S" ]; then
				hplayer="1"
			elif expr "$arg" : 'S[-0-9][-0-9]*$' >/dev/null; then
				hplayer=$(echo "$arg" | sed 's/S//')
			elif expr "$arg" : 'M[0-9][0-9]*$' >/dev/null; then
				pipemask=$(echo "$arg" | sed 's/M//')
			elif expr "$arg" : 'C[0-9][0-9]*$' >/dev/null; then
				hpcalib=$(echo "$arg" | sed 's/C//')
			elif expr "$arg" : 'R[0-9][0-9]*$' >/dev/null; then
				mipiidx=$(echo "$arg" | sed 's/R//')
			elif [ "$arg" = "x" ]; then
				showcfg=y
				showfilter=
			elif [ "$arg" = "n" ]; then
				not_run=y
			elif [ "$arg" = "E" ]; then
				diag_event=y
			elif expr "$arg" : 'm[0-9][0-9]*$' >/dev/null; then
				edit_mipi=$(echo "$arg" | sed 's/m//')
				edit_do=y
				not_run=y
			elif expr "$arg" : 'i[0-9][0-9]*$' >/dev/null; then
				edit_cim=$(echo "$arg" | sed 's/i//')
				edit_do=y
				not_run=y
			elif [ -n "$arg" ] && expr "$arg" : '[amipsg]*$' >/dev/null; then
				if expr "$arg" : '.*a.*' >/dev/null; then
					edit_cam=y
					edit_do=y
				fi
				if expr "$arg" : '.*m.*' >/dev/null; then
					edit_mipi=0
					edit_do=y
				fi
				if expr "$arg" : '.*i.*' >/dev/null; then
					edit_cim=0
					edit_do=y
				fi
				if expr "$arg" : '.*p.*' >/dev/null; then
					edit_vpm=y
					edit_do=y
				fi
				if expr "$arg" : '.*s.*' >/dev/null; then
					edit_sh=y
					edit_do=y
				fi
				if expr "$arg" : '.*g.*' >/dev/null; then
					: # allow run
				else
					not_run=y
				fi
			elif [ -z "$config_ed" ]; then
				config_sel="$arg"
				config_ed=y
			elif [ -z "$config_sel2" ]; then
				config_sel2="$arg"
			elif [ -z "$config_sel3" ]; then
				config_sel3="$arg"
			else
				echo "$arg not support"
				exit 1
			fi
			;;
	esac
done

if [ -f "$cam_json" ]; then
	# case in current path.
	case_dir=$(pwd)
	case_parent=$(dirname "$case_dir")
	case_name=$(basename "$case_dir")
	cam_json="./$cam_json"
else
	# case in sub dirs.
	case_parent=$(pwd)
	case_dirs=$(find . -maxdepth 2 -type f -name "$cam_json" -exec dirname {} \; | sort)
	if [ -z "$case_dirs" ] && [ ! -z "$case_path" ]; then
		case_ppath=$(dirname "$case_path")
		case_dpath=$(basename "$case_path")
		# Try to append _${config_sel}
		if [ ! -z "$config_sel" ] && [ -d "${case_ppath}/${case_dpath%_*}_${config_sel}" ]; then
			case_path="${case_ppath}/${case_dpath%_*}_${config_sel}"
			config_sel="$config_sel2"
			config_sel2="$config_sel3"
			config_sel3=
		elif [ ! -z "$config_sel2" ] && [ -d "${case_ppath}/${case_dpath%_*}_${config_sel2}" ]; then
			case_path="${case_ppath}/${case_dpath%_*}_${config_sel2}"
			config_sel2="$config_sel3"
			config_sel3=
		elif [ ! -z "$config_sel3" ] && [ -d "${case_ppath}/${case_dpath%_*}_${config_sel3}" ]; then
			case_path="${case_ppath}/${case_dpath%_*}_${config_sel3}"
			config_sel3=
		fi
		case_parent="$case_path"
		case_dirs=$(find "$case_path"/ -maxdepth 2 -type f -name "$cam_json" -exec dirname {} \; | sort)
	fi
	if [ -z "$case_dirs" ]; then
		echo "no cam case here $case_path"
		exit 1
	fi
fi

if [ -z "$case_dir" ]; then
	cam_cases="$case_dirs"
	if [ ! -z "$showcfg" ]; then
		if [ -z "$showfilter" ] && [ ! -z "$config_ed" ]; then
			showfilter="$config_sel"
			select_cname "$config_sel" y
			config_seled="$config_seled $config_sel"
		else
			select_cname "$showfilter" y
			config_seled="$config_seled $showfilter"
			config_sel2="$config_sel"
			config_sel="$showfilter"
		fi
		usage_cases "$showfilter"
		showfilter=
		if [ ! -z "$cname" ] && expr "$cname" : '[0-9][0-9]*$' >/dev/null; then
			: # cname is number, skip
		elif [ ! -z "$cnum" ] && [ "$cnum" -eq 1 ]; then
			cname="$cfirst"
		fi
	else
		select_cname "$config_sel"
		config_seled="$config_seled $config_sel"
	fi
	if [ ! -z "$cname" ]; then
		case_dir="$cname"
		if [ ! -d "$case_dir" ] && [ -z "$showcfg" ]; then
			if [ -d "$case_path/$case_dir" ]; then
				case_dir="$case_path/$case_dir"
			fi
		fi
		cam_json="$case_dir/$cam_json"
		if [ ! -z "$config_sel2" ]; then
			config_sel="$config_sel2"
		elif [ -z "$showcfg" ]; then
			config_sel=1
		else
			config_sel=
		fi
	elif [ -z "$config_sel" ]; then
		exit 0
	elif [ -z "$cnum" ] || [ "$cnum" -eq 0 ]; then
		echo "$case_parent no case $config_sel exist"
		exit 1
	else
		exit 1
	fi
fi

if [ ! -f "$cam_json" ]; then
	if [ ! -z "$showcfg" ]; then
		exit 0
	fi
	echo "no cam config here $cam_json"
	exit 1
elif [ ! -z "$showcfg" ]; then
	echo "     ---"
fi

# Extract config names: grep "config_" but not "config_index"
cam_cases="default(ROOT) $(cat "$cam_json" | grep '"config_' | grep -v 'config_index' | awk -F '"' '{print $2}')"
vpm_json=$(dirname "$cam_json")/$vpm_json

# show config x.
if [ ! -z "$showcfg" ]; then
	if [ -z "$cam_cases" ]; then
		echo "no vio cases exist"
		exit 1
	fi
	if [ -z "$showfilter" ] && [ ! -z "$config_ed" ]; then
		showfilter="$config_sel"
	fi
	usage_cases "$showfilter"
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
	if [ -z "$1" ] || [ -z "$2" ] || [ -z "$3" ]; then
		echo "json_replace error: $1-$2-$3"
		exit 1
	fi
	if [ ! -f "$1" ]; then
		echo "file $1 not exist"
		exit 1
	fi
	if [ -z "$json_comm" ]; then
		echo "-------------------------------------------------------------------------"
		json_comm=y
	fi

	printf "** %s: %s=%s\n" "$1" "$2" "$3"
	if [ -z "$4" ]; then
		if [ -z "$6" ]; then
			sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": $3#g" -i "$1"
		else
			sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": \"$3\"#g" -i "$1"
		fi
	else
		if [ -z "$6" ]; then
			sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": $3#" -i "$1"
		else
			sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": \"$3\"#" -i "$1"
		fi
	fi
}

# mipi index config.
# $1 - case name (dir).
mipi_cfg()
{
	if [ ! -z "$cname" ] && expr "$cname" : 'config_' >/dev/null; then
		config_select="$cname"
		config_line=8
	else
		config_line=8
	fi
	if [ -f "$cam_json" ]; then
		if [ -z "$config_select" ]; then
			config_line=8
		else
			config_lstart=$(cat "$cam_json" | grep "$config_select" -n | awk -F ':' '{print $1}')
			config_lines=$(cat "$cam_json" | sed -n "$((${config_lstart}+1)),\$p" | grep "config_" -n | grep -v "config_index" | head -n 1 | awk -F ':' '{print $1}')
			if [ -z "$config_lines" ]; then
				config_json=$(cat "$cam_json" | sed -n "${config_lstart},\$p")
			else
				config_json=$(cat "$cam_json" | sed -n "${config_lstart},+$((${config_lines}-1))p")
			fi
			config_line=$((config_lstart + 8))
			if [ ! -z "$edit_mipi" ]; then
				index=$((edit_mipi + 1))
			else
				index=1
			fi
			mipi_json=$(echo "$config_json" | grep "\"mipi\"" | sed -n "${index}p" | awk -F '[:,]' '{print $2}' | awk -F '"' '{print $2}')
			if [ ! -z "$mipi_json" ] && expr "$mipi_json" : '\$/' >/dev/null; then
				mipi_json="/system/etc/cam/${mipi_json#$/}"
			fi
		fi
	fi

	if [ -z "$mipiidx" ] && [ -z "$j5_rxfix" ]; then
		return
	fi

	if [ ! -f "$vpm_json" ]; then
		echo "vpm config $vpm_json no exist"
		return
	fi

	pipe_rx=$(cat "$vpm_json" | grep rx_index | awk -F '[:,]' '{print $2}' | sed 's/ //g' | sort | uniq)
	# Count lines
	pipe_rxn=$(echo "$pipe_rx" | wc -l)

	if [ -z "$pipe_rxn" ] || [ "$pipe_rxn" -gt 1 ]; then
		echo "mipi=rx$mipiidx fix not support for $pipe_rxn rx: $pipe_rx"
		exit 1
	fi

	# auto fix for j5 mipi rx: 0/2/..->2, 1/3->3.
	if [ -z "$mipiidx" ] && [ ! -z "$j5_rxfix" ]; then
		if [ "$pipe_rx" -eq 1 ]; then
			mipiidx=3
		else
			mipiidx=2
		fi
		if [ "$mipiidx" -eq "$pipe_rx" ]; then
			return
		fi
		vpm_json_sdir=$(echo "$vpm_json" | sed "s|^$case_parent||")
		j5_rxfix_vpm="$j5_rxfix_path$vpm_json_sdir"
		if [ ! -f "$j5_rxfix_vpm" ]; then
			echo "$1 auto cp&fix for j5: rx$pipe_rx -> rx$mipiidx"
			mkdir -p "$(dirname "$j5_rxfix_vpm")"
			cp -f "$vpm_json" "$j5_rxfix_vpm"
		else
			echo "$1 use vpm json: $j5_rxfix_vpm"
		fi
		vpm_json="$j5_rxfix_vpm"
	else
		echo "$1 mipi=rx$mipiidx:"
	fi
	json_setval "$vpm_json" rx_index "$mipiidx" n
	# auto fix for j5 poc map of deserial board: 0x01 -> 0x10, 0x2310 -> 0x3210.
	if [ ! -z "$j5_rxfix" ]; then
		cam_json_sdir=$(echo "$cam_json" | sed "s|^$case_parent||")
		j5_rxfix_cam="$j5_rxfix_path$cam_json_sdir"
		if [ ! -f "$j5_rxfix_cam" ]; then
			echo "$1 auto cp&fix for j5: poc_map 0x10/0x3210 -> 0x01/0x2310"
			mkdir -p "$(dirname "$j5_rxfix_cam")"
			cp -f "$cam_json" "$j5_rxfix_cam"
			sed -e 's/"poc_map":[  ]*"0x10"/"poc_map": "0x01"/g' -e 's/"poc_map":[  ]*"0x3210"/"poc_map": "0x2310"/g' -i "$j5_rxfix_cam"
		else
			echo "$1 use cam json: $j5_rxfix_cam"
		fi
		cam_json="$j5_rxfix_cam"
	fi
}

# calib config.
# $1 - case name (dir).
calib_cfg()
{
	if [ -z "$calib" ]; then
		return
	fi
	# only name need
	if [ "$(dirname "$calib")" = "$calibs_path" ]; then
		calib_so=$(basename "$calib")
	else
		calib_so="$calib"
	fi

	json_setval "$cam_json" calib_lname "$calib_so" "" "" y
}

# get type
# $1 - the pipe info as: pipeline:format:node
# $2 - if vin_force ?
type_auto_get()
{
	if [ -z "$1" ]; then
		return
	fi
	pipe_info="$1"
	ptype=
	if [ -z "$2" ] && expr "$pipe_info" : '.*pym.*' >/dev/null; then
		ptype="b22"
	elif [ -z "$2" ] && expr "$pipe_info" : '.*isp.*' >/dev/null; then
		ptype="b11"
	elif expr "$pipe_info" : '.*vin.*' >/dev/null; then
		# Remove non-digit from format part
		pformat=$(echo "$pipe_info" | sed -e 's/pipeline/_/' -e 's/[a-z]//g' -e 's/_[0-9]*//g' -e 's/://g')
		if [ ! -z "$pformat" ] && expr "$pformat" : '[0-9][0-9]*$' >/dev/null; then
			if [ "$pformat" -ge 40 ] && [ "$pformat" -le 47 ]; then
				ptype="b24"
			elif [ "$pformat" -ge 24 ] && [ "$pformat" -le 31 ]; then
				ptype="b25"
			fi
		fi
	fi
	echo "$ptype"
}

# type auot adapt.
type_auto_adapt()
{
	if [ ! -z "$type" ]; then
		vin_force=
		type_s=
		for t in $type; do
			if expr "$t" : '.*cim.*' >/dev/null || expr "$t" : '.*vin.*' >/dev/null; then
				vin_force=y
			elif expr "$t" : '.*isp.*' >/dev/null && expr "$t" : '.*raw.*' >/dev/null; then
				type_s="$type_s b19"
			elif expr "$t" : '.*isp.*' >/dev/null; then
				type_s="$type_s b11"
			elif expr "$t" : '.*pym.*' >/dev/null; then
				type_s="$type_s b22"
			elif expr "$t" : '.*gdc.*' >/dev/null; then
				type_s="$type_s b12"
			else
				type_s="$type_s $t"
			fi
		done
		type="$type_s"
		if [ -z "$vin_force" ]; then
			return
		fi
	fi
	if [ -z "$vpm_json" ] || [ ! -f "$vpm_json" ]; then
		return
	fi
	# auto get type:
	type_get=
	pipe_list=$(cat "$vpm_json" | grep -w "pipeline.*:\|vin_node.*:\|isp_node.*:\|pym_node.*:\|format" | sed -e 's/[": {,\t]//g' -e "s/format//" | uniq | tr '\n' ' ' | sed -e "s/pipeline/\npipeline/g" | tr ' ' ':' | sed '/^$/d')
	pipe_uniq=$(echo "$pipe_list" | sed -e 's/pipeline[0-9]*://' | uniq)
	format_cnt=$(echo "$pipe_uniq" | wc -l)
	if [ "$format_cnt" -eq 1 ]; then
		type_get=$(type_auto_get "$pipe_uniq" "$vin_force")
	else
		pipe_start=
		pipe_end=
		pipe_type=
		for p in $pipe_list; do
			pipe=$(echo "$p" | awk -F ':' '{print $1}' | sed -e 's/[a-z_]//g')
			if [ -z "$pipe" ]; then
				continue
			fi
			pipet=$(type_auto_get "$p" "$vin_force")
			if [ -z "$pipe_type" ]; then
				pipe_type="$pipet"
				pipe_start="$pipe"
				pipe_end="$pipe"
			elif [ "$pipe_type" != "$pipet" ] || [ "$pipe_end" -ne $((pipe - 1)) ]; then
				if [ "$pipe_start" -eq "$pipe_end" ]; then
					pipe_get="p$pipe_start"
				else
					pipe_get="p$pipe_start-$pipe_end"
				fi
				type_get="$type_get $pipe_get$pipe_type"
				for t in $type; do
					if expr "$t" : 'b[0-9]' >/dev/null; then
						type_get="$type_get $pipe_get$t"
					fi
				done
				pipe_type="$pipet"
				pipe_start="$pipe"
				pipe_end="$pipe"
			else
				pipe_end="$pipe"
			fi
		done
		if [ ! -z "$pipe_start" ]; then
			if [ -z "$type_get" ]; then
				type_get="$pipe_type"
			else
				if [ "$pipe_start" -eq "$pipe_end" ]; then
					pipe_get="p$pipe_start"
				else
					pipe_get="p$pipe_start-$pipe_end"
				fi
				type_get="$type_get $pipe_get$pipe_type"
				for t in $type; do
					if expr "$t" : 'b[0-9]' >/dev/null; then
						type_get="$type_get $pipe_get$t"
					fi
				done
			fi
		fi
	fi
	type="$type $type_get"
}

# sh params fix.
shparam_fix()
{
	run_param="-c $cam_json -v $vpm_json"
	if [ ! -z "$type" ]; then
		for t in $type; do
			run_param="$run_param -t $t"
		done
	fi
	if [ ! -z "$dump" ]; then
		run_param="$run_param -d $dump"
	fi
	if [ ! -z "$hplayer" ]; then
		if [ "$hplayer" -ge 0 ]; then
			run_param="$run_param -s $hplayer"
		else
			run_param="$run_param -S $((0 - hplayer))"
		fi
	fi
	if [ ! -z "$pipemask" ]; then
		run_param="$run_param -M $pipemask"
	fi
	if [ ! -z "$logparam" ]; then
		run_param="$run_param -l $logparam"
	fi
	if [ ! -z "$resetmask" ]; then
		run_param="$run_param -e $resetmask"
	fi
	if [ ! -z "$diag_event" ]; then
		run_param="$run_param -E"
	fi
	if [ ! -z "$runtime" ]; then
		run_param="$run_param -r $runtime"
	else
		run_param="$run_param -r $runtime_def"
	fi
	if [ ! -z "$help" ]; then
		run_param="$run_param -h"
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
	if [ ! -z "$edit_cam" ] && [ ! -z "$cam_json" ] && [ -f "$cam_json" ]; then
		vi "$cam_json" -c "$config_line"
		edited="$edited $cam_json"
	fi
	if [ ! -z "$edit_mipi" ] && [ ! -z "$mipi_json" ] && [ -f "$mipi_json" ]; then
		vi "$mipi_json" -c 8
		edited="$edited $mipi_json"
	fi
	if ([ ! -z "$edit_cim" ] || [ ! -z "$edit_vpm" ]) && [ ! -z "$vpm_json" ] && [ -f "$vpm_json" ]; then
		vi "$vpm_json" -c 11
		edited="$edited $vpm_json"
	fi
	if [ ! -z "$edit_sh" ] && [ ! -z "$this_script" ] && [ -f "$this_script" ]; then
		vi "$this_script"
		edited="$edited $this_script"
	fi
	if [ ! -z "$edited" ]; then
		echo "** edited:$edited"
	fi
}

# select case.
select_cname "$config_sel"
config_seled="$config_seled $config_sel"

# modify mipi index for case.
mipi_cfg "$case_dir"

# calib select.
select_calib "$hpcalib"
calib_cfg "$case_dir"

# type auto.
type_auto_adapt

# script param.
shparam_fix "$case_dir"

# edit json?
json_edit "$edit_do"

echo "========================================================================="
date_fmt=$(date '+%Y-%M-%d %H:%m:%S')
printf "[%s] run%s for %s %s:\n" "$date_fmt" "$config_seled" "$case_dir" "$cname"
printf "%s %s\n" "$this_script" "$*"
if [ ! -z "$calib" ]; then
	echo ">> raw calib: $calib"
fi
if [ ! -z "$hplayer" ]; then
	echo ">> hobotplayer: $hplayer"
fi
if [ ! -z "$printk" ]; then
	echo ">> printk: $printk"
fi
if [ ! -z "$loglevel" ]; then
	echo ">> LOGLEVEL: $loglevel"
fi
if [ ! -z "$loglevel_cam" ]; then
	echo ">> CAM_LOGLEVEL: $loglevel_cam"
fi
if [ ! -z "$config_select" ]; then
	echo ">> CAM_CONFIG_SELECT: $config_select"
fi
if [ ! -z "$not_run" ]; then
	echo "-------------------------------------------------------------------------"
	if [ ! -z "$vpm_json" ] && [ -f "$vpm_json" ]; then
		echo ">> VPM (p): $vpm_json"
	fi
	if [ ! -z "$cam_json" ] && [ -f "$cam_json" ]; then
		echo ">> CAM (a): $cam_json"
	fi
	if [ ! -z "$mipi_json" ] && [ -f "$mipi_json" ]; then
		echo ">> MIPI(m): $mipi_json"
	fi
fi
echo "-------------------------------------------------------------------------"
if [ ! -z "$help" ]; then
	usage
fi
printf ">> %s %s\n" "$bin_path" "$run_param"
if [ ! -z "$not_run" ]; then
	exit 0
fi

if [ ! -z "$printk" ]; then
	echo "$printk" >/proc/sys/kernel/printk
fi
if [ ! -z "$loglevel" ]; then
	export LOGLEVEL="$loglevel"
fi
if [ ! -z "$loglevel_cam" ]; then
	export CAM_LOGLEVEL="$loglevel_cam"
fi
if [ ! -z "$config_select" ]; then
	export CAM_CONFIG_SELECT="$config_select"
fi
if [ ! -x "$bin_path" ]; then
	chmod +x "$bin_path"
fi
"$bin_path" $run_param
exit $?
