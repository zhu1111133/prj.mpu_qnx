*** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit 

Install ara-dev locally:
https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Infrastructure/ara-dev/latest/doc/userguide/installation.html

Install pytatoo locally >= 3.3.0:
https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/pytatoo/develop-vrte/doc/user/installation.html


*** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit 
For UTs
*** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit 

# Step 1 - Install system variants
ara-dev variants install --version [^2.0.0]@vrte-ci/stable


# Step 2 
 ## Option 1 - Setup the Unit tests without lockfile
  # For Linux
  ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_linux_qemu_x86 -d VRTEonLinux

  # For QNX
  ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_qnx_qemu_x86 -d VRTEonQNX


 ## Option 2 - Setup the Unit tests with lockfile
  # For Linux
  ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_linux_qemu_x86 -d VRTEonLinux -l conan.lock

  # For QNX
  ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_qnx_qemu_x86 -d VRTEonQNX -l conan.lock


# Step 3 
  ## Option 1 - Does all: install + compile the exm-daemon + unit test + create the QEMU
    ara-dev build -t unit --install

  ## Option 2 - Retrieve dependencies
   *** Retrieve packages ***
    ara-dev install-deps --dependency-type unittest

   *** compile the unit test only ***
    ara-dev build-test-binaries --test-type unit

   *** create the QEMU ***
    ara-dev build-test-environment --test-type unit

# Step 4 - Run the unit test
ara-dev run-tests --test-type unit

*** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit *** Unit 