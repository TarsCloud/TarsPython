#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "ReqMessage.pybindx.hpp"
#include "servant/Message.h"
#include "servant/ServantProxy.h"


namespace py = pybind11;
//using ReqMessage=tars::ReqMessage ;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

void register_ReqMessage_class(py::module &m){
py::class_<ReqMessage  >(m, "ReqMessage")
        .def(py::init< >())
        .def_readwrite("eStatus", &ReqMessage::eStatus)
        .def_readwrite("eType", &ReqMessage::eType)
        .def_readwrite("bFromRpc", &ReqMessage::bFromRpc)
        .def_readwrite("request", &ReqMessage::request)
        .def_readwrite("response", &ReqMessage::response)
//        .def_readwrite("sReqData", &ReqMessage::sReqData)
        .def_readwrite("callback", &ReqMessage::callback)
//        .def_readwrite("proxy", &ReqMessage::proxy)
//        .def_readwrite("pObjectProxy", &ReqMessage::pObjectProxy)
//        .def_readwrite("adapter", &ReqMessage::adapter)
//        .def_readwrite("pMonitor", &ReqMessage::pMonitor)
        .def_readwrite("iBeginTime", &ReqMessage::iBeginTime)
        .def_readwrite("iEndTime", &ReqMessage::iEndTime)
        .def_readwrite("bPush", &ReqMessage::bPush)
//        .def_readwrite("bTraceCall", &ReqMessage::bTraceCall)
        .def_readwrite("sTraceKey", &ReqMessage::sTraceKey)
        .def_readwrite("sched", &ReqMessage::sched)
        .def_readwrite("iCoroId", &ReqMessage::iCoroId)
//        .def_readwrite("deconstructor", &ReqMessage::deconstructor)
//        .def_readwrite("data", &ReqMessage::data)
//        .def(
//            "init",
//            (void(ReqMessage::*)(tars::ReqMessage::CallType, ::tars::ServantProxy *)) &ReqMessage::init,
//            " " , py::arg("eCallType"), py::arg("proxy") )
    ;
    
//    py::class_<tars::ReqMessagePtr  >(m, "ReqMessagePtr")
//
//            .def("data",&tars::ReqMessagePtr::get," " ,py::return_value_policy::reference )
//            ;
}
