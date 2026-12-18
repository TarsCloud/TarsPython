#!/usr/bin/env python
# -*- coding: utf-8 -*-

from setuptools import setup, find_packages
import os

version = os.getenv('TARS_SDK_VERSION')
if version == "":
    version = "0.0.0"

setup(
    name='tars',  # 包名称
    version= version,
    keywords='tars',  # 关键词描述
    description='tars python client and server',   #简略描述
    author='leoxshen',  # 作者信息
    packages= find_packages(),
    package_data={
        '': ['*.txt', '*.so', '*.pyd', '*.dll', '*.dylib', '*.pyi','tarsc.lock', 'scripts/install-tarsc.sh', 'scripts/install-tarsc.ps1'],
    },
    entry_points={'console_scripts': [
        'tars2py=tars.compiler:main',
        'tars2python=tars.compiler:main',
    ]},
    scripts=['script/create_tars_svr.py', 'script/create_tar.py']
)
