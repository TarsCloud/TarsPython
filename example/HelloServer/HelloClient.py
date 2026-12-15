import sys

from Test.Hello import *
import time
from tars.kernel import TC_ProgressTimerU

def test_rpc():
    #return
    servant_obj = "Test.HelloServer.HelloObj@tcp -h 127.0.0.1 -p 11111 -t 60000";
    # servant_obj = "Test.HelloServer.HelloObj@tcp -h 192.168.7.16 -p 11111 -t 60000";
    prx = HelloProxy(servant_obj);
    req = TestReq()
    req.a = 3
    req.b = 4

    start_time = time.time()
    sum = 3
    t = TC_ProgressTimerU()
    prx.prx.tars_timeout(10000)

    for i in (range(sum)):
        #time.sleep(1)
        ret,rsp = prx.test(req)
        print("ret:" ,ret , "rsp:",rsp)
        #time.sleep(3)
        pass
    #time.sleep(3)
    end_time = time.time()
    total = (end_time - start_time) * 1000
    print(total , "avg(ms):",total /sum , t.elapse())
    #time.sleep(100)
   # print("耗时: {:.2f}s , avg = { }ms".format(total ))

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
    test_rpc();
    #异步调用
    test_rpc_async();
