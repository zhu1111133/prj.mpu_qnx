#upload non recovery files
for file in $(find mcubin/ -type f -not -name "*_recovery*"); do
    relative_path=${file#mcubin/}
    curl -n -X PUT -T "$file" "https://artifactory-02.boschdevcloud.com/artifactory/mpc4-conan-temp-local/mcubin/test/20251208_1/$relative_path"
done

#upload recovery files
for file in $(find mcubin/ -type f -name "*_recovery*"); do
    relative_path=${file#mcubin/}
    curl -n -X PUT -T "$file" "https://artifactory-02.boschdevcloud.com/artifactory/mpc4-conan-temp-local/mcubin/test/recovery/$relative_path"
done