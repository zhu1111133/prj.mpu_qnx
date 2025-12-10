#upload mcu bin files
for file in $(find mcubin/ -type f); do
    relative_path=${file#mcubin/}
    curl -n -X PUT -T "$file" "https://artifactory-02.boschdevcloud.com/artifactory/mpc4-conan-temp-local/mcubin/$relative_path"
done