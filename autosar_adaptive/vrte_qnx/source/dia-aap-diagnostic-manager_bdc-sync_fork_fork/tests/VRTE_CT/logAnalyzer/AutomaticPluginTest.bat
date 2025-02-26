# @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

call tini -useEnv:cdg.de python=latest
python testPlugins.py -i d:/temp --name1 rb_dm1.log --name2 rb_dm2.log -e rb_dm-err.log
