FROM ubuntu:20.04

RUN apt update \
    && apt install -y \
         python3-pip \
         libpcap-dev \
    && pip3 install \
         scapy \
         pytest \
         pytest-order \
         cryptography

# Needed to pretty print the XML of pytest for test_framework/tools/xml_create_summary.sh
COPY pretty_print_xml.py /usr/bin/
