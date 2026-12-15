#!/bin/bash

echo "Building..."

# 获取脚本所在路径
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
cd $SCRIPT_DIR

mkdir -p $SCRIPT_DIR/build/tarscpp-build
cd $SCRIPT_DIR/build/tarscpp-build
cmake $SCRIPT_DIR/tarscpp -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=$SCRIPT_DIR/build/tarscpp-install -DTARS_STD_SHARED_PTR=ON
make -j4
make install

mkdir -p $SCRIPT_DIR/build/tarspython-build
cd $SCRIPT_DIR/build/tarspython-build
cmake $SCRIPT_DIR -DCMAKE_BUILD_TYPE=Release -DTARS_INSTALL_PATH=$SCRIPT_DIR/build/tarscpp-install  -DTARS_STD_SHARED_PTR=ON -DTARS_MYSQL=ON
make -j4
