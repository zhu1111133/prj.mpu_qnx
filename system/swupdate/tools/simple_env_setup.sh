#!/bin/sh

# Install required Python packages

echo "################################"
echo "Install required Python packages"
echo "################################"

pip install -r ./python_packages.txt --trusted-host rb-artifactory.bosch.com

echo -n "\n"

# Install PlantUML support

echo "########################"
echo "Install PlantUML support"
echo "########################"

if [ -f /usr/share/plantuml/plantuml.jar ]; then
  echo "<plantuml.jar> already existing. File copy is skipped."
else
  if [ ! -d /usr/share/plantuml/ ]; then
    sudo mkdir -p /usr/share/plantuml/
  fi
  echo "<plantuml.jar> is not existing. File will be copied with sudo authentication."
  sudo cp -i -v -f ./plantuml/plantuml.jar /usr/share/plantuml/
fi

echo -n "\n"
