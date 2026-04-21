#!/bin/hbsh

case "$1" in
    pre)
        suspend-action.sh
        ;;
    post)
        resume-action.sh
        ;;
    *)
        echo "Usage: $0 {pre|post}"
        exit 1
        ;;
esac

exit 0
