# Download base image of sphinxneeds hosted in Bosch DTR
# TODO: resolve the registry for colleagues from Denso and PiNTeam
FROM cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:1.3.0

# If you get proxy errors, make sure Docker is configured following the 
# instructions here: https://inside-docupedia.bosch.com/confluence/x/V5nDXQ

USER root

# To prevent interactive shells
ENV DEBIAN_FRONTEND=noninteractive

# Get latest packages from server
RUN \
  apt-get --allow-releaseinfo-change update && \
  apt --fix-broken install -y && \

# Install basic utils needed inside devcontainer
RUN \
  apt-get install -qqy curl wget zip && \
  apt-get install -qqy git && \
  apt-get install -qqy bash && \
  apt-get install -qqy xz-utils && \
  apt-get install -qqy apt-transport-https

# Set the locale
RUN apt-get install -qqy locales locales-all
ENV LC_ALL en_US.UTF-8
ENV LANG en_US.UTF-8
ENV LANGUAGE en_US.UTF-8

# Set timezone inside Docker container
ENV TZ=Europe/Berlin
RUN echo $TZ > /etc/timezone && \
  apt-get install -qqy tzdata && \
  rm /etc/localtime && \
  dpkg-reconfigure -f noninteractive tzdata

# Install buildessentials and cmake
RUN apt -y install build-essential cmake

USER dockeruser