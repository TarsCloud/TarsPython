#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "util/tc_config.h"
#include "TC_Config.pybindx.hpp"


using namespace tars;
namespace py = pybind11;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

void register_TC_Config_class(py::module &m){
py::class_<tars::TC_Config  , std::shared_ptr<tars::TC_Config >   >(m, "TC_Config")
        .def(py::init< >())
        .def(py::init<tars::TC_Config const & >(), py::arg("tc"))
        .def(
            "parseFile", 
            (void(TC_Config::*)(std::string const &)) &TC_Config::parseFile,
            " " , py::arg("sFileName") )
        .def(
            "parseString", 
            (void(TC_Config::*)(std::string const &)) &TC_Config::parseString, 
            " " , py::arg("buffer") )
        .def(
            "get", 
            (std::string(TC_Config::*)(std::string const &, std::string const &) const ) &TC_Config::get, 
            " " , py::arg("sName"), py::arg("sDefault") = "" )
        .def(
            "set", 
            (void(TC_Config::*)(std::string const &, std::string const &)) &TC_Config::set, 
            " " , py::arg("sName"), py::arg("value") )
//        .def(
//            "getDomainMap",
//            [&](TC_Config& self, std::string const & path)
//            {
//                std::map<std::string,std::string> m;
//                auto ret__ = self.getDomainMap(path, m);
////                return py::make_tuple( ret__,m);
//                return m;
//            })
        .def(
            "getDomainMap", 
            (std::map<std::string,std::string>(TC_Config::*)(std::string const &) const ) &TC_Config::getDomainMap,
            " " , py::arg("path") )
        .def(
            "getDomainKey", 
            (std::vector<std::string >(TC_Config::*)(std::string const &) const ) &TC_Config::getDomainKey,
            " " , py::arg("path") )
        .def(
            "getDomainLine", 
            (std::vector<std::string >(TC_Config::*)(std::string const &) const ) &TC_Config::getDomainLine,
            " " , py::arg("path") )
//        .def(
//            "getDomainVector",
//            [&](TC_Config& self, std::string const & path)
//            {
//                std::vector<std::string > v;
//
//                auto ret__ = self.getDomainVector(path, v);
//                return py::make_tuple(ret__,v);
//            })
        .def(
            "getDomainVector", 
            (std::vector<std::string >(TC_Config::*)(std::string const &) const ) &TC_Config::getDomainVector,
            " " , py::arg("path") )
        .def(
            "hasDomainVector", 
            (bool(TC_Config::*)(std::string const &) const ) &TC_Config::hasDomainVector, 
            " " , py::arg("path") )
        .def(
            "insertDomain", 
            (int(TC_Config::*)(std::string const &, std::string const &, bool)) &TC_Config::insertDomain, 
            " " , py::arg("sCurDomain"), py::arg("sAddDomain"), py::arg("bCreate") )
        .def(
            "insertDomainParam", 
            (int(TC_Config::*)(std::string const &, std::map<std::string,std::string> const &, bool)) &TC_Config::insertDomainParam,
            " " , py::arg("sCurDomain"), py::arg("m"), py::arg("bCreate") )
        .def(
            "joinConfig", 
            (void(TC_Config::*)(tars::TC_Config const &, bool)) &TC_Config::joinConfig,
            " " , py::arg("cf"), py::arg("bUpdate") )
        .def(
            "tostr", 
            (std::string(TC_Config::*)() const ) &TC_Config::tostr, 
            " "  )
    ;

}
