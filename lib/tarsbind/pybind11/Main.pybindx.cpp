#include <pybind11/pybind11.h>

#include "servant/Communicator.h"
#include "servant/Application.h"
#include "Application.pybindx.hpp"
#include "TC_Option.pybindx.hpp"
#include "Current.pybindx.hpp"
#include "ServantProxy.pybindx.hpp"
#include "ServantProxyCallback.pybindx.hpp"
#include "Communicator.pybindx.hpp"
#include "BasePacket.pybindx.hpp"
#include "ReqMessage.pybindx.hpp"
#include "Servant.pybindx.hpp"
#include "Helper.pybindx.hpp"
#include "Logger.pybindx.hpp"
#include "TC_Config.pybindx.hpp"
#include "ServerConfig.pybindx.hpp"
#include "TC_Timer.pybindx.hpp"
#include "TC_Endpoint.pybindx.hpp"
#include "TC_Common.pybindx.hpp"
#include "EndpointInfo.pybindx.hpp"
#include "TC_ProgressTimer.pybindx.hpp"
#include "TC_ProgressTimerU.pybindx.hpp"


using namespace std;
namespace py = pybind11;

static string version()
{
    return "0.0.1";
}

static tars::Communicator* get_communicator()
{
    return tars::Application::getCommunicator().get();
}

static tars::ServantProxy * get_servant_prx(const string & servant_obj)
{
    ServantPrx prx = tars::Application::getCommunicator()->stringToProxy<ServantPrx>(servant_obj);
    return prx.get();
}

PYBIND11_MODULE(kernel, m) {
    m.doc() = "tars python";

    m.def("version", &version, " tarsbind version");
    m.def("communicator", &get_communicator ," tars communicator" , py::return_value_policy::reference );
    m.def("get_servant_prx", &get_servant_prx ," tars servant prx" , py::arg("servant_obj"), py::return_value_policy::reference );
    
    register_TC_Option_class(m);
    register_Application_class(m);
    register_ServantProxy_class(m);
    register_ServantProxyCallback_class(m);
    register_Communicator_class(m);
    register_Current_class(m);
//    register_BasePacket_class(m);
    register_RequestPacket_class(m);
    register_ResponsePacket_class(m);
    register_ReqMessage_class(m);
    register_Servant_class(m);
    register_Helper_class(m);
    register_Logger_class(m);
    register_TC_Config_class(m);
    register_ServerConfig_class(m);
    register_EndpointInfo_class(m);
    register_TC_Endpoint_class(m);
    register_TC_Timer_class(m);
    register_TC_Common_class(m);
    register_TC_ProgressTimer_class(m);
    register_TC_ProgressTimerU_class(m);
}

