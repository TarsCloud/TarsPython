#!/usr/bin/env python
# -*- coding: utf-8 -*-

from setuptools import setup, find_packages
import platform,os

version = os.getenv('TARS_SDK_VERSION')
if version == "":
    version = "0.0.0"

def is_windows_system():
    return 'Windows' in platform.system()

def is_linux_system():
    return 'Linux' in platform.system()

def is_macos_system():
    return 'Darwin' in platform.system()

if is_windows_system():
    tarstool = 'tars/tars2py.exe'
else:
    tarstool = 'tars/tars2py'

setup(
    name='tars',  # 包名称
    version= version,
    keywords='tars',  # 关键词描述
    description='tars python client and server',   #简略描述
    author='leoxshen',  # 作者信息
    packages= find_packages(),
    package_data={
        '': ['*.txt', '*.so', '*.pyd', '*.dll', '*.dylib', '*.pyi','tars2py*'],
    },
    data_files=[
        ('bin', [tarstool]),
    ],
    scripts=['script/create_tars_svr.py', 'script/create_tar.py']
    #scripts=['tars/tars2py']
)
