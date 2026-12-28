#pragma once
#include <shobjidl.h>
#include <shellapi.h>
#include <initguid.h>
#include <propkey.h>

constexpr wchar_t appId[]=L"Journal33.Desktop.Journal";

HRESULT setProperty(IPropertyStore* store, REFPROPERTYKEY key, const std::wstring& text){
    PROPVARIANT value{};
    value.vt=VT_LPWSTR;
    value.pwszVal=const_cast<wchar_t*>(text.c_str());
    return store->SetValue(key,value);
}

void configureTaskbar(HWND hwnd,const std::wstring& exe){
    IPropertyStore* store=nullptr;
    if(FAILED(SHGetPropertyStoreForWindow(hwnd,IID_PPV_ARGS(&store)))) return;
    setProperty(store,PKEY_AppUserModel_RelaunchCommand,L"\""+exe+L"\"");
    setProperty(store,PKEY_AppUserModel_RelaunchDisplayNameResource,L"@"+exe+L",-102");
    setProperty(store,PKEY_AppUserModel_RelaunchIconResource,exe+L",-101");
    setProperty(store,PKEY_AppUserModel_ID,appId);
    store->Release();
}
