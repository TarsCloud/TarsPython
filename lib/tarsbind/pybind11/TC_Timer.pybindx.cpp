#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "util/tc_timer.h"

#include "TC_Timer.pybindx.hpp"


namespace py = pybind11;
using namespace tars;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

void register_TC_Timer_class(py::module &m)
{
    py::class_<TC_Timer, std::shared_ptr<TC_Timer> >(m, "TC_Timer")
            .def(py::init<>())
            .def(
                    "startTimer",
                    (void (TC_Timer::*)(int)) &TC_Timer::startTimer,
                    " ", py::arg("numThread") = 1)
            .def(
                    "stopTimer",
                    (void (TC_Timer::*)()) &TC_Timer::stopTimer,
                    " ")
            .def(
                    "count",
                    (::size_t(TC_Timer::*)()) &TC_Timer::count,
                    " ")
            .def(
                    "repeatCount",
                    (::size_t(TC_Timer::*)()) &TC_Timer::repeatCount,
                    " ")
            .def(
                    "postAtTime", [](tars::TC_Timer &self,int64_t fireTime, const py::function &pyfunc, const py::object &obj) {
                        auto func = [pyfunc, obj] {
                            py::gil_scoped_acquire acquire;
                            try {
                                pyfunc(obj);
                            }
                            catch (std::exception &e) {
                                cout << "[Exception]" << e.what() << endl;
                            }
                            catch (...) {
                                cout << "[Exception]unknown exception." << endl;
                            }
                        };
                        self.postAtTime(fireTime, func);
                    }
                )
            .def(
                    "postDelayed", [](tars::TC_Timer &self, int64_t delay, const py::function &pyfunc, const py::object &obj) {

//                        if (PyGILState_Check() == 0) {
//                            std::cout << "当前线程未持有 GIL" << std::endl;
//                        } else {
//                            std::cout << "当前线程持有 GIL" << std::endl;
//                        }

                        auto func = [pyfunc, obj] {
                            py::gil_scoped_acquire acquire;
                            try {
                                pyfunc(obj);
                            }
                            catch (std::exception &e) {
                                cout << "[Exception]" << e.what() << endl;
                            }
                            catch (...) {
                                cout << "[Exception]unknown exception." << endl;
                            }
                        };
                        self.postDelayed(delay, func);
                    }
                )

            .def(
                    "postRepeated", [](tars::TC_Timer &self, int64_t repeatTime, bool execNow, const py::function &pyfunc, const py::object &obj) {
                        auto func = [pyfunc, obj] {
                            py::gil_scoped_acquire acquire;
                            try {
                                pyfunc(obj);
                            }
                            catch (std::exception &e) {
                                cout << "[Exception]" << e.what() << endl;
                            }
                            catch (...) {
                                cout << "[Exception]unknown exception." << endl;
                            }
                        };
                        self.postRepeated(repeatTime , execNow,  func);
                    }
                )
            .def(
                    "postCron", [](tars::TC_Timer &self, const string & cronexpr, const py::function &pyfunc, const py::object &obj) {
                        auto func = [pyfunc, obj] {
                            py::gil_scoped_acquire acquire;
                            try {
                                pyfunc(obj);
                            }
                            catch (std::exception &e) {
                                cout << "[Exception]" << e.what() << endl;
                            }
                            catch (...) {
                                cout << "[Exception]unknown exception." << endl;
                            }
                        };
                        self.postCron(cronexpr,  func);
                    }
                )
            .def(
                    "erase",
                    (void (TC_Timer::*)(::int64_t)) &TC_Timer::erase,
                    " ", py::arg("uniqId"))
            .def(
                    "nextTimer",
                    (::int64_t(TC_Timer::*)() const) &TC_Timer::nextTimer,
                    " ")
            .def(
                    "exist",
                    (bool (TC_Timer::*)(::int64_t, bool)) &TC_Timer::exist,
                    " ", py::arg("uniqId"), py::arg("repeat") = false)
            .def(
                    "clear",
                    (void (TC_Timer::*)()) &TC_Timer::clear,
                    " ");
    
}
