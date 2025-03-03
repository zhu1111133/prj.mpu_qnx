*** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** 

Install ara-dev locally:
https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Infrastructure/ara-dev/latest/doc/userguide/installation.html

Install pytatoo locally >= 3.3.0:
https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/pytatoo/develop-vrte/doc/user/installation.html


*** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** 
For Binaries
*** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** 

# Step 1 - Install system variants
ara-dev variants install --version [^2.0.0]@vrte-ci/stable


# Step 2
  ## Option 1 - Setup the Binary tests without lockfile
   # For Linux
   ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_linux_qemu_x86 -d VRTEonLinux

   # For QNX
   ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_qnx_qemu_x86 -d VRTEonQNX

  ## Option 2 - Setup the Binary tests with lockfile
   # For Linux
   ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_linux_qemu_x86 -d VRTEonLinux -l conan.lock

   # For QNX
   ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_qnx_qemu_x86 -d VRTEonQNX -l conan.lock


# Step 3 
  ## Option 1 - Does all: install + compile the exm-daemon + Binary test + create the QEMU
    ara-dev build -t binary --install

  ## Option 2 - Retrieve dependencies
   *** Retrieve packages ***
    ara-dev install-deps --dependency-type binarytest

   *** compile the Binary test only ***
    ara-dev build-test-binaries --test-type binary

   *** create the QEMU ***
    ara-dev build-test-environment --test-type binary

# Step 4 - Run the Binary test
ara-dev run-tests --test-type binary

*** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** Binary *** 