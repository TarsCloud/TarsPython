#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "servant/ServantProxy.h"
#include "ServantProxyCallback.pybindx.hpp"


namespace py = pybind11;

//PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);
PYBIND11_DECLARE_HOLDER_TYPE(T, tars::TC_AutoPtr<T>);

//typedef tars::ServantProxyCallback ServantProxyCallback;
//typedef std::string const & _std_stringconstRef;
//
////pybind11::detail::clear_instance
//class ServantProxyCallback_Overloads : public ServantProxyCallback{
//    public:
//    using ServantProxyCallback::ServantProxyCallback;
//    std::string const & getType() override {
//        PYBIND11_OVERLOAD(
//            _std_stringconstRef,
//            ServantProxyCallback,
//            getType,
//            );
//    }
//    void setType(std::string const & type) override {
//        PYBIND11_OVERLOAD(
//            void,
//            ServantProxyCallback,
//            setType,
//            type);
//    }
//    int onDispatch(::tars::ReqMessagePtr msg) override {
//        PYBIND11_OVERLOAD_PURE(
//            int,
//            ServantProxyCallback,
//            onDispatch,
//            *(msg.get()));
//    }
//    void onClose() override {
//        PYBIND11_OVERLOAD(
//            void,
//            ServantProxyCallback,
//            onClose,
//            );
//    }
//    void onClose(::tars::TC_Endpoint const & ep) override {
//        PYBIND11_OVERLOAD(
//            void,
//            ServantProxyCallback,
//            onClose,
//            ep);
//    }
//    void onConnect(::tars::TC_Endpoint const & ep) override {
//        PYBIND11_OVERLOAD(
//            void,
//            ServantProxyCallback,
//            onConnect,
//            ep);
//    }
//
//};
//void register_ServantProxyCallback_class(py::module &m){
////py::class_<ServantProxyCallback , ServantProxyCallback_Overloads , std::unique_ptr<ServantProxyCallback, py::nodelete>  >
//py::class_<ServantProxyCallback , ServantProxyCallback_Overloads , tars::TC_AutoPtr<ServantProxyCallback>  >(m, "ServantProxyCallback")
//        .def(py::init< >())
//        .def(
//            "setServantPrx",
//            (void(ServantProxyCallback::*)(::tars::ServantPrx const &)) &ServantProxyCallback::setServantPrx,
//            " " , py::arg("prx") )
//        .def(
//            "getType",
//            (std::string const &(ServantProxyCallback::*)()) &ServantProxyCallback::getType,
//            " "  )
//        .def(
//            "setType",
//            (void(ServantProxyCallback::*)(std::string const &)) &ServantProxyCallback::setType,
//            " " , py::arg("type") )
//        .def(
//            "setNetThreadProcess",
//            (void(ServantProxyCallback::*)(bool)) &ServantProxyCallback::setNetThreadProcess,
//            " " , py::arg("bNetThreadProcess") )
//        .def(
//            "getNetThreadProcess",
//            (bool(ServantProxyCallback::*)()) &ServantProxyCallback::getNetThreadProcess,
//            " "  )
//        .def(
//            "dispatch",
//            (int(ServantProxyCallback::*)(::tars::ReqMessagePtr)) &ServantProxyCallback::dispatch,
//            " " , py::arg("msg") )
//    ;
//
//
////-------------- current ptr ------------------------------------
////    py::class_<tars::ServantProxyCallbackPtr  >(m, "ServantProxyCallbackPtr")
//////            .def(py::init< >(&createCurrentPtr ))
////            .def("data",&tars::ServantProxyCallbackPtr::get," " ,py::return_value_policy::reference )
////            ;
//
//
//
//}
