#pragma once
#include <shlobj.h>
#include <knownfolders.h>
#include <filesystem>
namespace fs=std::filesystem;
wstring lastFile,detailPath;
int fileIndex=-1;
ICoreWebView2DownloadOperation* transfer=nullptr;
void finishTasks(LPCWSTR data);
constexpr UINT transferDone=WM_APP+44;

struct DownloadHandler final: ICoreWebView2DownloadStartingEventHandler {
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,void** out) override {
        *out=nullptr;
        if(id!=IID_IUnknown && id!=IID_ICoreWebView2DownloadStartingEventHandler)return E_NOINTERFACE;
        *out=this;
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override{return 2;}
    ULONG STDMETHODCALLTYPE Release() override{return 1;}
    HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2*,ICoreWebView2DownloadStartingEventArgs* args) override{
        if(!readingTasks || detailPath.empty() || fileIndex<0 || transfer)return S_OK;
        PWSTR folder=nullptr,original=nullptr;
        args->get_ResultFilePath(&original);
        SHGetKnownFolderPath(FOLDERID_Downloads,0,nullptr,&folder);
        fs::path name=original?fs::path(original).filename():fs::path();
        fs::path directory=folder?folder:L"";
        CoTaskMemFree(folder);
        CoTaskMemFree(original);
        std::error_code ec;
        auto destination=directory/name;
        for(int i=1;fs::exists(destination,ec)&&!ec&&i<10000;i++)
            destination=directory/(name.stem().wstring()+L" ("+to_wstring(i)+L")"+name.extension().wstring());
        if(directory.empty()||name.empty()||ec||fs::exists(destination,ec)||ec||
           FAILED(args->put_ResultFilePath(destination.c_str()))||FAILED(args->get_DownloadOperation(&transfer))){
            args->put_Cancel(TRUE);
            PostMessageW(window,transferDone,0,0);
            return S_OK;
        }
        args->put_Handled(TRUE);
        KillTimer(window,3);
        SetTimer(window,2,300000,nullptr);
        SetTimer(window,4,300,nullptr);
        return S_OK;
    }
} downloadHandler;

void checkTransfer(){
    COREWEBVIEW2_DOWNLOAD_STATE state;
    if(!transfer || FAILED(transfer->get_State(&state)))state=COREWEBVIEW2_DOWNLOAD_STATE_INTERRUPTED;
    if(state==COREWEBVIEW2_DOWNLOAD_STATE_IN_PROGRESS)return;
    PWSTR path=nullptr;
    if(transfer&&state==COREWEBVIEW2_DOWNLOAD_STATE_COMPLETED)transfer->get_ResultFilePath(&path);
    if(path){
        lastFile=path;
        CoTaskMemFree(path);
        dashboard->PostWebMessageAsString((L"saved:"+lastFile).c_str());
    }
    finishTasks(state==COREWEBVIEW2_DOWNLOAD_STATE_COMPLETED?L"{\"saved\":true}":L"{\"fileError\":true}");
}
void revealFile(){
    if(lastFile.empty())return;
    auto item=ILCreateFromPathW(lastFile.c_str());
    if(item){
        SHOpenFolderAndSelectItems(item,0,nullptr,0);
        ILFree(item);
    }
}

