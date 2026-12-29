#include <windows.h>
#include "WebView2.h"
#include <string>
#include <atomic>
#include "taskbar.h"
using namespace std;
template<class Interface, class Arg, const IID& guid>
struct Handler final : Interface {
    atomic<ULONG> refs{1};
    HRESULT (*callback)(HRESULT,Arg);
    Handler(HRESULT (*fn)(HRESULT,Arg)):callback(fn){}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        *out=nullptr;
        if(id!=IID_IUnknown && id!=guid) return E_NOINTERFACE;
        *out=this;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {return ++refs;}
    ULONG STDMETHODCALLTYPE Release() override {
        auto n=--refs;
        if(!n) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr,Arg value) override {return callback(hr,value);}
};
HWND window,backButton,retryButton;
ICoreWebView2Controller* controller;
ICoreWebView2* browser;
ICoreWebView2Controller* front;
ICoreWebView2* dashboard;
ICoreWebView2Environment* runtime;
const wchar_t* feed=L"https://www.gosuslugi.ru/school/feed";
enum Mode {Home,Reading,Login,Closing};
Mode mode=Home;
wstring snapshot=L"null";
wstring celebrated;
bool dark=false;
wstring settings;
bool loginError=false;
bool startupRetried=false;
bool startupTimeout=false;
ULONGLONG loginSeenAt=0;
HWND loginNotice;
bool readingFinals=false;
bool readingTasks=false;
bool showTasks=false;
#include "downloads.h"
bool openingResource=false;
bool openExternal(const wstring& url){
    if((url.rfind(L"https://",0)!=0 && url.rfind(L"http://",0)!=0) ||
       url.find_first_of(L"\r\n\t\"")!=wstring::npos)return false;
    return reinterpret_cast<INT_PTR>(ShellExecuteW(window,L"open",url.c_str(),nullptr,nullptr,SW_SHOWNORMAL))>32;
}
template<class Base,class Args,const IID& iid>
struct ResourceHandler final:Base{
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,void** out) override{
        *out=nullptr;
        if(id!=IID_IUnknown && id!=iid)return E_NOINTERFACE;
        *out=this;
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override{return 2;}
    ULONG STDMETHODCALLTYPE Release() override{return 1;}
    HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2* source,Args* args) override{
        if(source!=browser||!openingResource)return S_OK;
        LPWSTR uri=nullptr;
        if constexpr(is_same_v<Args,ICoreWebView2SourceChangedEventArgs>){
            source->get_Source(&uri);
            if(!uri||wstring(uri).rfind(L"https://www.gosuslugi.ru/school/homework",0)==0){
                CoTaskMemFree(uri);
                return S_OK;
            }
        }else{
            args->get_Uri(&uri);
            if constexpr(is_same_v<Args,ICoreWebView2NewWindowRequestedEventArgs>)args->put_Handled(TRUE);
            else args->put_Cancel(TRUE);
        }
        openingResource=false;
        bool ok=uri&&openExternal(uri);
        CoTaskMemFree(uri);
        finishTasks(ok?L"{\"opened\":true}":L"{\"linkError\":true}");
        return S_OK;
    }
};
ResourceHandler<ICoreWebView2NewWindowRequestedEventHandler,ICoreWebView2NewWindowRequestedEventArgs,IID_ICoreWebView2NewWindowRequestedEventHandler> resourcePopup;
ResourceHandler<ICoreWebView2NavigationStartingEventHandler,ICoreWebView2NavigationStartingEventArgs,IID_ICoreWebView2NavigationStartingEventHandler> resourceNavigation;
ResourceHandler<ICoreWebView2SourceChangedEventHandler,ICoreWebView2SourceChangedEventArgs,IID_ICoreWebView2SourceChangedEventHandler> resourceRoute;
#include <map>
#include <vector>
#include "updates.h"
wstring monday;
map<wstring,wstring> weeks;

wstring checkedKeys(){
    vector<wchar_t> keys(4096);
    while(GetPrivateProfileStringW(L"Completed",nullptr,L"",keys.data(),keys.size(),settings.c_str())>=keys.size()-2)
        keys.resize(keys.size()*2);
    wstring result=L"[";
    for(auto key=keys.data();*key;key+=wcslen(key)+1){
        if(wcsspn(key,L"0123456789abcdef")==wcslen(key)){
            if(result.size()>1)result+=L",";
            result+=L"\""+wstring(key)+L"\"";
        }
    }
    return result+L"]";
}
wstring tasksScript;
bool backgroundRefresh=false;
wstring progress;
ULONGLONG startedAt=0;
constexpr UINT changeScreen=WM_APP+33;
bool fullscreen=false;
WINDOWPLACEMENT previousPlacement{sizeof(WINDOWPLACEMENT)};
void toggleScreen(){
    if(!fullscreen){
        MONITORINFO monitor{sizeof(MONITORINFO)};
        if(!GetWindowPlacement(window,&previousPlacement) ||
           !GetMonitorInfoW(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST),&monitor)) return;
        const RECT& r=monitor.rcMonitor;
        SetWindowLongPtrW(window,GWL_STYLE,GetWindowLongPtrW(window,GWL_STYLE)&~WS_OVERLAPPEDWINDOW);
        SetWindowPos(window,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);
    }else{
        SetWindowLongPtrW(window,GWL_STYLE,GetWindowLongPtrW(window,GWL_STYLE)|WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(window,&previousPlacement);
        SetWindowPos(window,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);
    }
    fullscreen=!fullscreen;
    if(dashboard)dashboard->PostWebMessageAsJson(fullscreen?L"true":L"false");
}
bool screenKey(UINT key, LPARAM flags){
    if(key!=VK_F11 && !(key==VK_ESCAPE && fullscreen)) return false;
    if(!(flags & (1L<<30))) PostMessageW(window,changeScreen,0,0);
    return true;
}
struct KeyHandler final: ICoreWebView2AcceleratorKeyPressedEventHandler{
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,void** out) override{
        *out=nullptr;
        if(id!=IID_IUnknown && id!=IID_ICoreWebView2AcceleratorKeyPressedEventHandler)return E_NOINTERFACE;
        *out=this;
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override{return 2;}
    ULONG STDMETHODCALLTYPE Release() override{return 1;}
    HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2Controller*,ICoreWebView2AcceleratorKeyPressedEventArgs* args) override{
        COREWEBVIEW2_KEY_EVENT_KIND kind;
        args->get_KeyEventKind(&kind);
        if(kind==COREWEBVIEW2_KEY_EVENT_KIND_KEY_DOWN){
            UINT key=0;
            INT flags=0;
            args->get_VirtualKey(&key);
            args->get_KeyEventLParam(&flags);
            if(screenKey(key,flags))args->put_Handled(TRUE);
        }
        return S_OK;
    }
} keys;
void layout(){
    if(!front) return;
    RECT rect;
    GetClientRect(window,&rect);
    ShowWindow(loginNotice,mode==Login && loginError?SW_SHOW:SW_HIDE);
    ShowWindow(retryButton,mode==Login?SW_SHOW:SW_HIDE);
    ShowWindow(backButton,mode==Login?SW_SHOW:SW_HIDE);
    front->put_Bounds(rect);
    front->put_IsVisible(mode!=Login);
    if(!controller) return;
    controller->put_IsVisible(mode==Login);
    if(mode==Login) rect.top=40;
    controller->put_Bounds(rect);
}
constexpr UINT releaseSite=WM_APP+34;
bool creatingSite=false;

wstring resourcePage;
void closeSite(){
    KillTimer(window,5);
    resourcePage.clear();
    if(!controller) return;
    controller->Close();
    browser->Release();
    controller->Release();
    browser=nullptr;
    controller=nullptr;
}

constexpr UINT cacheFinished=WM_APP+45;
constexpr UINT_PTR cacheDeadline=6;
struct CacheDone final:ICoreWebView2ClearBrowsingDataCompletedHandler{
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,void** out) override{
        if(!out)return E_POINTER;
        *out=nullptr;
        if(id!=IID_IUnknown && id!=IID_ICoreWebView2ClearBrowsingDataCompletedHandler)return E_NOINTERFACE;
        *out=this;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override{return 2;}
    ULONG STDMETHODCALLTYPE Release() override{return 1;}
    HRESULT STDMETHODCALLTYPE Invoke(HRESULT) override{
        if(mode==Closing)PostMessageW(window,cacheFinished,0,0);
        return S_OK;
    }
} cacheDone;

bool clearDiskCache(){
    // Both views share this profile. Keep cookies, site storage and preferences.
    ICoreWebView2_13* view=nullptr;
    if(!dashboard || FAILED(dashboard->QueryInterface(IID_ICoreWebView2_13,reinterpret_cast<void**>(&view))))return false;
    ICoreWebView2Profile* profile=nullptr;
    HRESULT hr=view->get_Profile(&profile);
    view->Release();
    if(FAILED(hr)||!profile)return false;
    ICoreWebView2Profile2* cleaner=nullptr;
    hr=profile->QueryInterface(IID_ICoreWebView2Profile2,reinterpret_cast<void**>(&cleaner));
    profile->Release();
    if(FAILED(hr))return false;
    hr=cleaner->ClearBrowsingData(COREWEBVIEW2_BROWSING_DATA_KINDS_DISK_CACHE,&cacheDone);
    cleaner->Release();
    return SUCCEEDED(hr);
}
HRESULT failure();
HRESULT ready(HRESULT hr,ICoreWebView2Controller* ctl);
void navigateSite(){
    KillTimer(window,5);
    resourcePage.clear();
    if(!browser){
        if(creatingSite) return;
        creatingSite=true;
        auto cb=new Handler<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler,ICoreWebView2Controller*,IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(ready);
        HRESULT hr=runtime->CreateCoreWebView2Controller(window,cb);
        cb->Release();
        if(FAILED(hr)){
            creatingSite=false;
            failure();
        }
        return;
    }
    if(mode==Login){
        browser->Navigate(feed);
        return;
    }
    SetTimer(window,3,400,nullptr);
    const wchar_t* url=readingTasks?L"https://www.gosuslugi.ru/school/homework":L"https://www.gosuslugi.ru/school/marks/stats";
    if(readingTasks&&!detailPath.empty())url=detailPath.c_str();
    if(FAILED(browser->Navigate(url)))
        PostMessageW(window,WM_TIMER,2,0);
}

void home(){
    KillTimer(window,2);
    KillTimer(window,3);
    mode=Home;
    PostMessageW(window,releaseSite,0,0);
    layout();
    wstring html=
#include "home.inc"
    ;
    html+=L"completed=new Set("+checkedKeys()+L");";
    if(!monday.empty())html+=L"selected='"+monday+L"';";
    if(fullscreen) html+=L"screenLabel(true);";
    if(updates::downloading)html+=L"updateLabel(2);";
    html+=L"celebrated='"+celebrated+L"';render("+snapshot+(dark?L",true);":L",false);");
    if(showTasks && !loginError && !startupTimeout)html+=L"selectPage(true);";
    if(startupTimeout)html+=L"el('error').textContent='Госуслуги не ответили. Проверьте подключение и нажмите «Обновить всё».';";
    else if(loginError)html+=L"el('error').textContent='Госуслуги запросили вход.';";
    html+=L"</script>";
    dashboard->NavigateToString(html.c_str());
}
void login(bool error){
    KillTimer(window,2);
    KillTimer(window,3);
    readingTasks=false;
    weeks.clear();
    detailPath.clear();
    loginError=error;
    mode=Login;
    layout();

    if(!error || !browser)navigateSite();
}
void loading(){
    wstring page=LR"HTML(<!doctype html><meta charset="utf-8"><style>
    body{margin:0;height:100vh;display:grid;place-content:center;text-align:center;background:#f4f6fb;color:#192742;font:18px "Segoe UI"}
    h1{font-size:clamp(38px,5vw,62px);letter-spacing:-.04em;margin:0 0 10px}
    p{margin:0;opacity:.76}
    div{margin:34px auto 0;width:46px;height:46px;border:5px solid #91a5ea55;border-top-color:#5472ed;border-radius:50%;animation:spin .85s linear infinite}
    @keyframes spin{to{transform:rotate(360deg)}}
    </style>)HTML";
    if(dark) page+=L"<style>body{background:#101622;color:#eef3ff}</style>";
    dashboard->NavigateToString((page+L"<h1>Подождите</h1><p>Идёт обновление оценок</p><div></div><script>chrome.webview.addEventListener('message',e=>{if(typeof e.data==='string')document.querySelector('p').textContent=e.data})</script>").c_str());
}
void loadTasks(){
    if(mode!=Home)return;
    readingTasks=true;
    readingFinals=false;
    backgroundRefresh=true;
    mode=Reading;
    startedAt=GetTickCount64();
    progress.clear();
    if(detailPath.empty()){
        tasksScript=
#include "homework.inc"
        ;
        tasksScript.replace(tasksScript.find(L"WEEK_DATE"),9,monday);
    }else{
        tasksScript=
#include "files.inc"
        ;
        tasksScript.replace(tasksScript.find(L"FILE_INDEX"),10,to_wstring(fileIndex));
    }
    SetTimer(window,2,55000,nullptr);
    if(browser && fileIndex< -1 && resourcePage==detailPath){
        KillTimer(window,5);
        resourcePage.clear();
        SetTimer(window,3,1,nullptr);
        return;
    }
    navigateSite();
}
void finishTasks(LPCWSTR data){
    openingResource=false;
    KillTimer(window,2);
    KillTimer(window,3);
    KillTimer(window,4);
    if(transfer){
        transfer->Release();
        transfer=nullptr;
    }
    if(!detailPath.empty()){
        if(fileIndex==-1 && wstring(data).find(L"\"links\":[{")!=wstring::npos){
            resourcePage=detailPath;
            SetTimer(window,5,60000,nullptr);
        }
        if(fileIndex< -1 && wstring(data)!=L"{\"opened\":true}")data=L"{\"linkError\":true}";
        else if(wstring(data).find(L"\"failed\"")!=wstring::npos)data=L"{\"fileError\":true}";
        detailPath.clear();
        fileIndex=-1;
    }else if(wstring(data).find(L"\"days\"")!=wstring::npos){
        if(wstring(data).find(L"Не удалось загрузить")==wstring::npos)weeks[monday]=data;
    }else if(weeks.count(monday)){
        auto saved=weeks[monday];
        saved.pop_back();
        saved+=L",\"stale\":true}";
        dashboard->PostWebMessageAsJson(saved.c_str());
        data=nullptr;
    }
    readingTasks=false;
    mode=Home;
    if(data)dashboard->PostWebMessageAsJson(data);
    if(resourcePage.empty())PostMessageW(window,releaseSite,0,0);
}
void refresh(){
    if(mode==Reading) return;
    backgroundRefresh=mode==Home && snapshot!=L"null";
    if(mode==Login || startupTimeout) loading();
    startupTimeout=false;
    loginSeenAt=0;
    if(backgroundRefresh)dashboard->PostWebMessageAsString(L"Обновление оценок…");
    loginError=false;
    startedAt=GetTickCount64();
    progress.clear();
    readingFinals=false;
    mode=Reading;
    layout();
    SetTimer(window,2,35000,nullptr);
    navigateSite();
}
HRESULT result(HRESULT hr,LPCWSTR json){
    if(mode!=Reading) return S_OK;
    // Let a transient sign-in redirect finish before showing the portal.
    if(json && wstring(json)==L"\"login\""){
        const auto now=GetTickCount64();
        if(!loginSeenAt)loginSeenAt=now;
        if(now-loginSeenAt<4000){
            SetTimer(window,3,500,nullptr);
            return S_OK;
        }
    }else loginSeenAt=0;
    if(readingTasks){
        if(transfer)return S_OK;
        if(fileIndex< -1 && json && wstring(json)==L"\"resourceReady\""){
            KillTimer(window,3);
            openingResource=true;
            SetTimer(window,2,30000,nullptr);
            if(FAILED(browser->ExecuteScript(L"window.openHomeworkResource()",nullptr)))
                finishTasks(L"{\"linkError\":true}");
        }else if(fileIndex< -1 && json && wstring(json)==L"\"login\""){
            finishTasks(L"{\"linkError\":true}");
        }else if(json && *json==L'{') finishTasks(json);
        else if(json && wstring(json)==L"\"login\"") login(true);
        else{
            if(json && wstring(json).find(L"\"day ")==0 && progress!=json){
                progress=json;
                SetTimer(window,2,20000,nullptr);
                dashboard->PostWebMessageAsString((L"DZ"+progress.substr(5,1)).c_str());
            }
            SetTimer(window,3,300,nullptr);
        }
        return S_OK;
    }
    if(SUCCEEDED(hr)&&json&&*json==L'{'){
        if(readingFinals){
            snapshot.pop_back();
            snapshot+=L",\"finals\":"+wstring(json)+L"}";
        }else{
            snapshot=json;
        }
        for(size_t pos=0;(pos=snapshot.find(L'<',pos))!=wstring::npos;pos+=6)
            snapshot.replace(pos,1,L"\\u003c");
        if(readingFinals) home();
        else{
            readingFinals=true;
            dashboard->PostWebMessageAsString(L"Обновление итоговых оценок…");
            SetTimer(window,2,20000,nullptr);
            browser->Navigate(L"https://www.gosuslugi.ru/school/marks/final");
            SetTimer(window,3,500,nullptr);
        }
    }else if(json && wstring(json)==L"\"login\"") login(true);
    else{
        wstring value=json?json:L"";
        if(!readingFinals && value.size()>3 && value.front()==L'"' && value.find(L'/')!=wstring::npos && value!=progress){
            progress=value;
            wstring label=L"Обновление оценок · "+value.substr(1,value.size()-2);
            dashboard->PostWebMessageAsString(label.c_str());
            SetTimer(window,2,16000,nullptr);
        }
        SetTimer(window,3,220,nullptr);
    }
    return S_OK;
}
void inspect(){
    KillTimer(window,3);
    if(mode!=Reading) return;
    if(GetTickCount64()-startedAt>90000){
        PostMessageW(window,WM_TIMER,2,0);
        return;
    }
    auto cb=new Handler<ICoreWebView2ExecuteScriptCompletedHandler,LPCWSTR,IID_ICoreWebView2ExecuteScriptCompletedHandler>(result);
    const wchar_t* script=readingTasks?tasksScript.c_str():readingFinals?
#include "final.inc"
    :
#include "read.inc"
    ;
    if(FAILED(browser->ExecuteScript(script,cb))) SetTimer(window,3,500,nullptr);
    cb->Release();
}
struct Messages final: ICoreWebView2WebMessageReceivedEventHandler{
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id,void** out) override{
        *out=nullptr;
        if(id!=IID_IUnknown && id!=IID_ICoreWebView2WebMessageReceivedEventHandler) return E_NOINTERFACE;
        *out=this;
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override{return 2;}
    ULONG STDMETHODCALLTYPE Release() override{return 1;}
    HRESULT STDMETHODCALLTYPE Invoke(ICoreWebView2*,ICoreWebView2WebMessageReceivedEventArgs* args) override{
        LPWSTR url=nullptr,msg=nullptr;
        args->get_Source(&url);
        if((mode==Home || (mode==Reading && backgroundRefresh)) && url && wstring(url)==L"about:blank" && SUCCEEDED(args->TryGetWebMessageAsString(&msg))){
            wstring action(msg);
            if(action==L"update")updates::begin(true);
            if(action.rfind(L"celebrate:",0)==0){
                auto key=action.substr(10);
                if(key.size()==16&&key.find_first_not_of(L"0123456789abcdef")==wstring::npos)celebrated=key;
            }
            if(action==L"grades")showTasks=false;
            if(action==L"tasks")showTasks=true;
            if(action==L"reveal")revealFile();
            if(action.rfind(L"open:https://",0)==0||action.rfind(L"open:http://",0)==0){
                if(!openExternal(action.substr(5)))dashboard->PostWebMessageAsJson(L"{\"linkError\":true}");
            }
            if(action.rfind(L"done:",0)==0||action.rfind(L"undo:",0)==0){
                auto key=action.substr(5);
                if(key.size()==16&&key.find_first_not_of(L"0123456789abcdef")==wstring::npos){
                    if(!WritePrivateProfileStringW(L"Completed",key.c_str(),action[0]==L'd'?L"1":nullptr,settings.c_str()))
                        dashboard->PostWebMessageAsJson(L"{\"saveError\":true}");
                }
            }
            if(mode==Home&&(action.rfind(L"week:",0)==0||action.rfind(L"sync:",0)==0)){
                auto date=action.substr(5);
                if(date.size()==10&&date.find_first_not_of(L"0123456789-")==wstring::npos){
                    monday=date;
                    auto cached=weeks.find(date);
                    if(action[0]==L'w'&&cached!=weeks.end())
                        dashboard->PostWebMessageAsJson(cached->second.c_str());
                    else loadTasks();
                }
            }
            if(mode==Home&&action.rfind(L"file:",0)==0){
                auto split=action.find(L':',5);
                if(split!=wstring::npos&&action.substr(split+1).rfind(L"/school/homework/",0)==0){
                    fileIndex=_wtoi(action.substr(5,split-5).c_str());
                    detailPath=L"https://www.gosuslugi.ru"+action.substr(split+1);
                    loadTasks();
                }
            }
            if(action==L"screen") PostMessageW(window,changeScreen,0,0);
            if(action==L"refresh") refresh();
            if(action==L"site"&&!readingTasks) login(false);
            if(action==L"theme"){
                dark=!dark;
                WritePrivateProfileStringW(L"View",L"Dark",dark?L"1":L"0",settings.c_str());
            }
        }
        CoTaskMemFree(url);
        CoTaskMemFree(msg);
        return S_OK;
    }
} messages;
HRESULT failure(){
    MessageBoxW(window,L"Не удалось запустить Microsoft Edge WebView2.",L"Журнал",MB_ICONERROR);
    PostQuitMessage(1);
    return E_FAIL;
}
HRESULT ready(HRESULT hr,ICoreWebView2Controller* ctl){
    if(mode==Closing){if(ctl)ctl->Close();return S_OK;}
    if(FAILED(hr)||!ctl) return failure();
    creatingSite=false;
    if(mode==Home){
        ctl->Close();
        return S_OK;
    }
    controller=ctl;
    ctl->AddRef();
    ctl->get_CoreWebView2(&browser);
    EventRegistrationToken token;
    browser->add_NewWindowRequested(&resourcePopup,&token);
    browser->add_NavigationStarting(&resourceNavigation,&token);
    browser->add_SourceChanged(&resourceRoute,&token);
    ICoreWebView2_4* withDownloads=nullptr;
    if(SUCCEEDED(browser->QueryInterface(IID_ICoreWebView2_4,reinterpret_cast<void**>(&withDownloads)))){
        withDownloads->add_DownloadStarting(&downloadHandler,&token);
        withDownloads->Release();
    }
    controller->add_AcceleratorKeyPressed(&keys,&token);
    layout();
    navigateSite();
    return S_OK;
}
HRESULT frontReady(HRESULT hr,ICoreWebView2Controller* ctl){
    if(FAILED(hr)||!ctl) return failure();
    front=ctl;
    front->AddRef();
    front->get_CoreWebView2(&dashboard);
    EventRegistrationToken token;
    front->add_AcceleratorKeyPressed(&keys,&token);
    dashboard->add_WebMessageReceived(&::messages,&token);
    layout();
    loading();
    SetTimer(window,1,900000,nullptr);
    refresh();
    return S_OK;
}
HRESULT environment(HRESULT hr,ICoreWebView2Environment* env){
    if(FAILED(hr)||!env) return failure();
    auto cb=new Handler<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler,ICoreWebView2Controller*,IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(frontReady);
    runtime=env;
    runtime->AddRef();
    hr=env->CreateCoreWebView2Controller(window,cb);
    cb->Release();
    return FAILED(hr)?failure():S_OK;
}
LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){
    if(mode==Closing){
        if(m==cacheFinished || (m==WM_TIMER && w==cacheDeadline)){
            KillTimer(h,cacheDeadline);
            DestroyWindow(h);
            return 0;
        }
        if(m==WM_CLOSE||m==WM_TIMER||m==WM_COMMAND||m==transferDone||m==changeScreen)return 0;
    }
    switch(m){
    case WM_CLOSE:
        mode=Closing;
        ShowWindow(h,SW_HIDE);
        for(UINT_PTR id=1;id<=5;++id)KillTimer(h,id);
        openingResource=false;
        readingTasks=false;
        closeSite();
        if(!SetTimer(h,cacheDeadline,5000,nullptr)||!clearDiskCache())DestroyWindow(h);
        return 0;
    case transferDone: checkTransfer(); return 0;
    case releaseSite:
        if(mode==Home) closeSite();
        return 0;
    case changeScreen: toggleScreen(); return 0;
    case WM_SIZE: layout(); return 0;
    case WM_COMMAND:
        if(LOWORD(w)==1) home();
        if(LOWORD(w)==2) refresh();
        return 0;
    case WM_TIMER:
        if(w==updates::timer){updates::poll();return 0;}
        if(w==1 && mode==Home) refresh();
        if(w==2 && mode==Reading){
            KillTimer(window,2);
            KillTimer(window,3);
            if(browser) browser->Stop();
            if(readingTasks)finishTasks(L"{\"failed\":true}");
            else if(readingFinals) home();
            else if(backgroundRefresh){
                mode=Home;
                closeSite();
                dashboard->PostWebMessageAsString(L"Госуслуги не ответили вовремя. Показаны прежние данные.");
            }else if(!startupRetried && snapshot==L"null"){
                startupRetried=true;
                dashboard->PostWebMessageAsString(L"Госуслуги не ответили. Повторяем подключение…");
                startedAt=GetTickCount64();
                progress.clear();
                loginSeenAt=0;
                SetTimer(window,2,35000,nullptr);
                navigateSite();
            }else{
                startupTimeout=true;
                home();
            }
        }
        if(w==3) inspect();
        if(w==4 && transfer)checkTransfer();
        if(w==5 && mode==Home && !resourcePage.empty())closeSite();
        return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h,m,w,l);
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,LPWSTR,int){
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    SetCurrentProcessExplicitAppUserModelID(appId);
    SetProcessDPIAware();
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr,path,MAX_PATH);
    settings=wstring(path)+L".ini";
    dark=GetPrivateProfileIntW(L"View",L"Dark",0,settings.c_str())!=0;
    WNDCLASSEXW wc{};
    wc.cbSize=sizeof(wc);
    wc.hInstance=instance;
    auto loadIcon=[instance](int width,int height){
        return static_cast<HICON>(LoadImageW(instance,MAKEINTRESOURCEW(101),IMAGE_ICON,
            GetSystemMetrics(width),GetSystemMetrics(height),LR_SHARED));
    };
    wc.hIcon=loadIcon(SM_CXICON,SM_CYICON);
    wc.hIconSm=loadIcon(SM_CXSMICON,SM_CYSMICON);
    wc.lpfnWndProc=proc;
    wc.lpszClassName=L"School33";
    wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
    wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);
    RegisterClassExW(&wc);
    window=CreateWindowW(wc.lpszClassName,L"Журнал 33",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1390,810,nullptr,nullptr,instance,nullptr);
    SendMessageW(window,WM_SETICON,ICON_BIG,reinterpret_cast<LPARAM>(wc.hIcon));
    SendMessageW(window,WM_SETICON,ICON_SMALL,reinterpret_cast<LPARAM>(wc.hIconSm));
    configureTaskbar(window,path);
    ShowWindow(window,SW_SHOW);
    loginNotice=CreateWindowW(L"STATIC",L"Госуслуги запросили вход.",WS_CHILD,389,10,520,26,window,nullptr,instance,nullptr);
    backButton=CreateWindowW(L"BUTTON",L"На главную",WS_CHILD,8,3,140,34,window,(HMENU)1,instance,nullptr);
    retryButton=CreateWindowW(L"BUTTON",L"Обновить после входа",WS_CHILD,155,3,220,34,window,(HMENU)2,instance,nullptr);
    auto cb=new Handler<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler,ICoreWebView2Environment*,IID_ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(environment);
    // Keep using the existing on-disk WebView2 profile across restarts.
    const wstring profile=wstring(path)+L".WebView2";
    auto hr=CreateCoreWebView2EnvironmentWithOptions(nullptr,profile.c_str(),nullptr,cb);
    cb->Release();
    if(FAILED(hr)) return failure();
    updates::program=path;
    updates::begin(false);
    MSG msg;
    while(GetMessageW(&msg,nullptr,0,0)>0){
        if(msg.message==WM_KEYDOWN && screenKey((UINT)msg.wParam,msg.lParam))continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    closeSite();
    if(dashboard) dashboard->Release();
    if(front){
        front->Close();
        front->Release();
    }
    if(runtime) runtime->Release();
    CoUninitialize();
    return 0;
}







