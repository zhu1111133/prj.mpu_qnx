#!/bin/bash

for user_dir in /home/*; do
    if [ -d "$user_dir" ]; then
        username=$(basename "$user_dir")
        user_group=$(id -gn "$username")
        chmod -R 644 "$user_dir"
        chmod 700 "$user_dir"
        chown -R "$username:$user_group" "$user_dir"
    fi
done