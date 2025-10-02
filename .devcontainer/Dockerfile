ARG DockerimageInheritFrom

# https://faun.pub/set-current-host-user-for-docker-container-4e521cef9ffc
# https://www.redhat.com/en/blog/understanding-root-inside-and-outside-container
# https://jtreminio.com/blog/running-docker-containers-as-current-host-user/
# the is no perfect solution,
FROM ${DockerimageInheritFrom} as developer
ARG DockerUSER=Smith
ARG DockerUID=1984
ARG DockerGID=1984

# Ensure to use root before installing new tools and setting up user
# needed because some base images run with a non privileged user
USER root

# setup time zone for ubuntu
ENV \
    # Configure machine encoding
    LANG=C.UTF-8 \
    LC_ALL=C.UTF-8 \
    # some packages need timezone information
    TZ="Europe/Berlin"

# change shell
SHELL ["/bin/bash", "-euxo", "pipefail", "-c"]
# RUN \
#     apt-get update && \
#     apt-get install -y \
#     # install project specific tools
#     powershell-core\
#     && \
#     rm -rf /var/lib/apt/lists/*

# Uninstall Conan 1 if present, then install Conan 2.8.1
RUN pip uninstall -y conan || true \
    && pip install conan==2.8.1
# Ensure pip is installed for Python 3.12
RUN /opt/python/py312/bin/python3.12 -m ensurepip --upgrade \
    && /opt/python/py312/bin/python3.12 -m pip install --upgrade pip
# Uninstall Conan 1 if present, then install Conan 2.8.1 for Python 3.12
RUN /opt/python/py312/bin/pip uninstall -y conan || true \
    && /opt/python/py312/bin/pip install conan==2.8.1
    
# Create non-root user
# https://code.visualstudio.com/docs/remote/containers-advanced#_creating-a-nonroot-user
# Remove user if existing as the user with UID=1000 used in WSL2 already exists in the base image
RUN groupadd --gid ${DockerGID} ${DockerUSER} \
    && useradd --no-log-init --uid ${DockerUID} --gid ${DockerGID} -m ${DockerUSER} \
    && mkdir -p /etc/sudoers.d/ \
    && echo ${DockerUSER} ALL=\(root\) NOPASSWD:ALL > /etc/sudoers.d/${DockerUSER} \
    && chmod 0440 /etc/sudoers.d/${DockerUSER}
USER ${DockerUSER}
WORKDIR /home/${DockerUSER}

# call init scripts
# `# backticks Command substitution are used in one line command in order to add comment,`
# `# it does not get colored correctly but at least is possible to add some comments`
# ToDo check miniconda's hash number of the installer 536817d1b14cb1ada88900f5be51ce0a5e042bae178b5550e62f61e223deae7c
RUN echo "#### current env variables ####" && \
    env && \
    whoami && \
    id && \
    SNIPPET="export GIT_PS1_SHOWDIRTYSTATE=1 \
    GIT_PS1_SHOWCOLORHINTS=1 \
    GIT_PS1_SHOWSTASHSTATE=1 \
    PROMPT_COMMAND='history -a;__git_ps1 \"\[\033[01;32m\]\u@\h\[\033[00m\]:\[\033[01;34m\]\w\[\033[00m\]\" \"\n\\\\\\$ \"' \
    HISTFILE=/home/${DockerUSER}/commandhistory/.bash_history" && \
    # Create cache folder as user (otherwise it will be created as root when mounting ~/.cache/ccache)
    mkdir -p /home/${DockerUSER}/.cache && \
    mkdir -p /home/${DockerUSER}/.conan && \
    mkdir -p /home/${DockerUSER}/.conan_download_cache && \
    mkdir -p /home/${DockerUSER}/commandhistory && \
    touch /home/${DockerUSER}/commandhistory/.bash_history && \
    echo $SNIPPET >> "/home/${DockerUSER}/.bashrc"

# To allow python packages to be called directly
ENV PATH="/home/${DockerUSER}/.local/bin:${PATH}"

ENTRYPOINT [ "/bin/bash", "-il", "-c"]
CMD ["/bin/bash", "-il"]
