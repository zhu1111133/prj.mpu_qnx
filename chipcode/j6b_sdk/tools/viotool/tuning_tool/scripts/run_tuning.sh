# j5 tuning menu script.
# -- by lmg 20210521

# menu file format:
# ITEM_<NAME>="[<SEL_DESC>:][SEL1][,SEL2][,...][;...]"
# <NAME>_<SEL1>()
# {
#	do something when select NAME/SEL1
# }

# bin.
exec_bin=/app/utils/tuning_tool/bin/tuning_bin

# bin params evn:
# CPATH -- cam json path
# CJSON -- cam json
# CID   -- cam config index
# VPATH -- vpm json path
# VJSON -- vpm json
# VID   -- vpm pipeline id
# RTIME -- run timeout s
# WMODE -- work mode: feedback/sensor
# FFMT  -- fb raw format: raw8/raw12/raw16
# FLOOP -- fb loop count
# INPUT_PATH -- input path
# OUTPUT_PATH -- output path
# AEINFO-- ae feedback
# CONTEXT  -- context feedback
# DUMP_CNT -- dump count before scanf
# HBPLAYER -- en hbplayer
# YNR      -- dump pic after YNR
# DUAL_SENSOR -- dual sensor
exec_params_default()
{
	# case desc.
	IDESC=

	# json path.
	VPATH=/app/utils/tuning_tool/cfg/
	VJSON=
	VID=0
	CPATH=/app/utils/tuning_tool/cfg/
	CJSON=hb_j6dev.json
	CID=0
	# run mode.
	WMODE=1
	RTIME=

	# isp fb config.
	FFMT=
	FLOOP=3000000
	INPUT_PATH=./
	OUTPUT_PATH=./
	SET_AEINFO=
	GET_AEINFO=
	SET_CONTEXT=
	GET_CONTEXT=

	# dump config.
	DUMP_CNT=
	HBPLAYER=1
	YNR=
	YNR_DEBUG=
	DUAL_SENSOR=

	# codec config
	QUALITY_FACTOR=
	CODEC=
}

# bin params show.
exec_params_show()
{
	echo "~~ params:"
	for p in IDESC CPATH VPATH WMODE RTIME VJSON VID CJSON CID  FFMT FLOOP DUMP_CNT; do
		v=$(eval echo '$'${p})
		if [ ! -z "${v}" ]; then
			echo "${p}=${v}"
		fi
	done
}

# make sure json is rw.
# $1 - json file path.
p_mount_dir="/tmp/isp_json"
p_src_dir=
p_mount_flag=0
file_mount() {
	if [ -z "$1" ] || [ ! -e "$1" ] || [ "`expr \"$1\" : \"/\"`" -eq 0 ]; then
		echo File not exit!!!!!
		return 1
	fi

        if [ ${p_mount_flag} -eq 1 ]; then
                return 1
        fi

	dir=`dirname "$1"`
	#0 indicates has been mounted
	mountpoint -q "${dir}"
	if [ $? -eq 0 ]; then
		umount "${dir}"
	fi

	mountpoint -q "${dir}"
	if [ $? -eq 0 ]; then
		echo $dir mountpoint check failed
		return 0
	fi

	mount_dir=${p_mount_dir}${dir}
	mkdir -p ${mount_dir}
	cp -f ${dir}/* ${mount_dir}
	busybox mount ${mount_dir} ${dir}
	p_mount_flag=1
	echo ==========mount $mount_dir to $dir
	p_src_dir=$1
	return 0
}

file_umount() {
	 if [ -z "$1" ] || [ ! -e "$1" ] || [ "`expr \"$1\" : \"/\"`" -eq 0 ]; then
		return 1
	fi
	dir=`dirname $1`
	umount $dir
	rm -rf $p_mount_dir
	p_mount_flag=0
	echo ==========umount $dir rm $p_mount_dir
	return 0
}

cleanup() {
	trap '' INT
	file_umount ${p_src_dir} &
	wait $!
	exit 0
}

trap cleanup INT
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

	# eq=`cat $1 |grep "$2" |grep -w "$3"`
	# if [ ! -z "${eq}" ]; then
	# 	echo "-- $1: $2=$3"
	# 	return
	# fi
	echo "~~ $1: $2=$3"
	file_mount $1
	sed -i "s/\"$2\":\s*[0-9]*/\"$2\": $3/g" $1
	# if [ -z "$4" ]; then
	# 	if [ -z "$6" ]; then
	# 		sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": $3#g" -i $1
	# 	else
	# 		sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": \"$3\"#g" -i $1
	# 	fi
	# else
	# 	if [ -z "$6" ]; then
	# 		sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": $3#" -i $1
	# 	else
	# 		sed -e "$5s#\"$2\"[ ]*:.*[^,]#\"$2\": \"$3\"#" -i $1
	# 	fi
	# fi
}

exec_params=
# bin params get.
# $? - saved to exec_params
exec_params_get()
{
	# params for vcs_test:
	# " -m       work mode:0 sensor, 1 feedback\n"
	# " -v       vpm_config path\n"
	# " -c       cam_config path\n"
	# " -p		 pipe_id\n"
	# " -i		 camera_index\n"
	# " -r       run time for isp tool (second)\n"
	# " -l       loop count for feedback mode\n"
	# " -E       enable hobotplayer\n"
	# " -b       enable get aeinfo\n"
	# " -B       enable set aeinfo\n"
	# " -z       enable get context\n"
	# " -Z       enable set context\n"
	# " -n       raw/context file path\n"
	# " -y       get yuv after ynr\n"
	# " -F       raw-format 1:raw8 2:raw12 3:raw16\n"
	# " -d       dump count brfore scanf\n"
	# check null.
	null_err=
	for p in WMODE VJSON CJSON; do
		v=$(eval echo '$'${p})
		if [ -z "${v}" ]; then
			null_err="${null_err} ${p}"
		fi
	done
	if [ ! -z "${null_err}" ]; then
		echo "** null config:${null_err}"
		exit 1
	fi

	exec_params="-m ${WMODE}"

	# get params.
	if [ ! -f ${VPATH}/${VJSON} ]; then
		echo "## VJSON not exist: ${VPATH}/${VJSON}"
	fi
	exec_params="${exec_params} -v ${VPATH}/${VJSON} -p ${VID}"
	if [ ! -f ${CPATH}/${CJSON} ]; then
		echo "## CJSON not exist: ${CPATH}/${CJSON}"
	fi
	exec_params="${exec_params} -c ${CPATH}/${CJSON} -i ${CID}"


	if [ "${WMODE}" = "2" ] || [ "${WMODE}" = "3" ] || [ "${WMODE}" = "4" ]; then
		if [ -z "${FFMT}" ] || [ ${FFMT} -lt 1 ] || [ ${FFMT} -gt 4 ]; then
			echo "** FFMT not supported: ${FFMT}"
			exit 1
		fi
		exec_params="${exec_params} -F ${FFMT}"

		# Specify the dirpath for feedback	
		if [ -n "${INPUT_PATH}" ] && [ -d ${INPUT_PATH} ]; then
			exec_params="${exec_params} -D ${INPUT_PATH}"
		fi

		if [ -n "${OUTPUT_PATH}" ] && [ -d ${OUTPUT_PATH} ]; then
			exec_params="${exec_params} -o ${OUTPUT_PATH}"
		fi
		
		exec_params="${exec_params} -l ${FLOOP}"

		# modify isp output format
		if [ -n "${exec_fmt}" ]; then
			json_setval ${VPATH}/${VJSON} isp_dma_output_format ${exec_fmt}
		fi
	fi

	if [ ! -z "${DUMP_CNT}" ]; then
		exec_params="${exec_params} -d ${DUMP_CNT}"
	fi

	if [ ! -z "${GET_CONTEXT}" ]; then
		exec_params="${exec_params} -z 1"
	fi

	if [ ! -z "${SET_CONTEXT}" ]; then
		exec_params="${exec_params} -Z 1"
	fi

	if [ ! -z "${GET_AEINFO}" ]; then
		exec_params="${exec_params} -b 1"
	fi

	if [ ! -z "${SET_AEINFO}" ]; then
		exec_params="${exec_params} -B 1"
	fi

	if [ -z "${RTIME}" ]; then
		if [ ! -z "${runtime}" ]; then
			RTIME=${runtime}
		else
			RTIME=2147483647  # 0x7FFFFFFF
		fi
	fi
	exec_params="${exec_params} -r ${RTIME}"	
	if [ ! "0" -eq "${HBPLAYER}" ]; then
		exec_params="${exec_params} -E ${HBPLAYER}"
	fi

	if [ ! -z "${YNR}" ]; then
		exec_params="${exec_params} -y ${YNR}"
	fi

	if [ ! -z "${YNR_DEBUG}" ]; then
		exec_params="${exec_params} -Y ${YNR_DEBUG}"
	fi

	if [ ! -z "${DUAL_SENSOR}" ]; then
		exec_params="${exec_params} -M ${DUAL_SENSOR}"
	fi

	if [ ! -z "${QUALITY_FACTOR}" ]; then
		exec_params="${exec_params} -q ${QUALITY_FACTOR}"
	fi

	if [ ! -z "${CODEC}" ]; then
		exec_params="${exec_params} -e ${CODEC}"
	fi
}



ITEMS_EXEC=
ITEMS_CURRENT=
# set current item by name.
# $1 - item name.
# $? - from "ITEM_X=sel1:a,b;sel2:c,d", save to ITEMS_CURRENT
item_cur()
{
	ITEMS_CURRENT=$(eval echo '$'ITEM_$1)
}

# do select for one choice.
# $1 - select string list as "sel1:a,b"
# $2 - select by index
# $? - selected index(0-no select/255-back)
#      save to: SEL_IDX SEL_DESC SEL_KEY
item_select_one()
{
	#ssels=`echo $1 |awk -F ':' '{print $2}'`
	ssels=$(echo "$1" | cut -d':' -f2-)
	if [ -z "${ssels}" ]; then
		sdesc=
		ssels=$1
	else
		#sdesc=`echo $1 |awk -F ':' '{print $1}'`
		sdesc=$(echo "$1" | cut -d':' -f1)
	fi
	#echo "one $1 + $2 --> sdesc=${sdesc} + ssels=${ssels}"

	slist=`echo ${ssels} |sed -e 's/,[,]*/,/g' -e 's/^,//' -e 's/,$//'`
	#slist=${ssels}
	# no select list.
	if [ -z "${slist}" ]; then
		SEL_IDX=0
		SEL_DESC=
		SEL_KEY=
		return ${SEL_IDX}
	fi
	# only one, not need select.
	comma_count=$(echo "$slist" | tr -cd ',' | wc -c)
	sidx_max=$((comma_count + 1))
	if [ "${sidx_max}" -eq "1" ]; then
		SEL_IDX=1
		SEL_DESC=${sdesc}
		SEL_KEY=${slist}
		return ${SEL_IDX}
	fi
	# some thing to select.
	sidx_def=
	if ! echo "$slist" | grep -q ',@'; then
		# no @, default as 1.
		sidx_def=1
	fi
	# selected by $2?
	sidx_seled=
	if [ ! -z "$2" ]; then
		if [ "$2" -ge "1" ] && [ "$2" -le "${sidx_max}" ]; then
			sidx_seled=$2
		else
			echo "## invalid selected index $2"
		fi
	fi
	# do select.
	sidx_ret=
	while [ -z "${sidx_ret}" ]; do
		if [ -z "${sidx_seled}" ]; then
			if [ ! -z "${sdesc}" ]; then
				echo ">> please select ${sdesc} by 1-${sidx_max}:"
			else
				echo ">> please select 1-${sidx_max}:"
			fi
		fi
		sidx=1
		for i in $(echo "$slist" | tr ',' ' '); do
			if [ "$(echo "$i" | cut -c1)" = "@" ]; then
				if [ -z "${sidx_def}" ]; then
					sidx_def=${sidx}
				fi
				sx=$(echo "$i" | cut -c2-)
			else
				sx=$i
			fi
			 if [ "$(echo "$sx" | sed 's/.*\(.\)$/\1/')" = "$" ]; then
				sxd=$(echo "$sx" | sed 's/.$//')
			else
				sxd=${sx}
			fi
			if [ -z "${sidx_seled}" ]; then
				# list the menu.
				if [ "${sidx_def}" = "${sidx}" ]; then
					echo " @ ${sidx} - ${sxd}"
				else
					echo "   ${sidx} - ${sxd}"
				fi
			else
				# select direct by $2.
				if [ ${sidx} -eq ${sidx_seled} ];then
					SEL_IDX=${sidx}
					SEL_DESC=${sdesc}
					SEL_KEY=${sx}
					return ${SEL_IDX}
				fi
			fi
			sidx=$((${sidx} + 1))
		done
		# input select index.
		echo -n "-> "
		read sidx_in
		if [ -z "${sidx_in}" ]; then
			# use default if ENTER.
			sidx_ret=${sidx_def}
		elif expr "$sidx_in" : '[0-9]*$' > /dev/null && [ -n "$sidx_in" ]; then
			# input 0-9 num.
			if [ ${sidx_in} -le 0 ] || [ ${sidx_in} -ge ${sidx} ]; then
				echo "## invalid index ${sidx_in}, shoule be 1-$((${sidx} - 1)):"
			else
				sidx_ret=${sidx_in}
			fi
		elif [ "$(echo "$sidx_in" | cut -c1)" = "b" ]; then
			# b for back.
			SEL_IDX=255
			SEL_DESC=${sdesc}
			SEL_KEY=
			return ${SEL_IDX}
		elif [ "$(echo "$sidx_in" | cut -c1)" = "q" ]; then
			# q for quit.
			exit 1
		else
			# other as invalid.
			echo "## invalid input ${sidx_in}, shoule be 1-$((${sidx} - 1)):"
		fi
	done
	# get selected string.
	sidx=1
	for i in $(echo "$slist" | sed 's/,/ /g'); do
		if [ ${sidx_ret} -eq ${sidx} ]; then
			if [ "$(echo "$i" | cut -c1)" = "@" ]; then
				sstr=$(echo "$i" | cut -c2-)
			else
				sstr="${i}"
			fi
			break
		fi
		sidx=$((${sidx} + 1))
	done

	#echo "selected: ${sidx_ret} - ${sstr}"
	SEL_IDX=${sidx_ret}
	SEL_DESC=${sdesc}
	SEL_KEY=${sstr}
	return ${SEL_IDX}
}

ITEMS_IDX=
ITEMS_KEY=
# do select for one item.
# $1 - as "desp:a,b;..."
# $2 - as "1,2,3"
# $? - 255-back, >0-depth of select
item_select_do()
{
	#sdeps=`echo $1 |sed -e 's/;[;]*/;/g' -e 's/^;//' -e 's/;$//'`
	sdeps=$1
	dep_max=`echo ${sdeps} | tr -cd ';' | wc -c`
	dep_max=`expr ${dep_max} + 1`

	dep_idx=1
	idx_p=
	key_p=
	while [ ${dep_idx} -le ${dep_max} ]; do
		this_sel=`echo ${sdeps} |awk -F ';' '{print $i}' i=${dep_idx}`
		this_idx=`echo $2 |awk -F ',' '{print $i}' i=${dep_idx}`
		item_select_one "${this_sel}" "${this_idx}"
		ret=$?
		if [ $ret -eq 255 ]; then
			# back.
			idx_p=`echo "${idx_p}" | sed 's/,[^,]*$//'`
			key_p=`echo "${key_p}" | sed 's/,[^,]*$//'`
			dep_idx=$((${dep_idx} - 1))
			if [ ${dep_idx} -lt 1 ]; then
				return 255
			fi
			continue
		fi
		last_char=$(expr "$SEL_KEY" : '.*\(.\)$')
		if [ "$last_char" = "$" ] && [ -n "$SEL_KEY" ]; then
			# xx$ as the last dep item.
			SEL_KEY=`expr "$SEL_KEY" : "\(.*\)\$"`
			dep_max=${dep_idx}
		fi
		if [ ! -z "${SEL_DESC}" ]; then
			echo "<< ${SEL_DESC}: ${SEL_IDX} - ${SEL_KEY}"
		else
			echo "<< selected: ${SEL_IDX} - ${SEL_KEY}"
		fi
		idx_p="${idx_p},${SEL_IDX}"
		key_p="${key_p},${SEL_KEY}"
		dep_idx=$((${dep_idx} + 1))
	done
	ITEMS_IDX="${ITEMS_IDX}${idx_p}"
	ITEMS_KEY="${ITEMS_KEY}${key_p}"
	return ${dep_idx}
}

# do item select.
# $1 - item list as "A,B,C"
# $2 - item selected index as "1,2,3"
# $? - 255-back, 0-done, save to ITEMS_IDX ITEMS_KEY
item_select()
{
	ITEMS_IDX=
	ITEMS_KEY=

	sel_items="item:$1"
	sel_name=`echo "$2" | sed 's/,.*//'`
	sel_oth=`echo "$2" | sed 's/[^,]*,\(.*\)/\1/'`
	echo "$2" | grep -q ',' || sel_oth=
	while [ -z "${ITEMS_KEY}" ]; do
		item_select_one "${sel_items}" "${sel_name}"
		ret=$?
		if [ ${ret} -eq 0 ] || [ ${ret} -eq 255 ]; then
			return ${ret}
		fi
		echo "<< ${SEL_DESC}: ${SEL_IDX} - ${SEL_KEY}"
		ITEMS_IDX=${SEL_IDX}
		ITEMS_KEY=${SEL_KEY}
		item_cur "${SEL_KEY}"
		item_select_do "${ITEMS_CURRENT}" "${sel_oth}"
		if [ $? -eq 255 ]; then
			ITEMS_IDX=
			ITEMS_KEY=
		fi
	done

	#echo "ITEMS_IDX=${ITEMS_IDX}"
	#echo "ITEMS_KEY=${ITEMS_KEY}"
	return 0
}

# item show one.
# $1 - item mode as "name:sel1,@sel2,..."
# $2 - selected?
# $3 - this_sel?
item_show_one()
{
	if [ -z "$1" ]; then
		return
	fi
	# item keys.
	ssels=$(echo "$1" | awk -F ':' '{print $2}')
	if [ -z "${ssels}" ]; then
		ssels=$1
	else
		sdesc=`echo $1 |awk -F ':' '{print $1}'`
		# item key desc.
		echo "     + ${sdesc}"
	fi
	# item key selects.
	idy=1
	for y in $(echo "$ssels" | tr ',' ' '); do
		if [ ! -z "$2" ] && [ ! -z "$3" ] && [ "$3" = "${idy}" ]; then
			spre1="----->"
		else
			spre1="      "
		fi
		if [ "$(echo "$y" | cut -c1)" = "@" ]; then
			spre2="@"
			sy=`expr "$y" : "@\(.*\)"`
		else
			spre2=" "
			sy=${y}
		fi
		if [ "$(echo "$y" | cut -c1)" = "$" ]; then
			sy=`expr "$sy" : "\(.*\)\$"`
		fi
		echo "${spre1}${spre2} ${idy} - ${sy}"
		idy=$((${idy} + 1))
	done

}

# item show.
# $1 - item list as "A,B,C"
# $2 - item selected index as "1,2,3"
# $3 - show depth max
# $? - 255-back, 0-done, save to ITEMS_IDX ITEMS_KEY
item_show()
{
	idx=1
	selected=
	echo "ITEMS:"
	for i in $(echo "$1" | sed 's/,/ /g'); do
		dep_idx=1
		# item name.
		this_sel=`echo $2 |awk -F ',' '{print $i}' i=${dep_idx}`
		if [ ! -z "${this_sel}" ] && [ "${this_sel}" = "${idx}" ]; then
			spre1=">"
			selected=y
		else
			spre1=" "
			selected=
		fi
		echo "${spre1}  ${idx} - ${i}"
		idx=$((${idx} + 1))
		if [ ! -z "$3" ] && [ ${dep_idx} -ge $3 ]; then
			continue
		fi
		dep_idx=$((${dep_idx} + 1))
		item_cur "${i}"
		echo ${ITEMS_CURRENT} | tr ';' '\n' | while read x; do
			this_sel=`echo $2 |awk -F ',' '{print $i}' i=${dep_idx}`
			item_show_one "$x" "${selected}" "${this_sel}"
			# return for depth.
			if [ ! -z "$3" ] && [ ${dep_idx} -ge $3 ]; then
				break
			fi
			dep_idx=$((${dep_idx} + 1))
		done
	done
}

# item run.
# $1 - item keys from ITEMS_KEY
# $? - 255-exit, 0-done
item_run()
{
	kfun=
	kcnt=0
	knext=1
	for k in $(echo "$1" | sed 's/,/ /g'); do
		if [ -z "${kfun}" ]; then
			kfun="${k}"
		else
			kfun="${kfun}_${k}"
		fi
		kis=$(type ${kfun} 2>/dev/null |grep "function")
		knext=$((${knext} + 1))
		if [ ! -z "${kis}" ]; then
			echo " + ${kfun}()"
			# $@ - current and followed items.
			f=`echo $1 |awk -v n=${knext} -F ',' '{for (i=n;i<=NF;i++) print $i}'`
			#echo ${kfun} ${k} ${f}
			${kfun} ${k} ${f}
			kcnt=$((${kcnt} + 1))
		else
			echo " - ${kfun}()"
		fi
	done
	if [ ${kcnt} -eq 0 ]; then
		echo "** no valid config func"
		return 255
	fi
}

# params default.
exec_params_default
# script params.
menu_file=./tuning_menu.sh
if [ ! -e ${menu_file} ]; then
	menu_file=/app/utils/tuning_tool/scripts/tuning_menu.sh
fi
run_sel=
run_items=
loglevel=
printk=
show_it=
runtime=
notrun=
exec_fmt=

# args.
for arg in "$@"; do
		case "${arg}" in
				"-h")
						cat <<'EOF'
`basename $0` [.sh] [#] [r#] [g#] [G#] [D#] [E] [a] [x#] [n] [-h] [b#] [B#] [z#] [Z#] [m#] [input=#] [output=#] [Y#] [q#] [e#]
  .sh	  -- case menu files, default as ${menu_file}
  #		-- menu select index list
  r#	   -- runtime seconds
  g#	   -- userspace loglevel
  G#	   -- kernel loglevel
  D#	   -- isp dump(-M 8 -D 1): cnt default ${dump_cnt}
  a		-- run with yuv+raw16(A for yuv+raw12, a# for oth fmt) for hbplayer
  E		-- enable hbplayer
  x#	   -- show all support items as depth
  n		-- not run, only show info
  -h	   -- show this help tips
  b#	   -- get ae info
  B#	   -- set ae info
  z#	   -- get context
  Z#	   -- set context
  input=#  -- input path
  output=# -- output path
  m#	   -- mode 1 sensor 2 fb 3 multi_fb(jpeg)
  Y#	   -- ynr debug
  q#	   -- codec_quality_factor, default 50
  e#	   -- enable codec, default 0
EOF
						exit 0
						;;
				*.sh) menu_file="${menu_file} ${arg}" ;;
				[0-9]*) if [ -z "${run_sel}" ]; then run_sel="${arg}"; else run_sel="${run_sel},${arg}"; fi ;;
				r[0-9]*) runtime="${arg#r}" ;;
				g[0-9]*) loglevel="${arg#g}" ;;
				G[0-9]*) printk="${arg#G}" ;;
				d[0-9]*) DUMP_CNT="${arg#d}"; echo $DUMP_CNT ;;
				x[0-9]*) show_it="${arg#x}" ;;
				x) show_it=255 ;;
				a[0-9]*) exec_fmt="${arg#a}" ;;
				z[0-9]*) GET_CONTEXT="${arg#z}" ;;
				Z[0-9]*) SET_CONTEXT="${arg#Z}" ;;
				b[0-9]*) GET_AEINFO="${arg#b}" ;;
				B[0-9]*) SET_AEINFO="${arg#B}" ;;
				l[0-9]*) FLOOP="${arg#l}" ;;
				E[0-9]*) HBPLAYER="${arg#E}" ;;
				e[0-9]*) CODEC="${arg#e}" ;;
				y[0-9]*) YNR="${arg#y}" ;;
				Y[0-9]*) YNR_DEBUG="${arg#Y}" ;;
				input=*) INPUT_PATH="${arg#input=}" ;;
				output=*) OUTPUT_PATH="${arg#output=}" ;;
				m[0-9]*) WMODE="${arg#m}" ;;
				q[0-9]*) QUALITY_FACTOR="${arg#q}" ;;
				n) notrun=y ;;
				*) echo "${arg} not support"; exit 1 ;;
		esac
done
# source menu files.
for f in ${menu_file}; do
	if [ -e ${f} ]; then
		. ${f}
	else
		echo "** ${f} not exist and ignore"
	fi
done
run_items=`set |grep "^ITEM_.*=" |awk -F '=' '{print $1}' |sed -e 's/^ITEM_//' |tr '\n' ','`
# items valid?
if [ -z "${run_items}" ]; then
	echo "** no valid item case"
	exit 1
fi

# x/X for show.
if [ ! -z "${show_it}" ]; then
	item_show "${run_items}" "${run_sel}" "${show_it}"
	exit 0
fi

# item select do.
item_select "${run_items}" "${run_sel}"
ret=$?
if [ ${ret} -eq 255 ]; then
	exit ${ret}
fi


# item run.
echo "== `echo ${ITEMS_IDX} |sed 's/,/ /g'`: `echo ${ITEMS_KEY}|sed 's/,/_/g'`"
item_run "${ITEMS_KEY}"
ret=$?
if [ ${ret} -eq 255 ]; then
	exit ${ret}
fi

# item desc.
if [ -z "${IDESC}" ]; then
	IDESC="`echo ${ITEMS_KEY}|sed 's/,/_/g'`"
fi

# exec bin check.
if [ -z "${ITEMS_EXEC}" ]; then
	if [ ! -f ${exec_bin} ]; then
		if [ ! -z "${notrun}" ]; then
			exec_params_show
		else
			echo "** ${exec_bin} not exist"
			exit 1
		fi
	else
		exec_params=
	fi
fi

# show without run.
if [ ! -z "${notrun}" ]; then
	echo "[[ ${IDESC} ]]"
	if [ -z "${ITEMS_EXEC}" ]; then
		exec_params_get
		echo "${exec_bin} ${exec_params}"
	else
		echo "${ITEMS_EXEC}"
	fi
	if [ ! -z "${loglevel}" ]; then
		echo ">> LOGLEVEL=${loglevel}"
	elif [ ! -z "${LOGLEVEL}" ]; then
		echo ">> LOGLEVEL=${LOGLEVEL}"
	fi
	if [ ! -z "${printk}" ]; then
		echo ">> printk=${printk}"
	fi
	exit 0
fi

# loglevel.
#export LD_LIBRARY_PATH="${LD_LIBRARY_PATH}:`pwd`"
if [ ! -z "${loglevel}" ]; then
	export LOGLEVEL=${loglevel}
fi
if [ ! -z "${printk}" ]; then
	echo ${printk} >/proc/sys/kernel/printk
fi

# tunning run.
echo "[[ ${IDESC} ]]"
if [ -z "${ITEMS_EXEC}" ]; then
	if [ ! -x ${exec_bin} ]; then
		chmod +x ${exec_bin}
	fi
	exec_params_get
	echo "${exec_bin} ${exec_params}"
	${exec_bin} ${exec_params}
	ret=$?
else
	echo "${ITEMS_EXEC}"
	${ITEMS_EXEC}
	ret=$?
fi
file_umount ${p_src_dir}
exit ${ret}

