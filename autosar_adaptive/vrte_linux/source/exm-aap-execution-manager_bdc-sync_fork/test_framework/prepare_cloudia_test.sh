#!/bin/bash

#Hack to suppress ssh asking for accepting key
sed -i -e '/StrictHostKeyChecking/ s/#   StrictHostKeyChecking ask/StrictHostKeyChecking no/' /etc/ssh/ssh_config
