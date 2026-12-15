#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "servant/EndpointInfo.h"
#include "EndpointInfo.pybindx.hpp"


namespace py = pybind11;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);
void register_EndpointInfo_class(py::module &m){
py::class_<tars::EndpointInfo  , std::shared_ptr<tars::EndpointInfo >   >(m, "tars::EndpointInfo")
        .def(py::init< >())
        .def(
            "getEndpoint", 
            (::tars::TC_Endpoint const &(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::getEndpoint,
            " "  )
        .def(
            "getEndpoint", 
            (::tars::TC_Endpoint &(tars::EndpointInfo::*)()) &tars::EndpointInfo::getEndpoint,
            " "  )
        .def(
            "cmpDesc", 
            (::std::string const &(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::cmpDesc,
            " "  )
        .def(
            "desc", 
            (::std::string const &(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::desc,
            " "  )
        .def(
            "isTcp", 
            (bool(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::isTcp,
            " "  )
        .def(
            "isSsl", 
            (bool(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::isSsl,
            " "  )
        .def(
            "isUdp", 
            (bool(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::isUdp,
            " "  )
        .def(
            "host", 
            (::std::string const &(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::host,
            " "  )
        .def(
            "port", 
            (::uint16_t(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::port,
            " "  )
        .def(
            "grid", 
            (::int32_t(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::grid,
            " "  )
        .def(
            "qos", 
            (::int32_t(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::qos,
            " "  )
        .def(
            "weight", 
            (int(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::weight,
            " "  )
        .def(
            "getWeightType", 
            (unsigned int(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::getWeightType,
            " "  )
//        .def(
//            "type",
//            (::tars::TC_Endpoint::EType(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::type,
//            " "  )
        .def(
            "setDivision", 
            (::std::string const &(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::setDivision,
            " "  )
        .def(
            "authType", 
            (::tars::TC_Endpoint::AUTH_TYPE(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::authType,
            " "  )
        .def(
            "isIPv6", 
            (bool(tars::EndpointInfo::*)() const ) &tars::EndpointInfo::isIPv6,
            " "  )
    ;

}
