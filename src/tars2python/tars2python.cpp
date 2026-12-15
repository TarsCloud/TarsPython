#include "tars2python.h"

#define LOG_CONSOLE_DEBUG cout<< "|" << FILE_FUNC_LINE << "|"

#define TAB g_parse->getTab()
#define INC_TAB g_parse->incTab()
#define DEL_TAB g_parse->delTab()

const string MAP_PREFIX = "mapcls_";
const string VEC_PREFIX = "vctcls_";
GlobalParam g_globalParam;

string Tars2Python::generatePython(const EnumPtr &pPtr, const std::string &sNamespace)
{
    std::ostringstream s;
    s << TAB << "class " << pPtr->getId() << ":" << endl;
    INC_TAB;
    
    //成员变量
    int nenum = -1;
    vector<TypeIdPtr>& member = pPtr->getAllMemberPtr();
    for (size_t i = 0; i < member.size(); i++)
    {
        if (member[i]->hasDefault())
        {
            nenum = tars::TC_Common::strto<int>(member[i]->def());
        }
        else
        {
            nenum++;
        }
    
        s << TAB << member[i]->getId()<< " = " << tars::TC_Common::tostr(nenum) << ";" << endl;
    }
    //生成etos
    nenum = -1;
    string etosMapName = "ENUM_" + TC_Common::upper(pPtr->getId()) + "_ETOS";
    {
        s << TAB << endl;
        s << TAB << etosMapName << " = {"<< endl;
    
        INC_TAB;
        for (size_t i = 0; i < member.size(); i++)
        {
            if (member[i]->hasDefault())
            {
                nenum = tars::TC_Common::strto<int>(member[i]->def());
            }
            else
            {
                nenum++;
            }
    
            s << TAB << tars::TC_Common::tostr(nenum) << ":\"" << member[i]->getId() << "\"," << endl;
        }
        DEL_TAB;
        s << TAB << "};" << endl;
    }
    
    //生成stoe
    nenum = -1;
    string stoeMapName = "ENUM_" + TC_Common::upper(pPtr->getId()) + "_STOE";
    {
        s << TAB << endl;
        s << TAB << stoeMapName << " = {" << endl;
    
        INC_TAB;
        for (size_t i = 0; i < member.size(); i++)
        {
            if (member[i]->hasDefault())
            {
                nenum = tars::TC_Common::strto<int>(member[i]->def());
            }
            else
            {
                nenum++;
            }
    
            s << TAB <<"\""<< member[i]->getId() << "\":" << tars::TC_Common::tostr(nenum)  << "," << endl;
        }
        DEL_TAB;
        s << TAB << "};" << endl;
    }
    
    //生成etos 和 stoe的函数
    {
        s << TAB << endl;
        s << TAB << "@staticmethod"<< endl;
        s << TAB << "def etos(enum_int):" << endl;
        INC_TAB;
        s << TAB << "return " + pPtr->getId() + "." + etosMapName +  "[enum_int]; " << endl;
        DEL_TAB;
    }
    
    
    {
        s << TAB << endl;
        s << TAB << "@staticmethod" << endl;
        s << TAB << "def stoe(enum_str):" << endl;
        INC_TAB;
        s << TAB << "return " + pPtr->getId() + "." + stoeMapName + "[enum_str]; " << endl;
        DEL_TAB;
    }
    
    DEL_TAB;
    
    return s.str();
}

string Tars2Python::generatePython(const ConstPtr &pPtr, const std::string &sNamespace)
{
    ostringstream s;

//    if (pPtr->getConstTokPtr()->t == ConstTok::STRING)
    if (pPtr->getConstGrammarPtr()->t == ConstGrammar::STRING)
    {
//        string tmp = tars::TC_Common::replace(pPtr->getConstTokPtr()->v, "\"", "\\\"");
        string tmp = tars::TC_Common::replace(pPtr->getConstGrammarPtr()->v, "\"", "\\\"");
        s << TAB  << pPtr->getTypeIdPtr()->getId() << " = \"" << tmp << "\";" ;
    }
    else
    {
//        s << TAB << pPtr->getTypeIdPtr()->getId() << " = " << pPtr->getConstTokPtr()->v << ";";
        s << TAB << pPtr->getTypeIdPtr()->getId() << " = " << pPtr->getConstGrammarPtr()->v << ";";
    }

    return s.str();
}

std::string Tars2Python::toPythonClass(const TypeIdPtr & pPtr, const string & sName, const string &sPre)
{
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr->getTypePtr());
    if (bPtr)
    {
        switch (bPtr->kind())
        {
            case Builtin::KindBool	: 	return "tarscore.boolean";
            case Builtin::KindString:	return "tarscore.string";
            case Builtin::KindByte: 	return "tarscore.int8";
            case Builtin::KindShort:	return "tarscore." + string((bPtr->isUnsigned()?"uint8":"int16"));
            case Builtin::KindInt:		return "tarscore." + string((bPtr->isUnsigned()?"uint16":"int32"));
            case Builtin::KindLong: 	return "tarscore." + string((bPtr->isUnsigned()?"uint32":"int64"));
            case Builtin::KindFloat:	return "tarscore.float";
            case Builtin::KindDouble:	return "tarscore.double";
            default:					assert(false);
        }
    }
    
    StructPtr sPtr = StructPtr::dynamicCast(pPtr->getTypePtr());
    if (sPtr)
    {
        return sPtr->getId();
    }
    
    EnumPtr ePtr = EnumPtr::dynamicCast(pPtr->getTypePtr());
    if (ePtr)
    {
        return "tarscore.int32";
    }
    
    VectorPtr vPtr = VectorPtr::dynamicCast(pPtr->getTypePtr());
    if (vPtr)
    {
        BuiltinPtr vbPtr = BuiltinPtr::dynamicCast(vPtr->getTypePtr());
        if (vbPtr && vbPtr->kind() == Builtin::KindByte)
        {
            return "tarscore.bytes";
        }
    
        return sPre + "." + VEC_PREFIX + sName;
    }
    
    MapPtr mPtr = MapPtr::dynamicCast(pPtr->getTypePtr());
    if (mPtr)
    {
        return sPre + "." + MAP_PREFIX + sName;
    }
    
    assert(false);
    return "";
}


string Tars2Python::getDefault(const TypeIdPtr & pPtr, const std::string &sDefault, const std::string & sCurStruct)
{
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr->getTypePtr());
    if (bPtr)
    {
        switch (bPtr->kind())
        {
            case Builtin::KindBool		: return sDefault.empty()?"True": (sDefault == "true"?"True":"False");
            case Builtin::KindString	: return "\"" + tars::TC_Common::replace(sDefault, "\"", "\\\"") +  "\"";
            case Builtin::KindByte		:
            case Builtin::KindShort		:
            case Builtin::KindInt		:
            case Builtin::KindLong		: return sDefault.empty()?"0":sDefault;
            case Builtin::KindFloat		:
            case Builtin::KindDouble	: return sDefault.empty()?"0.0":sDefault;
            default						: assert(false);
        }
    }
    
    VectorPtr vPtr = VectorPtr::dynamicCast(pPtr->getTypePtr());
    if (vPtr)
    {
        BuiltinPtr vbPtr = BuiltinPtr::dynamicCast(vPtr->getTypePtr());
        if (vbPtr && vbPtr->kind() == Builtin::KindByte)
        {
            return "bytes()";
        }
    
        return sCurStruct + "." + VEC_PREFIX + pPtr->getId() + "()";
    }
    
    EnumPtr ePtr = EnumPtr::dynamicCast(pPtr->getTypePtr());
    if (ePtr)
    {
        string sid = ePtr->getSid();
        size_t pos = sid.find_last_of(":");
        return sDefault.empty()?"0":(sid.substr((pos == string::npos)?0:pos + 1) + "." + sDefault);
    }
    
    StructPtr sPtr = StructPtr::dynamicCast(pPtr->getTypePtr());
    if (sPtr)
    {
        return sPtr->getId() + "()";
    }
    
    MapPtr mPtr = MapPtr::dynamicCast(pPtr->getTypePtr());
    if (mPtr)
    {
        return sCurStruct + "." + MAP_PREFIX + pPtr->getId() + "()";
    }
    
    assert(false);
    return sDefault;
}

string Tars2Python::makeDataType(const TypePtr & pPtr)
{
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr);
    if (bPtr)
    {
        switch (bPtr->kind())
        {
            case Builtin::KindBool  :   return "tarscore.boolean";
            case Builtin::KindString:   return "tarscore.string";
            case Builtin::KindByte:     return "tarscore.int8";
            case Builtin::KindShort:    return "tarscore." + string((bPtr->isUnsigned()?"uint8":"int16"));
            case Builtin::KindInt:      return "tarscore." + string((bPtr->isUnsigned()?"uint16":"int32"));
            case Builtin::KindLong:     return "tarscore." + string((bPtr->isUnsigned()?"uint32":"int64"));
            case Builtin::KindFloat:    return "tarscore.float";
            case Builtin::KindDouble:   return "tarscore.double";
            default:    assert(false);
        }
    }
    
    //枚举值，当做int32 处理
    EnumPtr enumPtr = EnumPtr::dynamicCast(pPtr);
    if (enumPtr)
    {
        return "tarscore.int32";
    }
    
    VectorPtr vPtr = VectorPtr::dynamicCast(pPtr);
    if (vPtr)
    {
        BuiltinPtr vbPtr = BuiltinPtr::dynamicCast(vPtr->getTypePtr());
        if (vbPtr && vbPtr->kind() == Builtin::KindByte)
        {
            return "tarscore.bytes";
        }
    
        return "tarscore.vctclass(" + makeDataType(vPtr->getTypePtr()) + ")";
    }
    
    StructPtr sPtr = StructPtr::dynamicCast(pPtr);
    if (sPtr)
    {
        return sPtr->getId();
    }
    
    MapPtr mPtr = MapPtr::dynamicCast(pPtr);
    if (mPtr)
    {
        return "tarscore.mapclass(" + makeDataType(mPtr->getLeftTypePtr()) + ", " + makeDataType(mPtr->getRightTypePtr()) + ")";
    }
    
    //assert(false);
    return "xxxxx";
}

string Tars2Python::generatePython(const StructPtr & pPtr, const NamespacePtr & nPtr)
{
    std::ostringstream s;
    vector<string> key = pPtr->getKey();
    vector<TypeIdPtr> & member = pPtr->getAllMemberPtr();
    
    s << TAB << "class " << pPtr->getId() << "(tarscore.struct):"<< endl;
    INC_TAB;
    
    //STEP01 开始定义类需要的类型
    s << TAB << "__tars_class__ = \"" << nPtr->getId() << "." << pPtr->getId() << "\";" << endl;
    for (size_t i = 0, len = member.size(); i < len; i++)
    {
        VectorPtr vPtr = VectorPtr::dynamicCast(member[i]->getTypePtr());
        if (vPtr)
        {
            BuiltinPtr vbPtr = BuiltinPtr::dynamicCast(vPtr->getTypePtr());
            if (vbPtr && vbPtr->kind() == Builtin::KindByte) continue;
    
            string st = makeDataType(member[i]->getTypePtr());
            s << TAB << VEC_PREFIX << member[i]->getId() << " = " << st << ";" << endl;
        }
    
        MapPtr mPtr = MapPtr::dynamicCast(member[i]->getTypePtr());
        if (mPtr)
        {
            string st = makeDataType(member[i]->getTypePtr());
            s << TAB << MAP_PREFIX << member[i]->getId() << " = " << st << ";" << endl;
        }
    }
    
    //STEP02 定义数据成员
    s << TAB << endl;
    s << TAB << "def __init__(self):" << endl;
    INC_TAB;
    s << TAB << "super(" << pPtr->getId() << ", self).__init__()" << endl;
    for (size_t i = 0; i < member.size(); i++)
    {
        string sDefault = TC_Common::replace(member[i]->def(), "::", ".");
        s << TAB << "self." << member[i]->getId() << " = " << getDefault(member[i], sDefault, pPtr->getId()) << ";" << endl;
    }
    DEL_TAB;
    
    //STEP02-01 定义repr函数
    s << TAB << endl;
    s << TAB << "def __repr__(self):" << endl;
    INC_TAB;
    s << TAB << "return str(self.__dict__);" << endl;
    DEL_TAB;
    
    if(1)
    {
        //STEP03 开始生成classs.writeTo函数
        s << TAB << endl;
        s << TAB << "@staticmethod" << endl;
        s << TAB << "def writeTo(oos, value):" << endl;
        INC_TAB;
//        s << TAB << "oos.savePrecision(value._tars_double_precision_);" << endl;
        for (size_t i = 0; i < member.size(); i++)
        {
            TypeIdPtr typeIdPtr = member[i];
            MapPtr mPtr = MapPtr::dynamicCast(typeIdPtr->getTypePtr());
            VectorPtr vPtr = VectorPtr::dynamicCast(typeIdPtr->getTypePtr());
            BuiltinPtr bPtr = BuiltinPtr::dynamicCast(typeIdPtr->getTypePtr());
            string sDefault = typeIdPtr->def();
            StructPtr stPtr = StructPtr::dynamicCast(typeIdPtr->getTypePtr());
            
//            if (bPtr && bPtr->kind() == Builtin::KindString)
//            {
//                sDefault = "\"" + tars::TC_Common::replace(typeIdPtr->def(), "\"", "\\\"") + "\"";
//            }
//            if (bPtr && bPtr->kind() == Builtin::KindBool)
//            {
//                sDefault = (sDefault == "false") ? "False" : "True";
//            }
            sDefault = getDefault(typeIdPtr, sDefault, typeIdPtr->getId());
    
            if (stPtr)
            {
                std::string sFuncName = toPythonClass(typeIdPtr, typeIdPtr->getId());
                s << TAB << "oos.write(" << sFuncName << ", " << member[i]->getTag() << ", value." << member[i]->getId() << ");" << endl;
            }
            else
            {
                if (mPtr || vPtr)
                {
                    s << TAB << "if value." << typeIdPtr->getId() << ":" << endl;
                }
//            else if (bPtr && ( bPtr->kind() == Builtin::KindFloat || bPtr->kind() == Builtin::KindDouble ))
//            {
//                s << TAB << "if (!tars::TC_Common::equal(" << pPtr->getId() << "," << sDefault << "))" << endl;
//            }
                else
                {
                    s << TAB << "if value." << typeIdPtr->getId() << " != " <<sDefault  << ":" << endl;
                }
    
                std::string sFuncName = toPythonClass(typeIdPtr, typeIdPtr->getId());
                s << TAB << "    oos.write(" << sFuncName << ", " << member[i]->getTag() << ", value." << member[i]->getId() << ");" << endl;
            }

        }
//        s << TAB << "oos.resumePrecision();" << endl;
        
        DEL_TAB;
    }
    
    if(1)
    {
        //STEP04 开始生成class.readFrom函数
        s << TAB << endl;
        s << TAB << "@staticmethod" << endl;
        s << TAB << "def readFrom(ios):" << endl;
        INC_TAB;
//        s << TAB << "ios.savePrecision();" << endl;
        s << TAB << "value = " << pPtr->getId() << "();" << endl;
        for (size_t i = 0; i < member.size(); i++)
        {
            std::string sFuncName = toPythonClass(member[i], member[i]->getId());
            s << TAB << "value." << member[i]->getId() << "= ios.read(" << sFuncName << ", " << member[i]->getTag()
                    << ", " << (member[i]->isRequire()?"True":"False") << ", value." << member[i]->getId() << ");" << endl;
        }
//        s << TAB << "value._tars_double_precision_ = ios.resumePrecision();" << endl;
        s << TAB << "return value;" << endl;
        DEL_TAB;
    }
    
    if(1)
    {
        //STEP05 开始生成obj.toBuffer
        s << TAB << endl;
        s << TAB << "def toBuffer(self):" << endl;
        INC_TAB;
        s << TAB << "oos = tarscore.TarsOutputStream();" << endl;
//        s << TAB << "oos.savePrecision(self._tars_double_precision_);" << endl;
        for (size_t i = 0; i < member.size(); i++)
        {
            TypeIdPtr typeIdPtr = member[i];
            MapPtr mPtr = MapPtr::dynamicCast(typeIdPtr->getTypePtr());
            VectorPtr vPtr = VectorPtr::dynamicCast(typeIdPtr->getTypePtr());
            BuiltinPtr bPtr = BuiltinPtr::dynamicCast(typeIdPtr->getTypePtr());
            string sDefault = typeIdPtr->def();
            StructPtr stPtr = StructPtr::dynamicCast(typeIdPtr->getTypePtr());
    
            sDefault = getDefault(typeIdPtr, sDefault, typeIdPtr->getId());
//            if (bPtr && bPtr->kind() == Builtin::KindString)
//            {
//                sDefault = "\"" + tars::TC_Common::replace(typeIdPtr->def(), "\"", "\\\"") + "\"";
//            }
//
//            if (bPtr && bPtr->kind() == Builtin::KindBool)
//            {
//                sDefault = (sDefault == "false") ? "False" : "True";
//            }
            
            if (stPtr)
            {
                std::string sFuncName = toPythonClass(typeIdPtr, typeIdPtr->getId());
                s << TAB << "oos.write(" << sFuncName << ", " << member[i]->getTag() << ", self." << member[i]->getId() << ");" << endl;
            }
            else
            {
                if (mPtr || vPtr)
                {
                    s << TAB << "if self." << typeIdPtr->getId() << ":" << endl;
                }
//            else if (bPtr && ( bPtr->kind() == Builtin::KindFloat || bPtr->kind() == Builtin::KindDouble ))
//            {
//                s << TAB << "if (!tars::TC_Common::equal(" << pPtr->getId() << "," << sDefault << "))" << endl;
//            }
                else
                {
                    s << TAB << "if self." << typeIdPtr->getId() << " != " << sDefault << ":" << endl;
                }
                
                std::string sFuncName = toPythonClass(member[i], member[i]->getId(), pPtr->getId());
                s << TAB << "    oos.write(" << sFuncName << ", " << member[i]->getTag() << ", self." << member[i]->getId() << ");" << endl;
            }
        }
//        s << TAB << "oos.resumePrecision();" << endl;
        s << TAB << "return oos.getBuffer();" << endl;
        DEL_TAB;
    }
    if(1)
    {
        //STEP06 开始生成obj.fromBuffer
        s << TAB << endl;
        s << TAB << "def fromBuffer(self,buff):" << endl;
        INC_TAB;
        s << TAB << "ios = tarscore.TarsInputStream(buff);" << endl;
//        s << TAB << "ios.savePrecision();" << endl;
        for (size_t i = 0; i < member.size(); i++) {
            std::string sFuncName = toPythonClass(member[i], member[i]->getId(), pPtr->getId());
            s << TAB << "self." << member[i]->getId() << " = ios.read(" << sFuncName << ", " << member[i]->getTag()
              << ", " << (member[i]->isRequire() ? "True" : "False") << ", self." << member[i]->getId() << ");" << endl;
        }
//        s << TAB << "self._tars_double_precision_ = ios.resumePrecision();" << endl;
    
        DEL_TAB;
    }
    if(1)
    {
        //STEP03 开始生成classs.writeToJson 函数
        s << TAB << endl;
        s << TAB << "@staticmethod" << endl;
        s << TAB << "def writeToJson( oos, value):" << endl;
        INC_TAB;
        for (size_t i = 0; i < member.size(); i++)
        {
            std::string sFuncName = toPythonClass(member[i], member[i]->getId());
            s << TAB << "oos.write(" << sFuncName << ", '" << member[i]->getId() << "', value." << member[i]->getId() << ");" << endl;
        }

        DEL_TAB;
    }

    if(1)
    {
        //STEP04 开始生成class.readFromJson
        s << TAB << endl;
        s << TAB << "@staticmethod" << endl;
        s << TAB << "def readFromJson(ios):" << endl;
        INC_TAB;

        s << TAB << "value = " << pPtr->getId() << "();" << endl;
        for (size_t i = 0; i < member.size(); i++)
        {
            std::string sFuncName = toPythonClass(member[i], member[i]->getId());
            s << TAB << "value." << member[i]->getId() << "= ios.read(" << sFuncName << ", '" << member[i]->getId()
              << "', " << (member[i]->isRequire()?"True":"False") << ", value." << member[i]->getId() << ");" << endl;
        }
        s << TAB << "return value;" << endl;
        DEL_TAB;
    }
    
    if(1)
    {
        //STEP05 开始生成obj.toJsonString
        s << TAB << endl;
        s << TAB << "def toJsonString(self):" << endl;
        INC_TAB;
        s << TAB << "oos = tarscore.JsonOutputStream();" << endl;
        for (size_t i = 0; i < member.size(); i++)
        {
            std::string sFuncName = toPythonClass(member[i], member[i]->getId(), pPtr->getId());
            s << TAB << "oos.write(" << sFuncName << ", '" << member[i]->getId() << "', self." << member[i]->getId() << ");" << endl;
        }
        s << TAB << "return oos.toString();" << endl;
//        s<< TAB << "return json.dumps(self.__dict__ ,cls = tarscore.TarsJsonEncoder);" <<endl;
        DEL_TAB;
    }
    if(1)
    {
        //STEP06 开始生成obj.fromJsonString
        s << TAB << endl;
        s << TAB << "def fromJsonString(self,buff):" << endl;
        INC_TAB;
        s << TAB << "ios = tarscore.JsonInputStream(json.loads(buff));" << endl;

        for (size_t i = 0; i < member.size(); i++) {
            std::string sFuncName = toPythonClass(member[i], member[i]->getId(), pPtr->getId());
            s << TAB << "self." << member[i]->getId() << "= ios.read(" << sFuncName << ", '" << member[i]->getId()
              << "', " << (member[i]->isRequire() ? "True" : "False") << ", self." << member[i]->getId() << ");" << endl;
        }
        
        DEL_TAB;
    }
    
    if(1)
    {
        //STEP03 开始生成classs.toJsonString 函数
        s << TAB << endl;
        s << TAB << "@staticmethod" << endl;
        s << TAB << "def writeToJsonString( value):" << endl;
        INC_TAB;
        s << TAB << "return value.toJsonString();" << endl;

        DEL_TAB;
    }

    if(1)
    {
        //STEP04 开始生成class.fromJsonString
        s << TAB << endl;
        s << TAB << "@staticmethod" << endl;
        s << TAB << "def readFromJsonString(buff):" << endl;
        INC_TAB;
    
        s << TAB << "value = " << pPtr->getId() << "();" << endl;
        s << TAB << "value.fromJsonString(buff);" << endl;
        s << TAB << "return value;" << endl;
        DEL_TAB;
    }
    
    DEL_TAB;
    return s.str();
}

string Tars2Python::makeParams(const OperationPtr &pPtr)
{
     ostringstream str;
     vector<ParamDeclPtr>& vParamDecl = pPtr->getAllParamDeclPtr();
    
     for (size_t i = 0; i < vParamDecl.size(); i++)
     {
         if (vParamDecl[i]->isOut()) continue;
    
         str << vParamDecl[i]->getTypeIdPtr()->getId() << ", ";
     }
    
     str << "context = tarscore.mapcls_context()";
    
     return str.str();
}

string Tars2Python::makeCallBackParam(const OperationPtr &pPtr)
{
    vector<ParamDeclPtr>& vParamDecl = pPtr->getAllParamDeclPtr();

    string sParams;
    if (pPtr->getReturnPtr()->getTypePtr())
    {
        if (pPtr->getReturnPtr()->getTypePtr()->isSimple())
        {
            sParams = "ret ,";
        }
        else
        {
            sParams = "ret ,";
        }
    }
    for (size_t i = 0; i < vParamDecl.size(); i++)
    {
        ParamDeclPtr& pPtr = vParamDecl[i];
        if (pPtr->isOut())
        {
            sParams += " " + pPtr->getTypeIdPtr()->getId() + " ,";
        }
    }

    if (!sParams.empty()  && sParams[sParams.size() -1] == ',')
    {
        sParams = sParams.substr(0, sParams.size() - 1);
    }
    return sParams;
}


string Tars2Python::makeOperations(const OperationPtr &pPtr, bool sync )
{
	ostringstream str;
	vector<ParamDeclPtr>& vParamDecl = pPtr->getAllParamDeclPtr();

	str << TAB << "oos = tarscore.TarsOutputStream();" << endl;
    for(size_t i = 0; i < vParamDecl.size(); i++)
    {
        if(vParamDecl[i]->isOut()) continue;
        str << TAB << "oos.write(" << makeDataType(vParamDecl[i]->getTypeIdPtr()->getTypePtr()) << ", " << (i + 1) << ", " << vParamDecl[i]->getTypeIdPtr()->getId() << ");" << endl;
    }
    str << endl;

    //异步请求
    if (!sync)
    {
        str << TAB << "self.prx.tars_invoke_async(tarsconst.TARSNORMAL, \"" << pPtr->getId() << "\", oos.getBuffer(), context,callback);" << endl ;
    }
    else
    {
        str << TAB << "rsp = self.prx.tars_invoke(tarsconst.TARSNORMAL, \"" << pPtr->getId() << "\", oos.getBuffer(), context);" << endl << endl;

        if (vParamDecl.size() > 0 || pPtr->getReturnPtr()->getTypePtr())
        {
            str << TAB << "ios = tarscore.TarsInputStream(rsp.buffer());" << endl;

            string ret;
            if (pPtr->getReturnPtr()->getTypePtr())
            {
                str << TAB << "ret = ios.read(" << makeDataType(pPtr->getReturnPtr()->getTypePtr()) << ", 0, True);" << endl;
                ret += "ret, ";
            }

            for (size_t i = 0; i < vParamDecl.size(); i++)
            {
                if (!vParamDecl[i]->isOut()) continue;
                str << TAB << vParamDecl[i]->getTypeIdPtr()->getId() << " = ios.read(" << makeDataType(vParamDecl[i]->getTypeIdPtr()->getTypePtr()) << ", " << (i + 1) << ", True);" << endl;
                ret += vParamDecl[i]->getTypeIdPtr()->getId() + ", ";
            }

            str << endl;

            if (!ret.empty())
            {
                str << TAB << "return (" << ret.substr(0, ret.find_last_of(",")) << ");" << endl;
            }
        }
    }


    return str.str();
}

string Tars2Python::generatePythonAsync(const InterfacePtr &pPtr)
{
    std::ostringstream str;
    vector<OperationPtr>& vOperation = pPtr->getAllOperationPtr();
    str << "#callback proxy for client" << endl;

    str << TAB << "class " << pPtr->getId() << "PrxCallback(ServantProxyCallback):" << endl;

    //生成函数MAP
    if (1)
    {
        INC_TAB;

        str << TAB << "def __init__(self):" << endl;
        INC_TAB;
        str << TAB << "ServantProxyCallback.__init__(self);" << endl;
        str << TAB << "self.callback_map = {" << endl;

        INC_TAB;
        for (size_t i = 0; i < vOperation.size(); i++)
        {
            str << TAB << "'" << vOperation[i]->getId() << "':self.__invoke_" << vOperation[i]->getId() << "," << endl;

        }
        DEL_TAB;
        str << TAB << "};" << endl;
        DEL_TAB;
        
        //生成dispath
        str << endl;
        str << TAB << "def onDispatch(self, reqmsg):" << endl;
        str << TAB  << TAB << "self.callback_map[reqmsg.request.sFuncName](reqmsg);" << endl;
        str << TAB  << TAB << "return tarsconst.TARSSERVERSUCCESS;" << endl;
        str << endl;

        DEL_TAB;
    }
    
    //生成回调函数
    if (1)
    {
        INC_TAB;

        for (size_t i = 0; i < vOperation.size(); i++)
        {
            //生成每个接口的编解码
            str << TAB << "def callback_" << vOperation[i]->getId() << "(self, " << makeCallBackParam(vOperation[i]) << "):" << endl;
            str << TAB << TAB << "raise NotImplementedError();" << endl;
            str << endl;

            str << TAB << "def callback_" << vOperation[i]->getId() << "_exception(self,ret):" << endl;
            str << TAB << TAB << "raise NotImplementedError();" << endl;
            str << endl;
        }

        DEL_TAB;
    }

    //生成解码函数
    if (1)
    {
        INC_TAB;

        for (size_t i = 0; i < vOperation.size(); i++)
        {
            string funcName = vOperation[i]->getId();
            OperationPtr &opPtr = vOperation[i];

            vector<ParamDeclPtr>& vParamDecl = opPtr->getAllParamDeclPtr();

            //生成每个接口的编解码
            str << TAB << "def __invoke_" << vOperation[i]->getId() << "(self, reqmsg ):" << endl;
            str << TAB << TAB << "rsp = reqmsg.response;" << endl;
            str << TAB << TAB << "if rsp.iRet != tarsconst.TARSSERVERSUCCESS:" << endl;
            str << TAB << TAB << TAB << "self.callback_" << funcName <<  "_exception(rsp.iRet);" << endl;
            str << TAB << TAB << TAB << "return rsp.iRet;" << endl;
            str << endl;

            string ret;
            if (vParamDecl.size() > 0 || opPtr->getReturnPtr()->getTypePtr())
            {
                str << TAB << TAB  << "ios = tarscore.TarsInputStream(rsp.buffer());" << endl;
                
                if (opPtr->getReturnPtr()->getTypePtr())
                {
                    str << TAB << TAB  << "ret = ios.read(" << makeDataType(opPtr->getReturnPtr()->getTypePtr()) << ", 0, True);" << endl;
                    ret += "ret, ";
                }

                for (size_t i = 0; i < vParamDecl.size(); i++)
                {
                    if (!vParamDecl[i]->isOut()) continue;
                    str << TAB << TAB  << vParamDecl[i]->getTypeIdPtr()->getId() << " = ios.read(" << makeDataType(vParamDecl[i]->getTypeIdPtr()->getTypePtr()) << ", " << (i + 1) << ", True);" << endl;
                    ret += vParamDecl[i]->getTypeIdPtr()->getId() + ", ";
                }

                str << endl;
            }
            str << TAB << TAB << "self.callback_" << funcName << "(" + ret.substr(0, ret.find_last_of(",")) +  ");" << endl;
            str << endl;
        }
        DEL_TAB;
    }
    return str.str();
}

string Tars2Python::generatePythonSync(const InterfacePtr &pPtr)
{
    std::ostringstream str;
    str << "#proxy for client" << endl;
    
    str << TAB << "class " << pPtr->getId() << "Proxy():" << endl;
    
    INC_TAB;
    
    //初始化函数
    str << TAB << "def __init__(self ,servant_obj ):" << endl;
    str << TAB << TAB << "self.prx = Helper.get_servant_prx(servant_obj)" << endl;
    str << TAB << endl;
    
    //同步回调函数
    vector<OperationPtr>& vOperation = pPtr->getAllOperationPtr();
    for(size_t i = 0; i < vOperation.size(); i++)
    {
        //生成每个接口的编解码
        str << TAB << "def " << vOperation[i]->getId() << "(self, " << makeParams(vOperation[i]) << "):" << endl;
    
        INC_TAB;
        str << makeOperations(vOperation[i]) << endl;
        DEL_TAB;
    }
    
    //异步回调函数
    for (size_t i = 0; i < vOperation.size(); i++)
    {
        //生成每个接口的编解码
        str << TAB << "def async_" << vOperation[i]->getId() << "(self,callback," << makeParams(vOperation[i]) << "):" << endl;
    
        INC_TAB;
        str << makeOperations(vOperation[i] , false) << endl;
        DEL_TAB;
    }
    
    DEL_TAB;
    return str.str();
    }

string Tars2Python::generatePython(const NamespacePtr &pPtr)
{
    std::ostringstream str;
    
    //STEP01 开始生成常量
    vector<ConstPtr> &cs = pPtr->getAllConstPtr();
    for (size_t i = 0; i < cs.size(); i++)
    {
        str << generatePython(cs[i], pPtr->getId()) << endl;
    }
    str << endl;
    
    
    //STEP02 开始生成枚举值
    vector<EnumPtr> & es = pPtr->getAllEnumPtr();
    for (size_t i = 0; i < es.size(); i++)
    {
        str << generatePython(es[i], pPtr->getId()) << endl;
    }
    
    //STEP03 开始生成结构体编解码函数
    vector<StructPtr> & ss = pPtr->getAllStructPtr();
    for (size_t i = 0; i < ss.size(); i++)
    {
        str << generatePython(ss[i], pPtr) << endl;
    }
    
    vector<InterfacePtr> & is = pPtr->getAllInterfacePtr();
    //STEP04-1 生成异步回调函数
    for (size_t i = 0; i < is.size(); i++)
    {
        str << generatePythonAsync(is[i]) << endl ;
    }
    
    //STEP04-2 开始生成Proxy函数
    for(size_t i = 0; i < is.size(); i++)
    {
        str << generatePythonSync(is[i]) << endl;
    }
    
    
    //STEP05 开始生成 ServantHanlde 服务端部分函数
    for(size_t i = 0; i < is.size(); i++)
    {
        str << generateSvrIfs(is[i] , pPtr) << endl;
    }
    
    return str.str();
}

void Tars2Python::generatePython(const ContextPtr &pPtr)
{
    bool haveClient = false;
    vector<NamespacePtr> namespaces = pPtr->getNamespaces();
    
    for (auto & nsPtr : namespaces)
    {
        if (!nsPtr->getAllInterfacePtr().empty())
        {
            haveClient = true;
        }
    }
    
    for(size_t i = 0; i < namespaces.size(); i++)
    {
        std::ostringstream str;
        string importFrom = g_globalParam.importPreffix;
    
        str << "import json;" << endl;
        str << "from " << importFrom <<"tars.core import tarscore,tarsconst;" << endl;
        
        if (haveClient)
        {
            str << "from " << importFrom << "tars.kernel import ServantProxy,ServantProxyCallback,Servant;" << endl;
            str << "from " << importFrom << "tars.kernel import Helper;" << endl;
        }

//        str << "from . import tars.core;" << endl;
        vector<string> include = pPtr->getIncludes();
        for(size_t j = 0; j < include.size(); j++)
        {
            set<string> vec;
            getNamespace(tars::TC_File::excludeFileExt(include[j]) + ".tars", vec);
    
            for (set<string>::iterator it = vec.begin(); it != vec.end(); it++)
            {
                //str << "from " << _packagePrefix << *it << "." << tars::TC_File::excludeFileExt(include[j]) << " import *;" << endl;
                str << "from ." << tars::TC_File::excludeFileExt(tars::TC_File::extractFileName(include[j]) ) << " import *;" << endl;
            }
        }
        str << endl ;
    
        str << generatePython(namespaces[i]) << endl;
//        string sPath = getFilePath() + "/" + namespaces[i]->getId() + "/";
        string sPath = getFilePath()  + "/";
        
        string fileName = sPath + tars::TC_File::excludeFileExt(tars::TC_File::extractFileName(pPtr->getFileName())) + ".py";
        tars::TC_File::makeDirRecursive(sPath);
        tars::TC_File::save2file(fileName, str.str());
    
        string initFile = sPath + "__init__.py";
        tars::TC_File::save2file(initFile, "");
    }
}

void Tars2Python::getNamespace(const string & sFile, set<string> & vec)
{
    g_parse->parse(sFile);
    vector<ContextPtr> contexts = g_parse->getContexts();
    for (size_t i = 0; i < contexts.size(); i++)
    {
        if(sFile != contexts[i]->getFileName()) continue;
    
        vector<NamespacePtr> namespaces = contexts[i]->getNamespaces();
        for (size_t j = 0; j < namespaces.size(); j++)
            vec.insert(namespaces[j]->getId());
    }
}

void Tars2Python::createFile(const string &file)
{
    std::vector<ContextPtr> contexts = g_parse->getContexts();
    for(size_t i = 0; i < contexts.size(); i++)
    {
        if(file == contexts[i]->getFileName())
        {
            generatePython(contexts[i]);
        }
    }
}

void Tars2Python::makePackages()
{
    string root = _packagePrefix.substr(0, _packagePrefix.find("."));
    vector<string> files;
    tars::TC_File::listDirectory(_baseDir + "/" + root, files, true);
    files.push_back(_baseDir + "/" + root);
    
    for (size_t i = 0; i < files.size(); i++)
    {
        LOG_CONSOLE_DEBUG <<files[i] << endl;
        if (tars::TC_File::isFileExist(files[i], S_IFDIR) == true)
        {
            tars::TC_File::save2file(files[i] + "/__init__.py", "");
        }
    }
}

string Tars2Python::getFilePath() const
{
    return _baseDir + "/" + tars::TC_Common::replace(_packagePrefix, ".", "/");
}

struct SortOperation {
    bool operator ()(const OperationPtr& o1, const OperationPtr& o2)
    {
        return o1->getId() < o2->getId();
    }
};


string Tars2Python::toPythonType(const TypePtr& pPtr) const
{
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr);
    if (bPtr) return tostrBuiltin(bPtr);
    
    VectorPtr vPtr = VectorPtr::dynamicCast(pPtr);
    if (vPtr) return tostrVector(vPtr);
    
    MapPtr mPtr = MapPtr::dynamicCast(pPtr);
    if (mPtr) return tostrMap(mPtr);
    
    StructPtr sPtr = StructPtr::dynamicCast(pPtr);
    if (sPtr) return tostrStruct(sPtr);
    
    EnumPtr ePtr = EnumPtr::dynamicCast(pPtr);
    if (ePtr) return tostrEnum(ePtr);
    
    if (!pPtr) return "void";
    
    assert(false);
    return "";
}

string Tars2Python::tostrBuiltin(const BuiltinPtr& pPtr) const
{
    string s;
    
    switch (pPtr->kind())
    {
        case Builtin::KindBool	: 	return "tarscore.boolean";
        case Builtin::KindString:	return "tarscore.string";
        case Builtin::KindByte: 	return "tarscore.int8";
        case Builtin::KindShort:	return "tarscore." + string((pPtr->isUnsigned()?"uint8":"int16"));
        case Builtin::KindInt:		return "tarscore." + string((pPtr->isUnsigned()?"uint16":"int32"));
        case Builtin::KindLong: 	return "tarscore." + string((pPtr->isUnsigned()?"uint32":"int64"));
        case Builtin::KindFloat:	return "tarscore.float";
        case Builtin::KindDouble:	return "tarscore.double";
        case Builtin::KindVector:	return "tarscore.vector_context";
        case Builtin::KindMap:	    return "tarscore.mapcls_context";
        case Builtin::KindVoid:	    return "";
    }
    
    return s;
}

/*******************************VectorPtr********************************/
string Tars2Python::tostrVector(const VectorPtr& pPtr) const
{
    string s = "tarscore.vector_context";
    return s;
}

string Tars2Python::tostrMap(const MapPtr& pPtr) const
{
    string s = "tarscore.mapcls_context";
    return s;
}

string Tars2Python::tostrStruct(const StructPtr& pPtr) const
{
    return pPtr->getId();
}

string Tars2Python::tostrEnum(const EnumPtr& pPtr) const
{
    return pPtr->getSid();
}

string Tars2Python::generateInitValue(const TypeIdPtr& pPtr) const
{
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr->getTypePtr());
    string init = "";
    if (bPtr && Builtin::KindBool == bPtr->kind())
    {
        init = " = false";
    }
    
    //枚举强制类型转换在O2编译选项情况下会告警
    EnumPtr ePtr = EnumPtr::dynamicCast(pPtr->getTypePtr());
    if (ePtr)
    {
        if (pPtr->hasDefault())
        {
            string sid = ePtr->getSid();
            init = " = " + pPtr->def() + ";";
        }
        else
        {
            vector<TypeIdPtr>& eMember = ePtr->getAllMemberPtr();
            if (eMember.size() > 0)
            {
                string sid = ePtr->getSid();
                init = " = " + sid.substr(0, sid.find_first_of("::")) + "::" + eMember[0]->getId() + ";";
            }
        }
    }
    return init;
}

string Tars2Python::dispatchWupReadFrom(const TypeIdPtr &pPtr, bool bIsRequire ) const
{
    ostringstream s;
    
    string defaultValue;
    
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr);
    if (bPtr)
    {
        defaultValue = "";
    }
    else
    {
        defaultValue = toPythonType(pPtr->getTypePtr()) + "()";
    }
    
    s << TAB << pPtr->getId() <<  " = _is.get("  << toPythonType(pPtr->getTypePtr()) ;
    s << ", '" << pPtr->getId() << "', " << ((pPtr->isRequire() && bIsRequire) ? "True" : "False") <<"," << defaultValue<< ");" << endl;
    
    return s.str();
}

string Tars2Python::dispatchWupWriteTo(const TypeIdPtr& pPtr) const
{
    ostringstream s;
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr->getTypePtr());
    if (bPtr)
    {
        s << TAB << "_os.put(" << toPythonType(pPtr->getTypePtr()) << ", '"  << pPtr->getId()  << "'," << pPtr->getId() << ".value);" << endl;
    }
    else
    {
        s << TAB << "_os.put(" << toPythonType(pPtr->getTypePtr()) << ", '"  << pPtr->getId()  << "'," << pPtr->getId() << ");" << endl;
    }
    
    return s.str();
}
string Tars2Python::dispatchWupWriteToReturn(const TypeIdPtr &pPtr) const
{
    string returnId = "";
    ostringstream s;
    s << TAB << "_os.put(" << toPythonType(pPtr->getTypePtr()) << ", '"  <<returnId << "'," << pPtr->getId() << ");" << endl;
    return s.str();
}


string Tars2Python::dispatchReadFrom(const TypeIdPtr& pPtr, bool bIsRequire) const
{
    ostringstream s;

    string defaultValue;
    
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr);
    if (bPtr)
    {
        defaultValue = "";
    }
    else
    {
        defaultValue = toPythonType(pPtr->getTypePtr()) + "()";
    }
    
    s << TAB << pPtr->getId() <<  " = _is.read("  << toPythonType(pPtr->getTypePtr()) ;
    s << ", " << pPtr->getTag() << ", " << ((pPtr->isRequire() && bIsRequire) ? "True" : "False") <<"," << defaultValue<< ");" << endl;
    
    return s.str();
}

string Tars2Python::dispatchWriteTo(const TypeIdPtr& pPtr) const
{
    ostringstream s;
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr->getTypePtr());
    if (bPtr)
    {
        s << TAB << "_os.write(" << toPythonType(pPtr->getTypePtr()) << ", "  << pPtr->getTag()  << "," << pPtr->getId() << ".value);" << endl;
    }
    else
    {
        s << TAB << "_os.write(" << toPythonType(pPtr->getTypePtr()) << ", "  << pPtr->getTag()  << "," << pPtr->getId() << ");" << endl;
    }

    return s.str();
}

string Tars2Python::dispatchWriteToReturn(const TypeIdPtr &pPtr) const
{
    ostringstream s;

    s << TAB << "_os.write(" << toPythonType(pPtr->getTypePtr()) << ", "  << pPtr->getTag()  << "," << pPtr->getId() << ");" << endl;
    
    return s.str();
}

string Tars2Python::dispatchJsonReadFrom(const TypeIdPtr &pPtr, bool bIsRequire ) const
{
    ostringstream s;
    
    string defaultValue;
    
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr);
    if (bPtr)
    {
        defaultValue = "";
    }
    else
    {
        defaultValue = toPythonType(pPtr->getTypePtr()) + "()";
    }
    
    s << TAB << pPtr->getId() <<  " = _is.read("  << toPythonType(pPtr->getTypePtr()) ;
    s << ", '" << pPtr->getId() << "', " << ((pPtr->isRequire() && bIsRequire) ? "True" : "False") <<"," << defaultValue<< ");" << endl;
    
    return s.str();
}

string Tars2Python::dispatchJsonWriteTo(const TypeIdPtr& pPtr) const
{
    ostringstream s;
    BuiltinPtr bPtr = BuiltinPtr::dynamicCast(pPtr->getTypePtr());
    if (bPtr)
    {
        s << TAB << "_os.write(" << toPythonType(pPtr->getTypePtr()) << ", '"  << pPtr->getId()  << "'," << pPtr->getId() << ".value);" << endl;
    }
    else
    {
        s << TAB << "_os.write(" << toPythonType(pPtr->getTypePtr()) << ", '"  << pPtr->getId()  << "'," << pPtr->getId() << ");" << endl;
    }
    
    return s.str();
}
string Tars2Python::dispatchJsonWriteToReturn(const TypeIdPtr &pPtr) const
{
    string returnId = "";
    ostringstream s;
    s << TAB << "_os.write(" << toPythonType(pPtr->getTypePtr()) << ", '"  <<returnId << "'," << pPtr->getId() << ");" << endl;
    return s.str();
}

string Tars2Python::generateResponse(const OperationPtr &pPtr, const string &cn) const
{
    ostringstream s;
    //回调
    s << TAB << "def " << pPtr->getId() << "(self";
    
    vector<ParamDeclPtr>& vParamDecl = pPtr->getAllParamDeclPtr();
    
    for (size_t i = 0; i < vParamDecl.size(); i++)
    {
        s << "," << vParamDecl[i]->getTypeIdPtr()->getId();
    }
    s << ",current):" << endl;
    
    s << TAB << TAB << "raise NotImplementedError(); " << endl;

    return s.str();
}

string Tars2Python::generateAsyncResponse(const OperationPtr &pPtr, const string &cn) const
{
    ostringstream s;
    //异步回调
    s << TAB << "@staticmethod" <<endl;
    s << TAB << "def async_response_" << pPtr->getId() << "( current";
    
    if (pPtr->getReturnPtr()->getTypePtr())
    {
        s << ", " << pPtr->getReturnPtr()->getId();
    }
    
    vector<ParamDeclPtr>& vParamDecl = pPtr->getAllParamDeclPtr();
    
    for (size_t i = 0; i < vParamDecl.size(); i++)
    {
        if (!vParamDecl[i]->isOut()) continue;

        s << ", " << vParamDecl[i]->getTypeIdPtr()->getId();

    }
    s << "):" << endl;
    
    INC_TAB;
    
    //WUP输出参数
    if (1)
    {
        s << TAB << "if current.getRequestVersion() == tarsconst.WUPVERSION:" << endl;
        INC_TAB;
    
        s << TAB <<  "_os = tarscore.TarsUniPacket();" << endl;
        if (pPtr->getReturnPtr()->getTypePtr())
        {
            s << dispatchWupWriteToReturn(pPtr->getReturnPtr()) ;
        }
        for (size_t i = 0; i < vParamDecl.size(); i++)
        {
            if (!vParamDecl[i]->isOut()) continue;
        
            s << dispatchWupWriteTo(vParamDecl[i]->getTypeIdPtr()) ;
        }
        s << TAB<<endl;
        s << TAB << "current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.encode());" << endl;
        
        DEL_TAB;
    }
    //JSON输出参数
    if (1)
    {
        s << TAB <<endl;
        s << TAB << "elif current.getRequestVersion() == tarsconst.JSONVERSION:" << endl;
        INC_TAB;
    
        s << TAB <<  "_os = tarscore.JsonOutputStream();" << endl;
        if (pPtr->getReturnPtr()->getTypePtr())
        {
            s << dispatchJsonWriteToReturn(pPtr->getReturnPtr()) ;
        }
        for (size_t i = 0; i < vParamDecl.size(); i++)
        {
            if (!vParamDecl[i]->isOut()) continue;
        
            s << dispatchJsonWriteTo(vParamDecl[i]->getTypeIdPtr()) ;
        }
        s << TAB<<endl;
        s << TAB << "current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());" << endl;
        
        DEL_TAB;
    }

    //TARS输出参数
    if(1)
    {
        s << TAB <<endl;
        s << TAB << "elif current.getRequestVersion() == tarsconst.TARSVERSION:" << endl;
        INC_TAB;
    
        s << TAB <<  "_os = tarscore.TarsOutputStream();" << endl;
        if (pPtr->getReturnPtr()->getTypePtr())
        {
            s << dispatchWriteToReturn(pPtr->getReturnPtr()) ;
        }
        for (size_t i = 0; i < vParamDecl.size(); i++)
        {
            if (!vParamDecl[i]->isOut()) continue;
        
            s << dispatchWriteTo(vParamDecl[i]->getTypeIdPtr()) ;
        }
        s << TAB<<endl;
        s << TAB << "current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());" << endl;
    
        DEL_TAB;
    }
    
    DEL_TAB;
    
    return s.str();
}

string Tars2Python::generateAsyncResponsePush(const OperationPtr &pPtr, const string &cn) const
{
    ostringstream s;
    //异步回调
    s << TAB << "@staticmethod" <<endl;
    s << TAB << "def async_response_push" << pPtr->getId() << "( current";
    
    if (pPtr->getReturnPtr()->getTypePtr())
    {
        s << ", " << pPtr->getReturnPtr()->getId();
    }
    
    vector<ParamDeclPtr>& vParamDecl = pPtr->getAllParamDeclPtr();
    
    for (size_t i = 0; i < vParamDecl.size(); i++)
    {
        if (!vParamDecl[i]->isOut()) continue;
        
        s << ", " << vParamDecl[i]->getTypeIdPtr()->getId();
        
    }
    s << "):" << endl;
    
    INC_TAB;
    
    //WUP输出参数
    if (1)
    {
        s << TAB << "if current.getRequestVersion() == tarsconst.WUPVERSION:" << endl;
        INC_TAB;
        s << TAB <<  "_os = tarscore.TarsUniPacket();" << endl;
        if (pPtr->getReturnPtr()->getTypePtr())
        {
            s << dispatchWupWriteToReturn(pPtr->getReturnPtr()) ;
        }
        for (size_t i = 0; i < vParamDecl.size(); i++)
        {
            if (!vParamDecl[i]->isOut()) continue;
        
            s << dispatchWupWriteTo(vParamDecl[i]->getTypeIdPtr()) ;
        }
        s << TAB <<endl;
        s << TAB << "current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, \""  <<pPtr->getId()  <<  "\", _os.encode());" << endl;
        DEL_TAB;
    }
    //JSON输出参数
    if (1)
    {
        s << TAB<<endl;
        s << TAB << "elif current.getRequestVersion() == tarsconst.JSONVERSION:" << endl;
        INC_TAB;
    
        s << TAB <<  "_os = tarscore.JsonOutputStream();" << endl;
        if (pPtr->getReturnPtr()->getTypePtr())
        {
            s << dispatchJsonWriteToReturn(pPtr->getReturnPtr()) ;
        }
        for (size_t i = 0; i < vParamDecl.size(); i++)
        {
            if (!vParamDecl[i]->isOut()) continue;
        
            s << dispatchJsonWriteTo(vParamDecl[i]->getTypeIdPtr()) ;
        }
        s << TAB <<endl;
        s << TAB << "current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, \""  <<pPtr->getId()  <<  "\", _os.getBuffer());" << endl;

        DEL_TAB;
    }
    //TARS输出参数
    if(1)
    {
        s << TAB<<endl;
        s << TAB << "elif current.getRequestVersion() == tarsconst.TARSVERSION:" << endl;
        INC_TAB;
        
        s << TAB <<  "_os = tarscore.TarsOutputStream();" << endl;
        if (pPtr->getReturnPtr()->getTypePtr())
        {
            s << dispatchWriteToReturn(pPtr->getReturnPtr()) ;
        }
        for (size_t i = 0; i < vParamDecl.size(); i++)
        {
            if (!vParamDecl[i]->isOut()) continue;
            
            s << dispatchWriteTo(vParamDecl[i]->getTypeIdPtr()) ;
        }
        s << TAB <<endl;
        s << TAB << "current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, \""  <<pPtr->getId()  <<  "\", _os.getBuffer());" << endl;
        
        DEL_TAB;
    }
    
    DEL_TAB;
    
    return s.str();
}

string Tars2Python::generateSvrDispatch(const OperationPtr &pPtr, const string &cn)
{
    ostringstream s;

    vector<ParamDeclPtr>& vParamDecl = pPtr->getAllParamDeclPtr();
    
    //WUP 协议支持
    if(1)
    {
        {
            //WUP的支持
            s << TAB << "if current.getRequestVersion() == tarsconst.WUPVERSION:" << endl;
    
            INC_TAB;
    
            s << TAB << "_is = tarscore.TarsUniPacket();" << endl;
            s << TAB << "_is.decode( current.getRequestBuffer());" << endl;
            
            //请求参数
            for (size_t i = 0; i < vParamDecl.size(); i++)
            {
                s << dispatchWupReadFrom(vParamDecl[i]->getTypeIdPtr(), (!vParamDecl[i]->isOut()));
            }
            
            DEL_TAB;
        }
    
        //调用函数部分
        {
            INC_TAB;
            s << TAB << endl;
            //有返回值
            if (pPtr->getReturnPtr()->getTypePtr()) {
                //有返回值的函数调用
                s << TAB << pPtr->getReturnPtr()->getId() << " = " << "self." << pPtr->getId() << "(";
            } else {
                //无返回值的函数调用
                s << TAB << "self." << pPtr->getId() << "(";
            }
        
            for (size_t i = 0; i < vParamDecl.size(); i++) {
                s << vParamDecl[i]->getTypeIdPtr()->getId();
                if (i != vParamDecl.size() - 1) {
                    s << ",";
                } else {
                    s << ", current);" << endl;
                }
            }
            if (vParamDecl.size() == 0) {
                s << "current);" << endl;
            }
            DEL_TAB;
        }
    
        //应答部分
        {
            INC_TAB;
            s << TAB << endl;
            s << TAB << "if current.isResponse():" << endl;
            INC_TAB;
            s << TAB << "_os = " << string("tarscore") + ".TarsUniPacket() ;" << endl;
        
            //返回值
            if (pPtr->getReturnPtr()->getTypePtr()) {
                s << dispatchWupWriteToReturn(pPtr->getReturnPtr());
            }
            //解码输出参数
            for (size_t i = 0; i < vParamDecl.size(); i++) {
                if (vParamDecl[i]->isOut()) {
                    s << dispatchWupWriteTo(vParamDecl[i]->getTypeIdPtr());
                }
            }
            s << TAB << "response.assign(_os.encode());" << endl;
            DEL_TAB;
        
            s << TAB << "return tarsconst.TARSSERVERSUCCESS;" << endl;
            DEL_TAB;
        }

    }
    
    //Json协议支持
    if(1)
    {
        {
            s << TAB <<endl;
            //WUP的支持
            s << TAB << "elif current.getRequestVersion() == tarsconst.JSONVERSION:" << endl;
        
            INC_TAB;
            
            s << TAB << "_is = tarscore.JsonInputStream( json.loads(current.getRequestBuffer()));" << endl;
            //请求参数
            for (size_t i = 0; i < vParamDecl.size(); i++)
            {
                s << dispatchJsonReadFrom(vParamDecl[i]->getTypeIdPtr(), (!vParamDecl[i]->isOut()));
            }
        
            DEL_TAB;
        }
        
        //调用函数部分
        {
            INC_TAB;
            s << TAB << endl;
            //有返回值
            if (pPtr->getReturnPtr()->getTypePtr()) {
                //有返回值的函数调用
                s << TAB << pPtr->getReturnPtr()->getId() << " = " << "self." << pPtr->getId() << "(";
            } else {
                //无返回值的函数调用
                s << TAB << "self." << pPtr->getId() << "(";
            }
        
            for (size_t i = 0; i < vParamDecl.size(); i++) {
                s << vParamDecl[i]->getTypeIdPtr()->getId();
                if (i != vParamDecl.size() - 1) {
                    s << ",";
                } else {
                    s << ", current);" << endl;
                }
            }
            if (vParamDecl.size() == 0) {
                s << "current);" << endl;
            }
            DEL_TAB;
        }
    
        //应答部分
        {
            INC_TAB;
            s << TAB << endl;
            s << TAB << "if current.isResponse():" << endl;
            INC_TAB;
            s << TAB << "_os = " << string("tarscore") + ".JsonOutputStream() ;" << endl;
            
            //返回值
            if (pPtr->getReturnPtr()->getTypePtr()) {
                s << dispatchJsonWriteToReturn(pPtr->getReturnPtr());
            }
            //解码输出参数
            for (size_t i = 0; i < vParamDecl.size(); i++) {
                if (vParamDecl[i]->isOut()) {
                    s << dispatchJsonWriteTo(vParamDecl[i]->getTypeIdPtr());
                }
            }
            s << TAB << "response.assign(_os.getBuffer());" << endl;
            DEL_TAB;
        
            s << TAB << "return tarsconst.TARSSERVERSUCCESS;" << endl;
            DEL_TAB;
        }

    }
    
    //TARS协议支持
    if(1)
    {
        {
            s << TAB << endl;
            //TARS的支持
            s << TAB << "elif current.getRequestVersion() == tarsconst.TARSVERSION:" << endl;
        
            INC_TAB;
            s << TAB << "_is = tarscore.TarsInputStream(current.getRequestBuffer());" << endl;
        
            //普通tars请求
            for (size_t i = 0; i < vParamDecl.size(); i++) {
                s << dispatchReadFrom(vParamDecl[i]->getTypeIdPtr(), (!vParamDecl[i]->isOut()));
            }
            DEL_TAB;
        }
        
        //调用函数部分
        {
            INC_TAB;
            s << TAB << endl;
            //有返回值
            if (pPtr->getReturnPtr()->getTypePtr()) {
                //有返回值的函数调用
                s << TAB << pPtr->getReturnPtr()->getId() << " = " << "self." << pPtr->getId() << "(";
            } else {
                //无返回值的函数调用
                s << TAB << "self." << pPtr->getId() << "(";
            }
        
            for (size_t i = 0; i < vParamDecl.size(); i++) {
                s << vParamDecl[i]->getTypeIdPtr()->getId();
                if (i != vParamDecl.size() - 1) {
                    s << ",";
                } else {
                    s << ", current);" << endl;
                }
            }
            if (vParamDecl.size() == 0) {
                s << "current);" << endl;
            }
            DEL_TAB;
        }
    
        //应答部分
        {
            INC_TAB;
            s << TAB << endl;
            s << TAB << "if current.isResponse():" << endl;
            INC_TAB;
            s << TAB << "_os = " << m_sNamespace + ".TarsOutputStream() ;" << endl;
        
            if (pPtr->getReturnPtr()->getTypePtr()) {
                s << dispatchWriteToReturn(pPtr->getReturnPtr());
            }
            //解码输出参数
            for (size_t i = 0; i < vParamDecl.size(); i++) {
                if (vParamDecl[i]->isOut()) {
                    s << dispatchWriteTo(vParamDecl[i]->getTypeIdPtr());
                }
            }
            s << TAB << "response.assign(_os.getBuffer());" << endl;
            DEL_TAB;
        
            s << TAB << "return tarsconst.TARSSERVERSUCCESS;" << endl;
            DEL_TAB;
        }
    }
    return s.str();
}

string Tars2Python::generateSvrIfs(const InterfacePtr &pPtr, const NamespacePtr &nPtr)
{
    ostringstream s;
    vector<OperationPtr>& vOperation = pPtr->getAllOperationPtr();
    std::sort(vOperation.begin(), vOperation.end(), SortOperation());
    
    s << TAB <<  "#servant for server " << endl;
    s << TAB << "class " << pPtr->getId() << " (Servant):" << endl;

    INC_TAB;
    
    if(1)
    {
        s << TAB << "def onDispatch(self,current ,response):" << endl;
        //生成服务端接口
        INC_TAB;
        s << TAB << "func_name = current.getFuncName()" << endl;
        
        for (size_t i = 0; i < vOperation.size(); i++)
        {
            if (i ==0 )
            {
                s << TAB << "if func_name == \"" << vOperation[i]->getId() << "\":" << endl;
            }
            else
            {
                s << TAB << "elif func_name == \"" << vOperation[i]->getId() << "\":" << endl;
            }
            INC_TAB;

            s << generateSvrDispatch(vOperation[i], pPtr->getId()) << endl;
            
            DEL_TAB;
//            s << endl;
        }
        
        s << TAB << "return tarsconst.TARSSERVERNOFUNCERR;" << endl;
        DEL_TAB;
    
    }
    
    //生成函数回调
    if (1)
    {
        //生成服务端接口
        s << endl;
        //生成服务器端异步回消息接口
        for (size_t i = 0; i < vOperation.size(); i++)
        {
            s << generateAsyncResponse(vOperation[i], pPtr->getId()) << endl;
        
            s << generateAsyncResponsePush(vOperation[i], pPtr->getId()) << endl;
        }
    
        s << endl;
        //生成服务器端异步回消息接口
        for (size_t i = 0; i < vOperation.size(); i++)
        {
            s << generateResponse(vOperation[i], pPtr->getId()) << endl;
            
        }
    }
    return s.str();
}
