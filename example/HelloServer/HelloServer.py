import os
import sys
print ("workdir :" , os.getcwd() )
print(sys.path)

#python HelloServer.py --config=Test.HelloServer.config.conf

import time
import sys
from Test.Hello import *
from tars.kernel import Application,ServerConfig
from tars.kernel import Helper,TC_Config
from tars.util.logger import Logger
from tars.kernel import TC_Common,TC_Timer
import threading,datetime
from CountStat import *

from concurrent.futures import ThreadPoolExecutor
executor = ThreadPoolExecutor(max_workers=1)

class HelloImp(Hello):    
    def initialize(self):
        print("in hello imp initialize ...")

    def destroy(self):
        print("in hello imp destroy ...")

    def test(self, req , rsp , current):
        print(threading.currentThread().ident, time.time(), "in hello imp:" , req , rsp)
        #time.sleep(100)
        #同步应答
        rsp.c = req.a + req.b
        return  0;

        #异步应答
        current.setResponse(False);
        def test_async(req,rsp , current):
            try:
                print("test_async: ", req, rsp)
                rsp.c = req.a + req.b;

                Hello.async_response_test(current, 0 ,rsp)

            except Exception as e:
                print(time.time(),"exception...", e)

        #执行异步函数
        executor.submit(test_async,req,rsp,current)
        return 0;

    def testCost(self,text,serverUs,current):
        serverUs.value = TC_Common.now2us()
        g_countTars.addCount()

        #print("in:", type(serverUs), serverUs.value)
        return 0

    def fetchCost(self,req,rsp,current):

        rsp.name2Cost["tars"] = toCostItem(g_countTars);
        return 0


#定义imp ，注意多线程可能会同时进入imp得函数，框架不保证线程安全
helloImp = HelloImp();

def runSelfCmd( command, params):
    #注意，此函数一定不能阻塞
    Logger.roll("recv command:", command ,params )
    return "succ"

def delay_task(obj):
    print(datetime.datetime.now(), " delay task run:", obj)

    with open("wwww.txt","w") as f:
        f.write('Some text to write to CSV file')


def timer_task(tm , obj):
    # 延迟运行任务
    tm.postDelayed(2000, delay_task ,obj)
    print(datetime.datetime.now(), " post delay ")

class MyApp(Application):
    def __init__(self):
        print("timer init")
        super(MyApp, self).__init__()
        self.tm = TC_Timer()
        self.obj = {"a": 1, "b": 2}

    def initialize(self):
        print("in app init...........",ServerConfig.Application,ServerConfig.ServerName)
        self.addServant(helloImp, ServerConfig.Application + "." + ServerConfig.ServerName + ".HelloObj");

        servant_adaptor = ServerConfig.Application + "." + ServerConfig.ServerName + ".HelloObjAdapter";
        ep = self.getBindAdapterEndPoint(servant_adaptor)
        print("ep:",ep.toString())

        #拉取配置文件
        if not self.addConfig("HelloServer.conf"):
            print("add config faile")

        #解析配置文件，使用方法参考C++
        conf = TC_Config()
        conf.parseFile(ServerConfig.BasePath + "HelloServer.conf");
        dbconn = conf.get("/main/basic<dbconn>"," default_conn ")
        print (dbconn)

        conf_map = conf.getDomainMap("/main/basic")
        print ("conf_map:" , conf_map)

        conf_keys = conf.getDomainKey("/main/url")
        print ("conf_vec:" , conf_keys)

        conf_lines = conf.getDomainLine("/main/url")
        print ("conf_lines:" , conf_lines)

        #定时任务
        self.tm.startTimer(1)
        timer_task(self.tm,self.obj)

        #注册自定义命令
        self.ADD_ADMIN_CMD_NORMAL("selfcmd", runSelfCmd)

        #输出滚动日志
        Logger.roll("server init succ..")
        #输出按天日志 ，第一个参数为文件名
        Logger.day("logic" , "server init succ..")

        # #属性上报
        # Helper.REPORT_COUNT('count_quote',1);
        # Helper.REPORT_SUM('sum_quote',1);
        # Helper.REPORT_AVG('avg_quote',1);
        # Helper.REPORT_MAX('max_quote',2);
        # Helper.REPORT_MIN('min_quote',1);
        #
        # #NOTIFY邮件通知
        # Helper.NOTIFY('title','context msg');
        print('server init end..')

    def destroyApp(self):
        print("destory...")

def start_svr():
    try:
        app = MyApp();
        app.main(sys.argv);
        #定时任务
        #timer_task()
        app.waitForShutdown();
    except Exception as e:
        print(time.time(),"exception...", e)

#python HelloServer.py  --config=Test.HelloServer.config.conf
if __name__ == "__main__":
    start_svr()
    