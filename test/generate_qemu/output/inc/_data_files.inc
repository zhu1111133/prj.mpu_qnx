#if defined(__WIFIDEVICE__)
@[uid=0 gid=0 perms=640] var/etc/settings/wpa_supplicant.conf=output/build/wpa_supplicant.conf
#endif
@# local/snippets/data_files.custom
@# Placeholder for local list of files to add to data partition
@[gid=__SSHD_ID__ uid=__SSHD_ID__ perms=400] var/ssh/ssh_host_rsa_key=local/misc_files/ssh_host_rsa_key
@[gid=__SSHD_ID__ uid=__SSHD_ID__ perms=400] var/ssh/ssh_host_ed25519_key=local/misc_files/ssh_host_ed25519_key
@__DEFAULT_PERMISSIONS__
