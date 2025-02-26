*** Component *** Component *** Component *** Component *** Component *** Component *** Component *** Component *** Component

Install ara-dev locally:
https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Infrastructure/ara-dev/latest/doc/userguide/installation.html

Install pytatoo locally >= 3.3.0:
https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/pytatoo/develop-vrte/doc/user/installation.html


*** Component *** Component *** Component *** Component *** Component *** Component *** Component *** Component *** Component 
For CTs
*** Component *** Component *** Component *** Component *** Component *** Component *** Component *** Component *** Component 

# Step 1 - Install system variants
ara-dev variants install --version [^2.0.0]@vrte-ci/stable


# Step 2
 ## Option 1 - Setup the component tests without lockfile
  # For Linux
   ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_linux_qemu_x86 -d VRTEonLinux

  # For QNX
   ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_qnx_qemu_x86 -d VRTEonQNX


 ## Option 2 - Setup the component tests with lockfile
  # For Linux
   ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_linux_qemu_x86 -d VRTEonLinux -l conan.lock

  # For QNX
   ara-dev setup -b ./ara-dev-config.yml -p exm-daemon -v prp_class1_qnx_qemu_x86 -d VRTEonQNX -l conan.lock


# Step 3 
  ## Option 1 - Does all: install + compile the exm-daemon + component test + create the QEMU
    ara-dev build -t component --install

  ## Option 2 - Retrieve dependencies
   *** Retrieve packages ***
    ara-dev install-deps --dependency-type componenttest

   *** compile the component test only ***
    ara-dev build-test-binaries --test-type component

   *** create the QEMU ***
    ara-dev build-test-environment --test-type component

# Step 4 - Run the component test
ara-dev run-tests --test-type component

*** Component *** Component *** Component *** Component *** Component *** Component *** Component *** Component *** Component