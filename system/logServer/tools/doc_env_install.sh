#安装conda
mkdir -p ~/miniconda3
#wget https://repo.anaconda.com/miniconda/Miniconda3-latest-Linux-x86_64.sh -O ~/miniconda3/miniconda.sh
wget  https://repo.anaconda.com/miniconda/Miniconda3-py38_23.11.0-1-Linux-x86_64.sh  -O ~/miniconda3/miniconda.sh
 bash ~/miniconda3/miniconda.sh -b -u -p ~/miniconda3
rm -rf ~/miniconda3/miniconda.sh
  
#初始化shell
~/miniconda3/bin/conda init bash
~/miniconda3/bin/conda init zsh
  
#添加源
~/miniconda3/bin/conda config --add channels https://mirrors.tuna.tsinghua.edu.cn/anaconda/pkgs/free/
~/miniconda3/bin/conda config --add channels https://mirrors.tuna.tsinghua.edu.cn/anaconda/pkgs/main/
~/miniconda3/bin/conda config --set show_channel_urls yes
  
#添加conda 环境变量
~/miniconda3/bin/conda shell.bash hook >>~/.bashrc
source ~/.bashrc
  
#创建python3.8 虚拟环境
~/miniconda3/bin/conda create -n py38 python=3.8
  
#激活python3.8
conda activate py38

pip install -r ./requirements.txt --trusted-host rb-artifactory.bosch.com

mkdir -p ${HOME}/.local/share/plantuml/

cp -i -v -f ./plantuml/plantuml.jar ${HOME}/.local/share/plantuml/plantuml.jar




