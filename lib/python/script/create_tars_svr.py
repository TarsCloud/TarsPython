#!/usr/bin/env python

import argparse
import os

parser = argparse.ArgumentParser()
parser.add_argument('--app', type=str, required = True, help=' app (Test) ')
parser.add_argument('--server', type=str, required = True, help='server name (HelloServer)')
parser.add_argument('--servant', type=str, required = True, help='servant obj (Hello)')
args = parser.parse_args()

print("create svr : " ,args.app + "." + args.server +  "." + args.servant)

target_dir = args.server
tars_file = target_dir + "/" + args.servant + ".tars"
server_file = target_dir + "/main.py"
client_file = target_dir + "/" + args.servant + "Client.py"

server_config_file = target_dir + "/" + args.app + "." + args.server + ".config.conf"
app_config_file = target_dir+ "/" + args.server + ".conf"

def save_data_to_file(file_path,context, mode='w', encoding='utf-8'):
    file_path_dir = os.path.dirname(file_path)
    # 判断目录是否存在
    if not os.path.exists(file_path_dir):
        # 目录不存在创建，makedirs可以创建多级目录
        os.makedirs(file_path_dir)
    try:
        # 保存数据到文件
        with open(file_path, mode, encoding=encoding) as f:
            f.write(context)
        return True, 'save file succ'
    except Exception as e:
        return False, 'save file fail:{}'.format(e)

def create_tars():
    tars_context = '''
    module Test
    {
        struct TestReq
        {
            1 optional int a = 1000;
            2 optional int b = 1000;
        };
        
        struct TestRsp
        {
            1 optional int c;
        };
        
        interface Hello
        {
            int test(TestReq req ,out TestRsp rsp );
        
        };
    };
    
    '''
    tars_context = tars_context.replace("module Test","module " + args.app)
    tars_context = tars_context.replace("Hello",args.servant)

    save_data_to_file(tars_file,tars_context)

def create_tars_python():
    import subprocess
    subprocess.run(['tars2py', tars_file, '--dir=' + os.path.join(target_dir, args.app),
                    '--base-package=' + args.app], check=True)

def create_client():
    client_context = '''
from Test.Hello import *
import time

def test_rpc():
    servant_obj = "Test.HelloServer.HelloObj@tcp -h 127.0.0.1 -p 11111 -t 60000";
    prx = HelloProxy(servant_obj);
    req = TestReq()
    req.a = 3
    req.b = 4

    ret,rsp = prx.test(req)
    print("ret:" ,ret , "rsp:",rsp)

class AsyncCallBack(HelloPrxCallback):

    def callback_test(self,ret , rsp):
        print("callback_test:" ,ret ,rsp);

    def callback_test_exception(self,ret ):
        print("callback_test_exception ,ret:",ret);

def test_rpc_async():
    servant_obj = "Test.HelloServer.HelloObj@tcp -h 127.0.0.1 -p 11111 -t 60000";
    prx = HelloProxy(servant_obj);
    try:
        print("rpc before:", time.time());
        cb = AsyncCallBack()

        for i in range(1):
            req = TestReq();
            req.a = 100
            req.b = 200
            prx.async_test(cb,req);
    except Exception as e:
        print(time.time(),"exception...", e)

    time.sleep(5);

if __name__ == "__main__":
    #同步调用
    #test_rpc();
    #异步调用
    test_rpc_async();
    '''
    client_context = client_context.replace("Test.",args.app + ".")
    client_context = client_context.replace("Hello",args.servant)

    save_data_to_file(client_file,client_context)
    return ;

def create_server_config():
    config_context = '''
    <tars>
      <application>
        enableset=n
        setdivision=NULL
        <server>
          node=tars.tarsnode.ServerObj@tcp -h 172.16.11.250 -p 19386 -t 60000
          app=Test
          server=HelloServer
          localip=127.0.0.1
          local=tcp -h 127.0.0.1 -p 16009 -t 3000
          basepath=.
          datapath=.
          logpath=.
          logsize=10M
          lognum=10
          logLevel=DEBUG
          closecout = 0
          #config=tars.tarsconfig.ConfigObj
          #notify=tars.tarsnotify.NotifyObj
          #log=tars.tarslog.LogObj
          deactivating-timeout=3000
          <Test.HelloServer.HelloObjAdapter>
            allow
            endpoint=tcp -h 0.0.0.0 -p 11111 -t 60000
            maxconns=100000
            protocol=tars
            queuecap=50000
            queuetimeout=20000
            servant=Test.HelloServer.HelloObj
            threads=3
          </Test.HelloServer.HelloObjAdapter>
    
        </server>
        <client>
          locator=tars.tarsregistry.QueryObj@tcp -h 127.0.0.1 -p 11312
          sync-invoke-timeout=3000
          async-invoke-timeout=5000
          refresh-endpoint-interval=60000
          stat=tars.tarsstat.StatObj
          property=tars.tarsproperty.PropertyObj
          report-interval=60000
          asyncthread=3
          modulename=Test.HelloServer
        </client>
      </application>
    </tars>
    '''
    config_context = config_context.replace("Test",args.app)
    config_context = config_context.replace("Hello",args.servant)

    save_data_to_file(server_config_file,config_context)


def create_app_config():
    config_context = '''
<main>

<basic>
     dbconn = 172.16.8.163 ;test ; test2022 ; db_dt ;utf8 ; 3306
</basic>

</main>
    '''

    save_data_to_file(app_config_file,config_context)

def create_server():

    server_context = '''
import time
import sys
from Test.Hello import *
from tars.kernel import Application,ServerConfig
from tars.kernel import Helper,TC_Config
from tars.util.logger import Logger

from concurrent.futures import ThreadPoolExecutor
executor = ThreadPoolExecutor(max_workers=1)

class HelloImp(Hello):    
    def initialize(self):
        print("in hello imp initialize ...")

    def destroy(self):
        print("in hello imp destroy ...")

    def test(self, req , rsp , current):
        print("in hello imp...")
        #同步应答
        #rsp.c = req.a + req.b
        #return  a + b;

        #异步应答
        current.setResponse(False);
        def test_async(req,rsp , current):
            try:
                rsp.c = req.a + req.b;
                Hello.async_response_test(current, 0,rsp)

            except Exception as e:
                print(time.time(),"exception...", e)

        #执行异步函数
        executor.submit(test_async,req,rsp,current)

#定义imp ，注意多线程可能会同时进入imp得函数，框架不保证线程安全
helloImp = HelloImp();

def runSelfCmd( command, params):
    #注意，此函数一定不能阻塞
    Logger.roll("recv command:", command ,params )
    return "succ"

class MyApp(Application):

    def initialize(self):
        print("in app init...........",ServerConfig.Application,ServerConfig.ServerName)
        self.addServant(helloImp, ServerConfig.Application + "." + ServerConfig.ServerName + ".HelloObj");

        #拉取配置文件
        if not self.addConfig("HelloServer.conf"):
            print("add config faile")

        #解析配置文件，使用方法参考C++
        conf = TC_Config()
        conf.parseFile(ServerConfig.BasePath + "HelloServer.conf");
        dbconn = conf.get("/main/basic<dbconn>"," default_conn ")
        print (dbconn)

        #注册自定义命令
        self.ADD_ADMIN_CMD_NORMAL("selfcmd", runSelfCmd)

        #输出滚动日志
        Logger.roll("server init succ..")
        #输出按天日志 ，第一个参数为文件名
        Logger.day("logic" , "server init succ..")

    def destroyApp(self):
        print("destory...")

def start_svr():
    try:
        app = MyApp();
        app.main(sys.argv);
        app.waitForShutdown();

    except Exception as e:
        print(time.time(),"exception...", e)

#python HelloServer.py  --config=Test.HelloServer.config.conf
if __name__ == "__main__":
    start_svr()
        
    '''

    server_context = server_context.replace("Test",args.app)
    server_context = server_context.replace("Hello",args.servant)

    save_data_to_file(server_file,server_context)
    return ;

if __name__ == "__main__":
    create_tars();
    create_tars_python();
    create_server_config();
    create_app_config();
    create_server();
    create_client();