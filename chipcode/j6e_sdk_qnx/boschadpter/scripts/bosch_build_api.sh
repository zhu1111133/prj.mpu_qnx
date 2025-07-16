

function vrte_build_module
{
    tmp_out_dir=$1
    tmp_build_options="-experimental"
    set -e -o pipefail
    building=false
    session_index=0

    while true 
    do 
        exec 9<> $LOCKFILE
        ( flock 9 ) &>/dev/null
        session_index=`cat $LOCKFILE`
        echo "start session_index=$session_index"
        if [ $session_index -lt $SESSION_NUM ]; then
            building=true
            echo $(( session_index+1 )) > $LOCKFILE
        else
            building=false
        fi
        ( flock -u 9 ) &>/dev/null

        if [ $building == true ]; then
            vrteb.sh install -o $tmp_out_dir -s $(pwd) $tmp_build_options -a $VRTEB_ARCH --cb || ret=1
            ( flock 9 ) &>/dev/null
            session_index=`cat $LOCKFILE`
            echo $(( session_index-1 )) > $LOCKFILE
            echo "end session_index=$(( session_index-1 ))"
            ( flock -u 9 ) &>/dev/null
            break
        fi
        sleep 5
    done

    return $ret
}
