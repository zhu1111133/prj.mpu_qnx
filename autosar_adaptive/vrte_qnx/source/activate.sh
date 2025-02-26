#!/usr/bin/env sh

while read -r line; do
    LINE="$(eval echo $line)";
    export "$LINE";
done < "/__w/2/s/environment.sh.env"

export CONAN_OLD_PS1="$PS1"
export PS1="(conanenv) $PS1"