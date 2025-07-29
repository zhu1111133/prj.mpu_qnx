# Download base image of Ubuntu
FROM python:3

# If you get proxy errors, make sure Docker is configured following the 
# instructions here: https://inside-docupedia.bosch.com/confluence/x/V5nDXQ

ARG USERNAME=dockeruser
ARG USER_ID=1000
ARG GROUP_ID=$USER_ID

# To prevent interactive shells
ENV DEBIAN_FRONTEND=noninteractive

# Install apt & root utils needed inside devcontainer
RUN \
  sed -i 's/# \(.*multiverse$\)/\1/g' /etc/apt/sources.list && \
  apt-get update && \
  apt-get -y install --no-install-recommends apt-utils 2>&1 && \
  apt-get install -y software-properties-common && \
  apt-get install -qqy sudo

# Create dockeruser  
RUN groupadd -g ${GROUP_ID} ${USERNAME} &&\
    useradd -l -u ${USER_ID} -g ${USERNAME} ${USERNAME} &&\
    install -d -m 0755 -o ${USERNAME} -g ${USERNAME} /home/${USERNAME} &&\
    echo $USERNAME ALL=\(root\) NOPASSWD:ALL > /etc/sudoers.d/$USERNAME &&\
    chmod 0440 /etc/sudoers.d/$USERNAME &&\
    chown -R dockeruser /home/dockeruser

# Upgrade as needed
RUN apt-get update && apt-get upgrade -y

# Install PIP
RUN apt-get -y install python3-pip

# Latex/PDF support for Sphinx-docs
RUN apt-get -y install \
  latexmk \
  texlive-fonts-recommended \
  texlive-lang-english \
  texlive-lang-french \
  texlive-lang-german \
  texlive-latex-extra \
  texlive-latex-recommended

# Install some basic tooling
RUN apt-get -y install \
  inotify-tools \
  wget

# Install PlantUML dependencies
RUN apt-get -y install \
  default-jre \
  graphviz

# Install PlantUML
RUN wget -c https://netcologne.dl.sourceforge.net/project/plantuml/plantuml.jar -O /tmp/plantuml.jar && \
    mkdir -p /usr/share/plantuml && \
    mv /tmp/plantuml.jar /usr/share/plantuml/plantuml.jar

# Install Doxygen
RUN apt-get -y install \
  doxygen
   
# Install PIP components
RUN pip3 install --upgrade \
  pip \
  recommonmark \
  sphinx-rtd-theme \
  sphinxcontrib-needs \
  sphinxcontrib-plantuml \
  sphinx-test-reports \
  sphinx-theme \
  sphinx-test_reports \
  breathe \
  rstcheck \
  exhale \
  myst_parser \
  sphinx-git

WORKDIR /sphinxneeds

# Start as dockeruser
USER dockeruser