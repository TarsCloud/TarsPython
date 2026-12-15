#/bin/bash

SCRIPT=$(readlink -f "$0")

SRC_PATH=$(dirname $(dirname "$SCRIPT"))

echo ${SRC_PATH}

mkdir -p $SRC_PATH/whl

source ~/.bashrc

conda create -n py3.7 python=3.7 -y \
    && pip install setuptools wheel \
    && rm -rf $SRC_PATH/build3.7 \
    && mkdir -p $SRC_PATH/build3.7 \
    && cd $SRC_PATH/build3.7 \
    && conda activate py3.7 \
    && cmake .. \
    && make -j4 \
    && cp release/content/*.whl $SRC_PATH/whl/ \
    && rm -rf $SRC_PATH/build3.7

conda create -n py3.8 python=3.8 -y \
    && pip install setuptools wheel \
    && rm -rf $SRC_PATH/build3.8 \
    && mkdir -p $SRC_PATH/build3.8 \
    && cd $SRC_PATH/build3.8 \
    && activate py3.8 \
    && cmake .. \
    && make -j4 \
    && cp release/content/*.whl $SRC_PATH/whl/ \
    && rm -rf $SRC_PATH/build3.8

conda create -n py3.9 python=3.9 -y \
    && pip install setuptools wheel \
    && mkdir -p $SRC_PATH/build3.9 \
    && cd $SRC_PATH/build3.9 \
    && conda activate py3.9 \
    && cmake .. \
    && make -j4 \
    && cp release/content/*.whl $SRC_PATH/whl/ \
    && rm -rf $SRC_PATH/build3.9


conda create -n py3.10 python=3.10 -y \
    && pip install setuptools wheel \
    && mkdir -p $SRC_PATH/build3.10 \
    && cd $SRC_PATH/build3.10 \
    && conda activate py3.10 \
    && cmake .. \
    && make -j4 \
    && cp release/content/*.whl $SRC_PATH/whl/ \
    && rm -rf $SRC_PATH/build3.10


conda create -n py3.11 python=3.11 -y \
    && pip install setuptools wheel \
    && mkdir -p $SRC_PATH/build3.11 \
    && cd-DTARS_STD_SHARED_PTR=ON $SRC_PATH/build3.11 \
    && conda activate py3.11 \
    && cmake .. \
    && make -j4 \
    && cp release/content/*.whl $SRC_PATH/whl/ \
    && rm -rf $SRC_PATH/build3.11

conda create -n py3.12 python=3.12 -y \
    && pip install setuptools wheel \
    && mkdir -p $SRC_PATH/build3.12 \
    && cd $SRC_PATH/build3.12 \
    && conda activate py3.12 \
    && cmake .. \
    && make -j4 \
    && cp release/content/*.whl $SRC_PATH/whl/ \
    && rm -rf $SRC_PATH/build3.12
