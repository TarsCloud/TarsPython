#include "util/tc_option.h"
#include "util/tc_file.h"
#include "tars2python.h"

void usage()
{
    cout << "Usage : tars2py [OPTION] tarsfile" << endl;
    cout << "  --dir=DIRECTORY generate source file to DIRECTORY(生成文件到目录DIRECTORY,默认为当前目录)" << endl;
    cout << "  --base-package=NAME  package prefix, default ''(package 的前缀，比如 com.upchina. )" << endl;
    cout << "  --import-preffix=NAME  import prefix, default ''(import 的前缀 )" << endl;
    cout << "  --include=\"dir1;dir2;dir3\"      设置tars文件搜索路径" << endl;
    cout << "  --with-tars " << endl;
    cout << "  tars2py support type: bool byte short int long float double vector map" << endl;
    exit(0);
}

void check(vector<string> &vTars)
{
    for(size_t i  = 0; i < vTars.size(); i++)
    {
        string ext  = tars::TC_File::extractFileExt(vTars[i]);
        if(ext == "tars")
        {
            if(!tars::TC_File::isFileExist(vTars[i]))
            {
                cerr << "file '" << vTars[i] << "' not exists" << endl;
                usage();
                exit(0);
            }
        }
        else
        {
            cerr << "only support tars file." << endl;
            usage();
            exit(0);
        }
    }
}

int main(int argc, char* argv[])
{
    if(argc < 2)
    {
        usage();
    }
    
    tars::TC_Option option;
    option.decode(argc, argv);
    vector<string> vTars = option.getSingle();
    check(vTars);
    
    if(option.hasParam("help"))
    {
        usage();
    }
    
    Tars2Python j2python;
    if (option.hasParam("dir"))
    {
        j2python.setBaseDir(option.getValue("dir"));
    }
    else
    {
        j2python.setBaseDir(".");
    }
    
    if(option.hasParam("base-package"))
    {
        j2python.setBasePackage(option.getValue("base-package"));
    }
    else
    {
        j2python.setBasePackage("");
    }
    
    g_globalParam.importPreffix = option.getValue("import-preffix");
    if (!g_globalParam.importPreffix.empty())
    {
        g_globalParam.importPreffix = g_globalParam.importPreffix + ".";
    }
    
    try
    {
        //增加include搜索路径
        g_parse->addIncludePath(option.getValue("include"));
        //是否可以以tars开头
        g_parse->setTars(option.hasParam("with-tars"));
        for (size_t i = 0; i < vTars.size(); i++)
        {
            g_parse->parse(vTars[i]);
            j2python.createFile(vTars[i]);
        }
    }
    catch(exception & e)
    {
        cerr<<e.what()<<endl;
    }

    return 0;
}
