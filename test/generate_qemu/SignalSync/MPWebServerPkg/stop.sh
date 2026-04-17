#!/bin/bash

echo "Stopping services..."

kill $(cat backend.pid)
#kill $(cat cpp_app/cpp.pid)

echo "STOPPED BACKEND."