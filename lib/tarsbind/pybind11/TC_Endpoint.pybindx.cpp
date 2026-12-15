#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "util/tc_clientsocket.h"
#include "TC_Endpoint.pybindx.hpp"


namespace py = pybind11;
using namespace tars;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

void register_TC_Endpoint_class(py::module &m){
py::class_<TC_Endpoint  , std::shared_ptr<TC_Endpoint >   >(m, "TC_Endpoint")
        .def(py::init< >())
        .def(
            "setHost", 
            (void(TC_Endpoint::*)(std::string const &)) &TC_Endpoint::setHost, 
            " " , py::arg("host") )
        .def(
            "getHost", 
            (std::string const &(TC_Endpoint::*)() const ) &TC_Endpoint::getHost, 
            " "  )
        .def(
            "setPort", 
            (void(TC_Endpoint::*)(int)) &TC_Endpoint::setPort, 
            " " , py::arg("port") )
        .def(
            "getPort", 
            (int(TC_Endpoint::*)() const ) &TC_Endpoint::getPort, 
            " "  )
        .def(
            "setTimeout", 
            (void(TC_Endpoint::*)(int)) &TC_Endpoint::setTimeout, 
            " " , py::arg("timeout") )
        .def(
            "getTimeout", 
            (int(TC_Endpoint::*)() const ) &TC_Endpoint::getTimeout, 
            " "  )
        .def(
            "isTcp", 
            (bool(TC_Endpoint::*)() const ) &TC_Endpoint::isTcp, 
            " "  )
        .def(
            "isSSL", 
            (bool(TC_Endpoint::*)() const ) &TC_Endpoint::isSSL, 
            " "  )
        .def(
            "isUdp", 
            (bool(TC_Endpoint::*)() const ) &TC_Endpoint::isUdp, 
            " "  )
        .def(
            "setType", 
            (void(TC_Endpoint::*)(tars::TC_Endpoint::EType)) &TC_Endpoint::setType,
            " " , py::arg("type") )
        .def(
            "getType", 
            (tars::TC_Endpoint::EType(TC_Endpoint::*)() const ) &TC_Endpoint::getType,
            " "  )
        .def(
            "getGrid", 
            (int(TC_Endpoint::*)() const ) &TC_Endpoint::getGrid, 
            " "  )
        .def(
            "setGrid", 
            (void(TC_Endpoint::*)(int)) &TC_Endpoint::setGrid, 
            " " , py::arg("grid") )
        .def(
            "getQos", 
            (int(TC_Endpoint::*)() const ) &TC_Endpoint::getQos, 
            " "  )
        .def(
            "setQos", 
            (void(TC_Endpoint::*)(int)) &TC_Endpoint::setQos, 
            " " , py::arg("qos") )
        .def(
            "getWeight", 
            (int(TC_Endpoint::*)() const ) &TC_Endpoint::getWeight, 
            " "  )
        .def(
            "setWeight", 
            (void(TC_Endpoint::*)(int)) &TC_Endpoint::setWeight, 
            " " , py::arg("weight") )
        .def(
            "getWeightType", 
            (unsigned int(TC_Endpoint::*)() const ) &TC_Endpoint::getWeightType, 
            " "  )
        .def(
            "setWeightType", 
            (void(TC_Endpoint::*)(unsigned int)) &TC_Endpoint::setWeightType, 
            " " , py::arg("weighttype") )
        //.def(
        //    "isUnixLocal", 
        //    (bool(TC_Endpoint::*)() const ) &TC_Endpoint::isUnixLocal, 
        //    " "  )
        .def(
            "isIPv6", 
            (bool(TC_Endpoint::*)() const ) &TC_Endpoint::isIPv6, 
            " "  )
        .def(
            "getAuthType", 
            (tars::TC_Endpoint::AUTH_TYPE(TC_Endpoint::*)() const ) &TC_Endpoint::getAuthType,
            " "  )
        .def(
            "setAuthType", 
            (void(TC_Endpoint::*)(tars::TC_Endpoint::AUTH_TYPE)) &TC_Endpoint::setAuthType,
            " " , py::arg("type") )
        .def(
            "toString", 
            (std::string(TC_Endpoint::*)() const ) &TC_Endpoint::toString, 
            " "  )
        .def(
            "parse", 
            (void(TC_Endpoint::*)(std::string const &)) &TC_Endpoint::parse, 
            " " , py::arg("desc") )
        .def_static(
            "sepEndpoint", 
            (std::vector< string  >(*)(std::string const &)) &TC_Endpoint::sepEndpoint,
            " " , py::arg("sEndpoints") )
    ;

}
