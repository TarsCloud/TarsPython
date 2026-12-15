#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>

#include "Current.pybindx.hpp"
#include "servant/Current.h"
#include "servant/Global.h"

//PYBIND11_MAKE_OPAQUE(std::vector<int>)

using namespace tars;
namespace py = pybind11;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

static tars::Current createCurrent() { return tars::Current(nullptr); }

void register_Current_class(py::module &m){

//############## current #########
py::class_<Current  , std::shared_ptr<Current >   >(m, "Current")
        .def(py::init< >(&createCurrent ))
        .def(
            "getIp", 
            (std::string const &(Current::*)() const ) &Current::getIp, 
            " "  )
        .def(
            "getHostName", 
            (std::string const &(Current::*)() const ) &Current::getHostName, 
            " "  )
        .def(
            "getPort", 
            (int(Current::*)() const ) &Current::getPort, 
            " "  )
        .def(
            "getUId", 
            (::uint32_t(Current::*)() const ) &Current::getUId, 
            " "  )
        .def(
            "getFd", 
            (int(Current::*)() const ) &Current::getFd, 
            " "  )
        .def(
            "isResponse", 
            (bool(Current::*)() const ) &Current::isResponse, 
            " "  )
        .def(
            "setCloseType", 
            (void(Current::*)(int)) &Current::setCloseType, 
            " " , py::arg("type") )
        .def(
            "getCloseType", 
            (int(Current::*)() const ) &Current::getCloseType, 
            " "  )
        .def(
            "setResponse", 
            (void(Current::*)(bool)) &Current::setResponse, 
            " " , py::arg("value") )
        .def(
            "setResponseContext", 
            (void(Current::*)(std::map<std::basic_string<char>, std::basic_string<char>, std::less<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::basic_string<char> > > > const &)) &Current::setResponseContext, 
            " " , py::arg("context") )
        .def(
            "getResponseContext", 
            (std::map<std::basic_string<char>, std::basic_string<char>, std::less<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::basic_string<char> > > > const &(Current::*)() const ) &Current::getResponseContext, 
            " "  )
        .def(
            "close", 
            (void(Current::*)()) &Current::close, 
            " "  )
//        .def(
//            "getRequestBuffer",
//            (std::vector<char> const &(Current::*)() const ) &Current::getRequestBuffer,
//            " "  )
        .def("getRequestBuffer",[](Current & self){
                    return py::bytes(self.getRequestBuffer().data(), self.getRequestBuffer().size() );
                }
                )
        .def(
            "getServantName", 
            (std::string(Current::*)() const ) &Current::getServantName, 
            " "  )
        .def(
            "getRequestVersion", 
            (short int(Current::*)() const ) &Current::getRequestVersion, 
            " "  )
        .def(
            "getContext", 
            (std::map<std::basic_string<char>, std::basic_string<char>, std::less<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::basic_string<char> > > > &(Current::*)()) &Current::getContext, 
            " "  )
        .def(
            "getRequestStatus", 
            (std::map<std::basic_string<char>, std::basic_string<char>, std::less<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::basic_string<char> > > > const &(Current::*)() const ) &Current::getRequestStatus, 
            " "  )
        .def(
            "getFuncName", 
            (std::string(Current::*)() const ) &Current::getFuncName, 
            " "  )
        .def(
            "getRequestId", 
            (::uint32_t(Current::*)() const ) &Current::getRequestId, 
            " "  )
        .def(
            "getPacketType", 
            (char(Current::*)() const ) &Current::getPacketType, 
            " "  )
        .def(
            "getMessageType", 
            (::tars::Int32(Current::*)() const ) &Current::getMessageType,
            " "  )
        .def(
            "getRecvTime", 
            (::timeval(Current::*)() const ) &Current::getRecvTime, 
            " "  )
        .def(
            "sendResponse",
            [&](Current& self,int iRet, const py::bytes &  bytes)
            {
//                LOG_CONSOLE_DEBUG << " current addr:" <<  &self << ",ref:" << self.getRef() <<endl;
                py::buffer_info info(py::buffer(bytes).request());
                const char *data = reinterpret_cast<const char *>(info.ptr);
                size_t length = static_cast<size_t>(info.size);
                vector<char> buf =  std::vector<char>(data, data + length);
                self.sendResponse (iRet , buf);
    
//                LOG_CONSOLE_DEBUG << "after tcp send current addr:" <<  &self << ",ref:" << self.getRef() <<endl;
            })
        .def(
            "sendPushResponse",
            [&](Current& self,int iRet, const string &funcName , const py::bytes &  bytes)
            {
                py::buffer_info info(py::buffer(bytes).request());
                const char *data = reinterpret_cast<const char *>(info.ptr);
                size_t length = static_cast<size_t>(info.size);
                vector<char> buf =  std::vector<char>(data, data + length);
                self.sendPushResponse(iRet , funcName , buf);
            })
        .def(
            "isTraced", 
            (bool(Current::*)() const ) &Current::isTraced, 
            " "  )
        .def(
            "getTraceKey", 
            (std::string(Current::*)() const ) &Current::getTraceKey, 
            " "  )
        .def(
            "connectionExists", 
            (bool(Current::*)() const ) &Current::connectionExists, 
            " "  )
    ;
    
//-------------- current ptr ------------------------------------
//    py::class_<tars::CurrentPtr  >(m, "CurrentPtr")
//            .def(py::init< >(&createCurrentPtr ))
//            .def("data",&tars::CurrentPtr::get," " ,py::return_value_policy::reference )
//            ;
}
