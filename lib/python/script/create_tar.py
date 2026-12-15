#!/usr/bin/env python

import argparse
import os
from pathlib import Path

parser = argparse.ArgumentParser()
parser.add_argument('entry', type=str, help='entry point py file (HelloServer.py)')

parser.add_argument('--app' ,type=str , help='app')
parser.add_argument('--rename' ,type=str ,default='', help='server rename')
parser.add_argument('--excludes' ,type=[str] ,default=[], help='exclude module')
args = parser.parse_args()

print (args)
print("create tar : " ,args.entry )
#os.environ['PYTHONHASHSEED']="1"
print("PYTHONHASHSEED:",os.getenv('PYTHONHASHSEED'))


def exec_cmd(cmd):
    print(cmd)
    os.system(cmd)


def create_tar():

    file_path = Path(args.entry);
    dir_path = str(file_path.parent)
    main_file = str(file_path.name)

    exe_file = str(file_path.stem)

    if args.rename != "":
        exe_file = args.rename

    tgz_file = exe_file + ".tgz"

    print(file_path,dir_path ,main_file)

    #工作目录
    os.chdir(dir_path)
    #删除临时文件
    cmd = f'rm -rf build __pycache__ {exe_file}'
    exec_cmd(cmd)

    #判断文件存在
    spec = exe_file + ".spec"

    if os.path.isfile(spec):
        cmd = 'pyinstaller ' + spec + ' --distpath . '
    else:
        #可执行文件
        cmd =  'pyinstaller -F ' + main_file  + ' --name=' + exe_file + ' --distpath .  --exclude-module PyQt5 --exclude-module matplotlib ';
    
    if len(args.exclude) > 0:
        for exclude in args.exclude:
            cmd += ' --exclude-module ' + exclude

    exec_cmd(cmd)

    if not os.path.isfile(exe_file):
        print( f"\033[31m {exe_file} not found !pyinstaller run error:" + cmd  + "\033[0m")
        return

    #临时目录
    tmp_dir = exe_file + "_tmp_dir"
    tar_dir = tmp_dir + "/" + exe_file
    exec_cmd('mkdir ' + tmp_dir + ' ' + tar_dir)
    exec_cmd( f'cp -rf {exe_file} {tar_dir}/')

    #打tgz包
    cmd = f'cd {tmp_dir} && tar cvfz {tgz_file} {exe_file} ';
    exec_cmd(cmd)

    #备份历史
    if os.path.exists(tgz_file):
        from datetime import datetime
        date_time =  datetime.now().strftime("%Y%m%d%H%M%S")
        cmd = f'mv -vf {tgz_file} {exe_file}.{date_time}.tgz'
        exec_cmd(cmd)

    #拷贝tgz包
    cmd = f'mv {tmp_dir}/{tgz_file} ./'
    exec_cmd(cmd)

    #删除临时目录
    cmd = f'rm -rf {tmp_dir}'
    exec_cmd(cmd)

#    if args.upload:
#        create_upload(args.app,exe_file)

if __name__ == "__main__":
    if args.entry is None:
        parser.print_help();
        exit(0)

    create_tar();
