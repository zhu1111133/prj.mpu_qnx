FROM cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.11.0
COPY states.py.patch /tmp/states.py.patch
USER root
RUN patch  /usr/local/lib/python3.8/dist-packages/docutils/parsers/rst/states.py < /tmp/states.py.patch