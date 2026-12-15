#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "Application.pybindx.hpp"
#include "servant/Application.h"

namespace py = pybind11;
PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

class Application_Overloads : public tars::Application{
public:
    void initialize() override {
        PYBIND11_OVERLOAD_PURE(
            void,
            tars::Application,
            initialize,
            );
    }
    void destroyApp() override {
        PYBIND11_OVERLOAD(
            void,
            tars::Application,
            destroyApp,
            );
    }
    void onParseConfig(::tars::TC_Config & conf) override {
        PYBIND11_OVERLOAD(
            void,
            tars::Application,
            onParseConfig,
            conf);
    }
    void onServerConfig() override {
        PYBIND11_OVERLOAD(
            void,
            tars::Application,
            onServerConfig,
            );
    }
//    int onBakFlagChanged() override {
//        PYBIND11_OVERLOAD(
//            int,
//            tars::Application,
//            onBakFlagChanged,
//            );
//    }
};

void register_Application_class(py::module &m){
py::class_<Application , Application_Overloads , std::shared_ptr<tars::Application >   >(m, "Application")
        .def(py::init< >())
        .def("main",
             [](tars::Application& self, const std::vector<std::string>& args){
                std::vector<char *> c_str;
                c_str.reserve(args.size());
                char *head = (char *)"tars::Application";
                c_str.push_back(head);
                for (auto &s : args)
                {
                    c_str.push_back(const_cast<char *>(s.c_str()));
                }
                self.main(c_str.size(), c_str.data());
             })
        .def(
            "main", 
            (void(tars::Application::*)(::tars::TC_Option const &)) &tars::Application::main,
            " " , py::arg("option") )
        .def(
            "main", 
            (void(tars::Application::*)(::std::string const &)) &tars::Application::main,
            " " , py::arg("config") )
        .def("waitForShutdown",[](tars::Application & self){
            //主动释放gil
            pybind11::gil_scoped_release release;
            self.waitForShutdown();
        } )
        .def(
            "waitForReady", 
            (void(tars::Application::*)()) &tars::Application::waitForReady,
            " "  )
        .def(
            "getConfig", 
            (::tars::TC_Config &(tars::Application::*)()) &tars::Application::getConfig,
            " "  )
        .def(
            "getConfig", 
            (::tars::TC_Config const &(tars::Application::*)() const ) &tars::Application::getConfig,
            " "  )
        .def_static(
            "getCommunicator", 
            (::tars::Communicator *(*)()) &tars::Application::getCommunicator,
            " "  )
        .def(
            "getApplicationCommunicator", 
            (::tars::CommunicatorPtr &(tars::Application::*)()) &tars::Application::getApplicationCommunicator,
            " "  )
        .def(
            "getEpollServer", 
            (::tars::TC_EpollServerPtr &(tars::Application::*)()) &tars::Application::getEpollServer,
            " "  )
        .def(
            "getEpollServer", 
            (::tars::TC_EpollServerPtr const &(tars::Application::*)() const ) &tars::Application::getEpollServer,
            " "  )
        .def(
            "terminate", 
            (void(tars::Application::*)()) &tars::Application::terminate,
            " "  )
        .def_static(
            "getTarsVersion",
            (::std::string(*)()) &tars::Application::getTarsVersion,
            " "  )
        .def(
            "addConfig", 
            (bool(tars::Application::*)(::std::string const &)) &tars::Application::addConfig,
            " " , py::arg("filename") )
        .def(
            "addAppConfig", 
            (bool(tars::Application::*)(::std::string const &)) &tars::Application::addAppConfig,
            " " , py::arg("filename") )
        .def(
            "manualListen", 
            (void(tars::Application::*)()) &tars::Application::manualListen,
            " "  )
        .def(
            "getServantHelper", 
            (::std::shared_ptr<tars::ServantHelperManager> const &(tars::Application::*)()) &tars::Application::getServantHelper,
            " "  )
        .def(
            "getNotifyObserver", 
            (::std::shared_ptr<tars::NotifyObserver> const &(tars::Application::*)()) &tars::Application::getNotifyObserver,
            " "  )
        .def("getBindAdapterEndPoint", [ ](tars::Application& self,const string & servantAdapter ){
                TC_Endpoint ep = self.getEpollServer()->getBindAdapter(servantAdapter)->getEndpoint();
                return  ep;
            })
        .def(
            "addServantProtocol", 
            (void(tars::Application::*)(::std::string const &, ::tars::TC_NetWorkBuffer::protocol_functor const &)) &tars::Application::addServantProtocol,
            " " , py::arg("servant"), py::arg("protocol") )
        .def(
            "addAcceptCallback", 
            (void(tars::Application::*)(::tars::TC_EpollServer::accept_callback_functor const &)) &tars::Application::addAcceptCallback,
            " " , py::arg("cb") )
        .def(
            "addServant",[](tars::Application& self, Servant * servant, const string & servantObj){
                tars::Servant * tarsServant =   (tars::Servant *)servant;
                tarsServant->setModePython(true);
                shared_ptr<ServantHelperManager> helper = self.getServantHelper();
                tarsServant->setName(servantObj );
                tarsServant->setApplication(&self);
                helper->setServant(tarsServant ,servantObj);
            },py::return_value_policy::reference)
            
        .def(
            "addServantFunc",[](tars::Application& self, const std::function< Servant * (void) > &creator, const string & servantObj){
                shared_ptr<ServantHelperManager> helper = self.getServantHelper();
                helper->setCreateFunction( servantObj, &self,creator );
                
            },py::return_value_policy::reference)
        .def("ADD_ADMIN_CMD_NORMAL",[] (tars::Application& self,const string & cmd , const std::function<string(const string & , const string &)> & cmdFunc){
            
                using TarsAdminFunc = std::function<bool (const string&, const string&, string& ) >;
                TarsAdminFunc  func = [ cmdFunc] ( const string& tarsCmd, const string& tarsCmdParam, string&  result )-> bool {
                    result = cmdFunc(tarsCmd,tarsCmdParam);
                    return true;
                };
                self.addAdminCommandNormal(cmd, func);
            })
            
            
    ;
}
