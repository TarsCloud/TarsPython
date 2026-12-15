#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>

#include "servant/Servant.h"
#include "Servant.pybindx.hpp"


using namespace tars;
namespace py = pybind11;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

class Servant_Overloads : public tars::Servant{
public:
    void initialize() override {
        if (_firstInit.test_and_set())
        {
            return;
        }
        PYBIND11_OVERLOAD_PURE(
            void,
            Servant,
            initialize,
            );
    }
    void destroy() override {
        if (_firstDestory.test_and_set())
        {
            return;
        }
        PYBIND11_OVERLOAD_PURE(
            void,
            Servant,
            destroy,
            );
    }
    int dispatch(tars::CurrentPtr current, std::vector<char> & buffer) override {
        PYBIND11_OVERLOAD(
            int,
            Servant,
            dispatch,
            current, 
            buffer);
    }

    int onDispatch(tars::CurrentPtr current, tars::BufferWrapper * bufferWrapper) override {
//        LOG_CONSOLE_DEBUG << " before on dispatch wrapper, current addr:" << current.get()<<",uid:" <<current->getUId()<<endl;
        py::gil_scoped_acquire acquire;
        PYBIND11_OVERLOAD(
                int,
                Servant,
                onDispatch,
                current,
                bufferWrapper
                );
    }
    
    int doRequest(tars::CurrentPtr current, std::vector<char > & buffer) override {
        PYBIND11_OVERLOAD(
            int,
            Servant,
            doRequest,
            current, 
            buffer);
    }
    int doResponse(tars::ReqMessagePtr resp) override {
        PYBIND11_OVERLOAD(
            int,
            Servant,
            doResponse,
            resp);
    }
    int doResponseException(tars::ReqMessagePtr resp) override {
        PYBIND11_OVERLOAD(
            int,
            Servant,
            doResponseException,
            resp);
    }
    int doResponseNoRequest(tars::ReqMessagePtr resp) override {
        PYBIND11_OVERLOAD(
            int,
            Servant,
            doResponseNoRequest,
            resp);
    }
    int doCustomMessage(bool bExpectIdle) override {
        PYBIND11_OVERLOAD(
            int,
            Servant,
            doCustomMessage,
            bExpectIdle);
    }
    int doCustomMessage() override {
        PYBIND11_OVERLOAD(
            int,
            Servant,
            doCustomMessage,
            );
    }
    int doClose(tars::CurrentPtr current) override {
        PYBIND11_OVERLOAD(
            int,
            Servant,
            doClose,
            current);
    }

protected:
    atomic_flag _firstInit { false };
    atomic_flag _firstDestory { false };
};

void register_Servant_class(py::module &m){

py::class_<tars::BufferWrapper>(m, "BufferWrapper")
        .def(py::init< >())
        .def("__len__", [](tars::BufferWrapper & self) { return self.buffer.size(); })
        .def("__repr__", [](tars::BufferWrapper & self) {
            return  tars::TC_Common::bin2str( self.buffer.data(),self.buffer.size());
        })
        .def("assign", [](tars::BufferWrapper & self , const py::bytes & bytes){
            py::buffer_info info(py::buffer(bytes).request());
            const char *data = reinterpret_cast<const char *>(info.ptr);
            size_t length = static_cast<size_t>(info.size);
            vector<char> buf =  std::vector<char>(data, data + length);
            self.buffer.swap(buf);
        })
        ;

py::class_<Servant , Servant_Overloads  , std::unique_ptr<Servant, py::nodelete>  >(m, "Servant")
        .def(py::init< >())
        .def(
            "setName", 
            (void(Servant::*)(std::string const &)) &Servant::setName, 
            " " , py::arg("name") )
        .def(
            "getName", 
            (std::string(Servant::*)() const ) &Servant::getName, 
            " "  )
        .def(
            "setHandle", 
            (void(Servant::*)(tars::TC_EpollServer::Handle *)) &Servant::setHandle,
            " " , py::arg("handle") )
        .def(
            "getHandle", 
            (tars::TC_EpollServer::Handle *(Servant::*)()) &Servant::getHandle,
            " "  )
        .def(
            "initialize", 
            (void(Servant::*)()) &Servant::initialize, 
            " "  )
        .def(
            "destroy", 
            (void(Servant::*)()) &Servant::destroy, 
            " "  )
        .def(
            "dispatch",
            [&](Servant& self, tars::CurrentPtr current)
            {
                std::vector<char > buffer;
                
                auto ret__ = self.dispatch(current, buffer);
                return py::make_tuple(buffer, ret__);
            })
        .def(
            "onDispatch",
            [&](Servant& self, tars::CurrentPtr current)
            {
                std::vector<char > buffer;
                
                auto ret__ = self.onDispatch(current, buffer);
                return py::make_tuple(buffer, ret__);
            })
        .def(
            "doRequest",
            [&](Servant& self, tars::CurrentPtr current)
            {
                std::vector<char > buffer;
                
                auto ret__ = self.doRequest(current, buffer);
                return py::make_tuple(buffer, ret__);
            })
        .def(
            "doResponse", 
            (int(Servant::*)(tars::ReqMessagePtr)) &Servant::doResponse,
            " " , py::arg("resp") )
        .def(
            "doResponseException", 
            (int(Servant::*)(tars::ReqMessagePtr)) &Servant::doResponseException,
            " " , py::arg("resp") )
        .def(
            "doResponseNoRequest", 
            (int(Servant::*)(tars::ReqMessagePtr)) &Servant::doResponseNoRequest,
            " " , py::arg("resp") )
        .def(
            "doCustomMessage", 
            (int(Servant::*)(bool)) &Servant::doCustomMessage, 
            " " , py::arg("bExpectIdle") )
        .def(
            "doCustomMessage", 
            (int(Servant::*)()) &Servant::doCustomMessage, 
            " "  )
        .def(
            "doClose", 
            (int(Servant::*)(tars::CurrentPtr)) &Servant::doClose,
            " " , py::arg("current") )
    ;

}
