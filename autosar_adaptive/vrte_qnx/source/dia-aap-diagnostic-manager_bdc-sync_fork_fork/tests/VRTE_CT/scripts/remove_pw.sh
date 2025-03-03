#!/bin/sh
mkdir -p /etc
cd /etc
cp passwd passwd
cp shadow shadow
passwd << END



END
