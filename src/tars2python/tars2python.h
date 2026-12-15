#ifndef _TARS2PYTHON_H
#define _TARS2PYTHON_H

#include <set>

#include "util/tc_md5.h"
#include "util/tc_file.h"
#include "util/tc_common.h"
#include "tarsparse/parse.h"



using namespace std;
using namespace tars;

struct GlobalParam
{
public:
    string importPreffix;
};

extern GlobalParam g_globalParam;

class Tars2Python
{
public:
    void setBaseDir(const string &dir)
    {
        _baseDir = dir;
    }
    
    void setBasePackage(const string &prefix)
    {
        _packagePrefix = prefix;
        if (_packagePrefix.length() != 0 && _packagePrefix.substr(_packagePrefix.length() - 1, 1) != ".") {
            _packagePrefix += ".";
        }
    }
    
    void createFile(const string &file);

private:
    string generatePython(const ConstPtr &pPtr, const std::string &sNamespace);
    
    string generatePython(const EnumPtr &pPtr, const std::string &sNamespace);
    
    string generatePython(const StructPtr &pPtr, const NamespacePtr &nPtr);
    
    string generatePython(const NamespacePtr &pPtr);
    
    //异步回调函数
    string generatePythonAsync(const InterfacePtr &pPtr);
    
    string generatePythonSync(const InterfacePtr &pPtr);
    
    string toPythonClass(const TypeIdPtr &pPtr, const string &sName, const string &sPre = "value");
    
    string generateSvrIfs(const InterfacePtr &pPtr, const NamespacePtr &nPtr);
    string generateSvrDispatch(const OperationPtr &pPtr, const string &cn) ;
    
    string generateResponse(const OperationPtr &pPtr, const string &cn) const;
    
    string generateAsyncResponse(const OperationPtr &pPtr, const string &cn) const;
    
    string generateAsyncResponsePush(const OperationPtr &pPtr, const string &cn) const;
    
    string getDataType(const TypePtr &pPtr);
    
    string getDefault(const TypeIdPtr &pPtr, const std::string &sDefault, const std::string &sCurStruct);
    
    string makeDataType(const TypePtr &pPtr);
    
    string getFilePath() const;
    
    void getNamespace(const string &sFile, set<string> &vec);
    
    void makePackages();
    
    void generatePython(const ContextPtr &pPtr);
    
    string makeParams(const OperationPtr &pPtr);
    
    string makeOperations(const OperationPtr &pPtr, bool sync = true);
    
    string makeCallBackParam(const OperationPtr &pPtr);
    
    string dispatchWupReadFrom(const TypeIdPtr &pPtr, bool bIsRequire = true) const;
    string dispatchWupWriteTo(const TypeIdPtr &pPtr) const;
    string dispatchWupWriteToReturn(const TypeIdPtr &pPtr) const;
    
    string dispatchReadFrom(const TypeIdPtr &pPtr, bool bIsRequire = true) const;
    string dispatchWriteTo(const TypeIdPtr &pPtr) const;
    string dispatchWriteToReturn(const TypeIdPtr &pPtr) const;
    
    string dispatchJsonReadFrom(const TypeIdPtr &pPtr, bool bIsRequire = true) const;
    string dispatchJsonWriteTo(const TypeIdPtr &pPtr) const;
    string dispatchJsonWriteToReturn(const TypeIdPtr &pPtr) const;
    
    string generateInitValue(const TypeIdPtr &pPtr) const;
    
protected:
    /**
     * 生成某类型的字符串描述源码
     * @param pPtr
     *
     * @return string
     */
    string toPythonType(const TypePtr &pPtr) const;
    
    /**
     * 生成内建类型的字符串源码
     * @param pPtr
     *
     * @return string
     */
    string tostrBuiltin(const BuiltinPtr &pPtr) const;
    /**
     * 生成vector的字符串描述
     * @param pPtr
     *
     * @return string
     */
    string tostrVector(const VectorPtr &pPtr) const;
    
    /**
     * 生成map的字符串描述
     * @param pPtr
     *
     * @return string
     */
    string tostrMap(const MapPtr &pPtr) const;
    
    /**
     * 生成某种结构的符串描述
     * @param pPtr
     *
     * @return string
     */
    string tostrStruct(const StructPtr &pPtr) const;
    
    /**
     * 生成某种枚举的符串描述
     * @param pPtr
     *
     * @return string
     */
    string tostrEnum(const EnumPtr &pPtr) const;

private:
    string _packagePrefix;
    string _baseDir;
    bool m_bCheckDefault = false;
    string m_sNamespace = "tarscore";
};

#endif
