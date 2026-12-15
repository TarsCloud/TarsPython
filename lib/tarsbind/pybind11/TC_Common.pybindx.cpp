#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "util/tc_common.h"
#include "TC_Common.pybindx.hpp"


using namespace tars;
namespace py = pybind11;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);

void register_TC_Common_class(py::module &m){
py::class_<TC_Common  , std::shared_ptr<TC_Common >   >(m, "TC_Common")
        .def(py::init< >())
        .def_property_readonly_static("_EPSILON_FLOAT", 
                        [](py::object /* self */) { return TC_Common::_EPSILON_FLOAT; })
        .def_property_readonly_static("_EPSILON_DOUBLE", 
                        [](py::object /* self */) { return TC_Common::_EPSILON_DOUBLE; })
        .def_property_readonly_static("ONE_DAY_MS", 
                        [](py::object /* self */) { return TC_Common::ONE_DAY_MS; })
        .def_property_readonly_static("ONE_HOUR_MS", 
                        [](py::object /* self */) { return TC_Common::ONE_HOUR_MS; })
        .def_property_readonly_static("ONE_MIN_MS", 
                        [](py::object /* self */) { return TC_Common::ONE_MIN_MS; })
        .def_property_readonly_static("ONE_DAY_SEC", 
                        [](py::object /* self */) { return TC_Common::ONE_DAY_SEC; })
        .def_static(
            "sleep", 
            (void(*)(::uint32_t)) &TC_Common::sleep, 
            " " , py::arg("sec") )
        .def_static(
            "msleep", 
            (void(*)(::uint32_t)) &TC_Common::msleep, 
            " " , py::arg("ms") )
        .def_static(
            "equal", 
            (bool(*)(double, double, double)) &TC_Common::equal, 
            " " , py::arg("x"), py::arg("y"), py::arg("epsilon") = tars::TC_Common::_EPSILON_DOUBLE )
        .def_static(
            "equal", 
            (bool(*)(double, double, float)) &TC_Common::equal, 
            " " , py::arg("x"), py::arg("y"), py::arg("epsilon") )
        .def_static(
            "equal", 
            (bool(*)(float, float, float)) &TC_Common::equal, 
            " " , py::arg("x"), py::arg("y"), py::arg("epsilon") = tars::TC_Common::_EPSILON_FLOAT )
        .def_static(
            "equal", 
            (bool(*)(float, float, double)) &TC_Common::equal, 
            " " , py::arg("x"), py::arg("y"), py::arg("epsilon") )
        .def_static(
            "equal", 
            (bool(*)(std::vector<double, std::allocator<double> > const &, std::vector<double, std::allocator<double> > const &, double)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") = tars::TC_Common::_EPSILON_DOUBLE )
        .def_static(
            "equal", 
            (bool(*)(std::vector<double, std::allocator<double> > const &, std::vector<double, std::allocator<double> > const &, float)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") )
        .def_static(
            "equal", 
            (bool(*)(std::vector<float, std::allocator<float> > const &, std::vector<float, std::allocator<float> > const &, float)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") = tars::TC_Common::_EPSILON_FLOAT )
        .def_static(
            "equal", 
            (bool(*)(std::vector<float, std::allocator<float> > const &, std::vector<float, std::allocator<float> > const &, double)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") )
        .def_static(
            "equal", 
            (bool(*)(std::set<double, std::less<double>, std::allocator<double> > const &, std::set<double, std::less<double>, std::allocator<double> > const &, double)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") = tars::TC_Common::_EPSILON_DOUBLE )
        .def_static(
            "equal", 
            (bool(*)(std::set<double, std::less<double>, std::allocator<double> > const &, std::set<double, std::less<double>, std::allocator<double> > const &, float)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") )
        .def_static(
            "equal", 
            (bool(*)(std::set<float, std::less<float>, std::allocator<float> > const &, std::set<float, std::less<float>, std::allocator<float> > const &, float)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") = tars::TC_Common::_EPSILON_FLOAT )
        .def_static(
            "equal", 
            (bool(*)(std::set<float, std::less<float>, std::allocator<float> > const &, std::set<float, std::less<float>, std::allocator<float> > const &, double)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") )
        .def_static(
            "equal", 
            (bool(*)(std::unordered_set<double, std::hash<double>, std::equal_to<double>, std::allocator<double> > const &, std::unordered_set<double, std::hash<double>, std::equal_to<double>, std::allocator<double> > const &, double)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") = tars::TC_Common::_EPSILON_DOUBLE )
        .def_static(
            "equal", 
            (bool(*)(std::unordered_set<double, std::hash<double>, std::equal_to<double>, std::allocator<double> > const &, std::unordered_set<double, std::hash<double>, std::equal_to<double>, std::allocator<double> > const &, float)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") )
        .def_static(
            "equal", 
            (bool(*)(std::unordered_set<float, std::hash<float>, std::equal_to<float>, std::allocator<float> > const &, std::unordered_set<float, std::hash<float>, std::equal_to<float>, std::allocator<float> > const &, float)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") = tars::TC_Common::_EPSILON_FLOAT )
        .def_static(
            "equal", 
            (bool(*)(std::unordered_set<float, std::hash<float>, std::equal_to<float>, std::allocator<float> > const &, std::unordered_set<float, std::hash<float>, std::equal_to<float>, std::allocator<float> > const &, double)) &TC_Common::equal, 
            " " , py::arg("vx"), py::arg("vy"), py::arg("epsilon") )
        .def_static(
            "outfill", 
            (std::string(*)(std::string const &, char, ::size_t, bool)) &TC_Common::outfill, 
            " " , py::arg("s"), py::arg("pad") = ' ', py::arg("n") = 50, py::arg("rightPad") = true )
        .def_static(
            "trim", 
            (std::string(*)(std::string const &, std::string const &, bool)) &TC_Common::trim, 
            " " , py::arg("sStr"), py::arg("s") = " \r\n\t", py::arg("bChar") = true )
        .def_static(
            "trimleft", 
            (std::string(*)(std::string const &, std::string const &, bool)) &TC_Common::trimleft, 
            " " , py::arg("sStr"), py::arg("s") = " \r\n\t", py::arg("bChar") = true )
        .def_static(
            "trimright", 
            (std::string(*)(std::string const &, std::string const &, bool)) &TC_Common::trimright, 
            " " , py::arg("sStr"), py::arg("s") = " \r\n\t", py::arg("bChar") = true )
        .def_static(
            "lower", 
            (std::string(*)(std::string const &)) &TC_Common::lower, 
            " " , py::arg("sString") )
        .def_static(
            "upper", 
            (std::string(*)(std::string const &)) &TC_Common::upper, 
            " " , py::arg("sString") )
        .def_static(
            "isdigit", 
            (bool(*)(std::string const &)) &TC_Common::isdigit, 
            " " , py::arg("sInput") )
        .def_static(
            "str2tm",
            [&](TC_Common& self, std::string const & sString, std::string const & sFormat)
            {
                tm stTm;
                
                auto ret__ = self.str2tm(sString, sFormat, stTm);
                return py::make_tuple(stTm, ret__);
            })
        .def_static(
            "strgmt2tm",
            [&](TC_Common& self, std::string const & sString)
            {
                tm stTm;
                
                auto ret__ = self.strgmt2tm(sString, stTm);
                return py::make_tuple(stTm, ret__);
            })
        .def_static(
            "str2time", 
            (::time_t(*)(std::string const &, std::string const &)) &TC_Common::str2time, 
            " " , py::arg("sString"), py::arg("sFormat") = "%Y%m%d%H%M%S" )
        .def_static(
            "tm2str", 
            (std::string(*)(::tm const &, std::string const &)) &TC_Common::tm2str, 
            " " , py::arg("stTm"), py::arg("sFormat") = "%Y%m%d%H%M%S" )
        .def_static(
            "tm2str", 
            (std::string(*)(::time_t const &, std::string const &)) &TC_Common::tm2str, 
            " " , py::arg("t"), py::arg("sFormat") = "%Y%m%d%H%M%S" )
        .def_static(
            "tm2time",
            [&](TC_Common& self, time_t const & t)
            {
                tm tt;
                
                 self.tm2time(t, tt);
                return tt;
            })
        .def_static(
            "tm2tm",
            [&](TC_Common& self, time_t const & t)
            {
                tm stTm;
                
                 self.tm2tm(t, stTm);
                return stTm;
            })
        .def_static(
            "gettimeofday",
            [&](TC_Common& self)
            {
                timeval tv;
                
                auto ret__ = self.gettimeofday(tv);
                return py::make_tuple(tv, ret__);
            })
        .def_static(
            "now2str", 
            (std::string(*)(std::string const &)) &TC_Common::now2str, 
            " " , py::arg("sFormat") = "%Y%m%d%H%M%S" )
        .def_static(
            "now2msstr", 
            (std::string(*)()) &TC_Common::now2msstr, 
            " "  )
        .def_static(
            "ms2str", 
            (std::string(*)(::int64_t)) &TC_Common::ms2str, 
            " " , py::arg("ms") )
        .def_static(
            "tm2GMTstr", 
            (std::string(*)(::tm const &)) &TC_Common::tm2GMTstr, 
            " " , py::arg("stTm") )
        .def_static(
            "tm2GMTstr", 
            (std::string(*)(::time_t const &)) &TC_Common::tm2GMTstr, 
            " " , py::arg("t") )
        .def_static(
            "now2GMTstr", 
            (std::string(*)()) &TC_Common::now2GMTstr, 
            " "  )
        .def_static(
            "nowdate2str", 
            (std::string(*)()) &TC_Common::nowdate2str, 
            " "  )
        .def_static(
            "nowtime2str", 
            (std::string(*)()) &TC_Common::nowtime2str, 
            " "  )
        .def_static(
            "now2ms", 
            (::int64_t(*)()) &TC_Common::now2ms, 
            " "  )
        .def_static(
            "now2us", 
            (::int64_t(*)()) &TC_Common::now2us, 
            " "  )
        .def_static(
            "bin2str", 
            (std::string(*)(void const *, ::size_t, std::string const &, ::size_t)) &TC_Common::bin2str, 
            " " , py::arg("buf"), py::arg("len"), py::arg("sSep") = "", py::arg("lines") = 0 )
        .def_static(
            "bin2str", 
            (std::string(*)(std::string const &, std::string const &, ::size_t)) &TC_Common::bin2str, 
            " " , py::arg("sBinData"), py::arg("sSep") = "", py::arg("lines") = 0 )
        .def_static(
            "str2bin", 
            (int(*)(char const *, unsigned char *, int)) &TC_Common::str2bin, 
            " " , py::arg("psAsciiData"), py::arg("sBinData"), py::arg("iBinSize") )
        .def_static(
            "str2bin", 
            (std::string(*)(std::string const &, std::string const &, ::size_t)) &TC_Common::str2bin, 
            " " , py::arg("sBinData"), py::arg("sSep") = "", py::arg("lines") = 0 )
        .def_static(
            "replace", 
            (std::string(*)(std::string const &, std::string const &, std::string const &)) &TC_Common::replace, 
            " " , py::arg("sString"), py::arg("sSrc"), py::arg("sDest") )
        .def_static(
            "replace", 
            (std::string(*)(std::string const &, std::map<std::string,std::string > const &)) &TC_Common::replace,
            " " , py::arg("sString"), py::arg("mSrcDest") )
        .def_static(
            "matchPeriod", 
            (bool(*)(std::string const &, std::string const &)) &TC_Common::matchPeriod, 
            " " , py::arg("s"), py::arg("pat") )
//        .def_static(
//            "matchPeriod",
//            (bool(*)(int, int, std::string const &)) &TC_Common::matchPeriod,
//            " " , py::arg("lastDate"), py::arg("date"), py::arg("period") )
//        .def_static(
//            "matchPeriod",
//            (bool(*)(std::string const &, std::vector<std::string > const &)) &TC_Common::matchPeriod,
//            " " , py::arg("s"), py::arg("pat") )
        .def_static(
            "isPrimeNumber", 
            (bool(*)(::size_t)) &TC_Common::isPrimeNumber, 
            " " , py::arg("n") )
        //.def_static(
        //    "daemon", 
        //    (void(*)()) &TC_Common::daemon, 
        //    " "  )
        //.def_static(
        //    "ignorePipe", 
        //    (void(*)()) &TC_Common::ignorePipe, 
        //    " "  )
        //.def_static(
        //    "getRandomHexChars", 
        //    (void(*)(char *, unsigned int)) &TC_Common::getRandomHexChars, 
        //    " " , py::arg("p"), py::arg("len") )
        .def_static(
            "x2c", 
            (char(*)(std::string const &)) &TC_Common::x2c, 
            " " , py::arg("sWhat") )
        .def_static(
            "toSize", 
            (::size_t(*)(std::string const &, ::size_t)) &TC_Common::toSize, 
            " " , py::arg("s"), py::arg("iDefaultSize") )
        .def_static(
            "getHostName", 
            (std::string(*)()) &TC_Common::getHostName, 
            " "  )
        .def_static(
            "nextDate", 
            (std::string(*)(std::string const &)) &TC_Common::nextDate, 
            " " , py::arg("sDate") )
        .def_static(
            "prevDate", 
            (std::string(*)(std::string const &)) &TC_Common::prevDate, 
            " " , py::arg("sDate") )
        .def_static(
            "nextDate", 
            (int(*)(int)) &TC_Common::nextDate, 
            " " , py::arg("iDate") )
        .def_static(
            "prevDate", 
            (int(*)(int)) &TC_Common::prevDate, 
            " " , py::arg("iDate") )
        .def_static(
            "nextMonth", 
            (std::string(*)(std::string const &)) &TC_Common::nextMonth, 
            " " , py::arg("sMonth") )
        .def_static(
            "prevMonth", 
            (std::string(*)(std::string const &)) &TC_Common::prevMonth, 
            " " , py::arg("sMonth") )
        .def_static(
            "nextYear", 
            (std::string(*)(std::string const &)) &TC_Common::nextYear, 
            " " , py::arg("sYear") )
        .def_static(
            "prevYear", 
            (std::string(*)(std::string const &)) &TC_Common::prevYear, 
            " " , py::arg("sYear") )
        .def_static(
            "secondsToDateInt", 
            (int(*)(::time_t)) &TC_Common::secondsToDateInt, 
            " " , py::arg("seconds") )
        .def_static(
            "secondsToDateString", 
            (std::string(*)(::time_t)) &TC_Common::secondsToDateString, 
            " " , py::arg("seconds") )
        .def_static(
            "secondsToMondayString", 
            (std::string(*)(::time_t)) &TC_Common::secondsToMondayString, 
            " " , py::arg("seconds") )
        .def_static(
            "secondsToMonthString", 
            (std::string(*)(::time_t)) &TC_Common::secondsToMonthString, 
            " " , py::arg("seconds") )
        .def_static(
            "dateToMs", 
            (::int64_t(*)(std::string const &)) &TC_Common::dateToMs, 
            " " , py::arg("sDate") )
        .def_static(
            "dateToSecond", 
            (::int64_t(*)(std::string const &)) &TC_Common::dateToSecond, 
            " " , py::arg("sDate") )
        .def_static(
            "dateTo", 
            (int(*)(std::string const &, std::string const &)) &TC_Common::dateTo, 
            " " , py::arg("sDate"), py::arg("sPeriod") )
        .def_static(
            "dateToWeekday", 
            (int(*)(std::string const &)) &TC_Common::dateToWeekday, 
            " " , py::arg("sDate") )
        .def_static(
            "dateToWeek", 
            (int(*)(std::string const &)) &TC_Common::dateToWeek, 
            " " , py::arg("sDate") )
        .def_static(
            "dateToMonth", 
            (int(*)(std::string const &)) &TC_Common::dateToMonth, 
            " " , py::arg("sDate") )
        .def_static(
            "dateToSeason", 
            (int(*)(std::string const &)) &TC_Common::dateToSeason, 
            " " , py::arg("sDate") )
        .def_static(
            "dateToHalfYear", 
            (int(*)(std::string const &)) &TC_Common::dateToHalfYear, 
            " " , py::arg("sDate") )
        .def_static(
            "dateToYear", 
            (int(*)(std::string const &)) &TC_Common::dateToYear, 
            " " , py::arg("sDate") )
        .def_static(
            "msToTimeString", 
            (std::string(*)(::int64_t)) &TC_Common::msToTimeString, 
            " " , py::arg("ms") )
        .def_static(
            "timeStringToMs", 
            (::int64_t(*)(std::string const &)) &TC_Common::timeStringToMs, 
            " " , py::arg("timeStr") )
        .def_static(
            "getSectionFromMs",
            [&](TC_Common& self, int64_t ms)
            {
                std::basic_string<char, std::char_traits<char>, std::allocator<char> > date;
                std::basic_string<char, std::char_traits<char>, std::allocator<char> > time;
                std::basic_string<char, std::char_traits<char>, std::allocator<char> > mstick;
                
                auto ret__ = self.getSectionFromMs(ms, date, time, mstick);
                return py::make_tuple(date, time, mstick, ret__);
            })
        .def_static(
            "getDateFromMs", 
            (std::string(*)(::int64_t)) &TC_Common::getDateFromMs, 
            " " , py::arg("ms") )
        .def_static(
            "getTimeFromMs", 
            (std::string(*)(::int64_t)) &TC_Common::getTimeFromMs, 
            " " , py::arg("ms") )
        .def_static(
            "msToNowSeconds", 
            (int(*)(::int64_t)) &TC_Common::msToNowSeconds, 
            " " , py::arg("ms") )
        .def_static(
            "nowDaySeconds", 
            (int(*)()) &TC_Common::nowDaySeconds, 
            " "  )
        .def_static(
            "msToNowMs", 
            (::int64_t(*)(::int64_t)) &TC_Common::msToNowMs, 
            " " , py::arg("ms") )
        .def_static(
            "us", 
            (::int64_t(*)()) &TC_Common::us, 
            " "  )
        .def_static(
            "timeToDaySec", 
            (::int64_t(*)(::int64_t, ::int64_t)) &TC_Common::timeToDaySec, 
            " " , py::arg("hour"), py::arg("min") )
        .def_static(
            "getNextAbsClockMs", 
            (::int64_t(*)(::int64_t)) &TC_Common::getNextAbsClockMs, 
            " " , py::arg("clockSec") )
        .def_static(
            "nextDate", 
            (int(*)(int, int)) &TC_Common::nextDate, 
            " " , py::arg("iDate"), py::arg("offset") )
        .def_static(
            "prevDate", 
            (int(*)(int, int)) &TC_Common::prevDate, 
            " " , py::arg("iDate"), py::arg("offset") )
        .def_static(
            "lastDate", 
            (int(*)(int, char const)) &TC_Common::lastDate, 
            " " , py::arg("iDate"), py::arg("period") = 'D' )
        .def_static(
            "getMatchPeriodDays",
            [&](TC_Common& self, std::vector<int, std::allocator<int> > const & days, std::pair<std::basic_string<char>, int> const & period)
            {
                std::vector<int, std::allocator<int> > matchDays;
                
                auto ret__ = self.getMatchPeriodDays(days, period, matchDays);
                return py::make_tuple(matchDays, ret__);
            })
    ;

}
