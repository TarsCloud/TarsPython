#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "util/tc_clientsocket.h"
#include "TC_Exception.pybindx.hpp"


namespace py = pybind11;
using namespace tars;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

void register_TC_Exception_class(py::module &m){
py::class_<TC_Exception  , std::shared_ptr<TC_Exception >   >(m, "TC_Exception")
        .def(py::init<const string & >(), py::arg("buffer"))
        .def(py::init<const string &, int >(), py::arg("buffer"), py::arg("err"))
        .def(
            "what", 
            (const char*(TC_Exception::*)() const ) &TC_Exception::what, 
            " "  )
        .def(
            "getErrCode", 
            (int (TC_Exception::*)() ) &TC_Exception::getErrCode, 
            " "  )
        .def_static(
            "parseError", 
            (string(*)(int)) &TC_Exception::parseError,
            " " , py::arg("err") )
        .def_static(
            "getSystemCode", 
            (int(*)()) &TC_Exception::getSystemCode,
            " "  )
        .def_static(
            "getSystemError", 
            (string(*)()) &TC_Exception::getSystemError,
            " "  )
    ;

}
