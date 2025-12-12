#upload mcu bin files
for file in $(find tools/mcu_bin_upload/mcubin/ -type f); do
    relative_path=${file#tools/mcu_bin_upload/mcubin/}
    curl -n -X PUT -T "$file" "https://artifactory-02.boschdevcloud.com/artifactory/mpc4-conan-development-local/mcubin/$relative_path"
done