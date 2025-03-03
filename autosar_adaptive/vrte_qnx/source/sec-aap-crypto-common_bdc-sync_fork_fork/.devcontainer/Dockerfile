# Download base image of sphinxneeds hosted in Bosch DTR
FROM densovrte.azurecr.io/vrte-build-images/sphinxneeds:2.2.0

# If you get proxy errors, make sure Docker is configured following the 
# instructions here: https://inside-docupedia.bosch.com/confluence/x/V5nDXQ

USER root

# To prevent interactive shells
ENV DEBIAN_FRONTEND=noninteractive

# Install basic utils needed inside devcontainer
RUN apt-get update
RUN apt-get install -qqy curl
RUN apt-get install -qqy git
RUN apt-get install -qqy bash
RUN apt-get install -qqy xz-utils
RUN apt-get install -qqy apt-transport-https

# Set the locale
RUN apt-get update --allow-releaseinfo-change && \
  apt-get install -qqy locales locales-all
ENV LC_ALL en_US.UTF-8
ENV LANG en_US.UTF-8
ENV LANGUAGE en_US.UTF-8

# Set timezone inside Docker container
ENV TZ=Europe/Berlin
RUN echo $TZ > /etc/timezone && \
  apt-get update && apt-get install -qqy tzdata && \
  rm /etc/localtime && \
  dpkg-reconfigure -f noninteractive tzdata

RUN apt -y install build-essential cmake

USER dockeruser