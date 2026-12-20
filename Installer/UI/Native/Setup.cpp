#define IC_SDK_INTERNAL 1
#include "Interceptor.h"
namespace Interceptor {Init_Result Restore_Controller_Hid_Filters();}
#include <SetupAPI.h>
#include <newdev.h>
#include <cfgmgr32.h>
#include <initguid.h>
#include <devguid.h>
#include <string>
#include <vector>
#include <set>
#include <iostream>
#include <iomanip>
#include <system_error>
#include "SetupHealth.h"
#include "SetupBinding.h"

namespace {
void Check(BOOL ok,const char* operation) { if(!ok)throw std::system_error(static_cast<int>(GetLastError()),std::system_category(),operation); }
std::string ErrorDevice(const std::wstring& device) {
    const auto size=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,device.c_str(),-1,nullptr,0,nullptr,nullptr);
    if(size<=0)return "<unavailable>";
    std::string text(static_cast<std::size_t>(size),'\0');
    if(WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,device.c_str(),-1,text.data(),size,nullptr,nullptr)<=0)return "<unavailable>";
    text.resize(static_cast<std::size_t>(size)-1);return text;
}
struct Devices { HDEVINFO value;~Devices(){if(value!=INVALID_HANDLE_VALUE)SetupDiDestroyDeviceInfoList(value);} };
constexpr wchar_t ControlHardware[]=L"ROOT\\InterceptorGamepadController";
constexpr wchar_t ControlInstance[]=L"ROOT\\InterceptorGamepadController\\0000";
bool IsControl(HDEVINFO set,SP_DEVINFO_DATA& d) {
    wchar_t id[MAX_DEVICE_ID_LEN]{},hardware[4096]{};DWORD type=0;
    Check(SetupDiGetDeviceInstanceIdW(set,&d,id,MAX_DEVICE_ID_LEN,nullptr),"Read control instance");
    if(_wcsnicmp(id,L"ROOT\\InterceptorGamepadController\\",_countof(ControlHardware)))return false;
    if(!SetupDiGetDeviceRegistryPropertyW(set,&d,SPDRP_HARDWAREID,&type,reinterpret_cast<BYTE*>(hardware),sizeof(hardware)-2*sizeof(wchar_t),nullptr)) {
        if(GetLastError()==ERROR_INVALID_DATA)return false;Check(FALSE,"Read control hardware ID");
    }
    if(type!=REG_MULTI_SZ)return false;
    for(const auto* p=hardware;*p;p+=wcslen(p)+1)if(!_wcsicmp(p,ControlHardware))return true;
    return false;
}
bool IsUnboundControlStub(HDEVINFO set,SP_DEVINFO_DATA& device,const wchar_t* instance) {
    if(_wcsicmp(instance,ControlInstance) || !IsEqualGUID(device.ClassGuid,GUID_DEVCLASS_SYSTEM))return false;
    for(const auto property:{SPDRP_HARDWAREID,SPDRP_COMPATIBLEIDS,SPDRP_SERVICE,SPDRP_DRIVER,SPDRP_UPPERFILTERS,SPDRP_LOWERFILTERS}) {
        if(!SetupHealth::Strings(set,device,property).empty())return false;
    }
    return true;
}
void SetControlHardwareId(HDEVINFO set,SP_DEVINFO_DATA& device) {
    constexpr wchar_t hardware[]=L"ROOT\\InterceptorGamepadController\0";
    Check(SetupDiSetDeviceRegistryPropertyW(set,&device,SPDRP_HARDWAREID,
        reinterpret_cast<const BYTE*>(hardware),sizeof(hardware)),"Set root control hardware ID");
}
bool RemoveControlDevice(HDEVINFO set,SP_DEVINFO_DATA& d) {
    SP_REMOVEDEVICE_PARAMS remove{};remove.ClassInstallHeader.cbSize=sizeof(SP_CLASSINSTALL_HEADER);
    remove.ClassInstallHeader.InstallFunction=DIF_REMOVE;remove.Scope=DI_REMOVEDEVICE_GLOBAL;
    Check(SetupDiSetClassInstallParamsW(set,&d,&remove.ClassInstallHeader,sizeof(remove)),"Prepare root control removal");
    Check(SetupDiCallClassInstaller(DIF_REMOVE,set,&d),"Remove root control device");
    SP_DEVINSTALL_PARAMS_W params{};params.cbSize=sizeof(params);
    Check(SetupDiGetDeviceInstallParamsW(set,&d,&params),"Query root removal restart");
    return (params.Flags&(DI_NEEDREBOOT|DI_NEEDRESTART))!=0;
}
bool ConfigureControl(const wchar_t* inf,bool remove) {
    Devices scan{SetupDiGetClassDevsW(nullptr,nullptr,nullptr,DIGCF_ALLCLASSES|(remove?0:DIGCF_PRESENT))};
    Check(scan.value!=INVALID_HANDLE_VALUE,"Enumerate root control devices");
    std::vector<std::wstring> ids;
    bool foundStub=false;
    for(DWORD index=0;;++index) {
        SP_DEVINFO_DATA d{};d.cbSize=sizeof(d);
        if(!SetupDiEnumDeviceInfo(scan.value,index,&d)){if(GetLastError()==ERROR_NO_MORE_ITEMS)break;Check(FALSE,"Enumerate root control device");}
        wchar_t id[MAX_DEVICE_ID_LEN]{};
        if(!SetupDiGetDeviceInstanceIdW(scan.value,&d,id,MAX_DEVICE_ID_LEN,nullptr)) {
            if(GetLastError()==ERROR_NO_SUCH_DEVINST)continue;
            Check(FALSE,"Read root control ID");
        }
        if(IsControl(scan.value,d))ids.emplace_back(id);
        else if(!remove && IsUnboundControlStub(scan.value,d,id))foundStub=true;
    }
    Devices set{SetupDiCreateDeviceInfoList(nullptr,nullptr)};
    Check(set.value!=INVALID_HANDLE_VALUE,"Create root control information set");
    bool reboot=false;
    if(remove) {
        for(const auto& id:ids) {
            SP_DEVINFO_DATA d{};d.cbSize=sizeof(d);Check(SetupDiOpenDeviceInfoW(set.value,id.c_str(),nullptr,0,&d),"Open root control device");
            reboot|=RemoveControlDevice(set.value,d);
        }
        std::cout<<ids.size()<<" root control devices removed\n";return reboot;
    }
    SP_DEVINFO_DATA device{};device.cbSize=sizeof(device);
    bool registered=false,repairedStub=false;
    try {
        if(ids.empty()) {
            if(foundStub && SetupDiOpenDeviceInfoW(set.value,ControlInstance,nullptr,0,&device)
                && IsUnboundControlStub(set.value,device,ControlInstance)) {
                SetControlHardwareId(set.value,device);
                repairedStub=true;
                std::cout<<"Recovered the previously unbound root control device.\n";
            }else{
                device={};device.cbSize=sizeof(device);
                if(!SetupDiCreateDeviceInfoW(set.value,ControlInstance,&GUID_DEVCLASS_SYSTEM,L"Interceptor Control",nullptr,0,&device)) {
                    if(GetLastError()!=ERROR_DEVINST_ALREADY_EXISTS)Check(FALSE,"Create root control device");
                    // A non-present or foreign instance occupies the stable ID.
                    // Reuse any present owned instance on subsequent runs.
                    constexpr wchar_t rootName[]=L"InterceptorGamepadController";
                    Check(SetupDiCreateDeviceInfoW(set.value,rootName,&GUID_DEVCLASS_SYSTEM,L"Interceptor Control",
                        nullptr,DICD_GENERATE_ID,&device),"Allocate a free root control instance");
                }
                SetControlHardwareId(set.value,device);
                Check(SetupDiCallClassInstaller(DIF_REGISTERDEVICE,set.value,&device),"Register root control device");
                registered=true;
            }
        }
        BOOL needsRestart=FALSE;
        Check(UpdateDriverForPlugAndPlayDevicesW(nullptr,ControlHardware,inf,INSTALLFLAG_FORCE|INSTALLFLAG_NONINTERACTIVE,&needsRestart),"Bind root control driver");
        reboot=needsRestart!=FALSE;
    } catch(...) {
        if(registered)try {RemoveControlDevice(set.value,device);}catch(const std::exception& e){std::cerr<<"Root rollback failed: "<<e.what()<<'\n';}
        if(repairedStub && !SetupDiSetDeviceRegistryPropertyW(set.value,&device,SPDRP_HARDWAREID,nullptr,0))
            std::cerr<<"Could not restore the original root hardware property; Windows error "<<GetLastError()<<'\n';
        throw;
    }
    std::cout<<"Root control configured; reboot="<<reboot<<'\n';return reboot;
}
}
int ConfigureControlDriver(const wchar_t* inf,bool remove) {return ConfigureControl(inf,remove)?ERROR_SUCCESS_REBOOT_REQUIRED:0;}
int InstallDriver(const wchar_t* directory,bool restore,bool onlyNew,const wchar_t*,const wchar_t* controlInf) {
    bool needsReboot=false;
    if(!restore && (!onlyNew || controlInf)) {
        const auto path=onlyNew?std::wstring(controlInf):std::wstring(directory)+L"\\InterceptorGamepadControllerControl.inf";
        needsReboot=ConfigureControl(path.c_str(),false);
    }
    if(restore) {
        const auto hid=Interceptor::Restore_Controller_Hid_Filters();
        // Keep the control devnode and its driver while an input stack might
        // still reference this service. The installer must keep its package.
        if(hid.error) {
            std::string detail="Remove HID controller filters; control endpoint retained for recovery";
            if(!hid.error_detail.empty())detail+="; stage: "+hid.error_detail;
            if(!hid.error_device.empty())detail+="; device or class: "+ErrorDevice(hid.error_device);
            throw std::system_error(hid.error,std::system_category(),detail);
        }
        needsReboot|=hid.reboot_required;
    }
    if(restore)needsReboot|=ConfigureControl(nullptr,true);
    return needsReboot?3010:0;
}
