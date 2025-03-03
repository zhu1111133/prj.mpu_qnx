# Install cmake 3.24 - latest 2022-08-19
wget -e http_proxy=${http_proxy} https://github.com/Kitware/CMake/releases/download/v3.24.1/cmake-3.24.1-linux-x86_64.sh -q -O /tmp/cmake-install.sh
sudo chmod a+x /tmp/cmake-install.sh
mkdir /tmp/cmake
sudo /tmp/cmake-install.sh --skip-license --prefix=/tmp/cmake
sudo cp -r /tmp/cmake/bin/* /usr/bin/
sudo cp -r /tmp/cmake/share/* /usr/share/
cmake --version

# Install python tools for conan build and the vrte test framework
pip3 install --proxy ${http_proxy} --upgrade pip
# dependency conflict with pytatoo, pytatoo wins :)
sudo pip3 uninstall -y azure-cli
pip3 install --proxy ${http_proxy} --disable-pip-version-check --no-cache-dir pre-commit conan jsoncomment paramiko pexpect
pip3 install --proxy ${http_proxy} pytatoo

export PATH=/usr/bin/cmake/bin:/home/rgs5fe/.local/bin:${PATH}
