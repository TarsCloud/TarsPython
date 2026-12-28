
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
>python HelloServer.py --config=Test.HelloServer.config.conf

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
ret: 0 rsp: {'c': 7, 'ids': [], 'data': {}, 'items': {}}
ret: 0 rsp: {'c': 7, 'ids': [], 'data': {}, 'items': {}}
ret: 0 rsp: {'c': 7, 'ids': [], 'data': {}, 'items': {}}
3.858804702758789 avg(ms): 1.2862682342529297 3855
rpc before: 1711172368.9582412
callback_test: 0 {'c': 300, 'ids': [], 'data': {}, 'items': {}}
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
callback_test: 0 {'c': 300}

#如果没有抛出异常，则运行正确
```

#### 打包方式

在与目标节点兼容的系统中激活虚拟环境，安装包含新版 `create_tar.py` 的 wheel。以下命令从脚手架工程目录执行。

```sh
python -m pip install pyinstaller
create_tar.py main.py --rename HelloServer
tar -tzf HelloServer.tgz
```

仓库示例在 `example/HelloServer` 下运行 `create_tar.py HelloServer.py`。两种方式均生成可执行文件和包含 `HelloServer/HelloServer` 的发布包。首次启动时等服务开始监听，再执行客户端。框架配置与业务配置需要另外提供。

脚本默认排除 PyQt5 和 matplotlib，可重复传入 `--exclude 模块名`。若存在同名 `.spec` 文件，请在该文件内设置排除项。成功重建时已有的 tgz 会按时间戳备份。

### 非打包方式

打包模式下是一定弊端的, 如果依赖了cuda, torch之类的工程, 可能会出现一定兼容性的问题!这个时候, 如果你可以采用非打包模式来发布, 这种情况下服务器上需要安装好python环境, 但是包会小很多!

这个之后只需要将你的代码, 打包成tgz包即可!
```
tar czfv HelloServer.tgz HelloServer
```

## Python Hello 与统一编译器（预览）

只生成代码时可直接在 HelloServer 目录执行 `"$TARSC_EXECUTABLE" --python_out=. Hello.tars`，无需 Go 或 C++ 工具链。原生命令按模块创建 `Test/Hello.py`，兼容命令 `tars2py` 和 `tars2python` 直接写入指定目录，因此使用 `--dir=Test`。导入示例为 `from Test.Hello import HelloProxy`。同包依赖使用相对导入，已有的 `__init__.py` 会保留。

运行示例需在虚拟环境中安装与本机 Python 匹配、包含 `tars.kernel` 的新版 TarsPython wheel。以下命令从TarsPython 根目录执行，替换编译器路径。示例使用临时副本，仅监听本机。

```sh
export TARSC_EXECUTABLE=/absolute/path/to/tarsc
work=$(mktemp -d)
cp -R example/HelloServer "$work/"
cd "$work/HelloServer"
tars2py --dir=Test Hello.tars
sed -e '/^[[:space:]]*node=/d' -e '/^[[:space:]]*locator=/d' \
    -e '/^[[:space:]]*stat=/d' -e '/^[[:space:]]*property=/d' \
    -e 's/0\.0\.0\.0/127.0.0.1/g' Test.HelloServer.config.conf >local.conf
pwd
python HelloServer.py --config=local.conf
```

在另一终端激活同一虚拟环境，进入上面 pwd 输出的目录，执行 `python HelloClient.py`。同步结果为 7，异步回调结果为 300。完成后用 Ctrl+C 停止服务。

`TARSC_BIN` 也可指定宿主机编译器绝对路径。取消两个变量后使用 PATH 或共享缓存中与锁文件匹配的程序。

构建 wheel 时，使用启用 `TARS_STD_SHARED_PTR=ON` 的 TarsCpp SDK。使用新版 SDK 的 `servant/makefile/tars-compiler.cmake` 可同时切换 C++ 依赖生成。wheel 携带锁和安装脚本。首次调用 `tars2py` 缺少编译器时，按提示执行安装命令。扩展仍需编译。


### Install the IDL compiler

The build or generator installs the locked host compiler on demand. Set `TARSC_AUTO_INSTALL=0` to require an existing copy. To install manually, run `sh tarscpp/scripts/install-tarsc.sh` or `.\tarscpp\scripts\install-tarsc.ps1` in Windows PowerShell. The installer verifies the host tool against `tarsc.lock` and shares it through `~/.tars/versions` or `TARSC_CACHE_DIR`. For offline use, pass `--assets DIRECTORY` (PowerShell `-Assets DIRECTORY`) with the matching ZIP.

Set `TARSC_ASSETS_DIR` to the absolute directory containing the host ZIP. Both the CNB and lockfile names work. If the ZIP is missing, the installer can download it unless `TARSC_OFFLINE=1`. A checksum failure stops installation.


### 安装 IDL 编译器

构建或生成代码时默认按需安装锁定版本的编译器。设置环境变量 `TARSC_AUTO_INSTALL=0` 可仅使用已安装的工具。手动安装可执行 `sh tarscpp/scripts/install-tarsc.sh`，Windows PowerShell 执行 `.\tarscpp\scripts\install-tarsc.ps1`。脚本按 `tarsc.lock` 校验并安装当前主机的编译器。各项目共享 `~/.tars/versions` 或 `TARSC_CACHE_DIR`。离线时追加 `--assets 目录`（PowerShell 用 `-Assets 目录`），提供同批 ZIP。

将环境变量 `TARSC_ASSETS_DIR` 设为宿主机 ZIP 所在目录的绝对路径。CNB 原文件名和锁文件中的名称均可使用。缺包时默认尝试下载，设置 `TARSC_OFFLINE=1` 可禁止联网。校验失败会停止安装。

### TUP 和 JSON 协议升级

升级 wheel 后请使用 `tars2python` 重新生成服务端代码。当前 TarsCpp 使用 TUP v3 和 JSON v5。生成的分发逻辑也识别 v2 和旧版 JSON 版本号 9，实际接收的版本取决于底层服务协议。

`TarsUniPacket()` 默认使用 v3。需要 v2 嵌套映射时使用 `TarsUniPacket(2)`。直接处理完整报文使用 `encode()`、`decode(frame)`。处理 Current.getRequestBuffer() 返回的参数时使用 `decode_payload(data, version)`，回包使用 `encode_payload()`。旧导入路径和 `WUPVERSION = 2` 继续可用。

## TARS v1 Push Callback

With a regenerated proxy use `proxy.tars_set_push_callback(handler, PushNotice)` for IDL objects or omit the type for bytes. Retain the proxy for the lifetime of the subscription. On the server use `current.sendPushResponse(0, "onNotice", notice.toBuffer())`. Register before the subscription RPC and repeat the application subscription after reconnect.
