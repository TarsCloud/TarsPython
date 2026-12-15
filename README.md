
## 编译

- 首先在源码目录下, 拉取所有submodule的(tarscpp)代码
```
git submodule update --init
```

- 再拉取conda
```
# arm 机器执行
wget https://repo.anaconda.com/archive/Anaconda3-2023.09-0-Linux-aarch64.sh -O Anaconda3.sh --no-check-certificate"

# amd 机器执行
wget https://repo.anaconda.com/archive/Anaconda3-2023.09-0-Linux-x86_64.sh -O Anaconda3.sh --no-check-certificate"
```

- 在容器中编译

```shell
mkdir build
cd build
make compiler
```

生成编译镜像

- 生成包whl包

在TarsPython源码根目录下执行
```shell
docker run --rm --name compiler -v `pwd`:/data tars-python-compiler bash -c "/data/compiler/compiler.sh"
```

当前目录会得到whl, 目录下是各个版本的whl包.



## 使用示列

### 安装whl包

```
#安装tars包
>pip install tars-1.0.0-cp311-none-manylinux2014_x86_64.whl 

#验证是否安装成功,如果输出当前时间则安装正常，否则失败（请确认包的版本与系统是否匹配）
>python -c 'from tars.kernel  import TC_Common;print(TC_Common.now2msstr())' 

2024-03-23 12:53:54.910

#安装pyinstaller用来后续打包python程序使用
> pip install pyinstaller

```



### 运行DEMO工程

#### 启动服务端

```
>cd example/HelloServer
>python main.py --config=Test.HelloServer.config.conf

in app init........... Test HelloServer
ep: tcp -h 0.0.0.0 -p 11111 -t 60000
172.16.5.163 ;tars ; tarspython ; db_tarspython ;utf8 ; 3306
conf_map: {'dbconn': '172.16.5.163 ;tars ; tarspython ; db_tarspython ;utf8 ; 3306', 'timeout': '3000'}
conf_vec: ['www.baidu.com', 'www.qq.com']
conf_lines: ['www.baidu.com', 'www.qq.com']
2024-03-23 13:36:06.116935  post delay 
server init end..
in hello imp initialize ...

```

#### 启动客户端测试

```
>cd example/HelloServer
>python HelloClient.py 
ret: 0 rsp: {'_tars_double_precision_': -1, 'c': 7, 'ids': [], 'data': {}, 'items': {}}
ret: 0 rsp: {'_tars_double_precision_': -1, 'c': 7, 'ids': [], 'data': {}, 'items': {}}
ret: 0 rsp: {'_tars_double_precision_': -1, 'c': 7, 'ids': [], 'data': {}, 'items': {}}
3.858804702758789 avg(ms): 1.2862682342529297 3855
rpc before: 1711172368.9582412
callback_test: 0 {'_tars_double_precision_': -1, 'c': 300, 'ids': [], 'data': {}, 'items': {}}
```



### 自定义工程

#### 创建工程

```c++
#工程目录
mkdir workspace
cd workspace

#使用提供好的工具创建 demo 工程
create_tars_svr.py --app Test --server HelloServer --servant Hello

#会自动生成以下文件
HelloServer
    ├── HelloClient.py		#客户端文件
    ├── Hello.tars			#tars文件
    ├── HelloServer.conf	#业务配置文件
    ├── main.py		        #服务启动入口文件
    ├── Test
    │   ├── Hello.py		#tars生成的协议文件
    │   └── __init__.py		
    └── Test.HelloServer.config.conf	#服务servant配置，用于本地调试
```

#### 运行工程

```c++
#进入工程目录
cd HelloServer
#启动服务端程序
python main.py --config=Test.HelloServer.config.conf

#输出
...
[initialize server] .............................. [Done]
in app init........... Test HelloServer

 
#运行测试客户端
python HelloClient.py 

#输出
...
rpc before: 1652925700.5920298
callback_test: 0 {'_tars_double_precision_': -1, 'c': 300}

#如果没有抛出异常，则运行正确
```

#### 打包方式

代码开发完成后，需要将代码打包成一个单独的可执行程序，来通过tars平台发布.

使用打包方式下, 可以将整个程序打包成一个可执行程序, 服务器上不需要安装python环境了, 但是会导致这个包非常大! 

打包依赖 pyinstaller，需要先安装pyinstaller : `pip install pyinstaller`

```c++
#进入工程目录
cd HelloServer
    
#打包服务
create_tar.py main.py 

#生成文件/文件夹如下
HelloServer       --可执行程序
HelloServer.tgz   --用于发布到管理平台的tgz包
build		 	  --打包自动生成的中间过程文件

#直接执行可执行程序来启动服务端，如果启动正常，则打包成功，否则需要确认python环境和pyinstaller是否正确安装
./HelloServer --config=Test.HelloServer.config.conf


```


### 非打包方式

打包模式下是一定弊端的, 如果依赖了cuda, torch之类的工程, 可能会出现一定兼容性的问题!这个时候, 如果你可以采用非打包模式来发布, 这种情况下服务器上需要安装好python环境, 但是包会小很多!

这个之后只需要将你的代码, 打包成tgz包即可!
```
tar czfv HelloServer.tgz HelloServer
```

