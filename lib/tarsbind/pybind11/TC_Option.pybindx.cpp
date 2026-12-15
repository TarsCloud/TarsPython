#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>

#include "util/tc_option.h"
#include "TC_Option.pybindx.hpp"


using namespace tars;
namespace py = pybind11;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);
void register_TC_Option_class(py::module &m){
py::class_<TC_Option  , std::shared_ptr<TC_Option >   >(m, "TC_Option")
        .def(py::init< >())
        .def("decode", 
             [](TC_Option& self, const std::vector<std::string>& args){
                std::vector<char *> c_str;
                c_str.reserve(args.size());
                char *head = (char *)"TC_Option";
                c_str.push_back(head);
                for (auto &s : args)
                {
                    c_str.push_back(const_cast<char *>(s.c_str()));
                }

                 self.decode(c_str.size(), c_str.data());
             })
        .def(
            "decode", 
            (void(TC_Option::*)(char const *)) &TC_Option::decode, 
            " " , py::arg("command") )
        .def(
            "hasParam", 
            (bool(TC_Option::*)(::std::string const &) const ) &TC_Option::hasParam, 
            " " , py::arg("sName") )
        .def(
            "getValue", 
            (::std::string(TC_Option::*)(::std::string const &, ::std::string const &) const ) &TC_Option::getValue, 
            " " , py::arg("sName"), py::arg("def") = "" )
        .def(
            "getMulti", 
            (::std::map<std::basic_string<char>, std::basic_string<char>, std::less<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::basic_string<char> > > > const &(TC_Option::*)() const ) &TC_Option::getMulti, 
            " "  )
        .def(
            "getSingle", 
            (::std::vector<std::basic_string<char>, std::allocator<std::basic_string<char> > > const &(TC_Option::*)() const ) &TC_Option::getSingle, 
            " "  )
        .def(
            "getMulti", 
            (::std::map<std::basic_string<char>, std::basic_string<char>, std::less<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::basic_string<char> > > > &(TC_Option::*)()) &TC_Option::getMulti, 
            " "  )
        .def(
            "getSingle", 
            (::std::vector<std::basic_string<char>, std::allocator<std::basic_string<char> > > &(TC_Option::*)()) &TC_Option::getSingle, 
            " "  )
    ;

}
