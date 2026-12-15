#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "servant/Communicator.h"
#include "servant/CommunicatorEpoll.h"
#include "Communicator.pybindx.hpp"


namespace py = pybind11;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

void register_Communicator_class(py::module &m)
{
py::class_<Communicator  , std::shared_ptr<tars::Communicator >   >(m, "Communicator")
        
//        .def("getComm",&get_global_communicator," "  , py::return_value_policy::reference )
        .def(
            "getCommunicatorEpollNum", 
            (::size_t(Communicator::*)()) &Communicator::getCommunicatorEpollNum, 
            " "  )
        .def(
            "getCommunicatorEpoll", 
            (::std::shared_ptr<tars::CommunicatorEpoll> const &(Communicator::*)(::size_t)) &Communicator::getCommunicatorEpoll,
            " " , py::arg("iNum") )
        .def(
            "getAllCommunicatorEpoll", 
            (::std::vector<std::shared_ptr<tars::CommunicatorEpoll>, std::allocator<std::shared_ptr<tars::CommunicatorEpoll> > >(Communicator::*)()) &Communicator::getAllCommunicatorEpoll,
            " "  )
        .def(
            "getProperty", 
            (::std::string(Communicator::*)(::std::string const &, ::std::string const &)) &Communicator::getProperty, 
            " " , py::arg("name"), py::arg("dft") = "" )
        .def(
            "setProperty", 
            (void(Communicator::*)( std::map<std::string,std::string> const &)) &Communicator::setProperty,
            " " , py::arg("properties") )
        .def(
            "setProperty", 
            (void(Communicator::*)(::std::string const &, ::std::string const &)) &Communicator::setProperty, 
            " " , py::arg("name"), py::arg("value") )
        .def(
            "setProperty",
            [&](Communicator& self, std::string const & domain)
            {
                tars::TC_Config conf;
                
                 self.setProperty(conf, domain);
                return conf;
            })
        .def(
            "getServantProperty", 
            (::std::map<std::basic_string<char>, std::basic_string<char>, std::less<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::basic_string<char> > > >(Communicator::*)(::std::string const &)) &Communicator::getServantProperty, 
            " " , py::arg("sObj") )
        .def(
            "setServantProperty", 
            (void(Communicator::*)(::std::string const &, ::std::string const &, ::std::string const &)) &Communicator::setServantProperty, 
            " " , py::arg("sObj"), py::arg("name"), py::arg("value") )
        .def(
            "getServantProperty", 
            (::std::string(Communicator::*)(::std::string const &, ::std::string const &)) &Communicator::getServantProperty, 
            " " , py::arg("sObj"), py::arg("name") )
        .def(
            "getStatReport", 
            (::tars::StatReport *(Communicator::*)()) &Communicator::getStatReport,
            " "  )
        .def(
            "reloadProperty",
            [&](Communicator& self)
            {
                std::basic_string<char, std::char_traits<char>, std::allocator<char> > sResult;
                
                auto ret__ = self.reloadProperty(sResult);
                return py::make_tuple(sResult, ret__);
            })
        .def(
            "reloadLocator", 
            (void(Communicator::*)()) &Communicator::reloadLocator, 
            " "  )
        .def(
            "getEndpoint", 
            (::std::vector<tars::TC_Endpoint, std::allocator<tars::TC_Endpoint> >(Communicator::*)(::std::string const &)) &Communicator::getEndpoint,
            " " , py::arg("objName") )
        .def(
            "getEndpoint4All", 
            (::std::vector<tars::TC_Endpoint, std::allocator<tars::TC_Endpoint> >(Communicator::*)(::std::string const &)) &Communicator::getEndpoint4All,
            " " , py::arg("objName") )
        .def(
            "terminate", 
            (void(Communicator::*)()) &Communicator::terminate, 
            " "  )
        .def(
            "getTimeoutLogFlag", 
            (bool(Communicator::*)()) &Communicator::getTimeoutLogFlag, 
            " "  )
        .def(
            "getMinTimeout", 
            (::int64_t(Communicator::*)()) &Communicator::getMinTimeout, 
            " "  )
        .def(
            "getKeepAliveInterval", 
            (::int64_t(Communicator::*)()) &Communicator::getKeepAliveInterval, 
            " "  )
        .def(
            "getResourcesInfo", 
            (::std::string(Communicator::*)()) &Communicator::getResourcesInfo, 
            " "  )
        .def(
            "isTerminating", 
            (bool(Communicator::*)()) &Communicator::isTerminating, 
            " "  )

        .def(
            "stringToProxy",[&](Communicator& self, ServantProxy * proxy ,const string & servantObj){
                    string setName = "";
                    self.setServantProxy(proxy,servantObj, setName, true);
                    return proxy;
                }
            )
    ;

}
