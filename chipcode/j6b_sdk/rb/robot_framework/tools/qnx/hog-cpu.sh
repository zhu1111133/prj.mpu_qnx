#!/bin/sh

# Stress 4 CPU cores
for i in {1..4}; do
  while true; do
    echo "Stressing CPU core $i..." > /dev/null
  done &
done
# Wait for all background processes to finish (which they won't, unless manually killed)
wait
