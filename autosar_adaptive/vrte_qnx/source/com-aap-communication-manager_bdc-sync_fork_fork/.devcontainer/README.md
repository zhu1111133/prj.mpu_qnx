# Intro

This is a small Readme about how to use the prototype devcontainer and the prerequisites. Please keep in mind that it is a prototype and we have to work on it some additional iterations to use it for our work. Such a container somehow standardizes some routines and working processes over the whole group. Therefore, if you want to use it, it might be, that things work different than in your local personal setup. Please bring up your input to improve the dev container!

Additionally, this setup depends on the Microsoft standard containers and was adjusted to do what I know until now. It might make sense in future to shift to a Docker Compose appraoch, to be more flexible and to be able to change between images and install different layers. It reduces the size of the containers and provides flexibility to us, because we can utilize specialized containers.

# LIMITATIONS
IMPORTANT GITHOOKS: you have to install git-hooks before you can start working with this container. The env vars are set already, you just have to execute the setup-githooks script according to https://inside-docupedia.bosch.com/confluence/display/VRTE/User+guide+for+cscanner+inside+githooks#Userguideforcscannerinsidegithooks-Installation 

PROXY AUTH: sometimes you phase problems connecting to remote sides after a while working without using the network connection. A workaround is the authentification at the proxy side with your host system e.g. open the web browser. 

# Prerequisites:

You need the following env var DEVCONTAINERIMAGENAME defined in your host system to define your docker base image. 
For ETAS this is: DEVCONTAINERIMAGENAME=cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5
For DENSO this is: 

you have to have the following files/folders in your ~ folder:
1. .conan/
2. .qnx/
3. .flexlmrc
4. .config/
5. .git-credentials
I will replace the .git-credential helper with the GCM in the future...

Vscode prompts you the necessary extensions to use remote containers.

# USAGE

vscode prompts you a small window in the lower right corner. Please select "reopen in container". Another way is the usage of the command window ctrl+cap+P.
The first time it needs several minutes to download the osd6 image and to install all dependencies. The usage of the osd6 docker image allows you, to use the container for series development, because all paths and tools are maintained by BOSCH officially. It is somehow an image like your osd6 virtual box image.

If you miss any tools you can install those with "sudo apt ...". The whole environment is available in the container. Afterwards, let me know about your extension please or directly add it to the install script.

Once, the container is started, there is no magic. You can use it via the terminal either with a bash or a zsh. You can open the termin with the plus in the top right corner of the terminal view.

If you want to rebuild the container, maybe because something is broken, you can also do this by using the command palette and typing "rebuild container".