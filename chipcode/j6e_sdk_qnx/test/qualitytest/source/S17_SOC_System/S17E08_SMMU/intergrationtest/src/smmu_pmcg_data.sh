#!/bin/bash

sys="cam"
ip="tcu"
event="tlb_miss"
cmd=""
pmcg_addr="28c02"
sid_filter="-1"

show_help() {
    echo "Usage: $(basename "$0") [-h] [-s sysname] [-p tcu/tbu] [-e event] [-c cmd] [-i sid]"
    echo "  -h           Display this help message"
    echo "  -s           The smmu sys name, default: cam"
    echo "  -p           TCU/TBU, default: tcu"
    echo "  -e           Event, default: tlb_miss"
    echo "  -c           Cmd, use quotation marks to select, default: null"
    echo "  -i           Sid, Enable sid fitler and input the sid(0x), default: disable"
}

while getopts ":hs:p:e:c:i:" opt; do
    case ${opt} in
        h )
            show_help
            exit 0
            ;;
        s )
            sys="${OPTARG}"
            ;;
        p )
            ip="${OPTARG}"
            ;;
        e )
            event="${OPTARG}"
            ;;
        c )
            cmd="${OPTARG}"
            ;;
        i )
            sid_filter="${OPTARG}"
            ;;
        \? )
            echo "Invalid option: $OPTARG"
            show_help
            exit 1
            ;;
        : )
            echo "Invalid option: $OPTARG requires an argument"
            show_help
            exit 1
            ;;
    esac
done
shift $((OPTIND -1))

if [[ $sys == "cam" ]]; then
    if [[ $ip == "tcu" ]]; then
        pmcg_addr="38c02"
    elif [[ $ip == "tbu0" ]]; then
        pmcg_addr="38c42"
    else
        echo "invalid tbu/tcu parameter"
	    exit 255
    fi
elif [[ $sys == "bpu" ]]; then
    if [[ $ip == "tcu" ]]; then
        pmcg_addr="28c02"
    elif [[ $ip == "tbu0" ]]; then
        pmcg_addr="28c42"
    elif [[ $ip == "tbu1" ]]; then
        pmcg_addr="28c62"
    elif [[ $ip == "tbu2" ]]; then
        pmcg_addr="28c82"
    else
        echo "invalid tbu/tcu parameter"
	    exit 255
    fi
elif [[ $sys == "hsi" ]]; then
    if [[ $ip == "tcu" ]]; then
        pmcg_addr="33902"
    elif [[ $ip == "tbu0" ]]; then
        pmcg_addr="33942"
    elif [[ $ip == "tbu1" ]]; then
        pmcg_addr="33962"
    else
        echo "invalid tbu/tcu parameter"
	    exit 255
    fi
elif [[ $sys == "media_bot" ]]; then
    if [[ $ip == "tcu" ]]; then
        pmcg_addr="2a002"
    elif [[ $ip == "tbu0" ]]; then
        pmcg_addr="2a042"
    else
        echo "invalid tbu/tcu parameter"
	    exit 255
    fi
else
    echo "invalid sys paramters"
	exit 255
fi

if [[ $sid_filter == "-1" ]]; then
    echo "perf stat -e smmuv3_pmcg_$pmcg_addr/$event/ $cmd"
    perf stat -e smmuv3_pmcg_$pmcg_addr/$event/ $cmd
else
    echo "enable sid filter"
    echo "perf stat -e smmuv3_pmcg_$pmcg_addr/$event,filter_enable=1,filter_span=0,filter_stream_id=$sid_filter/ $cmd"
    perf stat -e smmuv3_pmcg_$pmcg_addr/$event,filter_enable=1,filter_span=0,filter_stream_id=$sid_filter/ $cmd
fi
