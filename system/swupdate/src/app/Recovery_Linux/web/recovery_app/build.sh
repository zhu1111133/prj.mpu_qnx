#!/bin/bash -e
npm install
npm run build
rm -rf ../../Executable/etc/www
mv dist ../../Executable/etc/www