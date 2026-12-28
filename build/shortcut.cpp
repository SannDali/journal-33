#include <windows.h>
#include <string>
#include <shlobj.h>
#include "../taskbar.h"
int wmain(int argc,wchar_t** argv){
    if(argc!=3 || FAILED(CoInitialize(nullptr)))return 1;
    IShellLinkW* link=nullptr;
    IPersistFile* file=nullptr;
    IPropertyStore* store=nullptr;
    if(FAILED(CoCreateInstance(CLSID_ShellLink,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&link))))return 2;
    if(FAILED(link->QueryInterface(IID_PPV_ARGS(&file)))||FAILED(file->Load(argv[1],STGM_READWRITE)))return 3;
    wchar_t target[MAX_PATH]{};
    if(FAILED(link->GetPath(target,MAX_PATH,nullptr,0))||_wcsicmp(target,argv[2]))return 4;
    if(FAILED(link->QueryInterface(IID_PPV_ARGS(&store))))return 5;
    if(FAILED(setProperty(store,PKEY_AppUserModel_ID,appId))||FAILED(link->SetIconLocation(target,-101)))return 6;
    if(FAILED(store->Commit())||FAILED(file->Save(argv[1],TRUE)))return 7;
    store->Release();
    file->Release();
    link->Release();
    SHChangeNotify(SHCNE_UPDATEITEM,SHCNF_PATHW,target,nullptr);
    SHChangeNotify(SHCNE_UPDATEITEM,SHCNF_PATHW,argv[1],nullptr);
    CoUninitialize();
}

