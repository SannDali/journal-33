#pragma once
#include <winhttp.h>
#include <bcrypt.h>
#include <array>
#include <future>
#include <thread>
#include <fstream>
#include <memory>

namespace updates {
using Version=std::array<unsigned,4>;
constexpr UINT_PTR timer=17;
const wchar_t repo[]=L"/SannDali/journal-33/releases/";
struct Result { wstring tag, error; fs::path file; };
struct Handle {
    HINTERNET value;
    ~Handle(){if(value)WinHttpCloseHandle(value);}
};

bool parseTag(const wstring& tag,Version& out){
    if(tag.empty()||tag.size()>25)return false;
    size_t i=tag[0]==L'v'?1:0;
    out={};
    for(size_t part=0;part<4;++part){
        const auto start=i;
        while(i<tag.size()&&tag[i]>=L'0'&&tag[i]<=L'9'){
            out[part]=out[part]*10+tag[i++]-L'0';
            if(out[part]>65535)return false;
        }
        if(i==start||(i-start>1&&tag[start]==L'0'))return false;
        if(i==tag.size())return part>=1;
        if(tag[i++]!=L'.')return false;
    }
    return false;
}
bool fileVersion(const fs::path& path,Version& out){
    DWORD size=GetFileVersionInfoSizeW(path.c_str(),nullptr);
    if(!size||size>1024*1024)return false;
    vector<BYTE> data(size);
    VS_FIXEDFILEINFO* info=nullptr;
    UINT length=0;
    if(!GetFileVersionInfoW(path.c_str(),0,size,data.data())||
       !VerQueryValueW(data.data(),L"\\",reinterpret_cast<void**>(&info),&length)||
       length<sizeof(*info)||info->dwSignature!=0xfeef04bd)return false;
    out={HIWORD(info->dwFileVersionMS),LOWORD(info->dwFileVersionMS),
         HIWORD(info->dwFileVersionLS),LOWORD(info->dwFileVersionLS)};
    return true;
}
wstring location(HINTERNET request){
    DWORD length=0;
    WinHttpQueryHeaders(request,WINHTTP_QUERY_LOCATION,nullptr,nullptr,&length,nullptr);
    if(!length||length>32768)return {};
    vector<wchar_t> value(length/sizeof(wchar_t)+1);
    if(!WinHttpQueryHeaders(request,WINHTTP_QUERY_LOCATION,nullptr,value.data(),&length,nullptr))return {};
    return value.data();
}
bool fetch(const wstring& path,string& bytes,size_t limit,wstring* tag=nullptr){
    Handle session{WinHttpOpen(L"Journal33-Update",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,nullptr,nullptr,0)};
    if(!session.value)return false;
    WinHttpSetTimeouts(session.value,5000,7000,10000,15000);
    wstring host=L"github.com",url=path;
    const auto start=GetTickCount64();
    for(int hop=0;hop<3;++hop){
        Handle connection{WinHttpConnect(session.value,host.c_str(),443,0)};
        if(!connection.value)return false;
        Handle request{WinHttpOpenRequest(connection.value,tag?L"HEAD":L"GET",url.c_str(),nullptr,nullptr,nullptr,WINHTTP_FLAG_SECURE|WINHTTP_FLAG_ESCAPE_DISABLE)};
        DWORD disabled=WINHTTP_DISABLE_REDIRECTS|WINHTTP_DISABLE_COOKIES;
        if(!request.value||!WinHttpSetOption(request.value,WINHTTP_OPTION_DISABLE_FEATURE,&disabled,sizeof(disabled))||
           !WinHttpSendRequest(request.value,nullptr,0,nullptr,0,0,0)||!WinHttpReceiveResponse(request.value,nullptr))return false;
        DWORD status=0,size=sizeof(status);
        if(!WinHttpQueryHeaders(request.value,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,nullptr,&status,&size,nullptr))return false;
        if(status==302||status==301||status==307||status==308){
            auto next=location(request.value);
            if(tag){
                const wstring prefix=wstring(L"https://github.com")+repo+L"tag/";
                if(next.rfind(prefix,0)!=0)return false;
                *tag=next.substr(prefix.size());
                Version parsed;
                return parseTag(*tag,parsed);
            }
            const wstring asset=L"https://release-assets.githubusercontent.com/";
            if(next.rfind(asset,0)!=0)return false;
            host=L"release-assets.githubusercontent.com";
            url=next.substr(asset.size()-1);
            continue;
        }
        if(tag||status!=200)return false;
        char buffer[32768];
        DWORD n=0;
        bytes.clear();
        while(GetTickCount64()-start<120000){
            if(!WinHttpReadData(request.value,buffer,sizeof(buffer),&n))return false;
            if(!n)return !bytes.empty();
            if(bytes.size()+n>limit)return false;
            bytes.append(buffer,n);
        }
        return false;
    }
    return false;
}
bool matches(string& data,string manifest){
    while(!manifest.empty()&&(manifest.back()=='\n'||manifest.back()=='\r'))manifest.pop_back();
    if(manifest.size()!=75||manifest.substr(64)!="  setup.exe")return false;
    BYTE digest[32];
    BCRYPT_ALG_HANDLE alg=nullptr;
    if(BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0)return false;
    BCRYPT_HASH_HANDLE hash=nullptr;
    auto status=BCryptCreateHash(alg,&hash,nullptr,0,nullptr,0,0);
    if(status>=0){
        status=BCryptHashData(hash,reinterpret_cast<PUCHAR>(data.data()),static_cast<ULONG>(data.size()),0);
        if(status>=0)status=BCryptFinishHash(hash,digest,32,0);
        BCryptDestroyHash(hash);
    }
    BCryptCloseAlgorithmProvider(alg,0);
    if(status<0)return false;
    string hex;
    for(auto b:digest){
        hex+="0123456789abcdef"[b>>4];
        hex+="0123456789abcdef"[b&15];
    }
    return _strnicmp(hex.c_str(),manifest.c_str(),64)==0;
}
Result download(const wstring& tag){
    Version expected,actual;
    if(!parseTag(tag,expected))return {{},L"Некорректная версия."};
    auto base=wstring(repo)+L"download/"+tag+L"/";
    string manifest,bytes;
    if(!fetch(base+L"SHA256SUMS.txt",manifest,2048)||!fetch(base+L"setup.exe",bytes,64*1024*1024))
        return {{},L"Не удалось скачать обновление с GitHub. Попробуйте позже."};
    if(!matches(bytes,manifest))return {{},L"Контрольная сумма не совпала. Установка отменена."};
    GUID id{};
    wchar_t text[40]{};
    if(FAILED(CoCreateGuid(&id))||!StringFromGUID2(id,text,40))return {{},L"Не удалось подготовить папку."};
    PWSTR downloads=nullptr;
    if(FAILED(SHGetKnownFolderPath(FOLDERID_Downloads,0,nullptr,&downloads)))return {{},L"Папка загрузок недоступна."};
    fs::path folder=fs::path(downloads)/(L"Journal33-"+tag+L"-"+wstring(text+1,8));
    CoTaskMemFree(downloads);
    if(!fs::create_directory(folder))return {{},L"Не удалось создать временную папку."};
    const auto file=folder/L"setup.exe";
    ofstream output(file,ios::binary);
    output.write(bytes.data(),bytes.size());
    output.close();
    if(!output||!fileVersion(file,actual)||expected!=actual){
        error_code ec;
        fs::remove(file,ec);fs::remove(folder,ec);
        return {{},L"Не удалось подтвердить версию установщика."};
    }
    return {tag,{},file};
}
Result check(const fs::path& exe){
    wstring tag;
    string ignored;
    Version current,latest;
    if(!fileVersion(exe,current)||!fetch(wstring(repo)+L"latest",ignored,0,&tag)||!parseTag(tag,latest))
        return {{},L"Не удалось проверить обновления на GitHub. Попробуйте позже."};
    return {latest>current?tag:L""};
}

future<Result> pending;
bool manual=false;
bool prompting=false;
bool downloading=false;
void indicate(){
    if(dashboard&&mode==Home)dashboard->PostWebMessageAsJson(
        downloading?L"{\"updater\":2}":pending.valid()&&manual?L"{\"updater\":1}":L"{\"updater\":0}");
}
fs::path program;
void begin(bool requested,wstring tag={}){
    if(prompting)return;
    if(pending.valid()){
        if(requested){
            manual=true;
            MessageBoxW(window,L"Проверка или загрузка обновления уже выполняется.",L"Журнал 33",MB_OK);
        }
        return;
    }
    manual=requested;
    try{
        packaged_task<Result()> job([exe=program,tag]{
            return tag.empty()?check(exe):download(tag);
        });
        auto response=job.get_future();
        thread(std::move(job)).detach();
        pending=std::move(response);
        downloading=!tag.empty();
        if(requested)indicate();
        SetTimer(window,timer,250,nullptr);
    }catch(...){
        if(requested)MessageBoxW(window,L"Не удалось начать проверку.",L"Журнал 33",MB_ICONWARNING);
    }
}
bool saveAttachment(const Result& r){
    IAttachmentExecute* guard=nullptr;
    if(FAILED(CoCreateInstance(CLSID_AttachmentServices,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&guard))))return false;
    auto url=wstring(L"https://github.com")+repo+L"download/"+r.tag+L"/setup.exe";
    bool ok=SUCCEEDED(guard->SetLocalPath(r.file.c_str()))&&SUCCEEDED(guard->SetSource(url.c_str()))&&SUCCEEDED(guard->Save());
    guard->Release();
    return ok;
}
void poll(){
    if(!pending.valid()||pending.wait_for(chrono::seconds(0))!=future_status::ready)return;
    KillTimer(window,timer);
    Result r;
    try{r=pending.get();}catch(...){r.error=L"Не удалось завершить проверку или загрузку.";}
    downloading=false;
    if(manual)indicate();
    const wchar_t* title=L"Обновление Журнала 33";
    prompting=true;
    if(!r.error.empty()){
        if(manual)MessageBoxW(window,r.error.c_str(),title,MB_ICONWARNING);
    }else if(r.tag.empty()){
        if(manual)MessageBoxW(window,L"На GitHub нет более новой версии.",title,MB_ICONINFORMATION);
    }else if(r.file.empty()){
        auto question=L"Доступна версия "+r.tag+L". Скачать обновление с GitHub?\n\nЖурнал проверит файл и покажет его в папке загрузок. Для установки запустите setup.exe.";
        const int reply=MessageBoxW(window,question.c_str(),title,MB_YESNO|MB_ICONINFORMATION|MB_DEFBUTTON2);
        prompting=false;
        if(reply==IDYES&&mode!=Closing)begin(true,r.tag);
        return;
    }else if(!saveAttachment(r)){
        error_code ec;
        fs::remove(r.file,ec);
        fs::remove(r.file.parent_path(),ec);
        MessageBoxW(window,L"Windows не подтвердила сохранение установщика.",title,MB_ICONWARNING);
    }else{
        auto info=L"Версия "+r.tag+L" загружена. Контрольная сумма совпала.\n\nДля установки запустите выделенный setup.exe. Сохраните прежнюю папку установки:\n"+program.parent_path().wstring();
        bool quit=false;
        if(transfer||fileIndex>=0){
            info+=L"\n\nДождитесь загрузки вложения и закройте журнал перед установкой.";
            MessageBoxW(window,info.c_str(),title,MB_ICONINFORMATION);
        }else{
            info+=L"\n\nЗакрыть журнал для установки сейчас?";
            quit=MessageBoxW(window,info.c_str(),title,MB_YESNO|MB_ICONQUESTION)==IDYES;
        }
        auto item=ILCreateFromPathW(r.file.c_str());
        if(item){SHOpenFolderAndSelectItems(item,0,nullptr,0);ILFree(item);}
        if(quit&&mode!=Closing&&!transfer&&fileIndex<0)PostMessageW(window,WM_CLOSE,0,0);
    }
    prompting=false;
}
}
