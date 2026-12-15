#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include <pybind11/stl_bind.h>
#include <string>
#include <pybind11/complex.h>
#include "servant/Application.h"
#include "servant/Communicator.h"
#include "util/tc_common.h"
//#include "servant/RemoteReport.h"
#include "servant/RemoteLogger.h"
#include "Logger.pybindx.hpp"


namespace py = pybind11;

class Logger{
public:
};

#define PY_LOG_DEBUG LOG->debug()

void register_Logger_class(py::module &m)
{
py::class_<Logger>(m, "logger")
//        .def(py::init<>())
        .def("roll", [](const string & text ){
            PY_LOG_DEBUG <<text <<endl;
            } )
        .def("roll", [](const py::args & args, const py::kwargs &kwargs  ){
//            return py::make_tuple(args, kwargs);
            string caller = kwargs["caller"].cast<std::string>();;
            string sep = kwargs["sep"].cast<std::string>();;
            
            ostringstream oss;
            for (auto &s : args)
            {
                oss << s << sep;
            }
            PY_LOG_DEBUG  << caller << "|" << oss.str() <<endl;
        } )
        
        .def("day", [](const string & log_name ,const string & text ){
            FDLOG(log_name) << text <<endl;
        } )

        .def("day", [](const string & log_name ,const py::args & args , const py::kwargs &kwargs ){
            string caller = kwargs["caller"].cast<std::string>();;
            string sep = kwargs["sep"].cast<std::string>();;
            ostringstream oss;
            for (auto &s : args)
            {
                oss << s << sep;
            }
            FDLOG(log_name) << caller <<"|" << oss.str() <<endl;
        } )
        ;
}
