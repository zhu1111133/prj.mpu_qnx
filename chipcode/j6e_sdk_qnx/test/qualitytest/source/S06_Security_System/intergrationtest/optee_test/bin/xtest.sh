#!/bin/bash
set -x

function cp_resource
{
	cp /app/testcase/S06_Security_System/lib/* /usr/lib/aarch64-linux-gnu/
	cp /app/testcase/S06_Security_System/ta/* /lib/optee_armtz/
}


cp_resource
xtest $1 $2
