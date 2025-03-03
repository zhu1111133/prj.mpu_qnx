FROM ubuntu:impish
# Define and install all required packages.
RUN /bin/bash -c 'apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y net-tools tcpdump'

COPY sdk/ /

CMD ["/bin/bash"]
