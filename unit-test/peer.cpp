// Use generated C++ bindings on both sides of a Python RPC.
#include "servant/Application.h"
#include "Hello.h"
#include <iostream>

class Calculator : public Test::Hello {
public:
    void initialize() override {}
    void destroy() override {}
    int add(int a, int b, tars::TarsCurrentPtr) override { return a + b; }
    int test(const Test::TestReq& req, Test::TestRsp& rsp, tars::TarsCurrentPtr) override {
        rsp.c = req.a + req.b;
        return 0;
    }
    int testParams(int, const Test::TestReq&, const Test::DataItem&, Test::DataItem&,
                   Test::TestRsp&, std::string&, tars::TarsCurrentPtr) override { return -1; }
    Test::EnoStatus testData(const Test::TestReq&, Test::TestRsp&, tars::TarsCurrentPtr) override {
        return Test::EnoStatus();
    }
    int testCost(const Test::CostReq&, tars::Int64&, tars::TarsCurrentPtr) override { return -1; }
    int fetchCost(const Test::FetchReq&, Test::FetchRsp&, tars::TarsCurrentPtr) override { return -1; }
};

class Server : public tars::Application {
    void initialize() override { addServant<Calculator>("Test.HelloServer.HelloObj"); }
    void destroyApp() override {}
};

int main(int argc, char** argv) {
    try {
        if (argc == 3 && std::string(argv[1]) == "client") {
            tars::Communicator comm;
            auto proxy = comm.stringToProxy<Test::HelloPrx>(argv[2]);
            Test::TestReq req;
            Test::TestRsp rsp;
            req.a = -19;
            req.b = 61;
            return proxy->add(8, -5) == 3 && proxy->test(req, rsp) == 0 && rsp.c == 42 ? 0 : 1;
        }
        Server server;
        server.main(argc, argv);
        server.waitForShutdown();
    } catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
        return 1;
    }
}
