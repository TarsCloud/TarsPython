#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "ServantProxy.pybindx.hpp"
#include "servant/ServantProxy.h"


namespace py = pybind11;
using namespace tars;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

class ServantProxyCallback_Overloads : public tars::ServantProxyCallback
{
public:

    void setType(std::string const & type) override {
        PYBIND11_OVERLOAD(
                void,
                ServantProxyCallback,
                setType,
                type);
    }
    int onDispatch(tars::ReqMessagePtr msg) override {
        PYBIND11_OVERLOAD_PURE(
                int,
                ServantProxyCallback,
                onDispatch,
                *(msg.get()));
    }
    void onClose() override {
        PYBIND11_OVERLOAD(
                void,
                ServantProxyCallback,
                onClose,
                         );
    }
    void onClose(tars::TC_Endpoint const & ep) override {
        PYBIND11_OVERLOAD(
                void,
                ServantProxyCallback,
                onClose,
                ep);
    }
    void onConnect(tars::TC_Endpoint const & ep) override {
        PYBIND11_OVERLOAD(
                void,
                ServantProxyCallback,
                onConnect,
                ep);
    }
};
void register_ServantProxyCallback_class(py::module &m){
py::class_<ServantProxyCallback , ServantProxyCallback_Overloads , std::shared_ptr<ServantProxyCallback>  >(m, "ServantProxyCallback")
            .def(py::init< >())
            .def(
                    "setServantPrx",
                    (void(ServantProxyCallback::*)(tars::ServantPrx const &)) &ServantProxyCallback::setServantPrx,
                    " " , py::arg("prx") )
            .def(
                    "getType",
                    (std::string const &(ServantProxyCallback::*)()) &ServantProxyCallback::getType,
                    " "  )
            .def(
                    "setType",
                    (void(ServantProxyCallback::*)(std::string const &)) &ServantProxyCallback::setType,
                    " " , py::arg("type") )
            .def(
                    "setNetThreadProcess",
                    (void(ServantProxyCallback::*)(bool)) &ServantProxyCallback::setNetThreadProcess,
                    " " , py::arg("bNetThreadProcess") )
            .def(
                    "getNetThreadProcess",
                    (bool(ServantProxyCallback::*)()) &ServantProxyCallback::getNetThreadProcess,
                    " "  )
            .def(
                    "dispatch",
                    (int(ServantProxyCallback::*)(tars::ReqMessagePtr)) &ServantProxyCallback::dispatch,
                    " " , py::arg("msg") )
            ;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void register_ServantProxy_class(py::module &m){

py::class_<ServantProxy, std::unique_ptr<ServantProxy, py::nodelete> >(m, "ServantProxy")
        .def(py::init<>())
        .def(
            "tars_endpoints",
            [&](ServantProxy& self)
            {
                std::vector<tars::EndpointInfo > activeEndPoint;
                std::vector<tars::EndpointInfo > inactiveEndPoint;
                
                 self.tars_endpoints(activeEndPoint, inactiveEndPoint);
                return py::make_tuple(activeEndPoint, inactiveEndPoint);
            })
        .def(
            "tars_endpointsAll",
            [&](ServantProxy& self)
            {
                std::vector<tars::EndpointInfo > activeEndPoint;
                std::vector<tars::EndpointInfo > inactiveEndPoint;
                
                 self.tars_endpointsAll(activeEndPoint, inactiveEndPoint);
                return py::make_tuple(activeEndPoint, inactiveEndPoint);
            })
        .def(
            "tars_endpointsBySet",
            [&](ServantProxy& self, std::string const & sName)
            {
                std::vector<tars::EndpointInfo > activeEndPoint;
                std::vector<tars::EndpointInfo > inactiveEndPoint;
                
                 self.tars_endpointsBySet(sName, activeEndPoint, inactiveEndPoint);
                return py::make_tuple(activeEndPoint, inactiveEndPoint);
            })
        .def(
            "tars_endpointsByStation",
            [&](ServantProxy& self, std::string const & sName)
            {
                std::vector<tars::EndpointInfo > activeEndPoint;
                std::vector<tars::EndpointInfo > inactiveEndPoint;
                
                 self.tars_endpointsByStation(sName, activeEndPoint, inactiveEndPoint);
                return py::make_tuple(activeEndPoint, inactiveEndPoint);
            })
        .def(
            "tars_endpoints",
            (std::vector<tars::TC_Endpoint, std::allocator<tars::TC_Endpoint> >(ServantProxy::*)(std::string const &)) &ServantProxy::tars_endpoints,
            " " , py::arg("sStation") )
        .def(
            "tars_endpoints",
            [&](ServantProxy& self, std::string const & sStation)
            {
                std::vector<tars::TC_Endpoint, std::allocator<tars::TC_Endpoint> > vecActive;
                std::vector<tars::TC_Endpoint, std::allocator<tars::TC_Endpoint> > vecInactive;
                
                 self.tars_endpoints(sStation, vecActive, vecInactive);
                return py::make_tuple(vecActive, vecInactive);
            })
//        .def(
//            "tars_getEndpoint",
//            (std::vector<tars::TC_Endpoint, std::allocator<tars::TC_Endpoint> >(ServantProxy::*)()) &ServantProxy::tars_getEndpoint,
//            " "  )
//        .def(
//            "tars_getEndpoint4All",
//            (std::vector<tars::TC_Endpoint, std::allocator<tars::TC_Endpoint> >(ServantProxy::*)()) &ServantProxy::tars_getEndpoint4All,
//            " "  )
        .def(
            "tars_ping",
            (void(ServantProxy::*)()) &ServantProxy::tars_ping,
            " "  )
        .def(
            "tars_async_ping",
            (void(ServantProxy::*)()) &ServantProxy::tars_async_ping,
            " "  )
        .def(
            "tars_set_proxy",
            (void(ServantProxy::*)(::ServantProxy::SERVANT_PROXY, tars::TC_Endpoint const &, std::string const &, std::string const &)) &ServantProxy::tars_set_proxy,
            " " , py::arg("type"), py::arg("ep"), py::arg("user"), py::arg("pass") )
        .def(
            "tars_timeout",
            (void(ServantProxy::*)(int)) &ServantProxy::tars_timeout,
            " " , py::arg("msecond") )
        .def(
            "tars_timeout",
            (int(ServantProxy::*)() const ) &ServantProxy::tars_timeout,
            " "  )
        .def(
            "tars_connect_timeout",
            (int(ServantProxy::*)() const ) &ServantProxy::tars_connect_timeout,
            " "  )
        .def(
            "tars_connect_timeout",
            (void(ServantProxy::*)(int)) &ServantProxy::tars_connect_timeout,
            " " , py::arg("conTimeout") )
        .def(
            "tars_reconnect",
            (void(ServantProxy::*)(int)) &ServantProxy::tars_reconnect,
            " " , py::arg("second") )
        .def(
            "tars_name",
            (std::string const &(ServantProxy::*)() const ) &ServantProxy::tars_name,
            " "  )
        .def(
            "tars_setName",
            (std::string const &(ServantProxy::*)() const ) &ServantProxy::tars_setName,
            " "  )
        .def(
            "tars_full_name",
            (std::string(ServantProxy::*)() const ) &ServantProxy::tars_full_name,
            " "  )
        .def_static(
            "tars_invoke_endpoint",
            (tars::TC_Endpoint(*)()) &ServantProxy::tars_invoke_endpoint,
            " "  )
        .def(
            "tars_connection_serial",
            (void(ServantProxy::*)(int)) &ServantProxy::tars_connection_serial,
            " " , py::arg("connectionSerial") )
        .def(
            "tars_connection_serial",
            (int(ServantProxy::*)() const ) &ServantProxy::tars_connection_serial,
            " "  )
        .def(
            "tars_set_protocol",[](ServantProxy & self , int protocol , int  connectionSerial){
                    self.tars_set_protocol(ServantProxy::SERVANT_PROTOCOL(protocol) , connectionSerial);
            })
//        .def(
//            "tars_set_protocol",
//            (void(ServantProxy::*)(tars::ProxyProtocol const &, int)) &ServantProxy::tars_set_protocol,
//            " " , py::arg("protocol"), py::arg("connectionSerial") = 0 )
//        .def(
//            "tars_get_protocol",
//            (tars::ProxyProtocol const &(ServantProxy::*)() const ) &ServantProxy::tars_get_protocol,
//            " "  )
        .def(
            "tars_open_keepalive",
            (void(ServantProxy::*)(bool)) &ServantProxy::tars_open_keepalive,
            " " , py::arg("keepAlive") )
        .def(
            "tars_open_keepalive",
            (bool(ServantProxy::*)() const ) &ServantProxy::tars_open_keepalive,
            " "  )
        .def(
            "tars_set_sockopt",
            (void(ServantProxy::*)(int, int, void const *, ::SOCKET_LEN_TYPE)) &ServantProxy::tars_set_sockopt,
            " " , py::arg("level"), py::arg("optname"), py::arg("optval"), py::arg("optlen") )
        .def(
            "tars_set_check_timeout",
            (void(ServantProxy::*)(tars::CheckTimeoutInfo const &)) &ServantProxy::tars_set_check_timeout,
            " " , py::arg("checkTimeoutInfo") )
        .def(
            "tars_get_check_timeout",
            (tars::CheckTimeoutInfo(ServantProxy::*)()) &ServantProxy::tars_get_check_timeout,
            " "  )
        .def(
            "tars_hash",
            (::ServantProxy *(ServantProxy::*)(::int64_t)) &ServantProxy::tars_hash,
            " " , py::arg("key") )
        .def(
            "tars_consistent_hash",
            (::ServantProxy *(ServantProxy::*)(::int64_t)) &ServantProxy::tars_consistent_hash,
            " " , py::arg("key") )
        .def(
            "tars_open_trace",
            (::ServantProxy *(ServantProxy::*)(bool)) &ServantProxy::tars_open_trace,
            " " , py::arg("traceParams") = false )
//        .def(
//            "tars_direct",
//            (::ServantProxy *(ServantProxy::*)()) &ServantProxy::tars_direct,
//            " "  )
        .def(
            "tars_clear_hash",
            (void(ServantProxy::*)()) &ServantProxy::tars_clear_hash,
            " "  )
        .def(
            "tars_set_timeout",
            (::ServantProxy *(ServantProxy::*)(int)) &ServantProxy::tars_set_timeout,
            " " , py::arg("msecond") )
        .def(
            "tars_async_timeout",
            (void(ServantProxy::*)(int)) &ServantProxy::tars_async_timeout,
            " " , py::arg("msecond") )
        .def(
            "tars_async_timeout",
            (int(ServantProxy::*)() const ) &ServantProxy::tars_async_timeout,
            " "  )
        .def(
            "tars_update_endpoints",
            (void(ServantProxy::*)(std::set<tars::EndpointInfo, std::less<tars::EndpointInfo> > const &, std::set<tars::EndpointInfo, std::less<tars::EndpointInfo> > const &)) &ServantProxy::tars_update_endpoints,
            " " , py::arg("active"), py::arg("inactive") )
        .def(
            "tars_set_custom_callback",
            (void(ServantProxy::*)(::ServantProxy::custom_callback)) &ServantProxy::tars_set_custom_callback,
            " " , py::arg("callback") )
        .def(
            "tars_enable_callback_hash",
            (void(ServantProxy::*)()) &ServantProxy::tars_enable_callback_hash,
            " "  )
        .def(
            "tars_gen_requestid",
            (::uint32_t(ServantProxy::*)()) &ServantProxy::tars_gen_requestid,
            " "  )
        .def(
            "tars_set_push_callback",
            (void(ServantProxy::*)(tars::ServantProxyCallbackPtr const &)) &ServantProxy::tars_set_push_callback,
            " " , py::arg("cb") )
        .def(
            "tars_get_push_callback",
            (tars::ServantProxyCallbackPtr(ServantProxy::*)()) &ServantProxy::tars_get_push_callback,
            " "  )
        .def(
            "tars_check_timeout_info",
            (tars::CheckTimeoutInfo const &(ServantProxy::*)() const ) &ServantProxy::tars_check_timeout_info,
            " "  )
        .def(
            "tars_rpc_call",
            [&](ServantProxy& self, uint32_t requestId, std::string const & sFuncName, char const * buff, uint32_t len)
            {
                pybind11::gil_scoped_release release;
                tars::ResponsePacket rsp;

                self.rpc_call(requestId, sFuncName, buff, len, rsp);
                return rsp;
            })
        .def(
            "tars_rpc_call_async",
            [&](ServantProxy& self, uint32_t requestId, std::string const & sFuncName, char const * buff, uint32_t len , ServantProxyCallbackPtr  callback )
            {
                pybind11::gil_scoped_release release;
                self.rpc_call_async(requestId,sFuncName, buff,len, callback);
            })
        .def(
            "http_call",
            [&](ServantProxy& self, std::string const & funcName)
            {
                pybind11::gil_scoped_release release;
                std::shared_ptr<tars::TC_HttpRequest> request;
                std::shared_ptr<tars::TC_HttpResponse> response;
                
                self.http_call(funcName, request, response);
                return py::make_tuple(request, response);
            })
        .def(
            "http_call_async",
            [&](ServantProxy& self, std::string const & funcName, tars::HttpCallbackPtr const & cb, bool bCoro)
            {
                pybind11::gil_scoped_release release;
                std::shared_ptr<tars::TC_HttpRequest> request;
                
                 self.http_call_async(funcName, request, cb, bCoro);
                return request;
            })

        .def("tars_invoke",
                [&](ServantProxy& self, int cPacketType, std::string const & sFuncName , py::bytes  bytes, std::map<string,string> const & context)
                {
                    pybind11::gil_scoped_release release;
                    py::buffer_info info(py::buffer(bytes).request());
                    const char* data = reinterpret_cast<const char*>(info.ptr);
                    size_t length = static_cast<size_t>(info.size);
                    vector<char> buf = std::vector<char>(data, data + length);
                    std::map<string,string> status;

                    shared_ptr<ResponsePacket> packet = self.tars_invoke(cPacketType, sFuncName, buf, context,status);
                    return packet;
                })
        .def("tars_invoke_async",
            [](ServantProxy& self, int cPacketType, std::string const & sFuncName,const py::bytes & bytes, const std::map<string,string>  & context,ServantProxyCallbackPtr  callback)
            {
                pybind11::gil_scoped_release release;
                py::buffer_info info(py::buffer(bytes).request());
                const char *data = reinterpret_cast<const char *>(info.ptr);
                size_t length = static_cast<size_t>(info.size);
                vector<char> buf =  std::vector<char>(data, data + length);
                std::map<string,string> status;

                bool bCoro = false;
                ServantProxyCallbackPtr cb = callback;
                self.tars_invoke_async(cPacketType, sFuncName, buf, context,status,  cb, bCoro);
            })
    ;

}
