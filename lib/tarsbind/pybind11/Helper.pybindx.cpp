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

namespace py = pybind11;

static tars::Communicator* get_communicator()
{
    if(tars::Application::getCommunicator().get()) {
        return tars::Application::getCommunicator().get();
    } 
    tars::Application::getCommunicator() = new Communicator();
    return tars::Application::getCommunicator().get();
}

static tars::ServantProxy * get_servant_prx(const string & servant_obj)
{
    ServantPrx prx = get_communicator()->stringToProxy<ServantPrx>(servant_obj);
    return prx.get();
}

class Helper{
public:

};

void register_Helper_class(py::module &m)
{
py::class_<Helper>(m, "Helper")
        .def("communicator", &get_communicator ," tars communicator" , py::return_value_policy::reference )
        .def("get_servant_prx", [](const string & servant_obj){
                return get_servant_prx(servant_obj);
            },py::return_value_policy::reference )
            
//        .def("NOTIFY", [](const string & title, const string & context){
//            TARS_NOTIFY(title,context);
//        })
//        .def("REPORT_COUNT", [](const string & str, int value){
//            tars::TARS_REPORT_COUNT(str,value);
//        })
//        .def("REPORT_SUM", [](const string & str, int value){
//            tars::TARS_REPORT_SUM(str,value);
//        })
//        .def("REPORT_AVG", [](const string & str, int value){
//            tars::TARS_REPORT_AVG(str,value);
//        })
//        .def("REPORT_MAX", [](const string & str, int value){
//            tars::TARS_REPORT_MAX(str,value);
//        })
//        .def("REPORT_MIN", [](const string & str, int value){
//            tars::TARS_REPORT_MIN(str,value);
//        })
//        .def("set_locator", [](const string & locator){
//            get_communicator()->setProperty("locator", locator);
//        } )
        ;
}
