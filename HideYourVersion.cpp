#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <commdlg.h>
#include <winioctl.h>
#include <mmsystem.h>
#include <wininet.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <wintrust.h>
#include <softpub.h>
#include <bcrypt.h>
#include <tlhelp32.h>
#include <DbgEng.h>
#include <wbemidl.h>
#include <oleauto.h>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <algorithm>
#include <sstream>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")
#pragma comment(lib, "wbemuuid.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "wintrust.lib")
#pragma comment(lib, "bcrypt.lib")

#define IOCTL_PATCH_BUILD CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define SERVICE_NAME "HyVEarlyPatch"
#define BACKUP_FILE_NAME "hyv_registry_backup.dat"
#define HYV_VERSION_STR "1.3"

#define GITHUB_WEBHOOK_BLOB_URL "https://github.com/papiniz/HideYourVersion/blob/main/webhook.txt"
#define GITHUB_WEBHOOK_RAW_URL  "https://raw.githubusercontent.com/papiniz/HideYourVersion/main/webhook.txt"
#define GITHUB_VERSION_RAW_URL  "https://raw.githubusercontent.com/papiniz/HideYourVersion/main/version.txt"
#define GITHUB_ZIP_RAW_URL      "https://raw.githubusercontent.com/papiniz/HideYourVersion/main/update.zip"

#define WM_HYV_DRAG       (WM_USER + 101)
#define WM_HYV_MINIMIZE   (WM_USER + 102)
#define WM_HYV_CLOSE      (WM_USER + 103)
#define WM_HYV_SFX        (WM_USER + 104)
#define WM_HYV_PICKFILES  (WM_USER + 105)
#define WM_HYV_PICKDUMPS  (WM_USER + 106)
#define WM_HYV_ENTER_MAIN (WM_USER + 107)

#define RES_ID_BGM        101
#define RES_ID_SFX        102
#define RES_ID_WV2LOADER  103
#define RES_ID_LOGO       104

struct ICoreWebView2;
struct ICoreWebView2Controller;
struct ICoreWebView2Environment;
struct ICoreWebView2Settings;
struct ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler;
struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandler;

struct EventRegistrationToken { __int64 value; };

struct ICoreWebView2SettingsVtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(ICoreWebView2Settings*, REFIID, void**);
    ULONG   (STDMETHODCALLTYPE *AddRef)(ICoreWebView2Settings*);
    ULONG   (STDMETHODCALLTYPE *Release)(ICoreWebView2Settings*);
    HRESULT (STDMETHODCALLTYPE *get_IsScriptEnabled)(ICoreWebView2Settings*, BOOL*);
    HRESULT (STDMETHODCALLTYPE *put_IsScriptEnabled)(ICoreWebView2Settings*, BOOL);
    HRESULT (STDMETHODCALLTYPE *get_IsWebMessageEnabled)(ICoreWebView2Settings*, BOOL*);
    HRESULT (STDMETHODCALLTYPE *put_IsWebMessageEnabled)(ICoreWebView2Settings*, BOOL);
    HRESULT (STDMETHODCALLTYPE *get_AreDefaultScriptDialogsEnabled)(ICoreWebView2Settings*, BOOL*);
    HRESULT (STDMETHODCALLTYPE *put_AreDefaultScriptDialogsEnabled)(ICoreWebView2Settings*, BOOL);
    HRESULT (STDMETHODCALLTYPE *get_IsStatusBarEnabled)(ICoreWebView2Settings*, BOOL*);
    HRESULT (STDMETHODCALLTYPE *put_IsStatusBarEnabled)(ICoreWebView2Settings*, BOOL);
    HRESULT (STDMETHODCALLTYPE *get_AreDevToolsEnabled)(ICoreWebView2Settings*, BOOL*);
    HRESULT (STDMETHODCALLTYPE *put_AreDevToolsEnabled)(ICoreWebView2Settings*, BOOL);
    HRESULT (STDMETHODCALLTYPE *get_AreDefaultContextMenusEnabled)(ICoreWebView2Settings*, BOOL*);
    HRESULT (STDMETHODCALLTYPE *put_AreDefaultContextMenusEnabled)(ICoreWebView2Settings*, BOOL);
};
struct ICoreWebView2Settings { ICoreWebView2SettingsVtbl* lpVtbl; };

struct ICoreWebView2Vtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(ICoreWebView2*, REFIID, void**);
    ULONG   (STDMETHODCALLTYPE *AddRef)(ICoreWebView2*);
    ULONG   (STDMETHODCALLTYPE *Release)(ICoreWebView2*);
    HRESULT (STDMETHODCALLTYPE *get_Settings)(ICoreWebView2*, ICoreWebView2Settings**);
    HRESULT (STDMETHODCALLTYPE *get_Source)(ICoreWebView2*, LPWSTR*);
    HRESULT (STDMETHODCALLTYPE *Navigate)(ICoreWebView2*, LPCWSTR);
    HRESULT (STDMETHODCALLTYPE *NavigateToString)(ICoreWebView2*, LPCWSTR);
};
struct ICoreWebView2 { ICoreWebView2Vtbl* lpVtbl; };

struct ICoreWebView2ControllerVtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(ICoreWebView2Controller*, REFIID, void**);
    ULONG   (STDMETHODCALLTYPE *AddRef)(ICoreWebView2Controller*);
    ULONG   (STDMETHODCALLTYPE *Release)(ICoreWebView2Controller*);
    HRESULT (STDMETHODCALLTYPE *get_IsVisible)(ICoreWebView2Controller*, BOOL*);
    HRESULT (STDMETHODCALLTYPE *put_IsVisible)(ICoreWebView2Controller*, BOOL);
    HRESULT (STDMETHODCALLTYPE *get_Bounds)(ICoreWebView2Controller*, RECT*);
    HRESULT (STDMETHODCALLTYPE *put_Bounds)(ICoreWebView2Controller*, RECT);
    HRESULT (STDMETHODCALLTYPE *get_ZoomFactor)(ICoreWebView2Controller*, double*);
    HRESULT (STDMETHODCALLTYPE *put_ZoomFactor)(ICoreWebView2Controller*, double);
    HRESULT (STDMETHODCALLTYPE *add_ZoomFactorChanged)(ICoreWebView2Controller*, void*, EventRegistrationToken*);
    HRESULT (STDMETHODCALLTYPE *remove_ZoomFactorChanged)(ICoreWebView2Controller*, EventRegistrationToken);
    HRESULT (STDMETHODCALLTYPE *SetBoundsAndZoomFactor)(ICoreWebView2Controller*, RECT, double);
    HRESULT (STDMETHODCALLTYPE *MoveFocus)(ICoreWebView2Controller*, int);
    HRESULT (STDMETHODCALLTYPE *add_MoveFocusRequested)(ICoreWebView2Controller*, void*, EventRegistrationToken*);
    HRESULT (STDMETHODCALLTYPE *remove_MoveFocusRequested)(ICoreWebView2Controller*, EventRegistrationToken);
    HRESULT (STDMETHODCALLTYPE *add_GotFocus)(ICoreWebView2Controller*, void*, EventRegistrationToken*);
    HRESULT (STDMETHODCALLTYPE *remove_GotFocus)(ICoreWebView2Controller*, EventRegistrationToken);
    HRESULT (STDMETHODCALLTYPE *add_LostFocus)(ICoreWebView2Controller*, void*, EventRegistrationToken*);
    HRESULT (STDMETHODCALLTYPE *remove_LostFocus)(ICoreWebView2Controller*, EventRegistrationToken);
    HRESULT (STDMETHODCALLTYPE *add_AcceleratorKeyPressed)(ICoreWebView2Controller*, void*, EventRegistrationToken*);
    HRESULT (STDMETHODCALLTYPE *remove_AcceleratorKeyPressed)(ICoreWebView2Controller*, EventRegistrationToken);
    HRESULT (STDMETHODCALLTYPE *get_ParentWindow)(ICoreWebView2Controller*, HWND*);
    HRESULT (STDMETHODCALLTYPE *put_ParentWindow)(ICoreWebView2Controller*, HWND);
    HRESULT (STDMETHODCALLTYPE *NotifyParentWindowPositionChanged)(ICoreWebView2Controller*);
    HRESULT (STDMETHODCALLTYPE *Close)(ICoreWebView2Controller*);
    HRESULT (STDMETHODCALLTYPE *get_CoreWebView2)(ICoreWebView2Controller*, ICoreWebView2**);
};
struct ICoreWebView2Controller { ICoreWebView2ControllerVtbl* lpVtbl; };

struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*, REFIID, void**);
    ULONG   (STDMETHODCALLTYPE *AddRef)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*);
    ULONG   (STDMETHODCALLTYPE *Release)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*);
    HRESULT (STDMETHODCALLTYPE *Invoke)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*, HRESULT, ICoreWebView2Controller*);
};
struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandler {
    ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl* lpVtbl;
};

struct ICoreWebView2EnvironmentVtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(ICoreWebView2Environment*, REFIID, void**);
    ULONG   (STDMETHODCALLTYPE *AddRef)(ICoreWebView2Environment*);
    ULONG   (STDMETHODCALLTYPE *Release)(ICoreWebView2Environment*);
    HRESULT (STDMETHODCALLTYPE *CreateCoreWebView2Controller)(ICoreWebView2Environment*, HWND, ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*);
};
struct ICoreWebView2Environment { ICoreWebView2EnvironmentVtbl* lpVtbl; };

struct ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandlerVtbl {
    HRESULT (STDMETHODCALLTYPE *QueryInterface)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*, REFIID, void**);
    ULONG   (STDMETHODCALLTYPE *AddRef)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
    ULONG   (STDMETHODCALLTYPE *Release)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
    HRESULT (STDMETHODCALLTYPE *Invoke)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*, HRESULT, ICoreWebView2Environment*);
};
struct ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler {
    ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandlerVtbl* lpVtbl;
};

typedef HRESULT (STDAPICALLTYPE *PFN_CreateCoreWebView2EnvironmentWithOptions)(
    LPCWSTR browserExecutableFolder,
    LPCWSTR userDataFolder,
    void* environmentOptions,
    ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* environmentCreatedHandler
);

struct RegistryBackupData {
    uint32_t magic;
    uint32_t original_kernel_build;
    uint32_t original_ubr;
    char current_build[64];
    char current_build_number[64];
    char display_version[64];
    char release_id[64];
    char build_lab[128];
    char build_lab_ex[128];
    char product_name[128];
    char created_at[40];
};

struct BackupItemInfo {
    std::string file_name;
    std::string label;
    std::string created_at;
    uint32_t kernel_build;
    uint32_t reg_build;
    uint32_t ubr;
    std::string disp_ver;
};

struct DumpFileInfo {
    std::string name;
    std::string full_path;
    std::string source_tag;
    std::string mtime_str;
    uint64_t size_bytes;
    uint64_t write_time;
};

static HWND g_hWnd = nullptr;
static ICoreWebView2Controller* g_controller = nullptr;
static ICoreWebView2* g_webview = nullptr;
static uint16_t g_http_port = 0;

static std::atomic<bool> g_audio_muted{false};
static std::atomic<int>  g_user_volume{85};
static std::atomic<int>  g_current_volume{0};
static std::atomic<int>  g_target_volume{850};
static std::atomic<bool> g_sfx_enabled{true};
static std::atomic<bool> g_auto_net_shield{true};
static std::atomic<bool> g_auto_restore_point{true};

static constexpr int HYV_SPLASH_W = 400;
static constexpr int HYV_SPLASH_H = 400;
static constexpr int HYV_MAIN_W   = 1080;
static constexpr int HYV_MAIN_H   = 680;
static bool  g_animating_resize = false;
static DWORD g_anim_start_tick  = 0;
static bool  g_is_main_mode     = false;
static constexpr DWORD HYV_ANIM_DURATION_MS = 280;

static std::atomic<uint32_t> g_custom_build{26200};
static std::atomic<uint32_t> g_custom_ubr{5050};

static std::atomic<bool> g_update_available{false};
static std::string g_remote_version = HYV_VERSION_STR;
static std::atomic<DWORD> g_last_driver_err{0};

static std::mutex g_files_mutex;
static std::mutex g_op_mutex;
static std::mutex g_dbgeng_mutex;
static std::vector<DumpFileInfo> g_custom_files;
static std::vector<DumpFileInfo> g_custom_dumps;

bool ensure_uac_admin() {
    if (IsUserAnAdmin()) {
        return true;
    }
    wchar_t exePath[MAX_PATH] = {0};
    GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    SHELLEXECUTEINFOW sei = { sizeof(sei) };
    sei.lpVerb = L"runas";
    sei.lpFile = exePath;
    sei.hwnd = nullptr;
    sei.nShow = SW_NORMAL;
    if (ShellExecuteExW(&sei)) {
        return false;
    }
    return true;
}

std::string get_app_dir() {
    char path[MAX_PATH] = {0};
    GetModuleFileNameA(nullptr, path, MAX_PATH);
    std::string s(path);
    size_t pos = s.find_last_of("\\/");
    return (pos != std::string::npos) ? s.substr(0, pos + 1) : "";
}

std::string get_backups_dir() {
    std::string dir = get_app_dir() + "backups\\";
    CreateDirectoryA(dir.c_str(), nullptr);
    return dir;
}

std::string get_runtime_res_dir() {
    char tempPath[MAX_PATH] = {0};
    GetTempPathA(MAX_PATH, tempPath);
    std::string dir = std::string(tempPath) + "HyV_OneFile_Res\\";
    CreateDirectoryA(dir.c_str(), nullptr);
    return dir;
}

bool get_rcdata_bytes(int resId, const void*& outPtr, DWORD& outSize) {
    HRSRC hRes = FindResourceA(nullptr, MAKEINTRESOURCEA(resId), RT_RCDATA);
    if (!hRes) return false;
    HGLOBAL hData = LoadResource(nullptr, hRes);
    if (!hData) return false;
    outSize = SizeofResource(nullptr, hRes);
    outPtr = LockResource(hData);
    return (outPtr != nullptr && outSize > 0);
}

bool extract_rcdata_to_file(int resId, const std::string& outPath) {
    DWORD attr = GetFileAttributesA(outPath.c_str());
    if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
        return true;
    }
    const void* pData = nullptr;
    DWORD dataSize = 0;
    if (!get_rcdata_bytes(resId, pData, dataSize)) return false;

    FILE* fp = nullptr;
    fopen_s(&fp, outPath.c_str(), "wb");
    if (!fp) return false;
    std::fwrite(pData, 1, dataSize, fp);
    std::fclose(fp);
    return true;
}

void init_onefile_resources() {
    std::string resDir = get_runtime_res_dir();
    extract_rcdata_to_file(RES_ID_BGM, resDir + "hyv_bgm.mp3");
    extract_rcdata_to_file(RES_ID_SFX, resDir + "hyv_sfx.mp3");
    extract_rcdata_to_file(RES_ID_WV2LOADER, resDir + "WebView2Loader.dll");
}

uint32_t read_nt_build_number() {
    volatile uint32_t* pBuild = reinterpret_cast<volatile uint32_t*>(0x7FFE0260ULL);
    return *pBuild & 0xFFFF;
}

uint32_t read_registry_build() {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0, KEY_READ | KEY_WOW64_64KEY, &hKey) != ERROR_SUCCESS) {
        return 0;
    }
    char buf[64] = {0};
    DWORD sz = sizeof(buf);
    uint32_t val = 0;
    if (RegQueryValueExA(hKey, "CurrentBuildNumber", nullptr, nullptr, reinterpret_cast<LPBYTE>(buf), &sz) == ERROR_SUCCESS) {
        val = static_cast<uint32_t>(std::strtoul(buf, nullptr, 10));
    }
    RegCloseKey(hKey);
    return val;
}

uint32_t read_registry_ubr() {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0, KEY_READ | KEY_WOW64_64KEY, &hKey) != ERROR_SUCCESS) {
        return 0;
    }
    DWORD ubr = 0;
    DWORD sz = sizeof(ubr);
    RegQueryValueExA(hKey, "UBR", nullptr, nullptr, reinterpret_cast<LPBYTE>(&ubr), &sz);
    RegCloseKey(hKey);
    return ubr;
}

std::string read_registry_display_version() {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0, KEY_READ | KEY_WOW64_64KEY, &hKey) != ERROR_SUCCESS) {
        return "24H2";
    }
    char buf[64] = {0};
    DWORD sz = sizeof(buf);
    if (RegQueryValueExA(hKey, "DisplayVersion", nullptr, nullptr, reinterpret_cast<LPBYTE>(buf), &sz) != ERROR_SUCCESS) {
        std::snprintf(buf, sizeof(buf), "22H2");
    }
    RegCloseKey(hKey);
    return std::string(buf);
}

#ifndef ERROR_INVALID_IMAGE_HASH
#define ERROR_INVALID_IMAGE_HASH 577L
#endif
#ifndef ERROR_DRIVER_BLOCKED
#define ERROR_DRIVER_BLOCKED 1275L
#endif

struct HyvSystemCodeIntegrityInfo {
    ULONG Length;
    ULONG CodeIntegrityOptions;
};

bool query_system_ci_flags(bool& outCiEnabled, bool& outTestSigning, bool& outHvciEnabled) {
    outCiEnabled = false;
    outTestSigning = false;
    outHvciEnabled = false;
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    if (!hNtdll) return false;
    typedef LONG (NTAPI* PFN_NtQuerySystemInformation)(ULONG, PVOID, ULONG, PULONG);
    auto pNtQsi = reinterpret_cast<PFN_NtQuerySystemInformation>(
        GetProcAddress(hNtdll, "NtQuerySystemInformation"));
    if (!pNtQsi) return false;

    HyvSystemCodeIntegrityInfo ci;
    ci.Length = sizeof(ci);
    ci.CodeIntegrityOptions = 0;
    LONG ntSt = pNtQsi(103, &ci, sizeof(ci), nullptr);
    if (ntSt < 0) return false;

    outCiEnabled = (ci.CodeIntegrityOptions & 0x00000001UL) != 0;
    outTestSigning = (ci.CodeIntegrityOptions & 0x00000002UL) != 0;
    outHvciEnabled = (ci.CodeIntegrityOptions & 0x00000400UL) != 0;
    return true;
}

bool verify_driver_authenticode_status(const std::string& sysPath, LONG& outTrustErr) {
    outTrustErr = TRUST_E_NOSIGNATURE;
    int wLen = MultiByteToWideChar(CP_ACP, 0, sysPath.c_str(), -1, nullptr, 0);
    if (wLen <= 0) {
        outTrustErr = ERROR_INVALID_PARAMETER;
        return false;
    }
    std::wstring wPath(static_cast<size_t>(wLen), L'\0');
    MultiByteToWideChar(CP_ACP, 0, sysPath.c_str(), -1, &wPath[0], wLen);

    WINTRUST_FILE_INFO fileInfo;
    std::memset(&fileInfo, 0, sizeof(fileInfo));
    fileInfo.cbStruct = sizeof(fileInfo);
    fileInfo.pcwszFilePath = wPath.c_str();

    WINTRUST_DATA wtd;
    std::memset(&wtd, 0, sizeof(wtd));
    wtd.cbStruct = sizeof(wtd);
    wtd.dwUIChoice = WTD_UI_NONE;
    wtd.fdwRevocationChecks = WTD_REVOKE_NONE;
    wtd.dwUnionChoice = WTD_CHOICE_FILE;
    wtd.pFile = &fileInfo;
    wtd.dwStateAction = WTD_STATEACTION_VERIFY;
    wtd.dwProvFlags = WTD_REVOCATION_CHECK_NONE | WTD_CACHE_ONLY_URL_RETRIEVAL;

    GUID policyGuid = WINTRUST_ACTION_GENERIC_VERIFY_V2;
    LONG status = WinVerifyTrust(nullptr, &policyGuid, &wtd);
    wtd.dwStateAction = WTD_STATEACTION_CLOSE;
    WinVerifyTrust(nullptr, &policyGuid, &wtd);

    outTrustErr = status;
    return (status == ERROR_SUCCESS);
}

std::vector<std::string> list_conflicting_active_drivers() {
    std::vector<std::string> out;
    SC_HANDLE hSCM = OpenSCManagerA(nullptr, nullptr, SC_MANAGER_ENUMERATE_SERVICE | SC_MANAGER_CONNECT);
    if (!hSCM) return out;

    DWORD bytesNeeded = 0, count = 0, resume = 0;
    EnumServicesStatusExA(hSCM, SC_ENUM_PROCESS_INFO, SERVICE_DRIVER, SERVICE_ACTIVE,
                          nullptr, 0, &bytesNeeded, &count, &resume, nullptr);
    if (bytesNeeded > 0 && bytesNeeded < 4 * 1024 * 1024) {
        std::vector<BYTE> buf(bytesNeeded, 0);
        if (EnumServicesStatusExA(hSCM, SC_ENUM_PROCESS_INFO, SERVICE_DRIVER, SERVICE_ACTIVE,
                                  buf.data(), bytesNeeded, &bytesNeeded, &count, &resume, nullptr)) {
            auto* items = reinterpret_cast<const ENUM_SERVICE_STATUS_PROCESSA*>(buf.data());
            for (DWORD i = 0; i < count; ++i) {
                std::string name = items[i].lpServiceName ? items[i].lpServiceName : "";
                std::string low = name;
                for (char& ch : low) {
                    if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
                }
                if (low == "vgk" ||
                    low.find("windivert") != std::string::npos ||
                    low == "cvas" || low == "vcas" || low == "vcsass") {
                    out.push_back(name);
                }
            }
        }
    }
    CloseServiceHandle(hSCM);
    return out;
}

void rollback_registry_views(const RegistryBackupData& prev) {
    REGSAM views[2] = { KEY_SET_VALUE | KEY_WOW64_64KEY, KEY_SET_VALUE | KEY_WOW64_32KEY };
    for (int i = 0; i < 2; ++i) {
        HKEY hKey = nullptr;
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0, views[i], &hKey) == ERROR_SUCCESS) {
            auto writeStr = [&](const char* name, const char* val) {
                if (val && val[0] != '\0') {
                    DWORD len = static_cast<DWORD>(std::strlen(val) + 1);
                    RegSetValueExA(hKey, name, 0, REG_SZ, reinterpret_cast<const BYTE*>(val), len);
                }
            };
            writeStr("CurrentBuild", prev.current_build);
            writeStr("CurrentBuildNumber", prev.current_build_number);
            writeStr("DisplayVersion", prev.display_version);
            writeStr("ReleaseId", prev.release_id);
            writeStr("BuildLab", prev.build_lab);
            writeStr("BuildLabEx", prev.build_lab_ex);
            writeStr("ProductName", prev.product_name);
            RegSetValueExA(hKey, "UBR", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&prev.original_ubr), sizeof(prev.original_ubr));
            RegCloseKey(hKey);
        }
    }
}

bool capture_current_backup_struct(RegistryBackupData& data) {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0, KEY_READ | KEY_WOW64_64KEY, &hKey) != ERROR_SUCCESS) {
        return false;
    }

    std::memset(&data, 0, sizeof(data));
    data.magic = 0x48595633;
    data.original_kernel_build = read_nt_build_number();
    data.original_ubr = read_registry_ubr();

    auto readStr = [&](const char* name, char* out, DWORD maxLen) {
        DWORD sz = maxLen;
        RegQueryValueExA(hKey, name, nullptr, nullptr, reinterpret_cast<LPBYTE>(out), &sz);
    };

    readStr("CurrentBuild", data.current_build, sizeof(data.current_build));
    readStr("CurrentBuildNumber", data.current_build_number, sizeof(data.current_build_number));
    readStr("DisplayVersion", data.display_version, sizeof(data.display_version));
    readStr("ReleaseId", data.release_id, sizeof(data.release_id));
    readStr("BuildLab", data.build_lab, sizeof(data.build_lab));
    readStr("BuildLabEx", data.build_lab_ex, sizeof(data.build_lab_ex));
    readStr("ProductName", data.product_name, sizeof(data.product_name));
    RegCloseKey(hKey);

    SYSTEMTIME st;
    GetLocalTime(&st);
    std::snprintf(data.created_at, sizeof(data.created_at), "%04u-%02u-%02u %02u:%02u:%02u",
        st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    return true;
}

void save_original_backup() {
    std::string backupPath = get_app_dir() + BACKUP_FILE_NAME;
    FILE* checkFp = nullptr;
    fopen_s(&checkFp, backupPath.c_str(), "rb");
    if (checkFp) {
        std::fclose(checkFp);
        return;
    }

    RegistryBackupData data;
    if (!capture_current_backup_struct(data)) return;

    FILE* fp = nullptr;
    fopen_s(&fp, backupPath.c_str(), "wb");
    if (fp) {
        std::fwrite(&data, sizeof(data), 1, fp);
        std::fclose(fp);
    }

    std::string autoSnapPath = get_backups_dir() + "Orijinal_Sistem_Yedegi.hyvbak";
    FILE* sfp = nullptr;
    fopen_s(&sfp, autoSnapPath.c_str(), "wb");
    if (sfp) {
        std::fwrite(&data, sizeof(data), 1, sfp);
        std::fclose(sfp);
    }
}

bool create_windows_restore_point();

bool create_manual_snapshot(bool* outRpCreated = nullptr) {
    if (outRpCreated) *outRpCreated = false;
    std::lock_guard<std::mutex> lock(g_op_mutex);
    save_original_backup();
    RegistryBackupData data;
    if (!capture_current_backup_struct(data)) return false;

    SYSTEMTIME st;
    GetLocalTime(&st);
    char fname[128];
    std::snprintf(fname, sizeof(fname), "Snapshot_%u_%04u%02u%02u_%02u%02u%02u.hyvbak",
        data.original_kernel_build, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);

    std::string fullPath = get_backups_dir() + fname;
    FILE* fp = nullptr;
    fopen_s(&fp, fullPath.c_str(), "wb");
    if (!fp) return false;
    std::fwrite(&data, sizeof(data), 1, fp);
    std::fclose(fp);

    if (g_auto_restore_point.load()) {
        bool rpOk = create_windows_restore_point();
        if (outRpCreated) *outRpCreated = rpOk;
    }
    return true;
}

std::vector<BackupItemInfo> list_backup_snapshots() {
    std::vector<BackupItemInfo> out;
    std::string dir = get_backups_dir();
    std::string pat = dir + "*.hyvbak";
    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(pat.c_str(), &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                std::string full = dir + fd.cFileName;
                FILE* fp = nullptr;
                fopen_s(&fp, full.c_str(), "rb");
                if (fp) {
                    RegistryBackupData d;
                    std::memset(&d, 0, sizeof(d));
                    size_t r = std::fread(&d, 1, sizeof(d), fp);
                    std::fclose(fp);
                    if (r >= sizeof(RegistryBackupData) - 40 && (d.magic == 0x48595632 || d.magic == 0x48595633)) {
                        BackupItemInfo item;
                        item.file_name = fd.cFileName;
                        item.label = fd.cFileName;
                        size_t dot = item.label.rfind(".hyvbak");
                        if (dot != std::string::npos) item.label = item.label.substr(0, dot);
                        item.created_at = d.created_at[0] ? d.created_at : "Kayitli Yedek";
                        item.kernel_build = d.original_kernel_build;
                        item.reg_build = static_cast<uint32_t>(std::strtoul(d.current_build_number, nullptr, 10));
                        if (item.reg_build == 0) item.reg_build = d.original_kernel_build;
                        item.ubr = d.original_ubr;
                        item.disp_ver = d.display_version[0] ? d.display_version : "22H2";
                        out.push_back(item);
                    }
                }
            }
        } while (FindNextFileA(hFind, &fd));
        FindClose(hFind);
    }
    return out;
}

bool has_windows_restore_point(std::string* outLatestDesc = nullptr) {
    if (outLatestDesc) outLatestDesc->clear();
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    bool needUninit = SUCCEEDED(hrCom);
    if (hrCom == RPC_E_CHANGED_MODE) {
        needUninit = false;
    }

    bool found = false;
    IWbemLocator* pLoc = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_IWbemLocator, reinterpret_cast<void**>(&pLoc));
    if (SUCCEEDED(hr) && pLoc) {
        IWbemServices* pSvc = nullptr;
        BSTR ns = SysAllocString(L"ROOT\\DEFAULT");
        hr = pLoc->ConnectServer(ns, nullptr, nullptr, nullptr, 0, nullptr, nullptr, &pSvc);
        SysFreeString(ns);
        if (SUCCEEDED(hr) && pSvc) {
            CoSetProxyBlanket(pSvc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
                              RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
            IEnumWbemClassObject* pEnum = nullptr;
            BSTR lang = SysAllocString(L"WQL");
            BSTR q = SysAllocString(L"SELECT SequenceNumber, Description FROM SystemRestore");
            hr = pSvc->ExecQuery(lang, q, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &pEnum);
            SysFreeString(q);
            SysFreeString(lang);
            if (SUCCEEDED(hr) && pEnum) {
                IWbemClassObject* pObj = nullptr;
                ULONG uRet = 0;
                while (pEnum->Next(2000, 1, &pObj, &uRet) == S_OK && uRet > 0 && pObj) {
                    found = true;
                    if (outLatestDesc) {
                        VARIANT vtDesc;
                        VariantInit(&vtDesc);
                        if (SUCCEEDED(pObj->Get(L"Description", 0, &vtDesc, nullptr, nullptr)) && vtDesc.vt == VT_BSTR && vtDesc.bstrVal) {
                            int n = WideCharToMultiByte(CP_UTF8, 0, vtDesc.bstrVal, -1, nullptr, 0, nullptr, nullptr);
                            if (n > 1) {
                                std::string d(static_cast<size_t>(n - 1), '\0');
                                WideCharToMultiByte(CP_UTF8, 0, vtDesc.bstrVal, -1, &d[0], n, nullptr, nullptr);
                                *outLatestDesc = d;
                            }
                        }
                        VariantClear(&vtDesc);
                    }
                    pObj->Release();
                }
                pEnum->Release();
            }
            pSvc->Release();
        }
        pLoc->Release();
    }
    if (needUninit) CoUninitialize();
    return found;
}

bool create_windows_restore_point() {
    #pragma pack(push, 1)
    struct RESTOREPTINFOW_LOCAL {
        DWORD dwEventType;
        DWORD dwRestorePtType;
        INT64 llSequenceNumber;
        WCHAR szDescription[256];
    };
    struct SMGRSTATUS_LOCAL {
        DWORD nStatus;
        INT64 llSequenceNumber;
    };
    #pragma pack(pop)

    HKEY hSysRestore = nullptr;
    if (RegCreateKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\SystemRestore", 0, nullptr, 0, KEY_SET_VALUE | KEY_WOW64_64KEY, nullptr, &hSysRestore, nullptr) == ERROR_SUCCESS) {
        DWORD zeroVal = 0;
        RegSetValueExW(hSysRestore, L"SystemRestorePointCreationFrequency", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&zeroVal), sizeof(DWORD));
        RegCloseKey(hSysRestore);
    }

    HMODULE hSrClient = LoadLibraryW(L"srclient.dll");
    if (hSrClient) {
        typedef BOOL (WINAPI *PFN_SRSetRestorePointW)(RESTOREPTINFOW_LOCAL*, SMGRSTATUS_LOCAL*);
        auto fnSet = reinterpret_cast<PFN_SRSetRestorePointW>(GetProcAddress(hSrClient, "SRSetRestorePointW"));
        if (fnSet) {
            RESTOREPTINFOW_LOCAL rpInfo;
            std::memset(&rpInfo, 0, sizeof(rpInfo));
            rpInfo.dwEventType = 100;
            rpInfo.dwRestorePtType = 12;
            wcscpy_s(rpInfo.szDescription, L"HideYourVersion (HyV) System Restore Point");

            SMGRSTATUS_LOCAL status;
            std::memset(&status, 0, sizeof(status));
            if (fnSet(&rpInfo, &status) && status.nStatus == 0) {
                rpInfo.dwEventType = 101;
                rpInfo.llSequenceNumber = status.llSequenceNumber;
                if (fnSet(&rpInfo, &status) && status.nStatus == 0) {
                    FreeLibrary(hSrClient);
                    return true;
                }
            }
        }
        FreeLibrary(hSrClient);
    }

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    std::memset(&si, 0, sizeof(si));
    std::memset(&pi, 0, sizeof(pi));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    char cmd[] = "powershell.exe -NoProfile -WindowStyle Hidden -Command \"Enable-ComputerRestore -Drive 'C:\\' -ErrorAction SilentlyContinue; Checkpoint-Computer -Description 'HideYourVersion Restore Point' -RestorePointType 'MODIFY_SETTINGS' -ErrorAction Stop\"";
    if (CreateProcessA(nullptr, cmd, nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, 18000);
        DWORD exitCode = 1;
        GetExitCodeProcess(pi.hProcess, &exitCode);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return (exitCode == 0) || has_windows_restore_point();
    }
    return false;
}

bool is_cdb_available() {
    HKEY hKits = nullptr;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots", 0, KEY_READ | KEY_WOW64_32KEY, &hKits) == ERROR_SUCCESS ||
        RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots", 0, KEY_READ | KEY_WOW64_64KEY, &hKits) == ERROR_SUCCESS) {
        char rootBuf[MAX_PATH] = {0};
        DWORD sz = sizeof(rootBuf);
        if (RegQueryValueExA(hKits, "KitsRoot10", nullptr, nullptr, reinterpret_cast<LPBYTE>(rootBuf), &sz) == ERROR_SUCCESS) {
            RegCloseKey(hKits);
            std::string root(rootBuf);
            if (!root.empty() && root.back() != '\\') root += '\\';
            std::string cand = root + "Debuggers\\x64\\cdb.exe";
            if (GetFileAttributesA(cand.c_str()) != INVALID_FILE_ATTRIBUTES) return true;
        } else {
            RegCloseKey(hKits);
        }
    }
    const char* cands[2] = {
        "C:\\Program Files (x86)\\Windows Kits\\10\\Debuggers\\x64\\cdb.exe",
        "C:\\Program Files\\Windows Kits\\10\\Debuggers\\x64\\cdb.exe"
    };
    for (const char* p : cands) {
        if (GetFileAttributesA(p) != INVALID_FILE_ATTRIBUTES) return true;
    }
    return false;
}

bool is_dbgeng_available() {
    char buf[MAX_PATH] = {0};
    if (SearchPathA(nullptr, "dbgeng.dll", nullptr, MAX_PATH, buf, nullptr) > 0) return true;
    const char* cands[2] = {
        "C:\\Windows\\System32\\dbgeng.dll",
        "C:\\Program Files (x86)\\Windows Kits\\10\\Debuggers\\x64\\dbgeng.dll"
    };
    for (const char* p : cands) {
        if (GetFileAttributesA(p) != INVALID_FILE_ATTRIBUTES) return true;
    }
    return false;
}

bool check_internet_connectivity(DWORD timeoutMs = 2000) {
    HINTERNET hInternet = InternetOpenA("HyVClient/1.3", INTERNET_OPEN_TYPE_PRECONFIG, nullptr, nullptr, 0);
    if (!hInternet) return false;
    InternetSetOptionA(hInternet, INTERNET_OPTION_CONNECT_TIMEOUT, &timeoutMs, sizeof(timeoutMs));
    InternetSetOptionA(hInternet, INTERNET_OPTION_RECEIVE_TIMEOUT, &timeoutMs, sizeof(timeoutMs));

    const char* urls[2] = {
        "https://www.msftconnecttest.com/connecttest.txt",
        GITHUB_VERSION_RAW_URL
    };
    bool online = false;
    for (const char* u : urls) {
        HINTERNET hUrl = InternetOpenUrlA(hInternet, u, nullptr, 0,
                                          INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_SECURE, 0);
        if (hUrl) {
            DWORD statusCode = 0, statusSize = sizeof(statusCode);
            HttpQueryInfoA(hUrl, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &statusCode, &statusSize, nullptr);
            InternetCloseHandle(hUrl);
            if (statusCode >= 200 && statusCode < 400) {
                online = true;
                break;
            }
        }
    }
    InternetCloseHandle(hInternet);
    return online;
}

bool patch_registry_views(uint32_t buildNum, uint32_t ubrVal, const char* dispVer, const char* relId, const char* lab, const char* labEx, const char* prodName) {
    char buildStr[32];
    std::snprintf(buildStr, sizeof(buildStr), "%u", buildNum);

    REGSAM views[2] = { KEY_SET_VALUE | KEY_WOW64_64KEY, KEY_SET_VALUE | KEY_WOW64_32KEY };
    bool ok = false;

    for (int i = 0; i < 2; ++i) {
        HKEY hKey;
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", 0, views[i], &hKey) == ERROR_SUCCESS) {
            RegSetValueExA(hKey, "CurrentBuild", 0, REG_SZ, reinterpret_cast<const BYTE*>(buildStr), static_cast<DWORD>(std::strlen(buildStr) + 1));
            RegSetValueExA(hKey, "CurrentBuildNumber", 0, REG_SZ, reinterpret_cast<const BYTE*>(buildStr), static_cast<DWORD>(std::strlen(buildStr) + 1));
            RegSetValueExA(hKey, "DisplayVersion", 0, REG_SZ, reinterpret_cast<const BYTE*>(dispVer), static_cast<DWORD>(std::strlen(dispVer) + 1));
            RegSetValueExA(hKey, "ReleaseId", 0, REG_SZ, reinterpret_cast<const BYTE*>(relId), static_cast<DWORD>(std::strlen(relId) + 1));
            RegSetValueExA(hKey, "BuildLab", 0, REG_SZ, reinterpret_cast<const BYTE*>(lab), static_cast<DWORD>(std::strlen(lab) + 1));
            RegSetValueExA(hKey, "BuildLabEx", 0, REG_SZ, reinterpret_cast<const BYTE*>(labEx), static_cast<DWORD>(std::strlen(labEx) + 1));
            if (prodName && prodName[0]) {
                RegSetValueExA(hKey, "ProductName", 0, REG_SZ, reinterpret_cast<const BYTE*>(prodName), static_cast<DWORD>(std::strlen(prodName) + 1));
            }
            DWORD dwUbr = ubrVal;
            RegSetValueExA(hKey, "UBR", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&dwUbr), sizeof(dwUbr));
            RegFlushKey(hKey);
            RegCloseKey(hKey);
            ok = true;
        }
    }

    HKEY hCtrl;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Control\\Windows", 0, KEY_SET_VALUE | KEY_WOW64_64KEY, &hCtrl) == ERROR_SUCCESS) {
        DWORD dwBuild = buildNum;
        RegSetValueExA(hCtrl, "CSDBuildNumber", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&dwBuild), sizeof(dwBuild));
        RegFlushKey(hCtrl);
        RegCloseKey(hCtrl);
    }

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    std::memset(&si, 0, sizeof(si));
    std::memset(&pi, 0, sizeof(pi));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    char killCmd[128] = "taskkill.exe /F /IM WmiPrvSE.exe";
    if (CreateProcessA(nullptr, killCmd, nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, 1500);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }

    SendMessageTimeoutA(HWND_BROADCAST, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>("Environment"), SMTO_ABORTIFHUNG, 100, nullptr);
    return ok;
}

bool is_driver_file_present(const std::string& driverPath) {
    DWORD attr = GetFileAttributesA(driverPath.c_str());
    return (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY));
}

bool is_driver_file_signed(const std::string& driverPath) {
    if (!is_driver_file_present(driverPath)) {
        return false;
    }

    std::wstring wPath(driverPath.begin(), driverPath.end());

    WINTRUST_FILE_INFO fileInfo;
    std::memset(&fileInfo, 0, sizeof(fileInfo));
    fileInfo.cbStruct = sizeof(fileInfo);
    fileInfo.pcwszFilePath = wPath.c_str();

    GUID policyGuid = WINTRUST_ACTION_GENERIC_VERIFY_V2;

    WINTRUST_DATA winData;
    std::memset(&winData, 0, sizeof(winData));
    winData.cbStruct = sizeof(winData);
    winData.dwUIChoice = WTD_UI_NONE;
    winData.fdwRevocationChecks = WTD_REVOKE_NONE;
    winData.dwUnionChoice = WTD_CHOICE_FILE;
    winData.pFile = &fileInfo;
    winData.dwStateAction = WTD_STATEACTION_VERIFY;
    winData.dwProvFlags = WTD_REVOCATION_CHECK_NONE | WTD_CACHE_ONLY_URL_RETRIEVAL;

    LONG lStatus = WinVerifyTrust(static_cast<HWND>(INVALID_HANDLE_VALUE), &policyGuid, &winData);

    winData.dwStateAction = WTD_STATEACTION_CLOSE;
    WinVerifyTrust(static_cast<HWND>(INVALID_HANDLE_VALUE), &policyGuid, &winData);

    return (lStatus == ERROR_SUCCESS);
}

static bool is_process_running_ci(const char* targetExe) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32 pe{};
    pe.dwSize = sizeof(pe);
    bool found = false;
    if (Process32First(snap, &pe)) {
        do {
            if (_stricmp(pe.szExeFile, targetExe) == 0) {
                found = true;
                break;
            }
        } while (Process32Next(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

static bool wait_service_stopped(SC_HANDLE hSvc, DWORD timeoutMs = 4000) {
    if (!hSvc) return true;
    ULONGLONG start = GetTickCount64();
    for (;;) {
        SERVICE_STATUS_PROCESS ssp{};
        DWORD needed = 0;
        if (!QueryServiceStatusEx(hSvc, SC_STATUS_PROCESS_INFO, reinterpret_cast<LPBYTE>(&ssp), sizeof(ssp), &needed)) {
            return true;
        }
        if (ssp.dwCurrentState == SERVICE_STOPPED) {
            return true;
        }
        if (GetTickCount64() - start >= timeoutMs) {
            return false;
        }
        Sleep(100);
    }
}

bool execute_driver_and_unload(uint32_t targetBuild, bool permMode) {
    (void)permMode;
    g_last_driver_err.store(0);
    if (read_nt_build_number() == targetBuild) {
        return true;
    }

    std::string appDir = get_app_dir();
    std::string srcDriver = appDir + "hyv_early.sys";
    if (!is_driver_file_present(srcDriver)) {
        g_last_driver_err.store(ERROR_FILE_NOT_FOUND);
        return false;
    }

    SC_HANDLE hSCM = OpenSCManagerA(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (!hSCM) {
        g_last_driver_err.store(GetLastError());
        return false;
    }

    SC_HANDLE hSvc = OpenServiceA(hSCM, SERVICE_NAME, SERVICE_ALL_ACCESS);
    if (hSvc) {
        SERVICE_STATUS st{};
        ControlService(hSvc, SERVICE_CONTROL_STOP, &st);
        wait_service_stopped(hSvc, 4000);
        DeleteService(hSvc);
        CloseServiceHandle(hSvc);
        Sleep(150);
    }

    hSvc = CreateServiceA(
        hSCM,
        SERVICE_NAME,
        SERVICE_NAME,
        SERVICE_ALL_ACCESS,
        SERVICE_KERNEL_DRIVER,
        SERVICE_DEMAND_START,
        SERVICE_ERROR_IGNORE,
        srcDriver.c_str(),
        nullptr, nullptr, nullptr, nullptr, nullptr
    );

    if (!hSvc) {
        DWORD createErr = GetLastError();
        hSvc = OpenServiceA(hSCM, SERVICE_NAME, SERVICE_ALL_ACCESS);
        if (!hSvc) {
            g_last_driver_err.store(createErr);
            CloseServiceHandle(hSCM);
            return false;
        }
    }

    HKEY hSvcKey = nullptr;
    if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Services\\" SERVICE_NAME, 0, nullptr, 0, KEY_SET_VALUE | KEY_WOW64_64KEY, nullptr, &hSvcKey, nullptr) == ERROR_SUCCESS) {
        DWORD dwTarget = targetBuild;
        RegSetValueExA(hSvcKey, "TargetBuild", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&dwTarget), sizeof(DWORD));
        RegFlushKey(hSvcKey);
        RegCloseKey(hSvcKey);
    }

    if (hSvc) {
        if (!StartServiceA(hSvc, 0, nullptr)) {
            DWORD startErr = GetLastError();
            if (startErr != ERROR_SERVICE_ALREADY_RUNNING) {
                g_last_driver_err.store(startErr);
            }
        }
    }

    bool patched = false;
    HANDLE hDev = CreateFileA("\\\\.\\WinVerPatch", GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hDev != INVALID_HANDLE_VALUE) {
        ULONG buildVal = targetBuild;
        DWORD bytesRet = 0;
        if (DeviceIoControl(hDev, IOCTL_PATCH_BUILD, &buildVal, sizeof(buildVal), nullptr, 0, &bytesRet, nullptr)) {
            patched = true;
        }
        CloseHandle(hDev);
    }

    if (hSvc) {
        SERVICE_STATUS status{};
        ControlService(hSvc, SERVICE_CONTROL_STOP, &status);
        wait_service_stopped(hSvc, 4000);
        DeleteService(hSvc);
        CloseServiceHandle(hSvc);
    }
    CloseServiceHandle(hSCM);

    RegDeleteTreeA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Services\\" SERVICE_NAME);

    bool verified = patched || (read_nt_build_number() == targetBuild);
    if (!verified && g_last_driver_err.load() == 0) {
        g_last_driver_err.store(ERROR_GEN_FAILURE);
    }
    return verified;
}

void run_non_disruptive_net_shield() {
    auto execHidden = [](const char* cmd) {
        STARTUPINFOA si;
        PROCESS_INFORMATION pi;
        std::memset(&si, 0, sizeof(si));
        std::memset(&pi, 0, sizeof(pi));
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        char mutableCmd[512];
        std::snprintf(mutableCmd, sizeof(mutableCmd), "%s", cmd);
        if (CreateProcessA(nullptr, mutableCmd, nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
            WaitForSingleObject(pi.hProcess, 3000);
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
        }
    };
    execHidden("ipconfig /flushdns");
    execHidden("arp -d *");
    execHidden("nbtstat -R");
}

int apply_profile_patch(const std::string& profile, uint32_t customBuild, uint32_t customUbr, bool permMode, bool skipRestorePoint = false) {
    uint32_t targetBuild = 26200;
    uint32_t targetUbr = 5050;
    const char* dispVer = "25H2";
    const char* relId = "2009";
    const char* lab = "26200.ge_release.250915-1400";
    const char* labEx = "26200.1.amd64fre.ge_release.250915-1400";
    const char* prodName = "Windows 11 Pro";

    if (profile == "24h2") {
        targetBuild = 26100;
        targetUbr = 8973;
        dispVer = "24H2";
        lab = "26100.ge_release.240331-1435";
        labEx = "26100.1.amd64fre.ge_release.240331-1435";
        prodName = "Windows 11 Pro";
    } else if (profile == "win10") {
        targetBuild = 19045;
        targetUbr = 6466;
        dispVer = "22H2";
        lab = "19041.vb_release.191206-1406";
        labEx = "19041.1.amd64fre.vb_release.191206-1406";
        prodName = "Windows 10 Pro";
    } else if (profile == "custom") {
        targetBuild = (customBuild >= 10240 && customBuild <= 65535) ? customBuild : 26200;
        targetUbr = customUbr;
        dispVer = (targetBuild >= 26200) ? "25H2" : ((targetBuild >= 22000) ? "24H2" : "22H2");
        prodName = (targetBuild >= 22000) ? "Windows 11 Pro" : "Windows 10 Pro";
    }

    bool needDriver = (read_nt_build_number() != targetBuild);
    std::string appDir = get_app_dir();
    std::string srcDriver = appDir + "hyv_early.sys";
    if (needDriver && !is_driver_file_present(srcDriver)) {
        return 1;
    }

    if (needDriver && is_process_running_ci("vgtray.exe")) {
        return 2;
    }

    std::lock_guard<std::mutex> lock(g_op_mutex);
    save_original_backup();

    if (!skipRestorePoint && g_auto_restore_point.load() && !has_windows_restore_point()) {
        create_windows_restore_point();
    }

    RegistryBackupData prePatchReg;
    bool hasPrePatch = capture_current_backup_struct(prePatchReg);
    patch_registry_views(targetBuild, targetUbr, dispVer, relId, lab, labEx, prodName);
    bool drvOk = execute_driver_and_unload(targetBuild, permMode);
    if (needDriver && !drvOk && hasPrePatch) {
        rollback_registry_views(prePatchReg);
    }

    if (g_auto_net_shield.load()) {
        run_non_disruptive_net_shield();
    }
    return drvOk ? 0 : 3;
}

bool restore_from_backup_file(const std::string& backupPath) {
    std::lock_guard<std::mutex> lock(g_op_mutex);
    FILE* fp = nullptr;
    fopen_s(&fp, backupPath.c_str(), "rb");
    if (!fp) return false;

    RegistryBackupData data;
    std::memset(&data, 0, sizeof(data));
    size_t r = std::fread(&data, 1, sizeof(data), fp);
    std::fclose(fp);
    if (r < sizeof(RegistryBackupData) - 40 || (data.magic != 0x48595632 && data.magic != 0x48595633)) return false;

    uint32_t origBuild = static_cast<uint32_t>(std::strtoul(data.current_build_number, nullptr, 10));
    if (origBuild == 0) origBuild = data.original_kernel_build;

    patch_registry_views(origBuild, data.original_ubr, data.display_version, data.release_id, data.build_lab, data.build_lab_ex, data.product_name);
    execute_driver_and_unload(data.original_kernel_build, true);
    if (g_auto_net_shield.load()) {
        run_non_disruptive_net_shield();
    }
    return true;
}

bool restore_original_system() {
    return restore_from_backup_file(get_app_dir() + BACKUP_FILE_NAME);
}

bool restore_named_snapshot(const std::string& fileName) {
    if (fileName.empty() || fileName.find("..") != std::string::npos || fileName.find('\\') != std::string::npos || fileName.find('/') != std::string::npos) {
        return false;
    }
    return restore_from_backup_file(get_backups_dir() + fileName);
}

bool delete_named_snapshot(const std::string& fileName) {
    if (fileName.empty() || fileName.find("..") != std::string::npos || fileName.find('\\') != std::string::npos || fileName.find('/') != std::string::npos) {
        return false;
    }
    std::string full = get_backups_dir() + fileName;
    return DeleteFileA(full.c_str()) != FALSE;
}

void delete_dir_contents(const std::string& dirPath) {
    std::string pattern = dirPath + "\\*";
    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(pattern.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;
    do {
        if (std::strcmp(fd.cFileName, ".") == 0 || std::strcmp(fd.cFileName, "..") == 0) continue;
        std::string full = dirPath + "\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            delete_dir_contents(full);
            RemoveDirectoryA(full.c_str());
        } else {
            SetFileAttributesA(full.c_str(), FILE_ATTRIBUTE_NORMAL);
            DeleteFileA(full.c_str());
        }
    } while (FindNextFileA(hFind, &fd));
    FindClose(hFind);
}

int run_native_trace_cleaner() {
    char localAppData[MAX_PATH] = {0};
    char appData[MAX_PATH] = {0};
    char progData[MAX_PATH] = {0};
    char tempDir[MAX_PATH] = {0};

    GetEnvironmentVariableA("LOCALAPPDATA", localAppData, MAX_PATH);
    GetEnvironmentVariableA("APPDATA", appData, MAX_PATH);
    GetEnvironmentVariableA("PROGRAMDATA", progData, MAX_PATH);
    GetTempPathA(MAX_PATH, tempDir);

    std::vector<std::string> dirsToClean = {
        std::string(progData) + "\\Riot Games\\Metadata",
        std::string(progData) + "\\Riot Games\\Temp",
        std::string(progData) + "\\Riot Games\\Logs",
        std::string(localAppData) + "\\Riot Games\\Riot Client\\Data\\Logs",
        std::string(localAppData) + "\\Riot Games\\Riot Client\\Data\\CrashDumps",
        std::string(localAppData) + "\\Riot Games\\Riot Client\\Config\\Lockfile",
        std::string(localAppData) + "\\VALORANT\\Saved\\Logs",
        std::string(localAppData) + "\\VALORANT\\Saved\\Crashes",
        std::string(localAppData) + "\\VALORANT\\Saved\\webcache",
        std::string(localAppData) + "\\VALORANT\\Saved\\Config\\CrashReportClient",
        std::string(localAppData) + "\\CrashDumps",
        std::string(appData) + "\\Riot Games\\Riot Client\\Data\\Logs",
        std::string(progData) + "\\Microsoft\\Windows\\WER\\ReportArchive",
        std::string(progData) + "\\Microsoft\\Windows\\WER\\ReportQueue",
        std::string(tempDir)
    };

    int cleaned = 0;
    for (const auto& d : dirsToClean) {
        if (!d.empty() && GetFileAttributesA(d.c_str()) != INVALID_FILE_ATTRIBUTES) {
            delete_dir_contents(d);
            ++cleaned;
        }
    }

    std::vector<std::string> singleFiles = {
        std::string(progData) + "\\Riot Games\\machine.cfg",
        std::string(localAppData) + "\\Riot Games\\Riot Client\\Config\\RiotClientPrivateSettings.yaml",
        std::string(localAppData) + "\\Riot Games\\Riot Client\\Data\\RiotGamesPrivateSettings.yaml"
    };
    for (const auto& f : singleFiles) {
        SetFileAttributesA(f.c_str(), FILE_ATTRIBUTE_NORMAL);
        if (DeleteFileA(f.c_str())) ++cleaned;
    }

    run_non_disruptive_net_shield();
    return cleaned;
}

static std::string format_filetime_local(uint64_t ft64) {
    if (ft64 == 0) return "-";
    FILETIME ftUtc{};
    ftUtc.dwLowDateTime = static_cast<DWORD>(ft64 & 0xFFFFFFFFULL);
    ftUtc.dwHighDateTime = static_cast<DWORD>(ft64 >> 32);
    FILETIME ftLocal{};
    SYSTEMTIME st{};
    if (!FileTimeToLocalFileTime(&ftUtc, &ftLocal) || !FileTimeToSystemTime(&ftLocal, &st)) {
        return "-";
    }
    char buf[32] = {0};
    std::snprintf(buf, sizeof(buf), "%04u-%02u-%02u %02u:%02u:%02u",
                  st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    return std::string(buf);
}

static std::string to_lower_ascii(std::string s) {
    for (char& c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return s;
}

static std::string trim_ascii(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

std::vector<DumpFileInfo> scan_minidump_files() {
    std::vector<DumpFileInfo> list;
    std::vector<std::string> seenLower;

    auto addCandidate = [&](const DumpFileInfo& item) {
        std::string low = to_lower_ascii(item.full_path);
        for (const auto& prev : seenLower) {
            if (prev == low) return;
        }
        seenLower.push_back(low);
        list.push_back(item);
    };

    auto scanDir = [&](const std::string& dir, const std::string& tag) {
        std::string searchPat = dir + "\\*.dmp";
        WIN32_FIND_DATAA fd{};
        HANDLE hFind = FindFirstFileA(searchPat.c_str(), &fd);
        if (hFind != INVALID_HANDLE_VALUE) {
            do {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    DumpFileInfo info;
                    info.name = fd.cFileName;
                    info.full_path = dir + "\\" + fd.cFileName;
                    info.source_tag = tag;
                    info.size_bytes = (static_cast<uint64_t>(fd.nFileSizeHigh) << 32) | fd.nFileSizeLow;
                    info.write_time = (static_cast<uint64_t>(fd.ftLastWriteTime.dwHighDateTime) << 32) | fd.ftLastWriteTime.dwLowDateTime;
                    info.mtime_str = format_filetime_local(info.write_time);
                    addCandidate(info);
                }
            } while (FindNextFileA(hFind, &fd));
            FindClose(hFind);
        }
    };

    scanDir("C:\\Windows\\Minidump", "Minidump");

    std::string localDumpDir = get_app_dir() + "bsoddumps";
    scanDir(localDumpDir, "Local");

    {
        std::lock_guard<std::mutex> lock(g_files_mutex);
        for (auto item : g_custom_dumps) {
            WIN32_FILE_ATTRIBUTE_DATA fad{};
            if (GetFileAttributesExA(item.full_path.c_str(), GetFileExInfoStandard, &fad)) {
                item.size_bytes = (static_cast<uint64_t>(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
                item.write_time = (static_cast<uint64_t>(fad.ftLastWriteTime.dwHighDateTime) << 32) | fad.ftLastWriteTime.dwLowDateTime;
                item.mtime_str = format_filetime_local(item.write_time);
                if (item.source_tag.empty()) item.source_tag = "Custom";
                addCandidate(item);
            }
        }
    }

    std::sort(list.begin(), list.end(), [](const DumpFileInfo& a, const DumpFileInfo& b) {
        return a.write_time > b.write_time;
    });
    return list;
}

void pick_custom_dumps_dialog() {
    wchar_t fileBuf[4096] = {0};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_hWnd;
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = 4096;
    ofn.lpstrFilter = L"Crash Dump Files (*.dmp)\0*.dmp\0All Files (*.*)\0*.*\0\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_ALLOWMULTISELECT | OFN_EXPLORER | OFN_NOCHANGEDIR;

    if (!GetOpenFileNameW(&ofn)) return;

    std::lock_guard<std::mutex> lock(g_files_mutex);

    auto w2u8 = [](const std::wstring& w) -> std::string {
        if (w.empty()) return "";
        int sz = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string s(sz > 0 ? sz - 1 : 0, 0);
        if (sz > 1) WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, s.data(), sz, nullptr, nullptr);
        return s;
    };

    auto addDump = [&](const std::wstring& fullW) {
        if (g_custom_dumps.size() >= 10) return;
        std::string fullUtf8 = w2u8(fullW);
        std::string low = to_lower_ascii(fullUtf8);
        for (const auto& existing : g_custom_dumps) {
            if (to_lower_ascii(existing.full_path) == low) return;
        }
        WIN32_FILE_ATTRIBUTE_DATA fad{};
        if (GetFileAttributesExW(fullW.c_str(), GetFileExInfoStandard, &fad)) {
            DumpFileInfo info;
            size_t slash = fullUtf8.find_last_of("\\/");
            info.name = (slash != std::string::npos) ? fullUtf8.substr(slash + 1) : fullUtf8;
            info.full_path = fullUtf8;
            info.source_tag = "Custom";
            info.size_bytes = (static_cast<uint64_t>(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
            info.write_time = (static_cast<uint64_t>(fad.ftLastWriteTime.dwHighDateTime) << 32) | fad.ftLastWriteTime.dwLowDateTime;
            info.mtime_str = format_filetime_local(info.write_time);
            g_custom_dumps.push_back(info);
        }
    };

    const wchar_t* p = fileBuf;
    std::wstring firstPart(p);
    p += firstPart.length() + 1;
    if (*p == 0) {
        addDump(firstPart);
    } else {
        while (*p != 0 && g_custom_dumps.size() < 10) {
            std::wstring fileName(p);
            addDump(firstPart + L"\\" + fileName);
            p += fileName.length() + 1;
        }
    }
}

void pick_additional_files_dialog() {
    wchar_t fileBuf[4096] = {0};
    OPENFILENAMEW ofn;
    std::memset(&ofn, 0, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_hWnd;
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = 4096;
    ofn.lpstrFilter = L"All Files (*.*)\0*.*\0Dump & Log Files (*.dmp;*.log;*.txt;*.png;*.jpg)\0*.dmp;*.log;*.txt;*.png;*.jpg\0\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_ALLOWMULTISELECT | OFN_EXPLORER | OFN_NOCHANGEDIR;

    if (!GetOpenFileNameW(&ofn)) return;

    std::lock_guard<std::mutex> lock(g_files_mutex);

    auto w2u8 = [](const std::wstring& w) -> std::string {
        if (w.empty()) return "";
        int sz = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
        std::string s(sz > 0 ? sz - 1 : 0, 0);
        if (sz > 1) WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, s.data(), sz, nullptr, nullptr);
        return s;
    };

    auto addSingleFile = [&](const std::wstring& fullW) {
        if (g_custom_files.size() >= 5) return;
        std::string fullUtf8 = w2u8(fullW);
        for (const auto& existing : g_custom_files) {
            if (existing.full_path == fullUtf8) return;
        }
        WIN32_FILE_ATTRIBUTE_DATA fad;
        if (GetFileAttributesExW(fullW.c_str(), GetFileExInfoStandard, &fad)) {
            DumpFileInfo info;
            size_t slash = fullUtf8.find_last_of("\\/");
            info.name = (slash != std::string::npos) ? fullUtf8.substr(slash + 1) : fullUtf8;
            info.full_path = fullUtf8;
            info.source_tag = "Attach";
            info.size_bytes = (static_cast<uint64_t>(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
            info.write_time = (static_cast<uint64_t>(fad.ftLastWriteTime.dwHighDateTime) << 32) | fad.ftLastWriteTime.dwLowDateTime;
            info.mtime_str = format_filetime_local(info.write_time);
            g_custom_files.push_back(info);
        }
    };

    const wchar_t* p = fileBuf;
    std::wstring firstPart(p);
    p += firstPart.length() + 1;
    if (*p == 0) {
        addSingleFile(firstPart);
    } else {
        while (*p != 0 && g_custom_files.size() < 5) {
            std::wstring fileName(p);
            addSingleFile(firstPart + L"\\" + fileName);
            p += fileName.length() + 1;
        }
    }
}

struct BsodAnalysisResult {
    bool valid = false;
    std::string error_msg;
    std::string file_path;
    std::string file_name;
    std::string source_tag;
    uint64_t file_size = 0;
    std::string dump_format;
    std::string dump_time_str;
    uint32_t os_major = 0;
    uint32_t os_build = 0;
    uint32_t cpu_count = 0;

    uint32_t bugcheck_code = 0;
    std::string bugcheck_hex;
    std::string bugcheck_name;
    uint64_t params[4] = {0, 0, 0, 0};

    std::string faulting_module;
    std::string faulting_image;
    std::string faulting_symbol;
    std::string followup_name;
    std::string process_name;
    std::string failure_bucket;
    std::string exception_code_str;
    std::string memory_addr_str;
    std::string args_summary;
    std::string third_party_drivers_csv;
    std::string unloaded_drivers_csv;

    std::string priority;
    std::string risk_level_tr;
    std::string risk_level_en;
    std::string risk_level_ru;
    int risk_score = 0;
    int embed_color = 0x3B82F6;

    std::string cause_tr;
    std::string cause_en;
    std::string cause_ru;
    std::string fix_tr;
    std::string fix_en;
    std::string fix_ru;
    std::string evidence_tr;
    std::string evidence_en;
    std::string evidence_ru;

    std::string registers_text;
    std::string stack_text;
    std::string stack_scan_text;
    std::string modules_text;
    std::string unloaded_text;
    std::string cdb_summary_text;
    std::string full_report;
};

static const GUID HYV_IID_IDebugClient =
    {0x27fe5639, 0x8407, 0x4f47, {0x83, 0x64, 0xee, 0x11, 0x8f, 0xb0, 0x8a, 0xc8}};
static const GUID HYV_IID_IDebugControl4 =
    {0x94e60ce9, 0x9b41, 0x4b19, {0x9f, 0xc0, 0x6d, 0x9e, 0xb3, 0x52, 0x72, 0xb3}};
static const GUID HYV_IID_IDebugDataSpaces =
    {0x88f7dfab, 0x3ea7, 0x4c3a, {0xae, 0xfb, 0xc4, 0xe8, 0x10, 0x61, 0x73, 0xaa}};
static const GUID HYV_IID_IDebugOutputCallbacks =
    {0x4bf58045, 0xd654, 0x4c40, {0xb0, 0xaf, 0x68, 0x30, 0x90, 0xf3, 0x56, 0xdc}};
static const GUID HYV_IID_IDebugSymbols3 =
    {0xf02fbecc, 0x50ac, 0x4f36, {0x9a, 0xd9, 0xc9, 0x75, 0xe8, 0xf3, 0x2f, 0xf8}};

class HyVDebugOutputCallbacks final : public IDebugOutputCallbacks {
public:
    std::string buffer;

    STDMETHODIMP QueryInterface(REFIID riid, PVOID* ppv) override {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, HYV_IID_IDebugOutputCallbacks)) {
            *ppv = static_cast<IDebugOutputCallbacks*>(this);
            AddRef();
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return 1; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }
    STDMETHODIMP Output(ULONG /*Mask*/, PCSTR Text) override {
        if (Text && buffer.size() < 262144) {
            buffer.append(Text);
        }
        return S_OK;
    }
};

static std::string lookup_bugcheck_name(uint32_t code) {
    switch (code) {
        case 0x0000000A: return "IRQL_NOT_LESS_OR_EQUAL";
        case 0x0000001A: return "MEMORY_MANAGEMENT";
        case 0x0000001E: return "KMODE_EXCEPTION_NOT_HANDLED";
        case 0x00000024: return "NTFS_FILE_SYSTEM";
        case 0x0000003B: return "SYSTEM_SERVICE_EXCEPTION";
        case 0x0000004E: return "PFN_LIST_CORRUPT";
        case 0x00000050: return "PAGE_FAULT_IN_NONPAGED_AREA";
        case 0x0000007A: return "KERNEL_DATA_INPAGE_ERROR";
        case 0x0000007E: return "SYSTEM_THREAD_EXCEPTION_NOT_HANDLED";
        case 0x0000007F: return "UNEXPECTED_KERNEL_MODE_TRAP";
        case 0x0000009F: return "DRIVER_POWER_STATE_FAILURE";
        case 0x000000BE: return "ATTEMPTED_WRITE_TO_READONLY_MEMORY";
        case 0x000000C2: return "BAD_POOL_CALLER";
        case 0x000000D1: return "DRIVER_IRQL_NOT_LESS_OR_EQUAL";
        case 0x000000EF: return "CRITICAL_PROCESS_DIED";
        case 0x000000F4: return "CRITICAL_OBJECT_TERMINATION";
        case 0x00000109: return "CRITICAL_STRUCTURE_CORRUPTION";
        case 0x00000116: return "VIDEO_TDR_FAILURE";
        case 0x00000124: return "WHEA_UNCORRECTABLE_ERROR";
        case 0x00000133: return "DPC_WATCHDOG_VIOLATION";
        case 0x00000139: return "KERNEL_SECURITY_CHECK_FAILURE";
        case 0x0000013A: return "KERNEL_MODE_HEAP_CORRUPTION";
        case 0x00000154: return "UNEXPECTED_STORE_EXCEPTION";
        default: return "UNKNOWN_BUGCHECK";
    }
}

static bool parse_hex64_after_token(const std::string& text, const char* token, uint64_t& outVal) {
    size_t pos = text.find(token);
    if (pos == std::string::npos) return false;
    pos += std::strlen(token);
    uint64_t val = 0;
    bool any = false;
    while (pos < text.size()) {
        char c = text[pos];
        if (c == '`') { ++pos; continue; }
        int d = -1;
        if (c >= '0' && c <= '9') d = c - '0';
        else if (c >= 'a' && c <= 'f') d = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'F') d = 10 + (c - 'A');
        else break;
        val = (val << 4) | static_cast<uint64_t>(d);
        any = true;
        ++pos;
    }
    if (any) outVal = val;
    return any;
}

static std::string resolve_addr_dbgeng(IDebugSymbols3* sym, uint64_t addr, std::string* outModuleName = nullptr) {
    if (!sym || addr < 0xFFFF800000000000ULL) return "";
    char nameBuf[256] = {0};
    ULONG64 disp = 0;
    if (SUCCEEDED(sym->GetNameByOffset(addr, nameBuf, sizeof(nameBuf), nullptr, &disp)) && nameBuf[0]) {
        std::string s(nameBuf);
        size_t bang = s.find('!');
        if (outModuleName) {
            if (bang != std::string::npos) {
                *outModuleName = s.substr(0, bang);
            } else {
                size_t plus = s.find('+');
                *outModuleName = (plus != std::string::npos) ? s.substr(0, plus) : s;
            }
        }
        char out[320] = {0};
        if (disp > 0) std::snprintf(out, sizeof(out), "%s+0x%llx", s.c_str(), static_cast<unsigned long long>(disp));
        else std::snprintf(out, sizeof(out), "%s", s.c_str());
        return std::string(out);
    }
    ULONG modIdx = 0;
    ULONG64 modBase = 0;
    if (SUCCEEDED(sym->GetModuleByOffset(addr, 0, &modIdx, &modBase))) {
        char modBuf[128] = {0};
        if (SUCCEEDED(sym->GetModuleNameString(DEBUG_MODNAME_MODULE, modIdx, modBase, modBuf, sizeof(modBuf), nullptr)) && modBuf[0]) {
            if (outModuleName) *outModuleName = modBuf;
            char out[192] = {0};
            std::snprintf(out, sizeof(out), "%s+0x%llx", modBuf, static_cast<unsigned long long>(addr - modBase));
            return std::string(out);
        }
    }
    return "";
}

static bool is_core_os_module_ci(const std::string& modName) {
    std::string m = to_lower_ascii(modName);
    return m.empty() || m == "nt" || m == "ntoskrnl" || m == "ntoskrnl.exe" || m == "ntkrnlmp" ||
           m == "hal" || m == "hal.dll" || m == "win32k" || m == "win32kbase" || m == "win32kfull" ||
           m == "fltmgr" || m == "wdf01000" || m == "ci" || m == "mcupdate_authenticamd" || m == "mcupdate_genuineintel";
}

static void run_dbgeng_dump_analysis(const std::string& dmpPath, BsodAnalysisResult& res) {
    std::lock_guard<std::mutex> lock(g_dbgeng_mutex);
    static HMODULE hDbgEng = LoadLibraryA("dbgeng.dll");
    if (!hDbgEng) return;

    typedef HRESULT(STDAPICALLTYPE* FnDebugCreate)(REFIID, PVOID*);
    FnDebugCreate pDebugCreate = reinterpret_cast<FnDebugCreate>(GetProcAddress(hDbgEng, "DebugCreate"));
    if (!pDebugCreate) return;

    IDebugClient* client = nullptr;
    if (FAILED(pDebugCreate(HYV_IID_IDebugClient, reinterpret_cast<void**>(&client))) || !client) return;

    IDebugControl4* ctrl = nullptr;
    IDebugSymbols3* sym = nullptr;
    IDebugDataSpaces* data = nullptr;
    client->QueryInterface(HYV_IID_IDebugControl4, reinterpret_cast<void**>(&ctrl));
    client->QueryInterface(HYV_IID_IDebugSymbols3, reinterpret_cast<void**>(&sym));
    client->QueryInterface(HYV_IID_IDebugDataSpaces, reinterpret_cast<void**>(&data));

    if (ctrl && SUCCEEDED(client->OpenDumpFile(dmpPath.c_str()))) {
        ctrl->WaitForEvent(0, INFINITE);

        ULONG bcCode = 0;
        ULONG64 b1 = 0, b2 = 0, b3 = 0, b4 = 0;
        if (SUCCEEDED(ctrl->ReadBugCheckData(&bcCode, &b1, &b2, &b3, &b4)) && bcCode != 0) {
            res.bugcheck_code = bcCode;
            res.params[0] = b1;
            res.params[1] = b2;
            res.params[2] = b3;
            res.params[3] = b4;
        }

        if (res.os_build == 0) {
            ULONG plat = 0, maj = 0, min = 0, sps = 0;
            if (SUCCEEDED(ctrl->GetSystemVersion(&plat, &maj, &min, nullptr, 0, nullptr, &sps, nullptr, 0, nullptr))) {
                res.os_major = maj;
                res.os_build = min;
            }
        }

        HyVDebugOutputCallbacks outCb;
        client->SetOutputCallbacks(&outCb);

        auto execCapture = [&](const char* cmd) -> std::string {
            outCb.buffer.clear();
            ctrl->Execute(DEBUG_OUTCTL_THIS_CLIENT, cmd, DEBUG_EXECUTE_NOT_LOGGED);
            return outCb.buffer;
        };

        execCapture(".reload");

        // Switch into stored trap/exception context when supplied by BugCheck parameters
        if ((res.bugcheck_code == 0x3B || res.bugcheck_code == 0x50) && res.params[2] >= 0xFFFF800000000000ULL) {
            char cxrCmd[64] = {0};
            std::snprintf(cxrCmd, sizeof(cxrCmd), ".cxr 0x%llx", static_cast<unsigned long long>(res.params[2]));
            execCapture(cxrCmd);
        } else if ((res.bugcheck_code == 0x1E || res.bugcheck_code == 0x7E) && res.params[3] >= 0xFFFF800000000000ULL) {
            char cxrCmd[64] = {0};
            std::snprintf(cxrCmd, sizeof(cxrCmd), ".cxr 0x%llx", static_cast<unsigned long long>(res.params[3]));
            execCapture(cxrCmd);
        } else {
            execCapture(".ecxr");
        }

        res.registers_text = trim_ascii(execCapture("r"));
        res.stack_text = trim_ascii(execCapture("kb 24"));

        std::string lmRaw = execCapture("lm");
        size_t unloadedPos = lmRaw.find("Unloaded modules:");
        if (unloadedPos != std::string::npos) {
            res.modules_text = trim_ascii(lmRaw.substr(0, unloadedPos));
            res.unloaded_text = trim_ascii(lmRaw.substr(unloadedPos));
        } else {
            res.modules_text = trim_ascii(lmRaw);
        }

        // Resolve primary fault address (BugCheck Arg2 or RIP)
        uint64_t ripVal = 0;
        parse_hex64_after_token(res.registers_text, "rip=", ripVal);
        uint64_t primaryAddr = (res.bugcheck_code == 0x3B || res.bugcheck_code == 0xD1 || res.bugcheck_code == 0x0A ||
                                res.bugcheck_code == 0x1E || res.bugcheck_code == 0x7E) && res.params[1] >= 0xFFFF800000000000ULL
                               ? res.params[1]
                               : ripVal;
        if (primaryAddr >= 0xFFFF800000000000ULL) {
            std::string mod;
            std::string symName = resolve_addr_dbgeng(sym, primaryAddr, &mod);
            if (!symName.empty()) res.faulting_symbol = symName;
            if (!mod.empty()) res.faulting_module = mod;
        }

        // Scan raw RSP stack pointers for third-party kernel drivers even without PDBs
        uint64_t rspVal = 0;
        if (parse_hex64_after_token(res.registers_text, "rsp=", rspVal) && rspVal >= 0xFFFF800000000000ULL && data && sym) {
            uint64_t stackQwords[128] = {0};
            ULONG bytesRead = 0;
            if (SUCCEEDED(data->ReadVirtual(rspVal, stackQwords, sizeof(stackQwords), &bytesRead)) && bytesRead >= 8) {
                ULONG count = bytesRead / 8;
                std::ostringstream ssScan;
                std::string firstThirdPartyMod;
                std::string firstThirdPartySym;
                int hits = 0;
                for (ULONG i = 0; i < count && hits < 28; ++i) {
                    uint64_t ptr = stackQwords[i];
                    if (ptr < 0xFFFFF80000000000ULL) continue;
                    std::string mod;
                    std::string label = resolve_addr_dbgeng(sym, ptr, &mod);
                    if (!label.empty()) {
                        char row[320] = {0};
                        std::snprintf(row, sizeof(row), "[rsp+0x%03x] 0x%016llx -> %s\n",
                                      static_cast<unsigned>(i * 8),
                                      static_cast<unsigned long long>(ptr),
                                      label.c_str());
                        ssScan << row;
                        ++hits;
                        if (firstThirdPartyMod.empty() && !is_core_os_module_ci(mod)) {
                            firstThirdPartyMod = mod;
                            firstThirdPartySym = label;
                        }
                    }
                }
                res.stack_scan_text = trim_ascii(ssScan.str());
                if (!firstThirdPartyMod.empty() && is_core_os_module_ci(res.faulting_module)) {
                    res.faulting_module = firstThirdPartyMod;
                    if (!res.faulting_symbol.empty()) {
                        res.faulting_symbol += " (via " + firstThirdPartySym + ")";
                    } else {
                        res.faulting_symbol = firstThirdPartySym;
                    }
                }
            }
        }

        client->SetOutputCallbacks(nullptr);
        client->EndSession(DEBUG_END_PASSIVE);
    }

    if (data) data->Release();
    if (sym) sym->Release();
    if (ctrl) ctrl->Release();
    client->Release();
}

static std::string extract_cdb_field(const std::string& text, const char* key) {
    std::string needle = std::string(key);
    size_t pos = text.find(needle);
    if (pos == std::string::npos) return "";
    pos += needle.size();
    size_t eol = text.find_first_of("\r\n", pos);
    return trim_ascii(text.substr(pos, (eol == std::string::npos) ? std::string::npos : (eol - pos)));
}

static void enrich_with_cdb_if_present(const std::string& dmpPath, BsodAnalysisResult& res) {
    std::string cdbFound;
    const char* cdbCandidates[2] = {
        "C:\\Program Files (x86)\\Windows Kits\\10\\Debuggers\\x64\\cdb.exe",
        "C:\\Program Files\\Windows Kits\\10\\Debuggers\\x64\\cdb.exe"
    };
    for (const char* cand : cdbCandidates) {
        if (GetFileAttributesA(cand) != INVALID_FILE_ATTRIBUTES) {
            cdbFound = cand;
            break;
        }
    }
    if (cdbFound.empty()) {
        HKEY hKits = nullptr;
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots", 0, KEY_READ | KEY_WOW64_64KEY, &hKits) == ERROR_SUCCESS ||
            RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots", 0, KEY_READ | KEY_WOW64_32KEY, &hKits) == ERROR_SUCCESS) {
            char rootBuf[MAX_PATH] = {0};
            DWORD sz = sizeof(rootBuf);
            if (RegQueryValueExA(hKits, "KitsRoot10", nullptr, nullptr, reinterpret_cast<LPBYTE>(rootBuf), &sz) == ERROR_SUCCESS) {
                std::string tryPath = std::string(rootBuf) + "Debuggers\\x64\\cdb.exe";
                if (GetFileAttributesA(tryPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
                    cdbFound = tryPath;
                }
            }
            RegCloseKey(hKits);
        }
    }
    if (cdbFound.empty()) return;

    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;
    HANDLE hRead = nullptr, hWrite = nullptr;
    if (!CreatePipe(&hRead, &hWrite, &sa, 0)) return;
    SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

    HANDLE hInRead = nullptr, hInWrite = nullptr;
    CreatePipe(&hInRead, &hInWrite, &sa, 0);
    if (hInWrite) SetHandleInformation(hInWrite, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES;
    si.wShowWindow = SW_HIDE;
    si.hStdInput = hInRead;
    si.hStdOutput = hWrite;
    si.hStdError = hWrite;

    std::string cmdLine = "\"" + cdbFound + "\" -z \"" + dmpPath + "\" -c \"!analyze -v; .bugcheck; .exr -1; !thread; !sysinfo machineid; lm t; q\"";
    std::vector<char> mutCmd(cmdLine.begin(), cmdLine.end());
    mutCmd.push_back('\0');

    PROCESS_INFORMATION pi{};
    BOOL started = CreateProcessA(nullptr, mutCmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    CloseHandle(hWrite);
    if (hInRead) CloseHandle(hInRead);
    if (hInWrite) CloseHandle(hInWrite);

    if (!started) {
        CloseHandle(hRead);
        return;
    }

    std::string out;
    DWORD startTick = GetTickCount();
    char buf[4096];
    for (;;) {
        DWORD avail = 0;
        if (PeekNamedPipe(hRead, nullptr, 0, nullptr, &avail, nullptr) && avail > 0) {
            DWORD rd = 0;
            if (ReadFile(hRead, buf, sizeof(buf) - 1, &rd, nullptr) && rd > 0) {
                if (out.size() < 262144) out.append(buf, rd);
            }
        } else {
            if (WaitForSingleObject(pi.hProcess, 50) == WAIT_OBJECT_0) {
                while (PeekNamedPipe(hRead, nullptr, 0, nullptr, &avail, nullptr) && avail > 0) {
                    DWORD rd = 0;
                    if (!ReadFile(hRead, buf, sizeof(buf) - 1, &rd, nullptr) || rd == 0) break;
                    if (out.size() < 262144) out.append(buf, rd);
                }
                break;
            }
            if (GetTickCount() - startTick > 15000) {
                TerminateProcess(pi.hProcess, 1);
                break;
            }
        }
    }

    CloseHandle(hRead);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    if (out.empty()) return;

    std::string proc = extract_cdb_field(out, "PROCESS_NAME:");
    std::string mod = extract_cdb_field(out, "MODULE_NAME:");
    std::string img = extract_cdb_field(out, "IMAGE_NAME:");
    std::string sym = extract_cdb_field(out, "SYMBOL_NAME:");
    std::string follow = extract_cdb_field(out, "FOLLOWUP_NAME:");
    std::string exCode = extract_cdb_field(out, "EXCEPTION_CODE_STR:");
    std::string readAddr = extract_cdb_field(out, "READ_ADDRESS:");
    std::string writeAddr = extract_cdb_field(out, "WRITE_ADDRESS:");
    std::string bucket = extract_cdb_field(out, "FAILURE_BUCKET_ID:");
    if (bucket.empty()) bucket = extract_cdb_field(out, "DEFAULT_BUCKET_ID:");

    if (!proc.empty()) res.process_name = proc;
    if (!img.empty()) res.faulting_image = img;
    if (!follow.empty()) res.followup_name = follow;
    if (!exCode.empty()) res.exception_code_str = exCode;
    if (!writeAddr.empty()) res.memory_addr_str = "Write: " + writeAddr;
    else if (!readAddr.empty()) res.memory_addr_str = "Read: " + readAddr;

    if (!mod.empty() && (res.faulting_module.empty() || is_core_os_module_ci(res.faulting_module))) {
        res.faulting_module = mod;
    }
    if (!sym.empty() && (res.faulting_symbol.empty() || res.faulting_symbol.find("nt!") == 0 || res.faulting_symbol.find("nt+") == 0)) {
        res.faulting_symbol = sym;
    }
    if (!bucket.empty()) res.failure_bucket = bucket;

    if (res.unloaded_text.empty()) {
        size_t unlPos = out.find("Unloaded modules:");
        if (unlPos != std::string::npos) {
            size_t endUnl = out.find("\n\n", unlPos);
            res.unloaded_text = trim_ascii(out.substr(unlPos, endUnl == std::string::npos ? 1600 : (std::min)(static_cast<size_t>(1600), endUnl - unlPos)));
        }
    }

    if (res.modules_text.empty()) {
        size_t lmPos = out.find("start             end");
        if (lmPos != std::string::npos) {
            size_t endLm = out.find("Unloaded modules:", lmPos);
            res.modules_text = trim_ascii(out.substr(lmPos, (std::min)(static_cast<size_t>(12000), (endLm == std::string::npos ? out.size() : endLm) - lmPos)));
        }
    }

    std::ostringstream cdbSum;
    size_t analyzePos = out.find("Bugcheck Analysis");
    if (analyzePos != std::string::npos) {
        size_t endPos = out.find("STACK_TEXT:", analyzePos);
        if (endPos == std::string::npos) endPos = (std::min)(out.size(), analyzePos + 2400);
        cdbSum << trim_ascii(out.substr(analyzePos, (std::min)(static_cast<size_t>(2400), endPos - analyzePos)));
    }
    size_t smbiosPos = out.find("BiosVendor");
    if (smbiosPos != std::string::npos) {
        cdbSum << "\r\n[SMBIOS / MachineID]\r\n" << trim_ascii(out.substr(smbiosPos, (std::min)(static_cast<size_t>(600), out.size() - smbiosPos)));
    }
    res.cdb_summary_text = cdbSum.str();
}

static bool is_inbox_or_known_os_driver_ci(const std::string& rawMod) {
    std::string m = to_lower_ascii(rawMod);
    size_t dot = m.rfind('.');
    if (dot != std::string::npos) m = m.substr(0, dot);
    if (is_core_os_module_ci(m)) return true;
    if (m.rfind("dump_", 0) == 0) return true;
    static const char* kOsDrivers[] = {
        "kd", "kdcom", "ntosext", "msseccore", "wmilib", "sgrmagent", "windowstrustedrt",
        "windowstrustedrtproxy", "intelta", "cea", "wof", "ntfs", "fs_rec", "amdpsp",
        "classpnp", "pacer", "netbios", "winhvr", "csc", "cldflt", "dfsc", "gpuenergydrv",
        "vhdmp", "wimfsf", "ramdisk", "tdi", "netbt", "ksthunk", "drmkaud", "msquic",
        "clfs", "tm", "pshed", "bootvid", "cng", "ksecdd", "ksecpkg", "werkernel",
        "acpi", "acpiex", "pci", "pciidex", "wdfldr", "volmgr", "volmgrx", "mountmgr", "partmgr",
        "disk", "refs", "fastfat", "exfat", "fvevol", "rdyboost", "mup", "iorate", "hwpolicy",
        "intelpep", "intelppm", "amdppm", "tcpip", "ndis", "netio", "fwpkclnt", "wfplwfs",
        "afd", "nsiproxy", "tdx", "http", "srv2", "srvnet", "mrxsmb", "mrxsmb20", "rdbss",
        "dxgkrnl", "dxgmms2", "watchdog", "basicdisplay", "basicrender", "cdd", "usbehci",
        "usbxhci", "usbhub3", "usbhub", "usbccgp", "hidclass", "hidparse", "hidusb", "i8042prt",
        "mouclass", "mouhid", "kbdclass", "kbdhid", "hdaudbus", "hdaudio", "portcls", "ks",
        "drmk", "cdrom", "spaceport", "stornvme", "storahci", "storport", "pcw", "clipsp",
        "cmimcext", "vmbus", "tpm", "tbs", "fileinfo", "filecrypt", "npsvctrig", "condrv",
        "null", "beep", "mssmbios", "swenum", "umbus", "compositebus", "rdpbus", "vdrvroot",
        "dam", "bam", "mmcss", "lltdio", "rspndr", "mslldp", "wanarp", "ndisuio", "nwifi",
        "vwififlt", "tunnel", "rasl2tp", "raspppoe", "raspptp", "rassstp", "bowser", "mpsdrv",
        "luafv", "wcifs", "bindflt", "storqosflt", "ahcache", "peauth", "tcpipreg", "wdfilter",
        "wdnisdrv", "wdboot", "mssecflt", "pdc", "sleepstudyhelper", "wpprecorder", "msrpc",
        "vmbkmcl", "winhv", "hvservice", "hypervideo", "storvsp", "netvsc",
        "ndiscap", "npfs", "msfs", "dxapi", "monitor", "vid", "vgem", "vwifibus", "ndiswan",
        "agilevpn", "ndistapi", "asyncmac", "dumpfve", "ehstorclass", "volume", "volsnap", "crashdmp",
        "diskdump", "msisadrv", "vgapnp", "acpitime", "acpipagr", "wmiacpi", "cmbatt", "battc",
        "uefi", "pnpmem", "ucx01000", "uaspstor", "storufs", "serial", "serenum", "parport"
    };
    for (const char* k : kOsDrivers) {
        if (m == k) return true;
    }
    return false;
}

static std::vector<std::string> extract_third_party_modules_from_lm(const std::string& lmText) {
    std::vector<std::string> out;
    std::istringstream iss(lmText);
    std::string line;
    auto pushUnique = [&](const std::string& n) {
        std::string low = to_lower_ascii(n);
        for (const auto& x : out) {
            if (to_lower_ascii(x) == low) return;
        }
        out.push_back(n);
    };
    while (std::getline(iss, line)) {
        std::string t = trim_ascii(line);
        if (t.empty()) continue;
        if (t.find("start") == 0 || t.find("Browse full") == 0 || t.find("Unloaded") == 0) continue;
        std::istringstream ls(t);
        std::string c1, c2, modName;
        if (!(ls >> c1 >> c2 >> modName)) continue;
        if (c1.find('`') == std::string::npos && c1.size() < 8) continue;
        if (!modName.empty() && !is_inbox_or_known_os_driver_ci(modName)) {
            pushUnique(modName);
        }
        if (out.size() >= 18) break;
    }
    return out;
}

static std::vector<std::string> extract_custom_unloaded_modules(const std::string& unloadedText) {
    std::vector<std::string> out;
    std::istringstream iss(unloadedText);
    std::string line;
    auto pushUnique = [&](const std::string& n) {
        std::string low = to_lower_ascii(n);
        for (const auto& x : out) {
            if (to_lower_ascii(x) == low) return;
        }
        out.push_back(n);
    };
    while (std::getline(iss, line)) {
        std::string t = trim_ascii(line);
        if (t.empty() || t.find("Unloaded") == 0) continue;
        std::istringstream ls(t);
        std::string c1, c2, modName;
        if (!(ls >> c1 >> c2 >> modName)) continue;
        if (!modName.empty() && !is_inbox_or_known_os_driver_ci(modName)) {
            pushUnique(modName);
        }
        if (out.size() >= 16) break;
    }
    return out;
}

static std::string decode_bugcheck_args_summary(const BsodAnalysisResult& r) {
    std::ostringstream ss;
    auto hex64 = [](uint64_t v) -> std::string {
        char b[24];
        std::snprintf(b, sizeof(b), "0x%llx", static_cast<unsigned long long>(v));
        return b;
    };
    uint32_t a1lo = static_cast<uint32_t>(r.params[0] & 0xFFFFFFFFULL);
    if (r.bugcheck_code == 0x3B) {
        const char* exName = "Exception";
        if (a1lo == 0xC0000005) exName = "STATUS_ACCESS_VIOLATION";
        else if (a1lo == 0xC000001D) exName = "STATUS_ILLEGAL_INSTRUCTION";
        else if (a1lo == 0xC0000094) exName = "STATUS_INTEGER_DIVIDE_BY_ZERO";
        else if (a1lo == 0xC0000096) exName = "STATUS_PRIVILEGED_INSTRUCTION";
        else if (a1lo == 0x80000003) exName = "STATUS_BREAKPOINT";
        ss << "Ex=" << exName << " (" << hex64(r.params[0]) << ") | FaultRIP=" << hex64(r.params[1]) << " | Ctx=" << hex64(r.params[2]);
    } else if (r.bugcheck_code == 0x50) {
        const char* op = (r.params[1] == 1) ? "Write" : ((r.params[1] == 2) ? "Execute" : "Read");
        ss << "FaultVA=" << hex64(r.params[0]) << " | Op=" << op << " | RIP=" << hex64(r.params[2]);
    } else if (r.bugcheck_code == 0xD1 || r.bugcheck_code == 0x0A) {
        const char* op = (r.params[2] == 1) ? "Write" : ((r.params[2] == 8) ? "Execute" : "Read");
        ss << "RefVA=" << hex64(r.params[0]) << " | IRQL=" << static_cast<unsigned>(r.params[1]) << " | Op=" << op << " | IP=" << hex64(r.params[3]);
    } else if (r.bugcheck_code == 0x1E || r.bugcheck_code == 0x7E) {
        ss << "ExCode=" << hex64(r.params[0]) << " | FaultAddr=" << hex64(r.params[1]);
    } else if (r.bugcheck_code == 0x9F) {
        ss << "PowerSubtype=" << hex64(r.params[0]) << " | PDO=" << hex64(r.params[1]) << " | BlockedIRP=" << hex64(r.params[3]);
    } else if (r.bugcheck_code == 0x133) {
        ss << "Mode=" << (r.params[0] == 0 ? "Single DPC Timeout" : "Cumulative DPC/ISR Timeout") << " | Ticks=" << r.params[1];
    } else if (r.bugcheck_code == 0x139) {
        ss << "Subcode=" << hex64(r.params[0]) << (a1lo == 3 ? " (CORRUPT_LIST_ENTRY)" : (a1lo == 0 ? " (STACK_COOKIE_GS)" : ""));
    } else if (r.bugcheck_code == 0x116) {
        ss << "DeviceObj=" << hex64(r.params[0]) << " | TdrCtx=" << hex64(r.params[1]);
    } else if (r.bugcheck_code == 0x124) {
        ss << "WheaSource=" << hex64(r.params[0]) << " | ErrorRecord=" << hex64(r.params[1]);
    } else if (r.bugcheck_code == 0x109) {
        ss << "TargetVA=" << hex64(r.params[0]) << " | CorruptionType=" << hex64(r.params[3]);
    } else {
        ss << "Arg1=" << hex64(r.params[0]) << " | Arg2=" << hex64(r.params[1])
           << " | Arg3=" << hex64(r.params[2]) << " | Arg4=" << hex64(r.params[3]);
    }
    return ss.str();
}

static std::string join_str_vec(const std::vector<std::string>& v, const char* sep) {
    std::string out;
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) out += sep;
        out += v[i];
    }
    return out;
}

static void classify_bsod_analysis(BsodAnalysisResult& r) {
    if (r.bugcheck_name.empty()) r.bugcheck_name = lookup_bugcheck_name(r.bugcheck_code);
    char hexBuf[16] = {0};
    std::snprintf(hexBuf, sizeof(hexBuf), "0x%08X", r.bugcheck_code);
    r.bugcheck_hex = hexBuf;

    if (r.faulting_module.empty()) r.faulting_module = "Unknown";
    if (r.faulting_symbol.empty()) {
        char symHex[32] = {0};
        std::snprintf(symHex, sizeof(symHex), "0x%llX", static_cast<unsigned long long>(r.params[1]));
        r.faulting_symbol = symHex;
    }
    if (r.process_name.empty()) r.process_name = "System / Kernel";
    if (r.failure_bucket.empty()) {
        r.failure_bucket = r.bugcheck_hex + "_" + r.faulting_module;
    }

    r.args_summary = decode_bugcheck_args_summary(r);
    std::vector<std::string> loaded3p = extract_third_party_modules_from_lm(r.modules_text);
    std::vector<std::string> unloaded3p = extract_custom_unloaded_modules(r.unloaded_text);
    r.third_party_drivers_csv = loaded3p.empty() ? "None" : join_str_vec(loaded3p, ", ");
    r.unloaded_drivers_csv = unloaded3p.empty() ? "None" : join_str_vec(unloaded3p, ", ");

    std::string faultScope = to_lower_ascii(r.faulting_module + " " + r.faulting_image + " " +
                                            r.faulting_symbol + " " + r.followup_name + " " +
                                            r.process_name + " " + r.failure_bucket + " " +
                                            r.stack_scan_text + " " + r.stack_text + " " +
                                            r.cdb_summary_text);
    std::string envScope = to_lower_ascii(r.third_party_drivers_csv + " " + r.unloaded_drivers_csv + " " + r.cdb_summary_text);

    bool hasVgkInFault = (faultScope.find("vgk") != std::string::npos || faultScope.find("vgc.exe") != std::string::npos);
    bool hasOtherAcInFault = (faultScope.find("bedaisy") != std::string::npos ||
                              faultScope.find("easyanticheat") != std::string::npos ||
                              faultScope.find("faceit") != std::string::npos);
    bool hasHyvInFault = (faultScope.find("hyv_early") != std::string::npos || faultScope.find("hysd_") != std::string::npos);
    bool hasHyvInDump = hasHyvInFault || (envScope.find("hyv_early") != std::string::npos || envScope.find("hysd_") != std::string::npos);
    bool hasBootSpooferInDump = (envScope.find("cvas") != std::string::npos ||
                                 envScope.find("vcas") != std::string::npos ||
                                 envScope.find("vcsass") != std::string::npos);
    bool hasWinDivertInFault = (faultScope.find("windivert") != std::string::npos);
    bool hasWinDivertInDump = hasWinDivertInFault || (envScope.find("windivert") != std::string::npos);
    bool hasIoDevPropNullExt = (faultScope.find("iogetdeviceproperty") != std::string::npos &&
                                r.bugcheck_code == 0x3B &&
                                (r.params[0] & 0xFFFFFFFFULL) == 0xC0000005ULL);
    bool hasGpuInFault = (r.bugcheck_code == 0x116 ||
                          faultScope.find("nvlddmkm") != std::string::npos ||
                          faultScope.find("amdkmdag") != std::string::npos ||
                          faultScope.find("igdkmd") != std::string::npos ||
                          faultScope.find("dxgkrnl") != std::string::npos ||
                          faultScope.find("dxgmms2") != std::string::npos);
    bool hasStorageInFault = (r.bugcheck_code == 0x24 || r.bugcheck_code == 0x7A ||
                              faultScope.find("stornvme") != std::string::npos ||
                              faultScope.find("iastor") != std::string::npos ||
                              faultScope.find("ntfs") != std::string::npos);
    bool hasNetInFault = (!hasWinDivertInFault &&
                          (faultScope.find("tcpip") != std::string::npos ||
                           faultScope.find("ndis") != std::string::npos ||
                           faultScope.find("rt640") != std::string::npos ||
                           faultScope.find("netwtw") != std::string::npos ||
                           faultScope.find("e2fnexpress") != std::string::npos ||
                           faultScope.find("e1d") != std::string::npos));

    auto setRisk = [&](const char* prio, int score, int color,
                       const char* rTr, const char* rEn, const char* rRu) {
        r.priority = prio;
        r.risk_score = score;
        r.embed_color = color;
        r.risk_level_tr = rTr;
        r.risk_level_en = rEn;
        r.risk_level_ru = rRu;
    };

    std::string targetMod = !r.faulting_image.empty() ? r.faulting_image : r.faulting_module;

    if (hasHyvInFault) {
        setRisk("P0", 96, 0xEF4444, "KRİTİK", "CRITICAL", "КРИТИЧНЫЙ");
        r.cause_tr = "Dump çökme yolunda " + targetMod + " (" + r.faulting_symbol + ") tespit edildi. Stop kodu " +
                     r.bugcheck_hex + " (" + r.bugcheck_name + ") [" + r.args_summary + "]. Süreç: " + r.process_name + ".";
        r.cause_en = targetMod + " (" + r.faulting_symbol + ") appears directly on the faulting path under " +
                     r.process_name + " (" + r.bugcheck_hex + ": " + r.args_summary + ").";
        r.cause_ru = "В стеке сбоя обнаружен модуль " + targetMod + " (" + r.faulting_symbol + ") в процессе " +
                     r.process_name + " (" + r.bugcheck_hex + ").";
        r.fix_tr = "Güncellenmiş driver\\hyv_early_fixed.sys (POOL_NX_OPTIN + IO_REMOVE_LOCK + FAST_MUTEX + rollback) sürümünü kullanın; vgc.exe/vgk aktifken sürücü yüklemeyin.";
        r.fix_en = "Deploy driver\\hyv_early_fixed.sys (POOL_NX_OPTIN, IO_REMOVE_LOCK, FAST_MUTEX) and ensure vgc.exe/vgk is stopped before loading.";
        r.fix_ru = "Используйте обновленный driver\\hyv_early_fixed.sys и останавливайте vgc.exe/vgk перед загрузкой.";
    } else if (hasVgkInFault) {
        int score = (hasIoDevPropNullExt || hasBootSpooferInDump || hasHyvInDump) ? 97 : 92;
        setRisk("P0", score, 0xEF4444, "KRİTİK", "CRITICAL", "КРИТИЧНЫЙ");
        r.cause_tr = "Vanguard sürücüsü (" + targetMod + " / " + r.faulting_symbol + "), " + r.process_name +
                     " bağlamında " + r.bugcheck_hex + " (" + r.bugcheck_name + ") üretti [" + r.args_summary + "]." +
                     (hasIoDevPropNullExt ? " nt!IoGetDeviceProperty üzerinden boş DeviceObjectExtension (+0x28) okuması görüldü." : "") +
                     (hasBootSpooferInDump ? " Unloaded modüllerde boot spoofer kalıntısı (" + r.unloaded_drivers_csv + ") mevcut." : "") +
                     (hasHyvInDump ? " Dump içinde sürüm yaması modülü izleri tespit edildi." : "") +
                     (hasWinDivertInDump ? " Yüklü ağ filtresi: WinDivert." : "");
        r.cause_en = "Vanguard module (" + targetMod + " / " + r.faulting_symbol + ") faulted under " + r.process_name +
                     " with " + r.bugcheck_hex + " [" + r.args_summary + "]." +
                     (hasIoDevPropNullExt ? " Confirmed null DeviceObjectExtension dereference (+0x28) inside nt!IoGetDeviceProperty." : "") +
                     (hasBootSpooferInDump ? " Unloaded modules contain boot spoofer traces (" + r.unloaded_drivers_csv + ")." : "") +
                     (hasHyvInDump ? " Kernel build modifier module traces present in dump." : "") +
                     (hasWinDivertInDump ? " WinDivert network filter present in dump." : "");
        r.cause_ru = "Модуль Vanguard (" + targetMod + " / " + r.faulting_symbol + ") вызвал " + r.bugcheck_hex +
                     " в процессе " + r.process_name + " [" + r.args_summary + "].";

        std::ostringstream ftr, fen, fru;
        ftr << "1) " << r.process_name << " / vgk çalışıyorken başka çekirdek sürücüsü yüklemeyin.";
        fen << "1) Never load kernel utilities while " << r.process_name << " or vgk is active.";
        fru << "1) Не загружайте драйверы при активном " << r.process_name << " / vgk.";
        if (hasBootSpooferInDump) {
            ftr << " 2) Dump'ta tespit edilen boot spoofer kalıntılarını (" << r.unloaded_drivers_csv << ") temizleyin.";
            fen << " 2) Remove boot spoofer traces found in this dump (" << r.unloaded_drivers_csv << ").";
            fru << " 2) Удалите следы boot-спуферов (" << r.unloaded_drivers_csv << ").";
        }
        if (hasWinDivertInDump) {
            ftr << " Aktif WinDivert/GoodbyeDPI filtresini durdurup tekrar test edin.";
            fen << " Stop active WinDivert/GoodbyeDPI filter driver during gameplay/patching.";
            fru << " Отключите фильтр WinDivert/GoodbyeDPI.";
        }
        r.fix_tr = ftr.str();
        r.fix_en = fen.str();
        r.fix_ru = fru.str();
    } else if (hasOtherAcInFault) {
        setRisk("P0", 91, 0xEF4444, "KRİTİK", "CRITICAL", "КРИТИЧНЫЙ");
        r.cause_tr = "Anti-cheat çekirdek modülü " + targetMod + " (" + r.faulting_symbol + ") " + r.process_name +
                     " içinde " + r.bugcheck_hex + " (" + r.bugcheck_name + ") hatası verdi [" + r.args_summary + "].";
        r.cause_en = "Kernel anti-cheat module " + targetMod + " (" + r.faulting_symbol + ") triggered " +
                     r.bugcheck_hex + " under " + r.process_name + " [" + r.args_summary + "].";
        r.cause_ru = "Античит-драйвер " + targetMod + " (" + r.faulting_symbol + ") вызвал " + r.bugcheck_hex + ".";
        r.fix_tr = targetMod + " sürücüsünü güncelleyin/onarın ve çakışan üçüncü parti sürücüleri (" + r.third_party_drivers_csv + ") kontrol edin.";
        r.fix_en = "Repair/reinstall " + targetMod + " and audit loaded third-party drivers (" + r.third_party_drivers_csv + ").";
        r.fix_ru = "Переустановите " + targetMod + " и проверьте сторонние драйверы (" + r.third_party_drivers_csv + ").";
    } else if (hasGpuInFault) {
        setRisk("P1", r.bugcheck_code == 0x116 ? 78 : 84, 0xF97316, "YÜKSEK", "HIGH", "ВЫСОКИЙ");
        r.cause_tr = "Grafik sürücüsü / DirectX alt sistemi (" + targetMod + " / " + r.faulting_symbol + ") " +
                     r.bugcheck_hex + " (" + r.bugcheck_name + ") üretti [" + r.args_summary + "]. Süreç: " + r.process_name + ".";
        r.cause_en = "Display/GPU kernel subsystem (" + targetMod + " / " + r.faulting_symbol + ") triggered " +
                     r.bugcheck_hex + " [" + r.args_summary + "] in " + r.process_name + ".";
        r.cause_ru = "Графический драйвер (" + targetMod + " / " + r.faulting_symbol + ") вызвал " + r.bugcheck_hex + ".";
        r.fix_tr = "DDU ile GPU sürücüsünü temiz kurun; varsa GPU overclock/undervolt ayarlarını sıfırlayın ve güç kablolarını kontrol edin.";
        r.fix_en = "Clean-reinstall GPU drivers with DDU, revert GPU OC/undervolt settings, and verify PCIe power delivery.";
        r.fix_ru = "Выполните чистую установку драйвера GPU через DDU и сбросьте разгон.";
    } else if (hasStorageInFault) {
        setRisk("P0", 90, 0xEF4444, "KRİTİK", "CRITICAL", "КРИТИЧНЫЙ");
        r.cause_tr = "Depolama veya dosya sistemi sürücüsü (" + targetMod + " / " + r.faulting_symbol + ") " +
                     r.bugcheck_hex + " (" + r.bugcheck_name + ") oluşturdu [" + r.args_summary + "].";
        r.cause_en = "Storage/filesystem stack (" + targetMod + " / " + r.faulting_symbol + ") failed with " +
                     r.bugcheck_hex + " [" + r.args_summary + "].";
        r.cause_ru = "Подсистема хранения (" + targetMod + ") вызвала " + r.bugcheck_hex + ".";
        r.fix_tr = "chkdsk C: /f, SFC /scannow, NVMe SMART sağlık kontrolü ve depolama denetleyici sürücü güncellemesi yapın.";
        r.fix_en = "Run chkdsk, SFC /scannow, check SSD SMART health, and update NVMe/AHCI firmware and drivers.";
        r.fix_ru = "Выполните chkdsk и проверку SMART состояния SSD/NVMe.";
    } else if (hasWinDivertInFault || hasNetInFault) {
        setRisk("P1", 80, 0xF97316, "YÜKSEK", "HIGH", "ВЫСОКИЙ");
        r.cause_tr = "Ağ sürücüsü veya paket filtresi (" + targetMod + " / " + r.faulting_symbol + ") " +
                     r.bugcheck_hex + " (" + r.bugcheck_name + ") üretti [" + r.args_summary + "].";
        r.cause_en = "Network driver/filter (" + targetMod + " / " + r.faulting_symbol + ") triggered " +
                     r.bugcheck_hex + " [" + r.args_summary + "].";
        r.cause_ru = "Сетевой драйвер/фильтр (" + targetMod + ") вызвал " + r.bugcheck_hex + ".";
        r.fix_tr = targetMod + " sürücüsünü güncelleyin veya geçici olarak kaldırın (WinDivert / VPN / sanal ağ adaptörü çakışmalarını kapatın).";
        r.fix_en = "Update or disable " + targetMod + " and test without VPN/WFP packet filter drivers.";
        r.fix_ru = "Обновите или отключите " + targetMod + " и проверьте работу сети без фильтров.";
    } else if (r.bugcheck_code == 0x124 || r.bugcheck_code == 0x4E || r.bugcheck_code == 0x109 ||
               r.bugcheck_code == 0x1A || r.bugcheck_code == 0x139 || r.bugcheck_code == 0x13A || r.bugcheck_code == 0xEF) {
        setRisk("P0", 91, 0xEF4444, "KRİTİK", "CRITICAL", "КРИТИЧНЫЙ");
        r.cause_tr = r.bugcheck_name + " (" + r.bugcheck_hex + ") kritik donanım/çekirdek bütünlüğü veya bellek havuzu hatası bildirdi. Modül: " +
                     targetMod + " (" + r.faulting_symbol + ") [" + r.args_summary + "].";
        r.cause_en = r.bugcheck_name + " (" + r.bugcheck_hex + ") indicates critical hardware, memory management, or kernel structure failure involving " +
                     targetMod + " [" + r.args_summary + "].";
        r.cause_ru = r.bugcheck_name + " (" + r.bugcheck_hex + "): критический сбой ядра или оборудования (" + targetMod + ").";
        r.fix_tr = (r.bugcheck_code == 0x124)
            ? "CPU Vcore/PBO/XMP kararlılığını ve sıcaklıkları kontrol edin; BIOS/chipset sürücüsünü güncelleyin."
            : "Sorumlu modülü (" + targetMod + ") inceleyin; MemTest86/Windows Bellek Tanılama ile RAM kararlılığını ve DISM/SFC ile sistem dosyalarını doğrulayın.";
        r.fix_en = (r.bugcheck_code == 0x124)
            ? "Reset CPU overclock/undervolt/XMP to stock and check VRM/CPU thermals + BIOS update."
            : "Audit " + targetMod + ", verify RAM stability (MemTest/mdsched), and run DISM / SFC.";
        r.fix_ru = "Проверьте стабильность ОЗУ/CPU и целостность системных файлов (SFC/DISM).";
    } else if (!is_core_os_module_ci(r.faulting_module) && r.faulting_module != "Unknown") {
        setRisk("P1", 83, 0xF97316, "YÜKSEK", "HIGH", "ВЫСОКИЙ");
        r.cause_tr = "Üçüncü parti çekirdek modülü " + targetMod + " (" + r.faulting_symbol + "), " + r.process_name +
                     " işlemi sırasında " + r.bugcheck_hex + " (" + r.bugcheck_name + ") oluşturdu [" + r.args_summary + "].";
        r.cause_en = "Third-party driver " + targetMod + " (" + r.faulting_symbol + ") caused " +
                     r.bugcheck_hex + " (" + r.bugcheck_name + ") under " + r.process_name + " [" + r.args_summary + "].";
        r.cause_ru = "Сторонний драйвер " + targetMod + " (" + r.faulting_symbol + ") вызвал " + r.bugcheck_hex + ".";
        r.fix_tr = targetMod + " sürücüsünü güncelleyin veya kaldırın; gerekirse Driver Verifier (standart ayarlar) ile doğrulayın.";
        r.fix_en = "Update or uninstall " + targetMod + " and test reproducibility.";
        r.fix_ru = "Обновите или удалите драйвер " + targetMod + ".";
    } else {
        setRisk(r.bugcheck_code == 0x9F || r.bugcheck_code == 0x133 ? "P2" : "P1",
                r.bugcheck_code == 0x9F || r.bugcheck_code == 0x133 ? 68 : 76,
                0xF59E0B, "ORTA", "MEDIUM", "СРЕДНИЙ");
        r.cause_tr = r.bugcheck_name + " (" + r.bugcheck_hex + ") | Çekirdek/OS modülü: " + targetMod + " (" + r.faulting_symbol +
                     ") | Süreç: " + r.process_name + " | Parametreler: " + r.args_summary + ".";
        r.cause_en = r.bugcheck_name + " (" + r.bugcheck_hex + ") in " + targetMod + " (" + r.faulting_symbol +
                     ") under " + r.process_name + " [" + r.args_summary + "].";
        r.cause_ru = r.bugcheck_name + " (" + r.bugcheck_hex + ") в модуле " + targetMod + ".";
        r.fix_tr = "Yüklü 3. parti sürücüleri (" + r.third_party_drivers_csv + ") gözden geçirin; tam yığın (Call Stack) sekmesinden çağıran sürücüyü kontrol edin.";
        r.fix_en = "Inspect loaded third-party drivers (" + r.third_party_drivers_csv + ") and review Call Stack frames.";
        r.fix_ru = "Проверьте загруженные сторонние драйверы (" + r.third_party_drivers_csv + ") и стек вызовов.";
    }

    auto buildEv = [&](const char* hdr1, const char* hdr2, const char* hdr3, const char* hdr4) {
        std::ostringstream ev;
        ev << hdr1 << r.args_summary << "\n"
           << hdr2 << (r.faulting_image.empty() ? r.faulting_module : r.faulting_image)
           << " | Symbol: " << r.faulting_symbol
           << (r.followup_name.empty() ? "" : (" | Followup: " + r.followup_name)) << "\n"
           << hdr3 << r.third_party_drivers_csv << "\n"
           << hdr4 << r.unloaded_drivers_csv;
        return ev.str();
    };
    r.evidence_tr = buildEv("BugCheck Parametreleri : ", "İmaj / Sembol         : ", "Yüklü 3. Parti (Dump): ", "Çıkarılan (Dump)     : ");
    r.evidence_en = buildEv("BugCheck Params       : ", "Image / Symbol        : ", "Loaded 3rd-Party      : ", "Unloaded (Dump)       : ");
    r.evidence_ru = buildEv("Параметры BugCheck    : ", "Образ / Символ        : ", "Сторонние модули      : ", "Выгруженные модули    : ");
}

static std::string build_advanced_bsod_report(const BsodAnalysisResult& r) {
    std::ostringstream ss;
    char line[256] = {0};
    ss << "========================================================================\r\n";
    ss << "   HIDE YOUR VERSION v" << HYV_VERSION_STR << " // ADVANCED BSOD CRASH DUMP REPORT\r\n";
    ss << "========================================================================\r\n";
    ss << "File           : " << r.file_name << " [" << r.source_tag << ", " << r.file_size << " bytes]\r\n";
    ss << "Path           : " << r.file_path << "\r\n";
    ss << "Dump Format    : " << r.dump_format << "\r\n";
    ss << "Crash Time     : " << (r.dump_time_str.empty() ? "-" : r.dump_time_str) << "\r\n";
    ss << "OS Build / CPU : Win " << r.os_major << " Build " << r.os_build << " | " << r.cpu_count << " Logical CPUs\r\n";
    {
        bool ciEn = false, testSign = false, hvciEn = false;
        query_system_ci_flags(ciEn, testSign, hvciEn);
        auto conflicts = list_conflicting_active_drivers();
        ss << "Host Security  : CI=" << (ciEn ? "ON" : "OFF")
           << " | HVCI=" << (hvciEn ? "ON" : "OFF")
           << " | TestSigning=" << (testSign ? "ON" : "OFF")
           << " | ActiveConflicts=";
        if (conflicts.empty()) {
            ss << "None";
        } else {
            for (size_t ci = 0; ci < conflicts.size(); ++ci) {
                if (ci > 0) ss << ",";
                ss << conflicts[ci];
            }
        }
        ss << "\r\n";
    }
    ss << "------------------------------------------------------------------------\r\n";
    ss << "PRIORITY / RISK: " << r.priority << " - " << r.risk_level_tr << " (" << r.risk_score << "/100)\r\n";
    ss << "BUGCHECK       : " << r.bugcheck_hex << " (" << r.bugcheck_name << ")\r\n";
    std::snprintf(line, sizeof(line), "ARG1..ARG4     : 0x%016llx | 0x%016llx | 0x%016llx | 0x%016llx\r\n",
                  static_cast<unsigned long long>(r.params[0]),
                  static_cast<unsigned long long>(r.params[1]),
                  static_cast<unsigned long long>(r.params[2]),
                  static_cast<unsigned long long>(r.params[3]));
    ss << line;
    ss << "DECODED ARGS   : " << r.args_summary << "\r\n";
    ss << "PROCESS        : " << r.process_name << "\r\n";
    ss << "FAULT MODULE   : " << r.faulting_module << (r.faulting_image.empty() ? "" : (" (" + r.faulting_image + ")")) << "\r\n";
    ss << "FAULT SYMBOL   : " << r.faulting_symbol << "\r\n";
    ss << "BUCKET ID      : " << r.failure_bucket << "\r\n";
    ss << "DUMP 3P DRIVERS: " << r.third_party_drivers_csv << "\r\n";
    ss << "DUMP UNLOADED  : " << r.unloaded_drivers_csv << "\r\n";
    ss << "------------------------------------------------------------------------\r\n";
    ss << "[ROOT CAUSE / KOK NEDEN]\r\n" << r.cause_tr << "\r\n\r\n";
    ss << "[RECOMMENDED FIX / COZUM ONERISI]\r\n" << r.fix_tr << "\r\n";
    if (!r.stack_scan_text.empty()) {
        ss << "\r\n------------------------------------------------------------------------\r\n";
        ss << "[RAW KERNEL STACK POINTERS (MODULE RESOLUTION)]\r\n" << r.stack_scan_text << "\r\n";
    }
    if (!r.stack_text.empty()) {
        ss << "\r\n------------------------------------------------------------------------\r\n";
        ss << "[CALL STACK (kb)]\r\n" << r.stack_text << "\r\n";
    }
    if (!r.registers_text.empty()) {
        ss << "\r\n------------------------------------------------------------------------\r\n";
        ss << "[TRAP CONTEXT REGISTERS (r)]\r\n" << r.registers_text << "\r\n";
    }
    if (!r.unloaded_text.empty()) {
        ss << "\r\n------------------------------------------------------------------------\r\n";
        ss << "[UNLOADED MODULES]\r\n" << r.unloaded_text << "\r\n";
    }
    if (!r.cdb_summary_text.empty()) {
        ss << "\r\n------------------------------------------------------------------------\r\n";
        ss << "[WINDOWS SDK !analyze -v ENRICHMENT]\r\n" << r.cdb_summary_text << "\r\n";
    }
    if (!r.modules_text.empty()) {
        ss << "\r\n------------------------------------------------------------------------\r\n";
        ss << "[LOADED KERNEL MODULES (lm)]\r\n" << r.modules_text << "\r\n";
    }
    ss << "========================================================================\r\n";
    return ss.str();
}

BsodAnalysisResult analyze_bsod_dump(const std::string& dmpPath) {
    BsodAnalysisResult res;
    res.file_path = dmpPath;
    size_t slash = dmpPath.find_last_of("\\/");
    res.file_name = (slash != std::string::npos) ? dmpPath.substr(slash + 1) : dmpPath;

    std::string lowPath = to_lower_ascii(dmpPath);
    if (lowPath.find("\\windows\\minidump\\") != std::string::npos) res.source_tag = "Minidump";
    else if (lowPath.find("\\bsoddumps\\") != std::string::npos) res.source_tag = "Local";
    else res.source_tag = "Custom";

    FILE* fp = nullptr;
    fopen_s(&fp, dmpPath.c_str(), "rb");
    if (!fp) {
        res.error_msg = "Dump dosyasi acilamadi (dosya yok veya erisim izni reddedildi).";
        return res;
    }

    _fseeki64(fp, 0, SEEK_END);
    __int64 fsz = _ftelli64(fp);
    _fseeki64(fp, 0, SEEK_SET);
    if (fsz < 64) {
        fclose(fp);
        res.error_msg = "Dump dosyasi cok kucuk veya gecersiz.";
        return res;
    }
    res.file_size = static_cast<uint64_t>(fsz);

    std::vector<uint8_t> hdr(static_cast<size_t>((std::min)(fsz, static_cast<__int64>(4096))), 0);
    std::fread(hdr.data(), 1, hdr.size(), fp);
    fclose(fp);

    bool validSig = false;
    if (hdr.size() >= 4096 && std::memcmp(hdr.data(), "PAGEDU64", 8) == 0) {
        validSig = true;
        auto rd32 = [&](size_t off) -> uint32_t {
            uint32_t v = 0; std::memcpy(&v, hdr.data() + off, 4); return v;
        };
        auto rd64 = [&](size_t off) -> uint64_t {
            uint64_t v = 0; std::memcpy(&v, hdr.data() + off, 8); return v;
        };
        res.dump_format = "PAGEDU64 (x64 Kernel Minidump)";
        res.os_major = rd32(0x08);
        res.os_build = rd32(0x0C);
        uint32_t cpus = rd32(0x34);
        if (cpus > 0 && cpus <= 512) res.cpu_count = cpus;
        res.bugcheck_code = rd32(0x38);
        res.params[0] = rd64(0x40);
        res.params[1] = rd64(0x48);
        res.params[2] = rd64(0x50);
        res.params[3] = rd64(0x58);
        uint32_t dumpType = rd32(0xF98);
        if (dumpType == 4) res.dump_format = "PAGEDU64 (Small Triage Minidump)";
        else if (dumpType == 2) res.dump_format = "PAGEDU64 (Kernel Summary Dump)";
        else if (dumpType == 1) res.dump_format = "PAGEDU64 (Complete Memory Dump)";
        res.dump_time_str = format_filetime_local(rd64(0xFA8));
    } else if (hdr.size() >= 32 && std::memcmp(hdr.data(), "MDMP", 4) == 0) {
        validSig = true;
        res.dump_format = "MDMP (Windows User/Minidump)";
    } else if (hdr.size() >= 8 && std::memcmp(hdr.data(), "PAGEDUMP", 8) == 0) {
        validSig = true;
        res.dump_format = "PAGEDUMP (x86 Kernel Dump)";
    }

    if (!validSig) {
        res.error_msg = "Gecersiz .dmp dosya imzasi (PAGEDU64 / MDMP bulunamadi).";
        return res;
    }

    run_dbgeng_dump_analysis(dmpPath, res);
    enrich_with_cdb_if_present(dmpPath, res);
    classify_bsod_analysis(res);
    res.valid = true;
    res.full_report = build_advanced_bsod_report(res);
    return res;
}

std::string export_bsod_report_to_file(const BsodAnalysisResult& res) {
    if (!res.valid) return "";
    std::string outDir = get_app_dir() + "bsoddumps";
    CreateDirectoryA(outDir.c_str(), nullptr);
    std::string stem = res.file_name;
    size_t dot = stem.find_last_of('.');
    if (dot != std::string::npos) stem = stem.substr(0, dot);
    std::string outPath = outDir + "\\" + stem + "_analysis.txt";
    FILE* fp = nullptr;
    fopen_s(&fp, outPath.c_str(), "wb");
    if (!fp) return "";
    std::fwrite(res.full_report.data(), 1, res.full_report.size(), fp);
    fclose(fp);
    return outPath;
}

std::string http_fetch_string(const char* url) {
    HINTERNET hInternet = InternetOpenA("HyVClient/1.3", INTERNET_OPEN_TYPE_PRECONFIG, nullptr, nullptr, 0);
    if (!hInternet) return "";

    DWORD timeoutMs = 4500;
    InternetSetOptionA(hInternet, INTERNET_OPTION_CONNECT_TIMEOUT, &timeoutMs, sizeof(timeoutMs));
    InternetSetOptionA(hInternet, INTERNET_OPTION_RECEIVE_TIMEOUT, &timeoutMs, sizeof(timeoutMs));

    HINTERNET hUrl = InternetOpenUrlA(hInternet, url, nullptr, 0, INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_SECURE, 0);
    if (!hUrl) {
        InternetCloseHandle(hInternet);
        return "";
    }

    DWORD statusCode = 0;
    DWORD statusSize = sizeof(statusCode);
    HttpQueryInfoA(hUrl, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &statusCode, &statusSize, nullptr);
    if (statusCode != 200) {
        InternetCloseHandle(hUrl);
        InternetCloseHandle(hInternet);
        return "";
    }

    std::string response;
    char buffer[4096];
    DWORD bytesRead = 0;
    while (InternetReadFile(hUrl, buffer, sizeof(buffer) - 1, &bytesRead) && bytesRead > 0) {
        buffer[bytesRead] = '\0';
        response.append(buffer, bytesRead);
    }

    InternetCloseHandle(hUrl);
    InternetCloseHandle(hInternet);
    return response;
}

static bool base64_decode_hyv(const std::string& in, std::vector<uint8_t>& out) {
    static const int LUT[256] = {
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63,
        52,53,54,55,56,57,58,59,60,61,-1,-1,-1,-1,-1,-1,
        -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,
        15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1,
        -1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,
        41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
    };
    out.clear();
    if (in.empty()) return false;
    int val = 0, valb = -8;
    bool seenPad = false;
    for (unsigned char c : in) {
        if (c == '=') {
            seenPad = true;
            continue;
        }
        if (seenPad) return false;
        int d = LUT[c];
        if (d == -1) return false;
        val = (val << 6) + d;
        valb += 6;
        if (valb >= 0) {
            out.push_back(static_cast<uint8_t>((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return !out.empty();
}

static std::string get_hyv_webhook_password() {
    static const uint8_t mask[64] = {
        0xD9, 0x9D, 0x91, 0x3B, 0x36, 0x38, 0xE1, 0x7F, 0xF4, 0xBE, 0x49, 0x85, 0x84, 0x5D, 0xB8, 0xAC,
        0xB8, 0xA2, 0xB7, 0x75, 0x54, 0x6D, 0x71, 0xF4, 0xE8, 0x95, 0xF4, 0x8D, 0x36, 0x6C, 0x4A, 0x6A,
        0x32, 0x5B, 0xB6, 0x6B, 0xE9, 0xD4, 0xA0, 0xAC, 0x5B, 0xA0, 0x54, 0xD7, 0x53, 0x25, 0x4B, 0x0A,
        0xD7, 0x81, 0x76, 0x08, 0x76, 0x4C, 0x00, 0xD3, 0xA7, 0x9C, 0xF2, 0x33, 0xB8, 0xFD, 0x14, 0x4F
    };
    static const uint8_t enc[64] = {
        0x8F, 0xE6, 0xAB, 0x68, 0x01, 0x62, 0xAC, 0x4A, 0xB1, 0xEA, 0x11, 0xE6, 0xD5, 0x2A, 0x87, 0x8D,
        0x8B, 0x99, 0xE3, 0x18, 0x75, 0x01, 0x23, 0xA3, 0x93, 0xE0, 0xB6, 0xB7, 0x1F, 0x40, 0x2E, 0x32,
        0x19, 0x7E, 0xE8, 0x5C, 0xDC, 0x90, 0x91, 0x9C, 0x6C, 0x97, 0x2F, 0xAA, 0x38, 0x60, 0x72, 0x77,
        0x95, 0xA8, 0x1C, 0x66, 0x4F, 0x64, 0x49, 0xAA, 0xCE, 0xDA, 0xB2, 0x08, 0xFE, 0xC5, 0x7F, 0x72
    };
    std::string pwd(64, '\0');
    for (size_t i = 0; i < 64; ++i) {
        pwd[i] = static_cast<char>(enc[i] ^ mask[i]);
    }
    return pwd;
}

static std::string decrypt_hyv_webhook(const std::string& b64Payload) {
    constexpr size_t kSaltLen = 16;
    constexpr size_t kIvLen = 12;
    constexpr size_t kTagLen = 16;
    constexpr size_t kKeyLen = 32;
    constexpr ULONGLONG kIterations = 100000;

    std::vector<uint8_t> raw;
    if (!base64_decode_hyv(b64Payload, raw)) return "";
    if (raw.size() <= kSaltLen + kIvLen + kTagLen) return "";

    const size_t cipherLen = raw.size() - kSaltLen - kIvLen - kTagLen;
    std::vector<uint8_t> salt(raw.begin(), raw.begin() + kSaltLen);
    std::vector<uint8_t> iv(raw.begin() + kSaltLen, raw.begin() + kSaltLen + kIvLen);
    std::vector<uint8_t> cipher(raw.begin() + kSaltLen + kIvLen, raw.begin() + kSaltLen + kIvLen + cipherLen);
    std::vector<uint8_t> tag(raw.begin() + kSaltLen + kIvLen + cipherLen, raw.end());

    std::string pwd = get_hyv_webhook_password();
    uint8_t derivedKey[kKeyLen] = {0};

    BCRYPT_ALG_HANDLE hPrf = nullptr;
    BCRYPT_ALG_HANDLE hAes = nullptr;
    BCRYPT_KEY_HANDLE hKey = nullptr;
    std::string result;

    do {
        if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&hPrf, BCRYPT_SHA256_ALGORITHM, nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG))) {
            break;
        }
        if (!BCRYPT_SUCCESS(BCryptDeriveKeyPBKDF2(
                hPrf,
                reinterpret_cast<PUCHAR>(const_cast<char*>(pwd.data())),
                static_cast<ULONG>(pwd.size()),
                salt.data(),
                static_cast<ULONG>(salt.size()),
                kIterations,
                derivedKey,
                static_cast<ULONG>(kKeyLen),
                0))) {
            break;
        }
        if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&hAes, BCRYPT_AES_ALGORITHM, nullptr, 0))) {
            break;
        }
        if (!BCRYPT_SUCCESS(BCryptSetProperty(
                hAes,
                BCRYPT_CHAINING_MODE,
                reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_GCM)),
                sizeof(BCRYPT_CHAIN_MODE_GCM),
                0))) {
            break;
        }
        if (!BCRYPT_SUCCESS(BCryptGenerateSymmetricKey(hAes, &hKey, nullptr, 0, derivedKey, static_cast<ULONG>(kKeyLen), 0))) {
            break;
        }

        BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO authInfo;
        BCRYPT_INIT_AUTH_MODE_INFO(authInfo);
        authInfo.pbNonce = iv.data();
        authInfo.cbNonce = static_cast<ULONG>(iv.size());
        authInfo.pbTag = tag.data();
        authInfo.cbTag = static_cast<ULONG>(tag.size());

        std::vector<uint8_t> plain(cipherLen);
        ULONG cbPlain = 0;
        NTSTATUS decStatus = BCryptDecrypt(
            hKey,
            cipher.data(),
            static_cast<ULONG>(cipher.size()),
            &authInfo,
            nullptr,
            0,
            plain.data(),
            static_cast<ULONG>(plain.size()),
            &cbPlain,
            0
        );
        if (BCRYPT_SUCCESS(decStatus)) {
            result.assign(reinterpret_cast<const char*>(plain.data()), cbPlain);
        }
        if (!plain.empty()) SecureZeroMemory(plain.data(), plain.size());
    } while (false);

    SecureZeroMemory(derivedKey, sizeof(derivedKey));
    if (!pwd.empty()) SecureZeroMemory(&pwd[0], pwd.size());
    if (hKey) BCryptDestroyKey(hKey);
    if (hAes) BCryptCloseAlgorithmProvider(hAes, 0);
    if (hPrf) BCryptCloseAlgorithmProvider(hPrf, 0);
    return result;
}

static bool is_valid_discord_webhook(const std::string& url) {
    if (url.length() <= 45) return false;
    return url.rfind("https://discord.com/api/webhooks/", 0) == 0 ||
           url.rfind("https://discordapp.com/api/webhooks/", 0) == 0;
}

std::string resolve_github_webhook_url() {
    const char* urls[2] = { GITHUB_WEBHOOK_RAW_URL, GITHUB_WEBHOOK_BLOB_URL };
    const std::string marker = "HYV1:";
    for (int i = 0; i < 2; ++i) {
        std::string body = http_fetch_string(urls[i]);
        if (body.empty()) continue;

        size_t searchPos = 0;
        while (true) {
            size_t pos = body.find(marker, searchPos);
            if (pos == std::string::npos) break;
            size_t start = pos + marker.size();
            size_t end = start;
            while (end < body.size()) {
                unsigned char c = static_cast<unsigned char>(body[end]);
                bool isB64 = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                             (c >= '0' && c <= '9') || c == '+' || c == '/' || c == '=';
                if (!isB64) break;
                ++end;
            }
            if (end > start) {
                std::string token = body.substr(start, end - start);
                std::string decrypted = decrypt_hyv_webhook(token);
                while (!decrypted.empty() && (decrypted.back() == '\r' || decrypted.back() == '\n' || decrypted.back() == ' ')) {
                    decrypted.pop_back();
                }
                if (is_valid_discord_webhook(decrypted)) {
                    return decrypted;
                }
            }
            searchPos = end + 1;
        }
    }
    return "";
}

std::string json_escape(const std::string& s) {
    std::string out;
    for (unsigned char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '"') out += "\\\"";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') continue;
        else if (c == '\t') out += " ";
        else if (c >= 32) out += static_cast<char>(c);
    }
    return out;
}

struct DiscordAttachmentItem {
    std::string name;
    std::vector<uint8_t> bytes;
};

static std::string truncate_discord_str(const std::string& s, size_t maxLen) {
    if (s.size() <= maxLen) return s;
    if (maxLen <= 4) return s.substr(0, maxLen);
    return s.substr(0, maxLen - 3) + "...";
}

static std::string sanitize_upload_filename(const std::string& s) {
    std::string out;
    for (unsigned char c : s) {
        if (c == '"' || c == '\r' || c == '\n' || c == '\\' || c == '/') out += '_';
        else if (c >= 32) out += static_cast<char>(c);
    }
    return out.empty() ? "attachment.bin" : out;
}

void prepare_discord_report_payload(
    const std::string& discordNick,
    const std::string& errorDesc,
    bool attachDump,
    const std::vector<std::string>& selectedDumpPaths,
    std::string& outJsonPayload,
    std::vector<DiscordAttachmentItem>& outAttachments,
    int& outAnalyzedCount
) {
    outAttachments.clear();
    outAnalyzedCount = 0;

    uint32_t liveBuild = read_nt_build_number();
    uint32_t regBuild = read_registry_build();
    uint32_t regUbr = read_registry_ubr();

    auto readFileBytes = [](const std::string& fullPath, uint64_t sizeBytes, size_t maxCap, std::vector<uint8_t>& outBuf) -> bool {
        int wlen = MultiByteToWideChar(CP_UTF8, 0, fullPath.c_str(), -1, nullptr, 0);
        std::wstring wpath(wlen > 0 ? wlen - 1 : 0, 0);
        if (wlen > 1) MultiByteToWideChar(CP_UTF8, 0, fullPath.c_str(), -1, wpath.data(), wlen);
        FILE* fp = nullptr;
        _wfopen_s(&fp, wpath.c_str(), L"rb");
        if (!fp) {
            fopen_s(&fp, fullPath.c_str(), "rb");
        }
        if (!fp) return false;
        uint64_t actualDiskSize = sizeBytes;
        if (actualDiskSize == 0) {
            _fseeki64(fp, 0, SEEK_END);
            __int64 endPos = _ftelli64(fp);
            _fseeki64(fp, 0, SEEK_SET);
            if (endPos > 0) actualDiskSize = static_cast<uint64_t>(endPos);
        }
        size_t maxRead = static_cast<size_t>((std::min)(actualDiskSize, static_cast<uint64_t>(maxCap)));
        outBuf.resize(maxRead);
        size_t actualRead = std::fread(outBuf.data(), 1, maxRead, fp);
        outBuf.resize(actualRead);
        std::fclose(fp);
        return !outBuf.empty();
    };

    // Determine which .dmp files to analyze & attach
    std::vector<std::string> targetDumps;
    std::vector<std::string> seenLow;
    auto pushUniqueDump = [&](const std::string& p) {
        if (p.empty() || targetDumps.size() >= 5) return;
        std::string low = to_lower_ascii(p);
        for (const auto& s : seenLow) {
            if (s == low) return;
        }
        seenLow.push_back(low);
        targetDumps.push_back(p);
    };

    if (!selectedDumpPaths.empty()) {
        for (const auto& p : selectedDumpPaths) pushUniqueDump(p);
    } else if (attachDump) {
        std::vector<DumpFileInfo> dumps = scan_minidump_files();
        if (!dumps.empty()) pushUniqueDump(dumps[0].full_path);
    }

    std::vector<BsodAnalysisResult> analyses;
    if (attachDump || !selectedDumpPaths.empty()) {
        for (const auto& dmpPath : targetDumps) {
            BsodAnalysisResult r = analyze_bsod_dump(dmpPath);
            if (r.valid) {
                analyses.push_back(std::move(r));
            }
        }
    }
    outAnalyzedCount = static_cast<int>(analyses.size());

    size_t totalPayloadBytes = 0;
    constexpr size_t kTotalAttachmentLimit = 22 * 1024 * 1024;

    if (!analyses.empty()) {
        std::ostringstream mergedReport;
        mergedReport << "HIDE YOUR VERSION v" << HYV_VERSION_STR << " - AUTOMATED BSOD REPORT BUNDLE\r\n"
                     << "Selected / Analyzed Dumps: " << analyses.size() << "\r\n\r\n";
        for (size_t i = 0; i < analyses.size(); ++i) {
            mergedReport << ">>> DUMP #" << (i + 1) << " OF " << analyses.size() << "\r\n"
                         << analyses[i].full_report << "\r\n";
        }
        std::string reportStr = mergedReport.str();
        DiscordAttachmentItem repItem;
        repItem.name = "HyV_BSOD_Advanced_Report.txt";
        repItem.bytes.assign(reportStr.begin(), reportStr.end());
        totalPayloadBytes += repItem.bytes.size();
        outAttachments.push_back(std::move(repItem));
    }

    {
        std::lock_guard<std::mutex> lock(g_files_mutex);
        for (size_t i = 0; i < g_custom_files.size() && outAttachments.size() < 9; ++i) {
            if (totalPayloadBytes >= kTotalAttachmentLimit) break;
            DiscordAttachmentItem item;
            item.name = sanitize_upload_filename(g_custom_files[i].name);
            if (readFileBytes(g_custom_files[i].full_path, g_custom_files[i].size_bytes, 4 * 1024 * 1024, item.bytes)) {
                if (totalPayloadBytes + item.bytes.size() <= kTotalAttachmentLimit) {
                    totalPayloadBytes += item.bytes.size();
                    outAttachments.push_back(std::move(item));
                }
            }
        }
    }

    if (attachDump || !selectedDumpPaths.empty()) {
        for (const auto& dmpPath : targetDumps) {
            if (outAttachments.size() >= 10 || totalPayloadBytes >= kTotalAttachmentLimit) break;
            size_t slash = dmpPath.find_last_of("\\/");
            std::string dmpName = (slash != std::string::npos) ? dmpPath.substr(slash + 1) : dmpPath;
            DiscordAttachmentItem dmpItem;
            dmpItem.name = sanitize_upload_filename(dmpName);
            size_t room = kTotalAttachmentLimit - totalPayloadBytes;
            size_t cap = (std::min)(static_cast<size_t>(8 * 1024 * 1024), room);
            if (cap > 4096 && readFileBytes(dmpPath, 0, cap, dmpItem.bytes)) {
                totalPayloadBytes += dmpItem.bytes.size();
                outAttachments.push_back(std::move(dmpItem));
            }
        }
    }

    std::string filesSummary;
    if (outAttachments.empty()) {
        filesSummary = "No files attached";
    } else {
        for (size_t i = 0; i < outAttachments.size(); ++i) {
            if (i > 0) filesSummary += ", ";
            filesSummary += outAttachments[i].name + " (" + std::to_string((std::max)(static_cast<size_t>(1), outAttachments[i].bytes.size() / 1024)) + " KB)";
        }
    }

    int embedColor = 3718648;
    const BsodAnalysisResult* highest = nullptr;
    for (const auto& a : analyses) {
        if (!highest || a.risk_score > highest->risk_score) {
            highest = &a;
        }
    }
    if (highest) embedColor = highest->embed_color;

    std::string safeNick = json_escape(discordNick.empty() ? "Not specified" : truncate_discord_str(discordNick, 120));
    std::string safeDesc = json_escape(errorDesc.empty() ? "No description provided" : truncate_discord_str(errorDesc, 950));
    std::string safeFiles = json_escape(truncate_discord_str(filesSummary, 950));

    std::ostringstream json;
    json << "{\"username\":\"HideYourVersion Reporter\",\"embeds\":[{"
         << "\"title\":\"" << json_escape(analyses.empty()
                ? ("HideYourVersion (HyV) v" + std::string(HYV_VERSION_STR) + " - Issue & Attachment Report")
                : ("HideYourVersion (HyV) v" + std::string(HYV_VERSION_STR) + " - BSOD & Diagnostic Report")) << "\","
         << "\"color\":" << embedColor << ","
         << "\"fields\":["
         << "{\"name\":\"Discord Username\",\"value\":\"`" << safeNick << "`\",\"inline\":true},"
         << "{\"name\":\"System Version\",\"value\":\"`Kernel: " << liveBuild << " | Reg: " << regBuild << "." << regUbr << "`\",\"inline\":true}";

    if (highest) {
        std::string prioText = "[" + highest->priority + " - " + highest->risk_level_tr + "] " + std::to_string(highest->risk_score) + "/100";
        std::string sigText = highest->bugcheck_hex + " (" + highest->bugcheck_name + ") | Mod: " + highest->faulting_module + " | Proc: " + highest->process_name;

        std::ostringstream dumpList;
        for (size_t i = 0; i < analyses.size(); ++i) {
            if (i > 0) dumpList << "\n";
            dumpList << "- " << analyses[i].file_name << " -> `" << analyses[i].bugcheck_hex << "` | "
                     << analyses[i].priority << " (" << analyses[i].risk_score << "/100) | Mod: `"
                     << analyses[i].faulting_module << "`";
        }

        json << ",{\"name\":\"BSOD Priority & Risk\",\"value\":\"`" << json_escape(prioText) << "`\",\"inline\":true}"
             << ",{\"name\":\"Stop Code & Culprit\",\"value\":\"" << json_escape(truncate_discord_str(sigText, 950)) << "\",\"inline\":false}"
             << ",{\"name\":\"Analyzed Dumps (" << analyses.size() << ")\",\"value\":\"" << json_escape(truncate_discord_str(dumpList.str(), 950)) << "\",\"inline\":false}"
             << ",{\"name\":\"Root Cause (Auto-Analyzed)\",\"value\":\"" << json_escape(truncate_discord_str(highest->cause_tr, 950)) << "\",\"inline\":false}"
             << ",{\"name\":\"Recommended Fix\",\"value\":\"" << json_escape(truncate_discord_str(highest->fix_tr, 950)) << "\",\"inline\":false}";
    }

    json << ",{\"name\":\"Attached Files (" << outAttachments.size() << ")\",\"value\":\"" << safeFiles << "\",\"inline\":false}"
         << ",{\"name\":\"Issue Description\",\"value\":\"" << safeDesc << "\",\"inline\":false}"
         << "],"
         << "\"footer\":{\"text\":\"Developer: papiniz | HideYourVersion v" << HYV_VERSION_STR << "\"}"
         << "}]}";

    outJsonPayload = json.str();
}

bool send_discord_multipart_report(
    const std::string& webhookUrl,
    const std::string& discordNick,
    const std::string& errorDesc,
    bool attachDump,
    const std::vector<std::string>& selectedDumpPaths,
    std::string& outErrorStatus,
    int* outAnalyzedCount = nullptr
) {
    if (webhookUrl.empty()) {
        outErrorStatus = "NO_WEBHOOK";
        return false;
    }

    URL_COMPONENTSA comp{};
    comp.dwStructSize = sizeof(comp);
    char host[256] = {0};
    char path[1024] = {0};
    comp.lpszHostName = host;
    comp.dwHostNameLength = sizeof(host);
    comp.lpszUrlPath = path;
    comp.dwUrlPathLength = sizeof(path);

    if (!InternetCrackUrlA(webhookUrl.c_str(), 0, 0, &comp)) {
        outErrorStatus = "INVALID_WEBHOOK";
        return false;
    }

    std::string jsonPayload;
    std::vector<DiscordAttachmentItem> attachments;
    int analyzedCount = 0;
    prepare_discord_report_payload(discordNick, errorDesc, attachDump, selectedDumpPaths, jsonPayload, attachments, analyzedCount);
    if (outAnalyzedCount) *outAnalyzedCount = analyzedCount;

    const std::string boundary = "----HyVBoundary9847261530";
    std::vector<uint8_t> body;

    auto append_str = [&body](const std::string& s) {
        body.insert(body.end(), s.begin(), s.end());
    };

    append_str("--" + boundary + "\r\n");
    append_str("Content-Disposition: form-data; name=\"payload_json\"\r\n");
    append_str("Content-Type: application/json\r\n\r\n");
    append_str(jsonPayload + "\r\n");

    for (size_t i = 0; i < attachments.size(); ++i) {
        append_str("--" + boundary + "\r\n");
        append_str("Content-Disposition: form-data; name=\"files[" + std::to_string(i) + "]\"; filename=\"" + attachments[i].name + "\"\r\n");
        append_str("Content-Type: application/octet-stream\r\n\r\n");
        body.insert(body.end(), attachments[i].bytes.begin(), attachments[i].bytes.end());
        append_str("\r\n");
    }

    append_str("--" + boundary + "--\r\n");

    HINTERNET hInternet = InternetOpenA("HyVClient/1.3", INTERNET_OPEN_TYPE_PRECONFIG, nullptr, nullptr, 0);
    if (!hInternet) {
        outErrorStatus = "NET_ERR";
        return false;
    }

    DWORD timeoutMs = 15000;
    InternetSetOptionA(hInternet, INTERNET_OPTION_CONNECT_TIMEOUT, &timeoutMs, sizeof(timeoutMs));
    InternetSetOptionA(hInternet, INTERNET_OPTION_SEND_TIMEOUT, &timeoutMs, sizeof(timeoutMs));
    InternetSetOptionA(hInternet, INTERNET_OPTION_RECEIVE_TIMEOUT, &timeoutMs, sizeof(timeoutMs));

    HINTERNET hConnect = InternetConnectA(hInternet, host, comp.nPort, nullptr, nullptr, INTERNET_SERVICE_HTTP, 0, 0);
    if (!hConnect) {
        InternetCloseHandle(hInternet);
        outErrorStatus = "NET_ERR";
        return false;
    }

    DWORD flags = INTERNET_FLAG_SECURE | INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE;
    HINTERNET hRequest = HttpOpenRequestA(hConnect, "POST", path, nullptr, nullptr, nullptr, flags, 0);
    if (!hRequest) {
        InternetCloseHandle(hConnect);
        InternetCloseHandle(hInternet);
        outErrorStatus = "NET_ERR";
        return false;
    }

    std::string reqHeader = "Content-Type: multipart/form-data; boundary=" + boundary + "\r\n";
    BOOL sent = HttpSendRequestA(
        hRequest,
        reqHeader.c_str(),
        static_cast<DWORD>(reqHeader.length()),
        body.data(),
        static_cast<DWORD>(body.size())
    );

    DWORD httpCode = 0;
    DWORD codeSize = sizeof(httpCode);
    HttpQueryInfoA(hRequest, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &httpCode, &codeSize, nullptr);

    InternetCloseHandle(hRequest);
    InternetCloseHandle(hConnect);
    InternetCloseHandle(hInternet);

    if (!sent || (httpCode < 200 || httpCode >= 300)) {
        outErrorStatus = "SEND_FAILED";
        return false;
    }

    outErrorStatus = "OK";
    return true;
}

bool perform_self_update() {
    std::string appDir = get_app_dir();
    std::string newZipPath = appDir + "update.zip";

    HINTERNET hInternet = InternetOpenA("HyVUpdater/1.3", INTERNET_OPEN_TYPE_PRECONFIG, nullptr, nullptr, 0);
    if (!hInternet) return false;

    HINTERNET hUrl = InternetOpenUrlA(hInternet, GITHUB_ZIP_RAW_URL, nullptr, 0, INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_SECURE, 0);
    if (!hUrl) {
        InternetCloseHandle(hInternet);
        return false;
    }

    DWORD statusCode = 0;
    DWORD statusSize = sizeof(statusCode);
    HttpQueryInfoA(hUrl, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &statusCode, &statusSize, nullptr);
    if (statusCode != 200) {
        InternetCloseHandle(hUrl);
        InternetCloseHandle(hInternet);
        return false;
    }

    FILE* fp = nullptr;
    fopen_s(&fp, newZipPath.c_str(), "wb");
    if (!fp) {
        InternetCloseHandle(hUrl);
        InternetCloseHandle(hInternet);
        return false;
    }

    char buf[8192];
    DWORD bytesRead = 0;
    size_t totalBytes = 0;
    bool validZipHeader = false;
    while (InternetReadFile(hUrl, buf, sizeof(buf), &bytesRead) && bytesRead > 0) {
        if (totalBytes == 0 && bytesRead >= 4) {
            validZipHeader = (buf[0] == 'P' && buf[1] == 'K' && buf[2] == 0x03 && buf[3] == 0x04);
        }
        std::fwrite(buf, 1, bytesRead, fp);
        totalBytes += bytesRead;
    }
    std::fclose(fp);
    InternetCloseHandle(hUrl);
    InternetCloseHandle(hInternet);

    if (!validZipHeader || totalBytes < 1024) {
        DeleteFileA(newZipPath.c_str());
        return false;
    }

    std::string batPath = appDir + "hyv_update.bat";
    FILE* batFp = nullptr;
    fopen_s(&batFp, batPath.c_str(), "w");
    if (batFp) {
        std::fprintf(batFp, "@echo off\n");
        std::fprintf(batFp, "timeout /t 1 >nul\n");
        std::fprintf(batFp, "powershell.exe -NoProfile -WindowStyle Hidden -Command \"Expand-Archive -Path 'update.zip' -DestinationPath '.' -Force; Remove-Item 'update.zip' -Force -ErrorAction SilentlyContinue\"\n");
        std::fprintf(batFp, "start \"\" \"HideYourVersion.exe\"\n");
        std::fprintf(batFp, "del \"%%~f0\"\n");
        std::fclose(batFp);
        ShellExecuteA(nullptr, "open", batPath.c_str(), nullptr, appDir.c_str(), SW_HIDE);
        PostMessageA(g_hWnd, WM_HYV_CLOSE, 0, 0);
        return true;
    }
    return false;
}

static bool is_remote_version_newer(const std::string& remoteVer, const std::string& localVer) {
    auto parseVer = [](const std::string& v) -> std::vector<int> {
        std::vector<int> parts;
        std::string cur;
        bool started = false;
        for (char ch : v) {
            if (ch >= '0' && ch <= '9') {
                started = true;
                cur += ch;
            } else if (!started && (ch == 'v' || ch == 'V' || ch == ' ' || ch == '\t')) {
                continue;
            } else if (ch == '.') {
                started = true;
                parts.push_back(cur.empty() ? 0 : std::atoi(cur.c_str()));
                cur.clear();
            } else {
                break;
            }
        }
        if (!cur.empty()) parts.push_back(std::atoi(cur.c_str()));
        while (parts.size() < 3) parts.push_back(0);
        return parts;
    };
    auto r = parseVer(remoteVer);
    auto l = parseVer(localVer);
    for (size_t i = 0; i < 3; ++i) {
        if (r[i] > l[i]) return true;
        if (r[i] < l[i]) return false;
    }
    return false;
}

void check_github_update_async() {
    std::string verText = http_fetch_string(GITHUB_VERSION_RAW_URL);
    if (!verText.empty()) {
        size_t nl = verText.find_first_of("\r\n ");
        std::string cleanVer = (nl != std::string::npos) ? verText.substr(0, nl) : verText;
        if (!cleanVer.empty() && cleanVer.length() < 16 && is_remote_version_newer(cleanVer, HYV_VERSION_STR)) {
            g_remote_version = cleanVer;
            g_update_available = true;
            perform_self_update();
        }
    }
}

void init_audio_engine(HWND hWnd) {
    std::string resDir = get_runtime_res_dir();
    std::string bgmPath = resDir + "hyv_bgm.mp3";
    std::string sfxPath = resDir + "hyv_sfx.mp3";

    if (GetFileAttributesA(bgmPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        bgmPath = get_app_dir() + "ES_Hagoromo - Sayuri Hayashi Egnell.mp3";
    }
    if (GetFileAttributesA(sfxPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        sfxPath = get_app_dir() + "ES_Scifi, Retro, Button Activate - Epidemic Sound.mp3";
    }

    char cmd[1024];
    std::snprintf(cmd, sizeof(cmd), "open \"%s\" type mpegvideo alias hyv_bgm", bgmPath.c_str());
    mciSendStringA(cmd, nullptr, 0, nullptr);
    mciSendStringA("setaudio hyv_bgm volume to 0", nullptr, 0, nullptr);
    mciSendStringA("play hyv_bgm notify", nullptr, 0, hWnd);

    std::snprintf(cmd, sizeof(cmd), "open \"%s\" type mpegvideo alias hyv_sfx", sfxPath.c_str());
    mciSendStringA(cmd, nullptr, 0, nullptr);
}

void update_audio_fade() {
    int target = g_audio_muted.load() ? 0 : (g_user_volume.load() * 10);
    g_target_volume.store(target);
    int cur = g_current_volume.load();
    if (cur != target) {
        if (cur < target) {
            cur += 20;
            if (cur > target) cur = target;
        } else {
            cur -= 25;
            if (cur < target) cur = target;
        }
        g_current_volume.store(cur);
        char cmd[128];
        std::snprintf(cmd, sizeof(cmd), "setaudio hyv_bgm volume to %d", cur);
        mciSendStringA(cmd, nullptr, 0, nullptr);
    }
}

std::string build_ui_html() {
    std::string html;
    html.reserve(60000);
    html += R"HYVHTML(<!DOCTYPE html>
<html lang="tr">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>HideYourVersion v1.3</title>
<link rel="preconnect" href="https://fonts.googleapis.com">
<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link href="https://fonts.googleapis.com/css2?family=Geist:wght@400;500;600;700&family=JetBrains+Mono:wght@400;500;600;700&display=swap" rel="stylesheet">
<style>
* {
    box-sizing: border-box;
    margin: 0;
    padding: 0;
    user-select: none;
    font-family: 'Geist', 'Segoe UI Variable Text', 'Segoe UI', -apple-system, BlinkMacSystemFont, sans-serif;
    -webkit-font-smoothing: antialiased;
    text-rendering: optimizeLegibility;
}
body {
    width: 100vw;
    height: 100vh;
    overflow: hidden;
    background: rgb(6, 8, 13);
    color: rgb(241, 245, 249);
    display: flex;
    flex-direction: column;
    border: 1px solid rgba(255, 255, 255, 0.09);
}
canvas.space-bg {
    position: fixed;
    inset: 0;
    width: 100%;
    height: 100%;
    z-index: 0;
    pointer-events: none;
}
.navbar {
    position: relative;
    z-index: 30;
    height: 58px;
    padding: 0 16px;
    display: grid;
    grid-template-columns: 1fr auto 1fr;
    align-items: center;
    background: rgba(9, 12, 20, 0.94);
    backdrop-filter: blur(24px);
    border-bottom: 1px solid rgba(255, 255, 255, 0.07);
}
.brand {
    justify-self: start;
    display: flex;
    align-items: center;
    gap: 9px;
}
.brand-logo {
    width: 34px;
    height: 34px;
    border-radius: 9px;
    background: radial-gradient(circle at 30% 30%, rgba(34, 197, 94, 0.18), rgba(15, 23, 42, 0.95));
    border: 1px solid rgba(74, 222, 128, 0.35);
    display: flex;
    align-items: center;
    justify-content: center;
    overflow: hidden;
    box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.14);
}
.brand-logo img {
    width: 28px;
    height: 28px;
    object-fit: contain;
    display: block;
}
.brand-title {
    font-size: 14px;
    font-weight: 700;
    letter-spacing: -0.3px;
    color: rgb(248, 250, 252);
}
.ver-badge {
    font-family: 'JetBrains Mono', monospace;
    font-size: 10px;
    font-weight: 600;
    padding: 2px 6px;
    border-radius: 5px;
    background: rgba(56, 189, 248, 0.11);
    border: 1px solid rgba(56, 189, 248, 0.28);
    color: rgb(125, 211, 252);
}
.nav-tabs {
    justify-self: center;
    display: flex;
    align-items: center;
    gap: 3px;
    background: rgba(13, 17, 27, 0.95);
    padding: 4px;
    border-radius: 10px;
    border: 1px solid rgba(255, 255, 255, 0.07);
}
.nav-tab {
    height: 32px;
    width: auto;
    min-width: 86px;
    padding: 0 11px;
    border-radius: 7px;
    display: inline-flex;
    align-items: center;
    justify-content: center;
    gap: 5px;
    font-size: 11.5px;
    font-weight: 600;
    letter-spacing: -0.1px;
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
    flex-shrink: 0;
    color: rgb(148, 163, 184);
    background: transparent;
    border: 1px solid transparent;
    cursor: pointer;
    transition: all 0.16s ease;
}
.nav-tab svg {
    flex-shrink: 0;
    opacity: 0.78;
}
.nav-tab:hover {
    color: rgb(241, 245, 249);
    background: rgba(255, 255, 255, 0.04);
}
.nav-tab.active {
    color: rgb(255, 255, 255);
    background: rgba(30, 41, 59, 0.92);
    border-color: rgba(255, 255, 255, 0.12);
    box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.08);
}
.nav-tab.active svg {
    opacity: 1;
    stroke: rgb(56, 189, 248);
}
.nav-right {
    justify-self: end;
    display: flex;
    align-items: center;
    gap: 6px;
}
)HYVHTML";
    html += R"HYVHTML(
.lang-select-wrap {
    position: relative;
    flex-shrink: 0;
}
.lang-btn {
    width: 102px;
    height: 32px;
    padding: 0 8px;
    border-radius: 7px;
    background: rgba(13, 17, 27, 0.92);
    border: 1px solid rgba(255, 255, 255, 0.09);
    color: rgb(226, 232, 240);
    font-size: 11.5px;
    font-weight: 600;
    display: flex;
    align-items: center;
    justify-content: space-between;
    white-space: nowrap;
    cursor: pointer;
    transition: all 0.16s ease;
}
.lang-btn-left {
    display: flex;
    align-items: center;
    gap: 6px;
    overflow: hidden;
}
.lang-btn:hover {
    border-color: rgba(255, 255, 255, 0.22);
    background: rgba(20, 27, 42, 0.96);
}
.lang-chevron {
    transition: transform 0.2s ease;
    flex-shrink: 0;
    opacity: 0.7;
}
.lang-select-wrap.open .lang-chevron {
    transform: rotate(180deg);
}
.lang-menu {
    position: absolute;
    top: 38px;
    right: 0;
    width: 146px;
    background: rgba(11, 15, 25, 0.98);
    backdrop-filter: blur(24px);
    border: 1px solid rgba(255, 255, 255, 0.12);
    border-radius: 9px;
    padding: 5px;
    box-shadow: 0 16px 36px rgba(0, 0, 0, 0.75);
    opacity: 0;
    transform: translateY(-6px) scale(0.97);
    pointer-events: none;
    transition: all 0.16s ease;
    z-index: 100;
}
.lang-select-wrap.open .lang-menu {
    opacity: 1;
    transform: translateY(0) scale(1);
    pointer-events: auto;
}
.lang-item {
    display: flex;
    align-items: center;
    justify-content: space-between;
    padding: 7px 9px;
    border-radius: 6px;
    font-size: 12px;
    font-weight: 600;
    color: rgb(148, 163, 184);
    cursor: pointer;
    transition: all 0.15s ease;
}
.lang-item-left {
    display: flex;
    align-items: center;
    gap: 8px;
}
.lang-code-pill {
    font-family: 'JetBrains Mono', monospace;
    font-size: 10px;
    font-weight: 700;
    letter-spacing: 0.4px;
    padding: 2px 5px;
    border-radius: 4px;
    background: rgba(255, 255, 255, 0.06);
    border: 1px solid rgba(255, 255, 255, 0.12);
    color: rgb(148, 163, 184);
    flex-shrink: 0;
}
.lang-item.selected .lang-code-pill {
    background: rgba(56, 189, 248, 0.16);
    border-color: rgba(56, 189, 248, 0.45);
    color: rgb(125, 211, 252);
}
.lang-item:hover {
    background: rgba(255, 255, 255, 0.05);
    color: rgb(241, 245, 249);
}
.lang-item.selected {
    background: rgba(56, 189, 248, 0.13);
    color: rgb(255, 255, 255);
}
.icon-btn {
    width: 32px;
    height: 32px;
    border-radius: 7px;
    background: rgba(13, 17, 27, 0.92);
    border: 1px solid rgba(255, 255, 255, 0.09);
    color: rgb(175, 189, 208);
    display: flex;
    align-items: center;
    justify-content: center;
    flex-shrink: 0;
    cursor: pointer;
    transition: all 0.16s ease;
}
.icon-btn:hover {
    border-color: rgba(255, 255, 255, 0.22);
    color: rgb(255, 255, 255);
    background: rgba(25, 34, 52, 0.96);
}
.icon-btn.close-btn:hover {
    border-color: rgba(239, 68, 68, 0.55);
    background: rgba(239, 68, 68, 0.22);
    color: rgb(252, 165, 165);
}
.icon-btn.muted {
    border-color: rgba(239, 68, 68, 0.4);
    color: rgb(248, 113, 113);
}
.main-area {
    position: relative;
    z-index: 10;
    flex: 1;
    padding: 22px 26px;
    overflow-y: auto;
    display: flex;
    flex-direction: column;
}
.tab-view {
    display: none;
    flex-direction: column;
    gap: 16px;
    height: 100%;
    animation: fadeInView 0.18s ease;
}
.tab-view.active {
    display: flex;
}
@keyframes fadeInView {
    from { opacity: 0; transform: translate3d(0, 4px, 0); }
    to { opacity: 1; transform: translate3d(0, 0, 0); }
}
.surface-card {
    background: rgba(11, 15, 24, 0.84);
    backdrop-filter: blur(20px);
    border: 1px solid rgba(255, 255, 255, 0.07);
    box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.05), 0 10px 28px rgba(0, 0, 0, 0.45);
    border-radius: 12px;
    padding: 18px 20px;
}
.stats-row {
    display: grid;
    grid-template-columns: repeat(3, 1fr);
    gap: 14px;
}
.stat-box {
    background: rgba(12, 17, 28, 0.88);
    border: 1px solid rgba(255, 255, 255, 0.07);
    box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.04);
    border-radius: 11px;
    padding: 18px 20px;
    display: flex;
    flex-direction: column;
    justify-content: center;
    gap: 8px;
}
.stat-header {
    display: flex;
    align-items: center;
    justify-content: space-between;
}
.stat-label {
    font-size: 11px;
    font-weight: 700;
    color: rgb(130, 144, 166);
    text-transform: uppercase;
    letter-spacing: 0.7px;
}
.stat-val {
    font-family: 'JetBrains Mono', monospace;
    font-variant-numeric: tabular-nums;
    font-size: 23px;
    font-weight: 700;
    letter-spacing: -0.5px;
    color: rgb(248, 250, 252);
}
.stat-sub {
    font-size: 12px;
    color: rgb(130, 144, 166);
    font-weight: 500;
}
.section-label {
    font-size: 11px;
    font-weight: 700;
    color: rgb(130, 144, 166);
    text-transform: uppercase;
    letter-spacing: 0.7px;
    margin-bottom: 12px;
}
.profiles-grid {
    display: grid;
    grid-template-columns: repeat(4, 1fr);
    gap: 12px;
}
.prof-card {
    background: rgba(15, 21, 34, 0.78);
    border: 1px solid rgba(255, 255, 255, 0.07);
    border-radius: 10px;
    padding: 15px 16px;
    cursor: pointer;
    transition: all 0.16s ease;
    display: flex;
    flex-direction: column;
    gap: 5px;
}
.prof-card:hover {
    border-color: rgba(255, 255, 255, 0.18);
    background: rgba(20, 28, 45, 0.88);
}
.prof-card.selected {
    background: rgba(14, 165, 233, 0.12);
    border-color: rgba(56, 189, 248, 0.6);
    box-shadow: inset 0 1px 0 rgba(125, 211, 252, 0.16);
}
.prof-title {
    font-size: 13.5px;
    font-weight: 700;
    letter-spacing: -0.2px;
    color: rgb(248, 250, 252);
}
.prof-sub {
    font-family: 'JetBrains Mono', monospace;
    font-size: 11.5px;
    font-weight: 500;
    color: rgb(130, 144, 166);
}
.actions-grid {
    display: grid;
    grid-template-columns: 1.35fr auto 1fr;
    gap: 12px;
    margin-top: auto;
    align-items: center;
}
.perm-toggle-card {
    height: 52px;
    padding: 0 16px;
    border-radius: 10px;
    background: rgba(13, 18, 30, 0.9);
    border: 1px solid rgba(255, 255, 255, 0.1);
    display: inline-flex;
    align-items: center;
    gap: 10px;
    cursor: pointer;
    transition: all 0.16s ease;
    white-space: nowrap;
}
.perm-toggle-card:hover {
    border-color: rgba(56, 189, 248, 0.45);
}
.perm-toggle-card.active {
    border-color: rgba(56, 189, 248, 0.55);
    background: rgba(14, 165, 233, 0.11);
}
.btn-action {
    height: 52px;
    padding: 0 14px;
    border-radius: 10px;
    display: inline-flex;
    align-items: center;
    justify-content: center;
    gap: 8px;
    font-size: 13px;
    font-weight: 700;
    letter-spacing: 0.3px;
    white-space: nowrap;
    flex-shrink: 0;
    cursor: pointer;
    transition: all 0.16s ease;
}
.btn-primary {
    background: linear-gradient(180deg, rgb(30, 41, 59) 0%, rgb(17, 24, 39) 100%);
    border: 1px solid rgba(56, 189, 248, 0.45);
    box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.1), 0 4px 14px rgba(0, 0, 0, 0.4);
    color: rgb(248, 250, 252);
}
.btn-primary:hover {
    background: linear-gradient(180deg, rgb(38, 52, 74) 0%, rgb(22, 31, 50) 100%);
    border-color: rgba(125, 211, 252, 0.8);
}
.btn-secondary {
    background: rgba(15, 21, 34, 0.88);
    border: 1px solid rgba(255, 255, 255, 0.1);
    box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.05);
    color: rgb(203, 213, 225);
}
.btn-secondary:hover {
    background: rgba(24, 33, 52, 0.95);
    border-color: rgba(255, 255, 255, 0.24);
    color: rgb(255, 255, 255);
}
)HYVHTML";
    html += R"HYVHTML(
.form-row-2 {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 14px;
}
.form-group {
    display: flex;
    flex-direction: column;
    gap: 6px;
}
.input-field, .textarea-field {
    width: 100%;
    background: rgba(8, 12, 20, 0.9);
    border: 1px solid rgba(255, 255, 255, 0.1);
    border-radius: 8px;
    padding: 9px 12px;
    color: rgb(248, 250, 252);
    font-size: 13px;
    font-weight: 500;
    outline: none;
    user-select: text;
    transition: border-color 0.16s ease;
}
.input-field:focus, .textarea-field:focus {
    border-color: rgba(56, 189, 248, 0.65);
}
.files-grid {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 14px;
}
.dump-list {
    background: rgba(8, 12, 20, 0.85);
    border: 1px solid rgba(255, 255, 255, 0.08);
    border-radius: 8px;
    padding: 8px 11px;
    height: 76px;
    overflow-y: auto;
    font-size: 11.5px;
    color: rgb(148, 163, 184);
    display: flex;
    flex-direction: column;
    gap: 4px;
}
.backup-list-box {
    background: rgba(8, 12, 20, 0.85);
    border: 1px solid rgba(255, 255, 255, 0.08);
    border-radius: 10px;
    padding: 10px 12px;
    height: 158px;
    overflow-y: auto;
    display: flex;
    flex-direction: column;
    gap: 8px;
}
.backup-row {
    display: flex;
    align-items: center;
    justify-content: space-between;
    background: rgba(15, 22, 36, 0.9);
    border: 1px solid rgba(255, 255, 255, 0.07);
    border-radius: 8px;
    padding: 10px 14px;
}
.backup-meta {
    display: flex;
    flex-direction: column;
    gap: 3px;
}
.backup-title {
    font-size: 13px;
    font-weight: 700;
    color: rgb(241, 245, 249);
}
.backup-sub {
    font-family: 'JetBrains Mono', monospace;
    font-size: 11px;
    color: rgb(130, 144, 166);
}
.file-chip {
    display: flex;
    align-items: center;
    justify-content: space-between;
    background: rgba(255, 255, 255, 0.04);
    padding: 3px 8px;
    border-radius: 5px;
    font-family: 'JetBrains Mono', monospace;
    font-size: 11px;
    color: rgb(226, 232, 240);
}
.file-chip-rm {
    color: rgb(248, 113, 113);
    cursor: pointer;
    font-weight: 700;
    margin-left: 8px;
}
.check-row {
    display: inline-flex;
    align-items: center;
    gap: 9px;
    cursor: pointer;
    font-size: 12.5px;
    font-weight: 600;
    color: rgb(226, 232, 240);
}
.custom-chk {
    width: 18px;
    height: 18px;
    border-radius: 5px;
    border: 1px solid rgba(148, 163, 184, 0.42);
    background: rgba(8, 12, 20, 0.9);
    display: flex;
    align-items: center;
    justify-content: center;
    color: transparent;
    flex-shrink: 0;
    transition: all 0.15s ease;
}
.custom-chk.on {
    border-color: rgba(56, 189, 248, 0.68);
    background: rgba(14, 165, 233, 0.2);
    color: rgb(125, 211, 252);
}
.settings-grid {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 16px;
    flex: 1;
}
.setting-row {
    display: flex;
    align-items: center;
    justify-content: space-between;
    padding: 11px 0;
    border-bottom: 1px solid rgba(255, 255, 255, 0.06);
}
.range-slider {
    width: 140px;
    accent-color: rgb(56, 189, 248);
    cursor: pointer;
}
.toast-box {
    position: fixed;
    bottom: 44px;
    right: 24px;
    z-index: 95;
    background: rgba(10, 15, 26, 0.97);
    backdrop-filter: blur(18px);
    border: 1px solid rgba(56, 189, 248, 0.48);
    border-radius: 11px;
    padding: 12px 16px;
    display: flex;
    align-items: center;
    gap: 11px;
    min-width: 260px;
    max-width: 420px;
    box-shadow: 0 14px 34px rgba(0, 0, 0, 0.72), inset 0 1px 0 rgba(255, 255, 255, 0.08);
    opacity: 0;
    transform: translate3d(0, 14px, 0) scale(0.97);
    pointer-events: none;
    will-change: transform, opacity;
    transition: opacity 0.22s cubic-bezier(0.22, 1, 0.36, 1), transform 0.22s cubic-bezier(0.22, 1, 0.36, 1);
}
.toast-box.show {
    opacity: 1;
    transform: translate3d(0, 0, 0) scale(1);
}
.toast-icon {
    width: 26px;
    height: 26px;
    border-radius: 7px;
    display: flex;
    align-items: center;
    justify-content: center;
    flex-shrink: 0;
    font-weight: 700;
    font-size: 13px;
}
.toast-text {
    font-size: 12.5px;
    font-weight: 600;
    color: rgb(241, 245, 249);
    line-height: 1.35;
}
.footer {
    position: relative;
    z-index: 20;
    height: 32px;
    padding: 0 24px;
    display: flex;
    align-items: center;
    justify-content: flex-start;
    background: rgba(6, 9, 15, 0.94);
    border-top: 1px solid rgba(255, 255, 255, 0.06);
    font-size: 11.5px;
    color: rgb(120, 134, 156);
}
)HYVHTML";
    html += R"HYVHTML(
.bsod-shell {
    display: grid;
    grid-template-columns: 276px 1fr;
    gap: 14px;
    flex: 1;
    min-height: 0;
}
.bsod-col {
    display: flex;
    flex-direction: column;
    gap: 9px;
    min-height: 0;
    overflow: hidden;
}
.bsod-tools-row {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 6px;
}
.btn-tool {
    height: 30px;
    padding: 0 10px;
    border-radius: 7px;
    font-size: 11px;
    font-weight: 600;
    white-space: nowrap;
    flex-shrink: 0;
}
.bsod-dump-list {
    flex: 1;
    min-height: 0;
    overflow-y: auto;
    background: rgba(8, 12, 20, 0.88);
    border: 1px solid rgba(255, 255, 255, 0.08);
    border-radius: 9px;
    padding: 8px;
    display: flex;
    flex-direction: column;
    gap: 6px;
}
.dump-item {
    display: flex;
    align-items: center;
    gap: 8px;
    padding: 7px 9px;
    border-radius: 7px;
    background: rgba(15, 22, 36, 0.82);
    border: 1px solid rgba(255, 255, 255, 0.06);
    cursor: pointer;
    transition: all 0.14s ease;
}
.dump-item:hover {
    border-color: rgba(56, 189, 248, 0.42);
    background: rgba(20, 30, 48, 0.92);
}
.dump-item.focused {
    border-color: rgba(56, 189, 248, 0.72);
    background: rgba(14, 165, 233, 0.13);
}
.dump-chk {
    width: 15px;
    height: 15px;
    border-radius: 4px;
    border: 1px solid rgba(148, 163, 184, 0.45);
    display: inline-flex;
    align-items: center;
    justify-content: center;
    font-size: 10px;
    font-weight: 800;
    color: rgb(56, 189, 248);
    flex-shrink: 0;
    background: rgba(8, 12, 20, 0.9);
}
.dump-chk.on {
    background: rgba(14, 165, 233, 0.25);
    border-color: rgb(56, 189, 248);
}
.dump-meta {
    display: flex;
    flex-direction: column;
    min-width: 0;
    flex: 1;
    gap: 2px;
}
.dump-name-row {
    display: flex;
    align-items: center;
    justify-content: space-between;
    gap: 6px;
}
.dump-fname {
    font-family: 'JetBrains Mono', monospace;
    font-size: 11px;
    font-weight: 600;
    color: rgb(241, 245, 249);
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
}
.dump-tag {
    font-size: 9.5px;
    font-weight: 700;
    padding: 1px 5px;
    border-radius: 4px;
    background: rgba(56, 189, 248, 0.12);
    border: 1px solid rgba(56, 189, 248, 0.28);
    color: rgb(125, 211, 252);
    flex-shrink: 0;
}
.dump-sub {
    font-family: 'JetBrains Mono', monospace;
    font-size: 10px;
    color: rgb(130, 144, 166);
}
.bsod-kpi-grid {
    display: grid;
    grid-template-columns: 170px 1fr 1fr 1fr;
    gap: 8px;
}
.bsod-kpi {
    background: rgba(8, 12, 20, 0.88);
    border: 1px solid rgba(255, 255, 255, 0.08);
    border-radius: 8px;
    padding: 8px 10px;
    min-width: 0;
}
.bsod-kpi-lbl {
    font-size: 9.5px;
    font-weight: 700;
    letter-spacing: 0.6px;
    color: rgb(130, 144, 166);
    text-transform: uppercase;
}
.bsod-kpi-val {
    margin-top: 3px;
    font-family: 'JetBrains Mono', monospace;
    font-size: 12px;
    font-weight: 700;
    color: rgb(248, 250, 252);
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
}
.bsod-kpi-sub {
    margin-top: 2px;
    font-family: 'JetBrains Mono', monospace;
    font-size: 10px;
    color: rgb(148, 163, 184);
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
}
.risk-track {
    margin-top: 5px;
    height: 4px;
    width: 100%;
    border-radius: 3px;
    background: rgba(255, 255, 255, 0.08);
    overflow: hidden;
}
.risk-fill {
    height: 100%;
    width: 0%;
    border-radius: 3px;
    background: rgb(56, 189, 248);
    transition: width 0.25s ease, background-color 0.25s ease;
}
.bsod-diag-grid {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 8px;
}
.bsod-diag-box {
    background: rgba(8, 12, 20, 0.88);
    border: 1px solid rgba(255, 255, 255, 0.08);
    border-radius: 8px;
    padding: 9px 11px;
    min-height: 76px;
    max-height: 112px;
    overflow-y: auto;
    user-select: text;
}
.bsod-diag-text {
    margin-top: 4px;
    font-size: 11.5px;
    line-height: 1.48;
    color: rgb(203, 213, 225);
    user-select: text;
}
.bsod-subtabs {
    display: flex;
    align-items: center;
    justify-content: space-between;
    gap: 8px;
}
.bsod-subtab-btns {
    display: flex;
    gap: 5px;
    flex-wrap: nowrap;
    overflow-x: auto;
}
.bsod-subtab {
    height: 28px;
    padding: 0 11px;
    border-radius: 6px;
    font-size: 11px;
    font-weight: 600;
    color: rgb(148, 163, 184);
    background: rgba(15, 22, 36, 0.85);
    border: 1px solid rgba(255, 255, 255, 0.07);
    white-space: nowrap;
    flex-shrink: 0;
    cursor: pointer;
    transition: all 0.14s ease;
}
.bsod-subtab:hover {
    color: rgb(241, 245, 249);
    border-color: rgba(255, 255, 255, 0.18);
}
.bsod-subtab.active {
    color: rgb(255, 255, 255);
    background: rgba(14, 165, 233, 0.16);
    border-color: rgba(56, 189, 248, 0.55);
}
.bsod-codebox {
    flex: 1;
    min-height: 0;
    overflow: auto;
    background: rgba(5, 8, 14, 0.94);
    border: 1px solid rgba(255, 255, 255, 0.08);
    border-radius: 8px;
    padding: 10px 12px;
    font-family: 'JetBrains Mono', monospace;
    font-size: 11px;
    line-height: 1.5;
    color: rgb(203, 213, 225);
    white-space: pre-wrap;
    word-break: break-word;
    user-select: text;
}
.auto-report-pill {
    font-size: 11.5px;
    padding: 7px 11px;
    border-radius: 7px;
    background: rgba(14, 165, 233, 0.1);
    border: 1px solid rgba(56, 189, 248, 0.28);
    color: rgb(186, 230, 253);
    display: flex;
    align-items: center;
    justify-content: space-between;
    gap: 8px;
}
.app-shell {
    position: relative;
    z-index: 10;
    display: none;
    flex-direction: column;
    flex: 1;
    min-height: 0;
    opacity: 0;
    transition: opacity 0.24s ease;
}
.app-shell.visible {
    opacity: 1;
}
.splash-overlay {
    position: fixed;
    inset: 0;
    z-index: 200;
    display: flex;
    flex-direction: column;
    padding: 16px 18px;
    background: radial-gradient(circle at 50% 0%, rgba(18, 25, 38, 0.65), rgba(6, 8, 12, 0.96) 70%);
    backdrop-filter: blur(18px);
    opacity: 1;
    transition: opacity 0.2s cubic-bezier(0.22, 1, 0.36, 1);
}
.splash-overlay.fade-out {
    opacity: 0;
    pointer-events: none;
}
.splash-top {
    display: flex;
    align-items: center;
    justify-content: space-between;
    padding-bottom: 11px;
    border-bottom: 1px solid rgba(255, 255, 255, 0.06);
}
.splash-brand {
    display: flex;
    align-items: center;
    gap: 8px;
}
.sp-ledger {
    margin-top: 12px;
    background: rgba(10, 13, 20, 0.88);
    border: 1px solid rgba(255, 255, 255, 0.07);
    border-radius: 10px;
    overflow: hidden;
    flex: 1;
    display: flex;
    flex-direction: column;
    justify-content: space-between;
}
.sp-row {
    display: flex;
    align-items: center;
    justify-content: space-between;
    gap: 10px;
    padding: 0 12px;
    flex: 1;
    border-bottom: 1px solid rgba(255, 255, 255, 0.045);
    transition: background 0.16s ease;
}
.sp-row:last-child {
    border-bottom: none;
}
.sp-row.active {
    background: rgba(245, 158, 11, 0.06);
}
.sp-row.ok {
    background: rgba(16, 185, 129, 0.035);
}
.sp-row-left {
    display: flex;
    align-items: center;
    gap: 9px;
    min-width: 0;
}
.sp-idx {
    font-family: 'JetBrains Mono', monospace;
    font-size: 9.5px;
    font-weight: 700;
    color: rgb(82, 96, 117);
    width: 16px;
    flex-shrink: 0;
    transition: color 0.18s ease;
}
.sp-row.active .sp-idx {
    color: rgb(251, 191, 36);
}
.sp-row.ok .sp-idx {
    color: rgb(52, 211, 153);
}
.sp-row.warn .sp-idx {
    color: rgb(245, 158, 11);
}
.sp-dom-icon {
    width: 15px;
    height: 15px;
    display: flex;
    align-items: center;
    justify-content: center;
    flex-shrink: 0;
    color: rgb(118, 132, 154);
    transition: color 0.18s ease;
}
.sp-row.active .sp-dom-icon {
    color: rgb(251, 191, 36);
}
.sp-row.ok .sp-dom-icon {
    color: rgb(56, 189, 248);
}
.sp-row.warn .sp-dom-icon {
    color: rgb(245, 158, 11);
}
.sp-lbl {
    font-size: 12px;
    font-weight: 500;
    color: rgb(218, 226, 238);
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
}
.sp-row-right {
    display: flex;
    align-items: center;
    gap: 8px;
    flex-shrink: 0;
}
.sp-val {
    font-family: 'JetBrains Mono', monospace;
    font-size: 10.5px;
    font-weight: 500;
    color: rgb(138, 153, 174);
    white-space: nowrap;
}
.sp-row.ok .sp-val {
    color: rgb(226, 232, 240);
}
.sp-row.warn .sp-val {
    color: rgb(251, 191, 36);
}
.sp-led {
    width: 6px;
    height: 6px;
    border-radius: 50%;
    background: rgb(42, 52, 68);
    transition: all 0.18s ease;
}
.sp-row.active .sp-led {
    background: rgb(251, 191, 36);
    box-shadow: 0 0 8px rgba(251, 191, 36, 0.75);
}
.sp-row.ok .sp-led {
    background: rgb(52, 211, 153);
    box-shadow: 0 0 6px rgba(52, 211, 153, 0.55);
}
.sp-row.warn .sp-led {
    background: rgb(245, 158, 11);
    box-shadow: 0 0 6px rgba(245, 158, 11, 0.55);
}
.revolver-dock {
    margin-top: 12px;
    padding: 12px 14px;
    border-radius: 11px;
    background: linear-gradient(180deg, rgba(16, 21, 31, 0.96) 0%, rgba(9, 12, 18, 0.98) 100%);
    border: 1px solid rgba(255, 255, 255, 0.085);
    box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.06), 0 10px 26px rgba(0, 0, 0, 0.5);
    display: flex;
    align-items: center;
    gap: 14px;
}
.drum-wrap {
    width: 72px;
    height: 72px;
    flex-shrink: 0;
    position: relative;
    display: flex;
    align-items: center;
    justify-content: center;
}
.drum-svg {
    width: 72px;
    height: 72px;
    overflow: visible;
}
#revolverDrumGroup {
    transform-origin: 36px 36px;
    transition: transform 0.26s cubic-bezier(0.22, 1.32, 0.36, 1);
}
.chamber-cap {
    opacity: 0;
    transform-box: fill-box;
    transform-origin: center;
    transform: scale(0.4);
    transition: opacity 0.16s ease, transform 0.22s cubic-bezier(0.22, 1.35, 0.36, 1);
}
.chamber-cap.loaded {
    opacity: 1;
    transform: scale(1);
}
.rack-col {
    flex: 1;
    min-width: 0;
    display: flex;
    flex-direction: column;
    gap: 7px;
}
.rack-hdr {
    display: flex;
    align-items: center;
    justify-content: space-between;
}
.rack-tag {
    font-family: 'JetBrains Mono', monospace;
    font-size: 9px;
    font-weight: 700;
    letter-spacing: 1px;
    color: rgb(118, 132, 154);
    text-transform: uppercase;
}
.rack-count {
    font-family: 'JetBrains Mono', monospace;
    font-size: 10px;
    font-weight: 700;
    color: rgb(212, 166, 74);
    font-variant-numeric: tabular-nums;
}
.bullet-rack {
    display: grid;
    grid-template-columns: repeat(5, 1fr);
    gap: 8px;
    padding: 6px 8px;
    border-radius: 8px;
    background: rgba(5, 7, 11, 0.92);
    border: 1px solid rgba(255, 255, 255, 0.055);
    box-shadow: inset 0 2px 8px rgba(0, 0, 0, 0.7);
}
.round-slot {
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 4px;
}
.round-svg {
    width: 20px;
    height: 36px;
    opacity: 0.22;
    filter: saturate(0);
    transform: translateY(4px) scale(0.92);
    transition: transform 0.22s cubic-bezier(0.22, 1.38, 0.36, 1), opacity 0.16s ease, filter 0.18s ease;
}
.round-slot.loading .round-svg {
    opacity: 0.85;
    filter: saturate(0.85) drop-shadow(0 0 6px rgba(245, 158, 11, 0.4));
    transform: translateY(-3px) scale(1);
}
.round-slot.ok .round-svg,
.round-slot.warn .round-svg {
    opacity: 1;
    filter: saturate(1.08) drop-shadow(0 2px 4px rgba(0, 0, 0, 0.6));
    transform: translateY(0px) scale(1);
}
.round-slot.ok .round-primer-led {
    background: rgb(52, 211, 153);
    box-shadow: 0 0 6px rgba(52, 211, 153, 0.7);
}
.round-slot.warn .round-primer-led {
    background: rgb(245, 158, 11);
    box-shadow: 0 0 6px rgba(245, 158, 11, 0.7);
}
.round-slot.loading .round-primer-led {
    background: rgb(251, 191, 36);
}
.round-primer-led {
    width: 14px;
    height: 2.5px;
    border-radius: 2px;
    background: rgba(148, 163, 184, 0.16);
    transition: all 0.18s ease;
}
.splash-note {
    font-family: 'JetBrains Mono', monospace;
    font-size: 9.5px;
    color: rgb(130, 144, 166);
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
}
.modal-backdrop {
    position: fixed;
    inset: 0;
    z-index: 150;
    background: rgba(4, 6, 11, 0.78);
    backdrop-filter: blur(8px);
    display: none;
    align-items: center;
    justify-content: center;
    padding: 20px;
}
.modal-backdrop.open {
    display: flex;
}
.modal-card {
    width: 100%;
    max-width: 450px;
    background: rgba(11, 16, 27, 0.98);
    border: 1px solid rgba(56, 189, 248, 0.35);
    border-radius: 14px;
    padding: 20px 22px;
    box-shadow: 0 24px 56px rgba(0, 0, 0, 0.8), inset 0 1px 0 rgba(255, 255, 255, 0.08);
    display: flex;
    flex-direction: column;
    gap: 12px;
}
.modal-hdr {
    display: flex;
    align-items: center;
    gap: 10px;
}
.modal-badge {
    width: 32px;
    height: 32px;
    border-radius: 8px;
    background: rgba(245, 158, 11, 0.14);
    border: 1px solid rgba(245, 158, 11, 0.4);
    color: rgb(251, 191, 36);
    display: flex;
    align-items: center;
    justify-content: center;
    flex-shrink: 0;
}
.modal-title {
    font-size: 14.5px;
    font-weight: 700;
    color: rgb(248, 250, 252);
}
.modal-desc {
    font-size: 12.5px;
    line-height: 1.5;
    color: rgb(186, 198, 214);
}
.modal-actions {
    display: flex;
    align-items: center;
    justify-content: flex-end;
    gap: 8px;
    margin-top: 4px;
    flex-wrap: wrap;
}
.modal-btn {
    height: 36px;
    padding: 0 13px;
    border-radius: 8px;
    font-size: 12px;
    font-weight: 700;
    white-space: nowrap;
    flex-shrink: 0;
}
</style>
</head>
)HYVHTML";
    html += R"HYVHTML(
<body>
<canvas id="spaceCanvas" class="space-bg"></canvas>

<div id="splashOverlay" class="splash-overlay">
    <svg width="0" height="0" style="position:absolute;pointer-events:none;" aria-hidden="true">
        <defs>
            <linearGradient id="cuTip" x1="0%" y1="0%" x2="100%" y2="0%">
                <stop offset="0%" stop-color="#92400e"/>
                <stop offset="38%" stop-color="#f59e0b"/>
                <stop offset="72%" stop-color="#d97706"/>
                <stop offset="100%" stop-color="#78350f"/>
            </linearGradient>
            <linearGradient id="brCase" x1="0%" y1="0%" x2="100%" y2="0%">
                <stop offset="0%" stop-color="#6b5220"/>
                <stop offset="35%" stop-color="#f5d076"/>
                <stop offset="68%" stop-color="#c99a3e"/>
                <stop offset="100%" stop-color="#5c4519"/>
            </linearGradient>
            <radialGradient id="steelDrum" cx="40%" cy="35%" r="65%">
                <stop offset="0%" stop-color="#2b3547"/>
                <stop offset="55%" stop-color="#151b26"/>
                <stop offset="100%" stop-color="#090c12"/>
            </radialGradient>
        </defs>
    </svg>

    <div class="splash-top" id="splashDragHdr">
        <div class="splash-brand">
            <div class="brand-logo" style="width:28px;height:28px;border-radius:7px;">
                <img src="/logo.png" alt="HyV" style="width:22px;height:22px;">
            </div>
            <span class="brand-title" style="font-size:13.5px;">HideYourVersion</span>
            <span class="ver-badge">v1.3</span>
        </div>
        <button class="icon-btn close-btn no-drag" onclick="winAction('close')" title="Close">
            <svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="square"><path d="M17 7L7 17M7 7l10 10"/></svg>
        </button>
    </div>

    <div class="sp-ledger">
        <div class="sp-row" id="spRow_os">
            <div class="sp-row-left">
                <span class="sp-idx">01</span>
                <span class="sp-dom-icon"><svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75"><rect x="6" y="6" width="12" height="12" rx="2" fill="currentColor" fill-opacity="0.14"/><path d="M9 3v3M15 3v3M9 18v3M15 18v3M3 9h3M3 15h3M18 9h3M18 15h3"/></svg></span>
                <span class="sp-lbl" id="spLbl_os">Sistem &amp; Mimari</span>
            </div>
            <div class="sp-row-right">
                <span class="sp-val" id="spVal_os">--</span>
                <span class="sp-led"></span>
            </div>
        </div>
        <div class="sp-row" id="spRow_drv">
            <div class="sp-row-left">
                <span class="sp-idx">02</span>
                <span class="sp-dom-icon"><svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linejoin="round"><polygon points="12 2 20 7 20 17 12 22 4 17 4 7" fill="currentColor" fill-opacity="0.14"/><polygon points="12 7 16 9.5 16 14.5 12 17 8 14.5 8 9.5"/></svg></span>
                <span class="sp-lbl" id="spLbl_drv">Sürücü &amp; İzinler</span>
            </div>
            <div class="sp-row-right">
                <span class="sp-val" id="spVal_drv">--</span>
                <span class="sp-led"></span>
            </div>
        </div>
        <div class="sp-row" id="spRow_dbg">
            <div class="sp-row-left">
                <span class="sp-idx">03</span>
                <span class="sp-dom-icon"><svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M3 12h4l2.5-6 4 12 2.5-6H21"/><circle cx="12" cy="12" r="9" stroke-opacity="0.28"/></svg></span>
                <span class="sp-lbl" id="spLbl_dbg">Analiz Motoru</span>
            </div>
            <div class="sp-row-right">
                <span class="sp-val" id="spVal_dbg">--</span>
                <span class="sp-led"></span>
            </div>
        </div>
        <div class="sp-row" id="spRow_rp">
            <div class="sp-row-left">
                <span class="sp-idx">04</span>
                <span class="sp-dom-icon"><svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linejoin="round"><path d="M12 3l8 4v6c0 4.5-3.4 7.5-8 9-4.6-1.5-8-4.5-8-9V7l8-4z" fill="currentColor" fill-opacity="0.14"/><path d="M9 12.2l2 2 4.2-4.4"/></svg></span>
                <span class="sp-lbl" id="spLbl_rp">Geri Yükleme Noktası</span>
            </div>
            <div class="sp-row-right">
                <span class="sp-val" id="spVal_rp">--</span>
                <span class="sp-led"></span>
            </div>
        </div>
        <div class="sp-row" id="spRow_net">
            <div class="sp-row-left">
                <span class="sp-idx">05</span>
                <span class="sp-dom-icon"><svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round"><rect x="3" y="13" width="4" height="7" rx="1" fill="currentColor" fill-opacity="0.2"/><rect x="10" y="9" width="4" height="11" rx="1" fill="currentColor" fill-opacity="0.2"/><rect x="17" y="4" width="4" height="16" rx="1" fill="currentColor" fill-opacity="0.2"/></svg></span>
                <span class="sp-lbl" id="spLbl_net">Ağ &amp; Sürüm</span>
            </div>
            <div class="sp-row-right">
                <span class="sp-val" id="spVal_net">--</span>
                <span class="sp-led"></span>
            </div>
        </div>
    </div>

    <div class="revolver-dock">
        <div class="drum-wrap">
            <svg class="drum-svg" viewBox="0 0 72 72">
                <polygon points="36,0 39.2,4.5 32.8,4.5" fill="rgb(245,158,11)"/>
                <circle cx="36" cy="36" r="32.5" fill="none" stroke="rgba(255,255,255,0.08)" stroke-width="1"/>
                <g id="revolverDrumGroup">
                    <circle cx="36" cy="36" r="30.5" fill="url(#steelDrum)" stroke="#475569" stroke-width="1.4"/>
                    <circle cx="53.6" cy="11.7" r="4.2" fill="#070a0f"/>
                    <circle cx="64.5" cy="45.3" r="4.2" fill="#070a0f"/>
                    <circle cx="36" cy="66" r="4.2" fill="#070a0f"/>
                    <circle cx="7.5" cy="45.3" r="4.2" fill="#070a0f"/>
                    <circle cx="18.4" cy="11.7" r="4.2" fill="#070a0f"/>
                    <circle cx="36" cy="36" r="6.8" fill="#0a0e16" stroke="#64748b" stroke-width="1.1"/>
                    <circle cx="36" cy="36" r="2.6" fill="#334155"/>
                    <circle cx="36" cy="17" r="7.2" fill="#070a0f" stroke="#334155" stroke-width="1.1"/>
                    <g id="chRound_0" class="chamber-cap"><circle cx="36" cy="17" r="6" fill="url(#brCase)" stroke="#fde68a" stroke-width="0.6" stroke-opacity="0.5"/><circle id="chPrimer_0" cx="36" cy="17" r="2.3" fill="#34d399"/></g>
                    <circle cx="54.07" cy="30.13" r="7.2" fill="#070a0f" stroke="#334155" stroke-width="1.1"/>
                    <g id="chRound_1" class="chamber-cap"><circle cx="54.07" cy="30.13" r="6" fill="url(#brCase)" stroke="#fde68a" stroke-width="0.6" stroke-opacity="0.5"/><circle id="chPrimer_1" cx="54.07" cy="30.13" r="2.3" fill="#34d399"/></g>
                    <circle cx="47.17" cy="51.37" r="7.2" fill="#070a0f" stroke="#334155" stroke-width="1.1"/>
                    <g id="chRound_2" class="chamber-cap"><circle cx="47.17" cy="51.37" r="6" fill="url(#brCase)" stroke="#fde68a" stroke-width="0.6" stroke-opacity="0.5"/><circle id="chPrimer_2" cx="47.17" cy="51.37" r="2.3" fill="#34d399"/></g>
                    <circle cx="24.83" cy="51.37" r="7.2" fill="#070a0f" stroke="#334155" stroke-width="1.1"/>
                    <g id="chRound_3" class="chamber-cap"><circle cx="24.83" cy="51.37" r="6" fill="url(#brCase)" stroke="#fde68a" stroke-width="0.6" stroke-opacity="0.5"/><circle id="chPrimer_3" cx="24.83" cy="51.37" r="2.3" fill="#34d399"/></g>
                    <circle cx="17.93" cy="30.13" r="7.2" fill="#070a0f" stroke="#334155" stroke-width="1.1"/>
                    <g id="chRound_4" class="chamber-cap"><circle cx="17.93" cy="30.13" r="6" fill="url(#brCase)" stroke="#fde68a" stroke-width="0.6" stroke-opacity="0.5"/><circle id="chPrimer_4" cx="17.93" cy="30.13" r="2.3" fill="#34d399"/></g>
                </g>
            </svg>
        </div>
        <div class="rack-col">
            <div class="rack-hdr">
                <span class="rack-tag">PREFLIGHT CHAMBER</span>
                <span class="rack-count" id="chamberCounter">00 / 05</span>
            </div>
            <div class="bullet-rack">
                <div class="round-slot" id="roundSlot_0">
                    <svg class="round-svg" viewBox="0 0 22 40"><path d="M11 1.5C13.6 3.5 15.2 8.2 15.5 13H6.5C6.8 8.2 8.4 3.5 11 1.5Z" fill="url(#cuTip)"/><rect x="6" y="13" width="10" height="20.5" rx="0.8" fill="url(#brCase)"/><rect x="7" y="33.5" width="8" height="1.8" fill="#523d16"/><rect x="4.5" y="35.3" width="13" height="2.7" rx="0.8" fill="#eab308"/><line x1="7.5" y1="15.5" x2="7.5" y2="32" stroke="rgba(255,255,255,0.28)" stroke-width="0.8"/></svg>
                    <span class="round-primer-led"></span>
                </div>
                <div class="round-slot" id="roundSlot_1">
                    <svg class="round-svg" viewBox="0 0 22 40"><path d="M11 1.5C13.6 3.5 15.2 8.2 15.5 13H6.5C6.8 8.2 8.4 3.5 11 1.5Z" fill="url(#cuTip)"/><rect x="6" y="13" width="10" height="20.5" rx="0.8" fill="url(#brCase)"/><rect x="7" y="33.5" width="8" height="1.8" fill="#523d16"/><rect x="4.5" y="35.3" width="13" height="2.7" rx="0.8" fill="#eab308"/><line x1="7.5" y1="15.5" x2="7.5" y2="32" stroke="rgba(255,255,255,0.28)" stroke-width="0.8"/></svg>
                    <span class="round-primer-led"></span>
                </div>
                <div class="round-slot" id="roundSlot_2">
                    <svg class="round-svg" viewBox="0 0 22 40"><path d="M11 1.5C13.6 3.5 15.2 8.2 15.5 13H6.5C6.8 8.2 8.4 3.5 11 1.5Z" fill="url(#cuTip)"/><rect x="6" y="13" width="10" height="20.5" rx="0.8" fill="url(#brCase)"/><rect x="7" y="33.5" width="8" height="1.8" fill="#523d16"/><rect x="4.5" y="35.3" width="13" height="2.7" rx="0.8" fill="#eab308"/><line x1="7.5" y1="15.5" x2="7.5" y2="32" stroke="rgba(255,255,255,0.28)" stroke-width="0.8"/></svg>
                    <span class="round-primer-led"></span>
                </div>
                <div class="round-slot" id="roundSlot_3">
                    <svg class="round-svg" viewBox="0 0 22 40"><path d="M11 1.5C13.6 3.5 15.2 8.2 15.5 13H6.5C6.8 8.2 8.4 3.5 11 1.5Z" fill="url(#cuTip)"/><rect x="6" y="13" width="10" height="20.5" rx="0.8" fill="url(#brCase)"/><rect x="7" y="33.5" width="8" height="1.8" fill="#523d16"/><rect x="4.5" y="35.3" width="13" height="2.7" rx="0.8" fill="#eab308"/><line x1="7.5" y1="15.5" x2="7.5" y2="32" stroke="rgba(255,255,255,0.28)" stroke-width="0.8"/></svg>
                    <span class="round-primer-led"></span>
                </div>
                <div class="round-slot" id="roundSlot_4">
                    <svg class="round-svg" viewBox="0 0 22 40"><path d="M11 1.5C13.6 3.5 15.2 8.2 15.5 13H6.5C6.8 8.2 8.4 3.5 11 1.5Z" fill="url(#cuTip)"/><rect x="6" y="13" width="10" height="20.5" rx="0.8" fill="url(#brCase)"/><rect x="7" y="33.5" width="8" height="1.8" fill="#523d16"/><rect x="4.5" y="35.3" width="13" height="2.7" rx="0.8" fill="#eab308"/><line x1="7.5" y1="15.5" x2="7.5" y2="32" stroke="rgba(255,255,255,0.28)" stroke-width="0.8"/></svg>
                    <span class="round-primer-led"></span>
                </div>
            </div>
            <div class="splash-note" id="splashStatusText">Gereksinimler denetleniyor...</div>
        </div>
    </div>
</div>
)HYVHTML";
    html += R"HYVHTML(
<div id="appShell" class="app-shell">
<header class="navbar" id="topNavbar">
    <div class="brand">
        <div class="brand-logo">
            <img src="/logo.png" alt="HyV">
        </div>
        <span class="brand-title">HideYourVersion</span>
        <span class="ver-badge">v1.3</span>
    </div>

    <nav class="nav-tabs no-drag">
        <button class="nav-tab active" onclick="switchTab('dash', this)">
            <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75"><rect x="3" y="3" width="8" height="9" rx="1.5" fill="currentColor" fill-opacity="0.16"/><rect x="13" y="3" width="8" height="5" rx="1.5"/><rect x="13" y="10" width="8" height="11" rx="1.5" fill="currentColor" fill-opacity="0.16"/><rect x="3" y="14" width="8" height="7" rx="1.5"/></svg>
            <span id="navDash">Panel</span>
        </button>
        <button class="nav-tab" onclick="switchTab('backups', this)">
            <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linejoin="round"><polygon points="12 3 21 7.5 12 12 3 7.5" fill="currentColor" fill-opacity="0.18"/><path d="M3 12.5l9 4.5 9-4.5"/><path d="M3 17l9 4.5 9-4.5"/></svg>
            <span id="navBackups">Yedekler</span>
        </button>
        <button class="nav-tab" onclick="switchTab('trace', this)">
            <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M4 7h16M9 4h6l1 3H8l1-3z"/><rect x="6" y="7" width="12" height="14" rx="2" fill="currentColor" fill-opacity="0.12"/><path d="M10 11v6M14 11v6"/></svg>
            <span id="navTrace">Temizleyici</span>
        </button>
        <button class="nav-tab" id="tabBtnAnalyzer" onclick="switchTab('analyzer', this)">
            <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="16" rx="2.5" fill="currentColor" fill-opacity="0.14"/><path d="M6 12h3l2-4.5 2.5 9L16 12h2"/></svg>
            <span id="navAnalyzer">BSOD Analiz</span>
        </button>
        <button class="nav-tab" id="tabBtnReport" onclick="switchTab('report', this)">
            <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M21 3L10 14"/><polygon points="21 3 14.5 21 10 14 3 9.5" fill="currentColor" fill-opacity="0.16"/></svg>
            <span id="navReport">Hata Bildir</span>
        </button>
        <button class="nav-tab" onclick="switchTab('settings', this)">
            <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round"><path d="M4 6h16M4 12h16M4 18h16"/><circle cx="9" cy="6" r="2.2" fill="rgb(11,15,24)"/><circle cx="16" cy="12" r="2.2" fill="rgb(11,15,24)"/><circle cx="11" cy="18" r="2.2" fill="rgb(11,15,24)"/></svg>
            <span id="navSettings">Ayarlar</span>
        </button>
    </nav>

    <div class="nav-right no-drag">
        <div class="lang-select-wrap" id="langDropdown">
            <button class="lang-btn" onclick="toggleLangMenu(event)">
                <span class="lang-btn-left">
                    <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="rgb(56,189,248)" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M4 5h7M7.5 3v2M4 11c2.5-1.5 4.8-3.8 6-6"/><path d="M5.5 7.5c1.2 1.8 3 3.3 4.8 4.2"/><path d="M13 20l3.5-9L20 20M14.2 17.5h4.6"/></svg>
                    <span id="currentLangLabel">Türkçe</span>
                </span>
                <svg class="lang-chevron" width="11" height="11" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M6 9l6 6 6-6"/></svg>
            </button>
            <div class="lang-menu">
                <div class="lang-item selected" id="langOpt_tr" onclick="setLang('tr')">
                    <span class="lang-item-left">
                        <span class="lang-code-pill">TR</span>
                        <span>Türkçe</span>
                    </span>
                </div>
                <div class="lang-item" id="langOpt_en" onclick="setLang('en')">
                    <span class="lang-item-left">
                        <span class="lang-code-pill">EN</span>
                        <span>English</span>
                    </span>
                </div>
                <div class="lang-item" id="langOpt_ru" onclick="setLang('ru')">
                    <span class="lang-item-left">
                        <span class="lang-code-pill">RU</span>
                        <span>Русский</span>
                    </span>
                </div>
            </div>
        </div>

        <button class="icon-btn" id="audioMuteBtn" onclick="toggleAudioMute()" title="Audio">
            <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M11 5L6.5 9H3v6h3.5L11 19V5z" fill="currentColor" fill-opacity="0.16"/><path d="M15.5 8.8a4.8 4.8 0 0 1 0 6.4"/><path d="M18.6 6.2a8.5 8.5 0 0 1 0 11.6"/></svg>
        </button>
        <button class="icon-btn" onclick="winAction('minimize')" title="Minimize">
            <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="square"><path d="M6 12h12"/></svg>
        </button>
        <button class="icon-btn close-btn" onclick="winAction('close')" title="Close">
            <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="square"><path d="M17 7L7 17M7 7l10 10"/></svg>
        </button>
    </div>
</header>
)HYVHTML";
    html += R"HYVHTML(
<main class="main-area">
    <section id="view-dash" class="tab-view active">
        <div class="stats-row">
            <div class="stat-box">
                <div class="stat-header">
                    <span class="stat-label" id="lblKuser">KERNEL</span>
                    <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="rgb(56,189,248)" stroke-width="1.75"><rect x="6" y="6" width="12" height="12" rx="2" fill="rgb(56,189,248)" fill-opacity="0.14"/><rect x="10" y="10" width="4" height="4" rx="0.5"/><path d="M9 2v4M15 2v4M9 18v4M15 18v4M2 9h4M2 15h4M18 9h4M18 15h4"/></svg>
                </div>
                <div class="stat-val" id="valKernelBuild">---</div>
            </div>
            <div class="stat-box">
                <div class="stat-header">
                    <span class="stat-label" id="lblReg">REGISTRY</span>
                    <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="rgb(56,189,248)" stroke-width="1.75" stroke-linejoin="round"><polygon points="12 3 21 7.5 12 12 3 7.5" fill="rgb(56,189,248)" fill-opacity="0.16"/><path d="M3 12.2l9 4.5 9-4.5M3 16.8l9 4.5 9-4.5"/></svg>
                </div>
                <div class="stat-val" id="valRegBuild">---</div>
            </div>
            <div class="stat-box">
                <div class="stat-header">
                    <span class="stat-label" id="lblDrv">DRIVER</span>
                    <span id="valDrvIcon"><svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="rgb(52,211,153)" stroke-width="1.75" stroke-linejoin="round"><polygon points="12 2 20 7 20 17 12 22 4 17 4 7" fill="rgb(52,211,153)" fill-opacity="0.16"/><polygon points="12 7 16 9.5 16 14.5 12 17 8 14.5 8 9.5"/></svg></span>
                </div>
                <div class="stat-val" style="font-size:18px;color:rgb(52,211,153);" id="valDrvState">hyv_early.sys</div>
                <div id="valDrvSub" style="font-size:11px;margin-top:4px;color:rgba(148,163,184,0.9);white-space:nowrap;overflow:hidden;text-overflow:ellipsis;">HVCI: ---</div>
            </div>
        </div>

        <div class="surface-card">
            <div class="section-label" id="lblSelectProf">HEDEF SÜRÜM PROFİLİ</div>
            <div class="profiles-grid">
                <div class="prof-card selected" id="prof_25h2" onclick="selectProfile('25h2')">
                    <div class="prof-title">Windows 11 25H2</div>
                    <div class="prof-sub" id="sub25h2">26200.5050</div>
                </div>
                <div class="prof-card" id="prof_24h2" onclick="selectProfile('24h2')">
                    <div class="prof-title">Windows 11 24H2</div>
                    <div class="prof-sub" id="sub24h2">26100.8973</div>
                </div>
                <div class="prof-card" id="prof_win10" onclick="selectProfile('win10')">
                    <div class="prof-title">Windows 10 22H2</div>
                    <div class="prof-sub" id="subWin10">19045.6466</div>
                </div>
                <div class="prof-card" id="prof_custom" onclick="selectProfile('custom')">
                    <div class="prof-title" id="lblCustomCard">Özel Sürüm</div>
                    <div class="prof-sub" id="subCustomCard">26200.5050</div>
                </div>
            </div>
        </div>

        <div class="actions-grid">
            <button class="btn-action btn-primary" onclick="doApplyPatch()">
                <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="rgb(56,189,248)" stroke-width="1.8" stroke-linejoin="round"><polygon points="13 2 4 13.5 11.5 13.5 10.5 22 20 10.5 12.5 10.5 13 2" fill="rgb(56,189,248)" fill-opacity="0.18"/></svg>
                <span id="btnPermText">YAMA UYGULA</span>
            </button>
            <div class="perm-toggle-card" id="permToggleCard" onclick="togglePermOption()">
                <div class="custom-chk" id="chkPermBox"></div>
                <span style="font-size:12.5px;font-weight:700;color:rgb(241,245,249);" id="lblPermTick">Perm Patch</span>
            </div>
            <button class="btn-action btn-secondary" onclick="doRestore()">
                <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M4 12a8 8 0 1 0 3-6.25L4 8.5"/><path d="M4 3.5v5h5"/></svg>
                <span id="btnRestoreText">ORİJİNAL SÜRÜME DÖN</span>
            </button>
        </div>
    </section>

    <section id="view-backups" class="tab-view">
        <div class="surface-card" style="display:flex;flex-direction:column;gap:14px;flex:1;">
            <div style="display:flex;align-items:center;justify-content:space-between;">
                <div>
                    <h3 style="font-size:16px;font-weight:700;color:rgb(248,250,252);" id="bakTitle">Yedekler &amp; Sistem Güvencesi</h3>
                    <p style="font-size:12.5px;color:rgb(130,144,166);margin-top:3px;" id="bakDesc">Kayıtlı sistem yedeği oluşturun veya mevcut yedeği geri yükleyin.</p>
                </div>
                <button class="btn-action btn-primary" style="height:38px;padding:0 16px;font-size:12px;" onclick="doCreateSnapshot()">
                    <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="rgb(56,189,248)" stroke-width="2" stroke-linecap="square"><path d="M12 5v14M5 12h14"/></svg>
                    <span id="btnNewSnap">Şu Anki Durumu Yedekle</span>
                </button>
            </div>

            <div class="backup-list-box" id="backupsListContainer"></div>

            <div class="stat-box" style="padding:14px 18px;flex-direction:row;align-items:center;justify-content:space-between;margin-top:auto;">
                <div class="check-row" onclick="toggleRestorePointOpt()">
                    <div class="custom-chk on" id="chkRpBox"><svg width="11" height="11" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="square"><path d="M5 12.5l4.5 4.5L19 7.5"/></svg></div>
                    <span id="lblRpToggle">Yedek oluştururken otomatik Windows Geri Yükleme Noktası oluştur</span>
                </div>
                <button class="btn-action btn-secondary" style="height:38px;padding:0 16px;font-size:12px;" onclick="doCreateRestorePointNow()">
                    <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="rgb(52,211,153)" stroke-width="1.8" stroke-linejoin="round"><path d="M12 3l8 4v6c0 4.5-3.4 7.5-8 9-4.6-1.5-8-4.5-8-9V7l8-4z" fill="rgb(52,211,153)" fill-opacity="0.16"/><path d="M9 12.2l2 2 4.2-4.4"/></svg>
                    <span id="btnCreateRpNow">Geri Yükleme Noktası Oluştur</span>
                </button>
            </div>
        </div>
    </section>

    <section id="view-trace" class="tab-view">
        <div class="surface-card" style="display:flex;flex-direction:column;gap:16px;flex:1;">
            <div>
                <h3 style="font-size:16px;font-weight:700;color:rgb(248,250,252);" id="trTitle">İz ve Önbellek Temizleyici</h3>
                <p style="font-size:12.5px;color:rgb(130,144,166);margin-top:4px;" id="trDesc">Çalışan servis ve uygulamalar kapatılmaz; yalnızca log, döküm ve geçici önbellek dosyaları silinir.</p>
            </div>
            <div class="stats-row" style="grid-template-columns:repeat(2,1fr);gap:12px;">
                <div class="stat-box"><div class="stat-label" id="trCat1Title">UYGULAMA &amp; İSTEMCİ LOGLARI</div><div class="stat-sub" id="trCat1Sub">AppData, ProgramData, CrashDumps, WER Raporları</div></div>
                <div class="stat-box"><div class="stat-label" id="trCat2Title">OTURUM &amp; METADATA ÖNBELLEĞİ</div><div class="stat-sub" id="trCat2Sub">machine.cfg, PrivateSettings, WebCache &amp; Temp</div></div>
                <div class="stat-box"><div class="stat-label" id="trCat3Title">SİSTEM GEÇİCİ DOSYALARI</div><div class="stat-sub" id="trCat3Sub">Kullanıcı Temp Dizinleri ve Kilit Dosyaları</div></div>
                <div class="stat-box"><div class="stat-label" id="trCat4Title">AĞ &amp; DNS ÖNBELLEK YENİLEME</div><div class="stat-sub" id="trCat4Sub">Kesintisiz DNS, ARP ve NetBIOS Tablosu Yenileme</div></div>
            </div>
            <button class="btn-action btn-primary" style="margin-top:auto;" onclick="doTraceClean()">
                <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="rgb(56,189,248)" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M4 7h16M9 4h6l1 3H8l1-3z"/><rect x="6" y="7" width="12" height="14" rx="2" fill="rgb(56,189,248)" fill-opacity="0.14"/><path d="M10 11v6M14 11v6"/></svg>
                <span id="btnTraceAction">TÜM İZLERİ VE LOGLARI TEMİZLE</span>
            </button>
        </div>
    </section>
)HYVHTML";
    html += R"HYVHTML(
    <section id="view-analyzer" class="tab-view">
        <div class="surface-card" style="display:flex;flex-direction:column;gap:10px;flex:1;min-height:0;">
            <div class="bsod-shell">
                <div class="bsod-col">
                    <span class="section-label" style="margin-bottom:0;" id="anDumpsHdr">CRASH DUMPS (.DMP)</span>
                    <div class="bsod-tools-row">
                        <button class="btn-action btn-secondary btn-tool" onclick="doPickDumps()">
                            <svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.1" stroke-linecap="square"><path d="M12 5v14M5 12h14"/></svg>
                            <span id="btnPickDumps">.dmp Ekle</span>
                        </button>
                        <button class="btn-action btn-secondary btn-tool" onclick="doClearDumps()">
                            <svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9"><path d="M4 7h16M9 4h6"/><rect x="6" y="7" width="12" height="13" rx="2"/></svg>
                            <span id="btnClearDumps">Temizle</span>
                        </button>
                    </div>
                    <div class="bsod-dump-list" id="analyzerDumpList"></div>
                    <button class="btn-action btn-primary" style="height:38px;font-size:12px;" onclick="doAnalyzeSelectedDump()">
                        <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="rgb(56,189,248)" stroke-width="1.8" stroke-linecap="round"><rect x="3" y="4" width="18" height="16" rx="2.5" fill="rgb(56,189,248)" fill-opacity="0.14"/><path d="M6 12h3l2-4.5 2.5 9L16 12h2"/></svg>
                        <span id="btnRunAnalyze">ANALİZ ET</span>
                    </button>
                    <button class="btn-action btn-secondary" style="height:34px;font-size:11.5px;" onclick="sendAnalyzedToReport()">
                        <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round"><path d="M21 3L10 14"/><polygon points="21 3 14.5 21 10 14 3 9.5" fill="currentColor" fill-opacity="0.14"/></svg>
                        <span id="btnSendToRep">WEBHOOK RAPORUNA AKTAR</span>
                    </button>
                </div>

                <div class="bsod-col">
                    <div class="bsod-kpi-grid">
                        <div class="bsod-kpi" id="anRiskCard">
                            <div class="bsod-kpi-lbl" id="anLblRisk">RİSK / ÖNCELİK</div>
                            <div class="bsod-kpi-val" id="anPrioVal">--</div>
                            <div class="risk-track"><div class="risk-fill" id="anScoreBar"></div></div>
                        </div>
                        <div class="bsod-kpi">
                            <div class="bsod-kpi-lbl" id="anLblStop">STOP KODU</div>
                            <div class="bsod-kpi-val" id="anStopVal">--</div>
                            <div class="bsod-kpi-sub" id="anStopSub">--</div>
                        </div>
                        <div class="bsod-kpi">
                            <div class="bsod-kpi-lbl" id="anLblMod">SORUMLU MODÜL</div>
                            <div class="bsod-kpi-val" id="anModVal">--</div>
                            <div class="bsod-kpi-sub" id="anModSub">--</div>
                        </div>
                        <div class="bsod-kpi">
                            <div class="bsod-kpi-lbl" id="anLblProc">İŞLEM / ZAMAN</div>
                            <div class="bsod-kpi-val" id="anProcVal">--</div>
                            <div class="bsod-kpi-sub" id="anTimeSub">--</div>
                        </div>
                    </div>

                    <div class="bsod-diag-grid">
                        <div class="bsod-diag-box">
                            <div class="bsod-kpi-lbl" id="anLblCause">KÖK NEDEN</div>
                            <div class="bsod-diag-text" id="anCauseText">-</div>
                        </div>
                        <div class="bsod-diag-box">
                            <div class="bsod-kpi-lbl" id="anLblFix">ÇÖZÜM</div>
                            <div class="bsod-diag-text" id="anFixText">-</div>
                        </div>
                    </div>

                    <div class="bsod-subtabs">
                        <div class="bsod-subtab-btns">
                            <button class="bsod-subtab active" id="anTabBtn_evidence" onclick="switchAnSubtab('evidence', this)">Kanıt &amp; Özet</button>
                            <button class="bsod-subtab" id="anTabBtn_stack" onclick="switchAnSubtab('stack', this)">Call Stack</button>
                            <button class="bsod-subtab" id="anTabBtn_mod" onclick="switchAnSubtab('mod', this)">Modüller</button>
                            <button class="bsod-subtab" id="anTabBtn_regs" onclick="switchAnSubtab('regs', this)">Registers</button>
                            <button class="bsod-subtab" id="anTabBtn_full" onclick="switchAnSubtab('full', this)">Tam Rapor</button>
                        </div>
                        <div style="display:flex;gap:6px;flex-shrink:0;">
                            <button class="bsod-subtab" onclick="copyCurrentBsod()" id="btnCopyRep">Kopyala</button>
                            <button class="bsod-subtab" onclick="exportCurrentBsod()" id="btnExportTxt">.txt Kaydet</button>
                        </div>
                    </div>

                    <div class="bsod-codebox" id="anOutputBox">-</div>
                </div>
            </div>
        </div>
    </section>
)HYVHTML";
    html += R"HYVHTML(
    <section id="view-report" class="tab-view">
        <div class="surface-card" style="display:flex;flex-direction:column;gap:10px;flex:1;min-height:0;">
            <div>
                <h3 style="font-size:15.5px;font-weight:700;color:rgb(248,250,252);" id="repTitle">Hata ve Dosya Raporlama</h3>
                <p style="font-size:12px;color:rgb(130,144,166);margin-top:2px;" id="repSub">Yaşadığınız sorunu, Minidump dökümlerini ve en fazla 5 ek dosyayı doğrudan geliştiriciye iletin.</p>
            </div>
            <div class="auto-report-pill" id="repAutoPill">
                <span id="repAutoText">Otomatik BSOD Analizi: Seçili .dmp dosyaları gönderimde analiz edilip gelişmiş rapor olarak eklenecek.</span>
                <span style="font-family:'JetBrains Mono',monospace;font-weight:700;color:rgb(56,189,248);" id="repSelCountBadge">0 .dmp</span>
            </div>
            <div class="form-row-2">
                <div class="form-group">
                    <label class="section-label" style="margin-bottom:2px;" id="lblNick">DISCORD KULLANICI ADINIZ</label>
                    <input type="text" class="input-field" id="inpDiscordNick" placeholder="Örn: papiniz">
                </div>
                <div class="form-group">
                    <label class="section-label" style="margin-bottom:2px;" id="lblErrDesc">HATA VEYA SORUN AÇIKLAMASI</label>
                    <input type="text" class="input-field" id="inpErrorDesc" placeholder="Sorunu kısaca açıklayınız...">
                </div>
            </div>
            <div class="files-grid">
                <div class="form-group">
                    <div style="display:flex;align-items:center;justify-content:space-between;margin-bottom:2px;">
                        <label class="section-label" style="margin-bottom:0;" id="lblDumpFiles">SİSTEM MINIDUMP DÖKÜMLERİ (SEÇİLİ)</label>
                        <button class="btn-action btn-secondary" style="height:24px;padding:0 10px;font-size:11px;border-radius:6px;" onclick="doPickDumps()" id="btnPickDumpsRep">+ .dmp Seç</button>
                    </div>
                    <div class="dump-list" id="dumpFilesList" style="height:96px;"></div>
                </div>
                <div class="form-group">
                    <div style="display:flex;align-items:center;justify-content:space-between;margin-bottom:2px;">
                        <label class="section-label" style="margin-bottom:0;" id="lblExtraFiles">EK DOSYALAR (MAKS. 5 DOSYA)</label>
                        <div style="display:flex;gap:6px;">
                            <button class="btn-action btn-secondary" style="height:24px;padding:0 10px;font-size:11px;border-radius:6px;" onclick="doPickFiles()" id="btnPickFiles">+ Dosya Seç</button>
                            <button class="btn-action btn-secondary" style="height:24px;padding:0 8px;font-size:11px;border-radius:6px;" onclick="doClearFiles()" id="btnClearFiles">Temizle</button>
                        </div>
                    </div>
                    <div class="dump-list" id="customFilesList" style="height:96px;"></div>
                </div>
            </div>
            <div style="display:flex;align-items:center;justify-content:space-between;margin-top:auto;padding-top:4px;">
                <div class="check-row" onclick="toggleDumpAttach()">
                    <div class="custom-chk on" id="chkDumpBox"><svg width="11" height="11" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="square"><path d="M5 12.5l4.5 4.5L19 7.5"/></svg></div>
                    <span id="lblDumpChk">Seçili .dmp dosyalarını analiz et ve gelişmiş raporu Webhook'a ekle</span>
                </div>
                <button class="btn-action btn-primary" style="height:44px;padding:0 24px;" onclick="doSendReport()">
                    <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="rgb(56,189,248)" stroke-width="1.8" stroke-linejoin="round"><path d="M21 3L10 14"/><polygon points="21 3 14.5 21 10 14 3 9.5" fill="rgb(56,189,248)" fill-opacity="0.16"/></svg>
                    <span id="btnSendRep">RAPORU VE DOSYALARI GÖNDER</span>
                </button>
            </div>
        </div>
    </section>

    <section id="view-settings" class="tab-view">
        <div class="settings-grid">
            <div class="surface-card" style="display:flex;flex-direction:column;gap:10px;">
                <h3 style="font-size:15px;font-weight:700;color:rgb(248,250,252);" id="setAudioHdr">Ses ve Sistem Ayarları</h3>
                <div class="setting-row">
                    <span style="font-size:12.5px;color:rgb(203,213,225);" id="setVolLbl">Arka Plan Müziği Seviyesi (Smooth Fade)</span>
                    <input type="range" min="0" max="100" value="85" class="range-slider" id="volSlider" oninput="onVolumeSlide(this.value)">
                </div>
                <div class="setting-row">
                    <span style="font-size:12.5px;color:rgb(203,213,225);" id="setSfxLbl">Buton Etkileşim Ses Efektleri (SFX)</span>
                    <input type="checkbox" checked id="chkSfx" onchange="updateSettings()">
                </div>
                <div class="setting-row">
                    <span style="font-size:12.5px;color:rgb(203,213,225);" id="setNetLbl">Yama Sonrası Otomatik Ağ &amp; DNS Yenileme</span>
                    <input type="checkbox" checked id="chkNet" onchange="updateSettings()">
                </div>
                <div style="margin-top:auto;">
                    <button class="btn-action btn-secondary" style="width:100%;height:44px;font-size:12.5px;" onclick="doCheckUpdate()">
                        <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3v12m0 0l-4.5-4.5M12 15l4.5-4.5"/><rect x="4" y="16" width="16" height="4" rx="1.5" fill="currentColor" fill-opacity="0.14"/></svg>
                        <span id="btnCheckUpd">GÜNCELLEMELERİ DENETLE (v1.3)</span>
                    </button>
                </div>
            </div>

            <div class="surface-card" style="display:flex;flex-direction:column;gap:12px;">
                <h3 style="font-size:15px;font-weight:700;color:rgb(248,250,252);" id="setCustHdr">Özel Sürüm Yapılandırması</h3>
                <div class="form-group">
                    <label class="section-label" style="margin-bottom:2px;" id="lblTargetBuild">HEDEF KERNEL &amp; REGISTRY BUILD NUMARASI</label>
                    <input type="number" class="input-field" id="inpCustomBuild" value="26200">
                </div>
                <div class="form-group">
                    <label class="section-label" style="margin-bottom:2px;" id="lblTargetUbr">HEDEF UBR (UPDATE BUILD REVISION)</label>
                    <input type="number" class="input-field" id="inpCustomUbr" value="5050">
                </div>
                <button class="btn-action btn-primary" style="margin-top:auto;height:44px;font-size:12.5px;" onclick="saveCustomBuild()">
                    <span id="btnSaveCust">ÖZEL SÜRÜM DEĞERLERİNİ KAYDET</span>
                </button>
            </div>
        </div>
    </section>
</main>

<footer class="footer">
    <span>Developer: <strong style="color:rgb(226,232,240);font-weight:700;">papiniz</strong></span>
</footer>
</div>

<div id="rpModal" class="modal-backdrop">
    <div class="modal-card">
        <div class="modal-hdr">
            <div class="modal-badge">
                <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linejoin="round"><polygon points="12 2 21 7 21 17 12 22 3 17 3 7" fill="currentColor" fill-opacity="0.18"/><path d="M12 8v5M12 16.5v.5"/></svg>
            </div>
            <div class="modal-title" id="rpModalTitle">Sistem Geri Yükleme Noktası Bulunamadı</div>
        </div>
        <div class="modal-desc" id="rpModalDesc">Sistemde kayıtlı bir Windows Geri Yükleme Noktası bulunamadı. Yama uygulanmadan önce oluşturmak ister misiniz?</div>
        <div class="modal-actions">
            <button class="btn-action btn-secondary modal-btn" onclick="resolveRpModal('cancel')" id="rpBtnCancel">İptal</button>
            <button class="btn-action btn-secondary modal-btn" onclick="resolveRpModal('skip')" id="rpBtnSkip">Oluşturmadan Devam Et</button>
            <button class="btn-action btn-primary modal-btn" onclick="resolveRpModal('create')" id="rpBtnCreate">Oluştur ve Yamayı Uygula</button>
        </div>
    </div>
</div>

<div id="toastBox" class="toast-box">
    <div id="toastIcon" class="toast-icon"></div>
    <div id="toastText" class="toast-text"></div>
</div>
)HYVHTML";
    html += R"HYVHTML(
<script>
let currentLang = 'tr';
let selectedProfile = '25h2';
let permOption = false;
let attachDump = true;
let autoRestorePoint = true;
let toastTimer = null;

let cachedDumps = [];
let selectedDumps = new Set();
let hasUserToggledDumps = false;
let activeDumpPath = '';
let lastAnalysis = null;
let currentAnTab = 'evidence';

const SVG_CHECK = '<svg width="11" height="11" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="square"><path d="M5 12.5l4.5 4.5L19 7.5"/></svg>';
const SVG_ALERT = '<svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linejoin="round"><polygon points="12 3 21 19 3 19" fill="currentColor" fill-opacity="0.16"/><path d="M12 9.5v4.5M12 16.8v.4"/></svg>';
const SVG_CLOSE = '<svg width="11" height="11" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="square"><path d="M17 7L7 17M7 7l10 10"/></svg>';

function escHtml(str) {
    return String(str || '').replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;');
}

const i18n = {
    tr: {
        langName: 'Türkçe', navDash: 'Panel', navBackups: 'Yedekler', navTrace: 'Temizleyici', navAnalyzer: 'BSOD Analiz', navReport: 'Hata Bildir', navSettings: 'Ayarlar',
        lblKuser: 'KERNEL', lblReg: 'REGISTRY', lblDrv: 'DRIVER',
        lblSelectProf: 'HEDEF SÜRÜM PROFİLİ', lblCustomCard: 'Özel Sürüm',
        btnPermText: 'YAMA UYGULA', lblPermTick: 'Perm Patch', btnRestoreText: 'ORİJİNAL SÜRÜME DÖN',
        bakTitle: 'Yedekler & Sistem Güvencesi',
        bakDesc: 'Kayıtlı sistem yedeği oluşturun veya mevcut yedeği geri yükleyin.',
        btnNewSnap: 'Şu Anki Durumu Yedekle',
        lblRpToggle: 'Yedek oluştururken otomatik Windows Geri Yükleme Noktası oluştur',
        btnCreateRpNow: 'Geri Yükleme Noktası Oluştur',
        noBackupsText: 'Henüz kayıtlı bir yedek yok. İlk yamada veya üstteki butonla oluşturulur.',
        btnSnapRestore: 'Yükle', btnSnapDelete: 'Sil',
        trTitle: 'İz ve Önbellek Temizleyici',
        trDesc: 'Çalışan servis ve uygulamalar kapatılmaz; yalnızca log, döküm ve geçici önbellek dosyaları silinir.',
        trCat1Title: 'UYGULAMA & İSTEMCİ LOGLARI', trCat1Sub: 'AppData, ProgramData, CrashDumps, WER Raporları',
        trCat2Title: 'OTURUM & METADATA ÖNBELLEĞİ', trCat2Sub: 'machine.cfg, PrivateSettings, WebCache & Temp',
        trCat3Title: 'SİSTEM GEÇİCİ DOSYALARI', trCat3Sub: 'Kullanıcı Temp Dizinleri ve Kilit Dosyaları',
        trCat4Title: 'AĞ & DNS ÖNBELLEK YENİLEME', trCat4Sub: 'Kesintisiz DNS, ARP ve NetBIOS Tablosu Yenileme',
        btnTraceAction: 'TÜM İZLERİ VE LOGLARI TEMİZLE',
        anDumpsHdr: 'CRASH DUMPS (.DMP)', btnPickDumps: '.dmp Ekle', btnClearDumps: 'Temizle',
        btnRunAnalyze: 'ANALİZ ET', btnSendToRep: 'WEBHOOK RAPORUNA AKTAR',
        anLblRisk: 'RİSK / ÖNCELİK', anLblStop: 'STOP KODU', anLblMod: 'SORUMLU MODÜL', anLblProc: 'İŞLEM / ZAMAN',
        anLblCause: 'KÖK NEDEN', anLblFix: 'ÇÖZÜM',
        anTabBtn_evidence: 'Kanıt & Özet', anTabBtn_stack: 'Call Stack', anTabBtn_mod: 'Modüller', anTabBtn_regs: 'Registers', anTabBtn_full: 'Tam Rapor',
        btnCopyRep: 'Kopyala', btnExportTxt: '.txt Kaydet', btnPickDumpsRep: '+ .dmp Seç',
        anEmptyHint: 'Sol listeden bir .dmp dosyası seçip "ANALİZ ET" butonuna tıklayın.',
        anAnalyzing: 'BSOD dökümü analiz ediliyor (dbgeng + cdb + modül taraması)...',
        anDone: 'BSOD analizi tamamlandı.', anErr: 'Dump analiz edilemedi: ',
        anExported: 'Gelişmiş dump raporu kaydedildi: ', anCopied: 'Gelişmiş BSOD raporu panoya kopyalandı.',
        repTitle: 'Hata ve Dosya Raporlama',
        repSub: 'Açıklamanızı, seçili .dmp dökümlerini ve en fazla 5 ek dosyayı iletin.',
        repAutoReady: 'Otomatik BSOD Raporu Hazır: Seçili .dmp dosyaları analiz edilip HyV_BSOD_Advanced_Report.txt + özet olarak Webhook\'a eklenecek.',
        repAutoEmpty: 'Not: .dmp seçili değil. Seçilirse otomatik BSOD analizi rapora eklenir.',
        lblNick: 'DISCORD KULLANICI ADINIZ', phNick: 'Örn: papiniz',
        lblErrDesc: 'HATA VEYA SORUN AÇIKLAMASI', phDesc: 'Sorunu kısaca açıklayın...',
        lblDumpFiles: 'C:\\WINDOWS\\MINIDUMP & .DMP DÖKÜMLERİ (SEÇİLİ)', noDumpText: 'C:\\Windows\\Minidump veya bsoddumps içinde .dmp bulunamadı.',
        lblExtraFiles: 'EK DOSYALAR (MAKS. 5 DOSYA)', noExtraText: 'Henüz ek dosya seçilmedi (Maks. 5 dosya).',
        btnPickFiles: '+ Dosya Seç', btnClearFiles: 'Temizle',
        lblDumpChk: 'Seçili .dmp dosyalarını analiz et ve gelişmiş raporu Webhook\'a ekle',
        btnSendRep: 'RAPORU VE DOSYALARI GÖNDER',
        setAudioHdr: 'Ses ve Sistem Ayarları', setVolLbl: 'Arka Plan Müziği Seviyesi',
        setSfxLbl: 'Buton Etkileşim Ses Efektleri (SFX)', setNetLbl: 'Yama Sonrası Otomatik Ağ & DNS Yenileme',
        btnCheckUpd: 'GÜNCELLEMELERİ DENETLE (v1.3)',
        setCustHdr: 'Özel Sürüm Yapılandırması',
        lblTargetBuild: 'HEDEF KERNEL & REGISTRY BUILD NUMARASI', lblTargetUbr: 'HEDEF UBR (UPDATE BUILD REVISION)',
        btnSaveCust: 'ÖZEL SÜRÜM DEĞERLERİNİ KAYDET',
        rpModalTitle: 'Sistem Geri Yükleme Noktası Bulunamadı',
        rpModalDesc: 'Sistemde kayıtlı bir Windows Geri Yükleme Noktası bulunamadı. Yama uygulanmadan önce oluşturmak ister misiniz?',
        rpBtnCancel: 'İptal', rpBtnSkip: 'Oluşturmadan Devam Et', rpBtnCreate: 'Oluştur ve Yamayı Uygula',
        msgPermOk: 'Yama uygulandı.',
        msgVgcActive: 'Vanguard Tray (vgtray.exe) açıkken sürücü yüklenemez; vgtray uygulamasını kapatın (vgk aktif kalabilir).',
        msgDriverFailPrefix: 'Kernel sürücü yüklenemedi; Registry geri alındı (Kod: ',
        msgRestoreOk: 'Orijinal sistem sürümü geri yüklendi.',
        msgRestoreErr: 'Kayıtlı yedek dosyası bulunamadı.',
        msgSnapCreated: 'Sistem yedeği kaydedildi.',
        msgSnapAndRpCreated: 'Sistem yedeği ve Windows Geri Yükleme Noktası oluşturuldu.',
        msgSnapDeleted: 'Seçilen yedek kaydı silindi.',
        msgRpCreating: 'Windows Sistem Geri Yükleme Noktası oluşturuluyor...',
        msgRpCreated: 'Windows Sistem Geri Yükleme Noktası oluşturuldu.',
        msgRpFailed: 'Geri Yükleme Noktası oluşturulamadı (Sistem Koruması kapalı olabilir).',
        msgTraceOk: 'Log ve önbellek dosyaları temizlendi.',
        msgCustomSaved: 'Özel sürüm değerleri kaydedildi: ',
        msgReportSending: 'Rapor, seçili .dmp analizi ve dosyalar gönderiliyor...',
        msgReportOk: 'Rapor ve BSOD analiz dökümü iletildi.',
        webhookErr: 'Webhook bağlantısı kurulamadı. İletişim: Discord (papiniz)',
        msgUpToDate: 'Sürüm güncel (v1.3).',
        msgDriverMissing: 'Sürücü dosyası (hyv_early.sys) bulunamadı.',
        msgUpdating: 'Güncelleme indirildi, yeniden başlatılıyor...',
        spLbl_os: 'Sistem & Mimari', spLbl_drv: 'Sürücü & İzinler', spLbl_dbg: 'Analiz Motoru', spLbl_rp: 'Geri Yükleme Noktası', spLbl_net: 'Ağ & Sürüm',
        spChecking: 'Gereksinimler denetleniyor...', spReady: 'Hazır, ana ekran açılıyor...'
    },
)HYVHTML";
    html += R"HYVHTML(
    en: {
        langName: 'English', navDash: 'Dashboard', navBackups: 'Backups', navTrace: 'Cleaner', navAnalyzer: 'BSOD Analyzer', navReport: 'Report', navSettings: 'Settings',
        lblKuser: 'KERNEL', lblReg: 'REGISTRY', lblDrv: 'DRIVER',
        lblSelectProf: 'TARGET VERSION PROFILE', lblCustomCard: 'Custom Build',
        btnPermText: 'APPLY PATCH', lblPermTick: 'Perm Patch', btnRestoreText: 'RESTORE ORIGINAL',
        bakTitle: 'Backups & System Safety',
        bakDesc: 'Create a system backup snapshot or restore a previously saved configuration.',
        btnNewSnap: 'Backup Current State',
        lblRpToggle: 'Automatically create a Windows System Restore Point when creating backups',
        btnCreateRpNow: 'Create Restore Point',
        noBackupsText: 'No snapshots saved yet. Created on first patch or via the button above.',
        btnSnapRestore: 'Restore', btnSnapDelete: 'Delete',
        trTitle: 'Trace & Cache Cleaner',
        trDesc: 'Running services and apps remain untouched; only logs, crash dumps, and temporary caches are removed.',
        trCat1Title: 'APPLICATION & CLIENT LOGS', trCat1Sub: 'AppData, ProgramData, CrashDumps, WER Archives',
        trCat2Title: 'SESSION & METADATA CACHE', trCat2Sub: 'machine.cfg, PrivateSettings, WebCache & Temp',
        trCat3Title: 'SYSTEM TEMPORARY FILES', trCat3Sub: 'User Temp Directories & Stale Lockfiles',
        trCat4Title: 'NETWORK & DNS CACHE REFRESH', trCat4Sub: 'Non-disruptive DNS, ARP & NetBIOS Table Flush',
        btnTraceAction: 'CLEAN ALL TRACES & LOGS',
        anDumpsHdr: 'CRASH DUMPS (.DMP)', btnPickDumps: 'Add .dmp', btnClearDumps: 'Clear',
        btnRunAnalyze: 'ANALYZE', btnSendToRep: 'SEND TO WEBHOOK REPORT',
        anLblRisk: 'RISK / PRIORITY', anLblStop: 'STOP CODE', anLblMod: 'FAULTING MODULE', anLblProc: 'PROCESS / TIME',
        anLblCause: 'ROOT CAUSE', anLblFix: 'REMEDIATION',
        anTabBtn_evidence: 'Evidence & Summary', anTabBtn_stack: 'Call Stack', anTabBtn_mod: 'Modules', anTabBtn_regs: 'Registers', anTabBtn_full: 'Full Report',
        btnCopyRep: 'Copy', btnExportTxt: 'Save .txt', btnPickDumpsRep: '+ Pick .dmp',
        anEmptyHint: 'Select a .dmp file on the left and click "ANALYZE".',
        anAnalyzing: 'Running deep BSOD analysis (dbgeng + cdb + module scan)...',
        anDone: 'BSOD analysis complete.', anErr: 'Dump analysis failed: ',
        anExported: 'Advanced dump report saved: ', anCopied: 'Advanced BSOD report copied to clipboard.',
        repTitle: 'Issue & File Reporting',
        repSub: 'Send a description, selected .dmp dumps, and up to 5 additional files.',
        repAutoReady: 'Auto BSOD Report Ready: Selected .dmp files will be analyzed and attached as HyV_BSOD_Advanced_Report.txt.',
        repAutoEmpty: 'Note: No .dmp selected. Selecting a dump enables automated BSOD analysis.',
        lblNick: 'YOUR DISCORD USERNAME', phNick: 'e.g. papiniz',
        lblErrDesc: 'ISSUE OR ERROR DESCRIPTION', phDesc: 'Describe the issue...',
        lblDumpFiles: 'C:\\WINDOWS\\MINIDUMP & .DMP FILES (SELECTED)', noDumpText: 'No .dmp files found in C:\\Windows\\Minidump or bsoddumps.',
        lblExtraFiles: 'ADDITIONAL FILES (MAX 5)', noExtraText: 'No additional files selected (Max 5 files).',
        btnPickFiles: '+ Select Files', btnClearFiles: 'Clear',
        lblDumpChk: 'Analyze selected .dmp files and attach advanced report to Webhook',
        btnSendRep: 'SEND REPORT & FILES',
        setAudioHdr: 'Audio & System Settings', setVolLbl: 'Background Music Volume',
        setSfxLbl: 'Button Interaction Sound Effects (SFX)', setNetLbl: 'Auto Network & DNS Refresh After Patch',
        btnCheckUpd: 'CHECK FOR UPDATES (v1.3)',
        setCustHdr: 'Custom Build Configuration',
        lblTargetBuild: 'TARGET KERNEL & REGISTRY BUILD NUMBER', lblTargetUbr: 'TARGET UBR (UPDATE BUILD REVISION)',
        btnSaveCust: 'SAVE CUSTOM BUILD VALUES',
        rpModalTitle: 'No System Restore Point Found',
        rpModalDesc: 'No Windows System Restore Point was found on this system. Would you like to create one before applying the patch?',
        rpBtnCancel: 'Cancel', rpBtnSkip: 'Continue Without Creating', rpBtnCreate: 'Create & Apply Patch',
        msgPermOk: 'Patch applied.',
        msgVgcActive: 'Close Vanguard Tray (vgtray.exe) before loading the driver (vgk can remain active).',
        msgDriverFailPrefix: 'Kernel driver failed to load; Registry rolled back (Code: ',
        msgRestoreOk: 'Original system version restored.',
        msgRestoreErr: 'No backup file found.',
        msgSnapCreated: 'Backup snapshot saved.',
        msgSnapAndRpCreated: 'Backup snapshot and Windows Restore Point created.',
        msgSnapDeleted: 'Selected backup snapshot deleted.',
        msgRpCreating: 'Creating Windows System Restore Point...',
        msgRpCreated: 'Windows System Restore Point created.',
        msgRpFailed: 'Failed to create Restore Point (System Protection may be disabled).',
        msgTraceOk: 'Logs and temporary caches cleared.',
        msgCustomSaved: 'Custom build saved: ',
        msgReportSending: 'Analyzing selected dumps and uploading report...',
        msgReportOk: 'Report and BSOD analysis uploaded.',
        webhookErr: 'Webhook request failed. Contact on Discord: papiniz',
        msgUpToDate: 'Up to date (v1.3).',
        msgDriverMissing: 'Driver file (hyv_early.sys) not found.',
        msgUpdating: 'Update downloaded, restarting...',
        spLbl_os: 'OS & Architecture', spLbl_drv: 'Driver & Privileges', spLbl_dbg: 'Analysis Engine', spLbl_rp: 'Restore Point', spLbl_net: 'Network & Version',
        spChecking: 'Checking requirements...', spReady: 'Checks complete, opening workspace...'
    },
)HYVHTML";
    html += R"HYVHTML(
    ru: {
        langName: 'Русский', navDash: 'Панель', navBackups: 'Бэкапы', navTrace: 'Очистка', navAnalyzer: 'BSOD Анализ', navReport: 'Отчет', navSettings: 'Настройки',
        lblKuser: 'KERNEL', lblReg: 'REGISTRY', lblDrv: 'DRIVER',
        lblSelectProf: 'ЦЕЛЕВОЙ ПРОФИЛЬ ВЕРСИИ', lblCustomCard: 'Своя сборка',
        btnPermText: 'ПРИМЕНИТЬ ПАТЧ', lblPermTick: 'Perm Patch', btnRestoreText: 'ВЕРНУТЬ ОРИГИНАЛ',
        bakTitle: 'Резервные копии и защита',
        bakDesc: 'Создайте снимок состояния системы или восстановите сохраненную конфигурацию.',
        btnNewSnap: 'Создать снимок',
        lblRpToggle: 'Автоматически создавать точку восстановления Windows при резервном копировании',
        btnCreateRpNow: 'Создать точку восстановления',
        noBackupsText: 'Сохраненных копий нет. Создаются при первом патче или кнопкой выше.',
        btnSnapRestore: 'Вернуть', btnSnapDelete: 'Удалить',
        trTitle: 'Очистка следов и кэша',
        trDesc: 'Работающие службы и приложения не закрываются; удаляются только логи, дампы и временный кэш.',
        trCat1Title: 'ЛОГИ ПРИЛОЖЕНИЙ И КЛИЕНТА', trCat1Sub: 'AppData, ProgramData, CrashDumps, отчеты WER',
        trCat2Title: 'КЭШ СЕССИЙ И МЕТАДАННЫХ', trCat2Sub: 'machine.cfg, PrivateSettings, WebCache и Temp',
        trCat3Title: 'ВРЕМЕННЫЕ ФАЙЛЫ СИСТЕМЫ', trCat3Sub: 'Папки Temp пользователя и файлы блокировки',
        trCat4Title: 'ОБНОВЛЕНИЕ СЕТИ И DNS', trCat4Sub: 'Безопасная очистка таблиц DNS, ARP и NetBIOS',
        btnTraceAction: 'ОЧИСТИТЬ ВСЕ СЛЕДЫ И ЛОГИ',
        anDumpsHdr: 'ДАМПЫ СБОЕВ (.DMP)', btnPickDumps: 'Добавить .dmp', btnClearDumps: 'Сброс',
        btnRunAnalyze: 'АНАЛИЗ', btnSendToRep: 'ПЕРЕДАТЬ В ОТЧЕТ WEBHOOK',
        anLblRisk: 'РИСК / ПРИОРИТЕТ', anLblStop: 'СТОП-КОД', anLblMod: 'МОДУЛЬ', anLblProc: 'ПРОЦЕСС / ВРЕМЯ',
        anLblCause: 'ПЕРВОПРИЧИНА', anLblFix: 'РЕШЕНИЕ',
        anTabBtn_evidence: 'Сводка и улики', anTabBtn_stack: 'Call Stack', anTabBtn_mod: 'Модули', anTabBtn_regs: 'Registers', anTabBtn_full: 'Полный отчет',
        btnCopyRep: 'Копировать', btnExportTxt: 'Сохранить .txt', btnPickDumpsRep: '+ Выбрать .dmp',
        anEmptyHint: 'Выберите файл .dmp слева и нажмите "АНАЛИЗ".',
        anAnalyzing: 'Выполняется глубокий анализ BSOD (dbgeng + cdb + модули)...',
        anDone: 'Анализ BSOD завершен.', anErr: 'Ошибка анализа дампа: ',
        anExported: 'Расширенный отчет сохранен: ', anCopied: 'Отчет скопирован в буфер обмена.',
        repTitle: 'Отправка отчетов и файлов',
        repSub: 'Отправьте описание, выбранные .dmp (авто-анализ) и до 5 доп. файлов.',
        repAutoReady: 'Авто-отчет BSOD готов: выбранные .dmp будут проанализированы с добавлением HyV_BSOD_Advanced_Report.txt.',
        repAutoEmpty: 'Примечание: файлы .dmp не выбраны. Выберите дамп для авто-анализа.',
        lblNick: 'ВАШ НИКНЕЙМ В DISCORD', phNick: 'Напр.: papiniz',
        lblErrDesc: 'ОПИСАНИЕ ОШИБКИ', phDesc: 'Кратко опишите проблему...',
        lblDumpFiles: 'ФАЙЛЫ C:\\WINDOWS\\MINIDUMP И .DMP (ВЫБРАНО)', noDumpText: 'Файлы .dmp в C:\\Windows\\Minidump или bsoddumps не найдены.',
        lblExtraFiles: 'ДОП. ФАЙЛЫ (МАКС. 5)', noExtraText: 'Дополнительные файлы не выбраны (Макс. 5).',
        btnPickFiles: '+ Выбрать', btnClearFiles: 'Сброс',
        lblDumpChk: 'Анализировать выбранные .dmp и прикрепить расширенный отчет к Webhook',
        btnSendRep: 'ОТПРАВИТЬ ОТЧЕТ И ФАЙЛЫ',
        setAudioHdr: 'Настройки звука и системы', setVolLbl: 'Громкость фоновой музыки',
        setSfxLbl: 'Звуковые эффекты кнопок (SFX)', setNetLbl: 'Авто-обновление DNS после патча',
        btnCheckUpd: 'ПРОВЕРИТЬ ОБНОВЛЕНИЯ (v1.3)',
        setCustHdr: 'Настройка своей сборки',
        lblTargetBuild: 'ЦЕЛЕВОЙ НОМЕР СБОРКИ (BUILD)', lblTargetUbr: 'ЦЕЛЕВОЙ НОМЕР UBR (РЕВИЗИЯ)',
        btnSaveCust: 'СОХРАНИТЬ ПАРАМЕТРЫ СБОРКИ',
        rpModalTitle: 'Точка восстановления не найдена',
        rpModalDesc: 'В системе не обнаружена точка восстановления Windows. Создать её перед применением патча?',
        rpBtnCancel: 'Отмена', rpBtnSkip: 'Продолжить без точки', rpBtnCreate: 'Создать и применить патч',
        msgPermOk: 'Патч применен.',
        msgVgcActive: 'Закройте Vanguard Tray (vgtray.exe) перед загрузкой драйвера (vgk может оставаться активным).',
        msgDriverFailPrefix: 'Ошибка загрузки драйвера; реестр откачен (Код: ',
        msgRestoreOk: 'Оригинальная версия системы восстановлена.',
        msgRestoreErr: 'Файл резервной копии не найден.',
        msgSnapCreated: 'Резервная копия сохранена.',
        msgSnapAndRpCreated: 'Снимок и точка восстановления Windows созданы.',
        msgSnapDeleted: 'Резервная копия удалена.',
        msgRpCreating: 'Создание точки восстановления Windows...',
        msgRpCreated: 'Точка восстановления Windows создана.',
        msgRpFailed: 'Не удалось создать точку восстановления.',
        msgTraceOk: 'Очистка следов и кэша завершена.',
        msgCustomSaved: 'Сборка сохранена: ',
        msgReportSending: 'Анализ дампов и отправка отчета...',
        msgReportOk: 'Отчет и авто-анализ BSOD отправлены.',
        webhookErr: 'Ошибка подключения к Webhook. Контакт: Discord (papiniz)',
        msgUpToDate: 'Актуальная версия (v1.3).',
        msgDriverMissing: 'Файл драйвера (hyv_early.sys) не найден.',
        msgUpdating: 'Обновление скачано, перезапуск...',
        spLbl_os: 'ОС и архитектура', spLbl_drv: 'Драйвер и права', spLbl_dbg: 'Анализатор дампов', spLbl_rp: 'Точка восстановления', spLbl_net: 'Сеть и версия',
        spChecking: 'Проверка требований...', spReady: 'Проверка завершена, запуск...'
    }
};
)HYVHTML";
    html += R"HYVHTML(
function showToast(msg, isErr = false) {
    const box = document.getElementById('toastBox');
    const ic = document.getElementById('toastIcon');
    const tx = document.getElementById('toastText');
    box.style.borderColor = isErr ? 'rgba(248, 113, 113, 0.55)' : 'rgba(56, 189, 248, 0.48)';
    ic.style.background = isErr ? 'rgba(239, 68, 68, 0.2)' : 'rgba(14, 165, 233, 0.2)';
    ic.style.color = isErr ? 'rgb(252, 165, 165)' : 'rgb(125, 211, 252)';
    ic.innerHTML = isErr ? SVG_ALERT : SVG_CHECK;
    tx.innerText = msg;
    box.classList.add('show');
    if (toastTimer) clearTimeout(toastTimer);
    toastTimer = setTimeout(() => box.classList.remove('show'), 3600);
}

function bindDrag(elId) {
    const el = document.getElementById(elId);
    if (!el) return;
    el.addEventListener('mousedown', (e) => {
        if (!e.target.closest('.no-drag')) {
            fetch('/api/drag', { method: 'POST' });
        }
    });
}
bindDrag('topNavbar');
bindDrag('splashDragHdr');

function playSfx() {
    fetch('/api/sfx', { method: 'POST' });
}

function winAction(act) {
    playSfx();
    fetch('/api/' + act, { method: 'POST' });
}

function toggleLangMenu(e) {
    e.stopPropagation();
    playSfx();
    document.getElementById('langDropdown').classList.toggle('open');
}

document.addEventListener('click', () => {
    document.getElementById('langDropdown').classList.remove('open');
});

function syncCheckUi() {
    const pBox = document.getElementById('chkPermBox');
    const pCard = document.getElementById('permToggleCard');
    if (pBox) {
        pBox.classList.toggle('on', permOption);
        pBox.innerHTML = permOption ? SVG_CHECK : '';
    }
    if (pCard) pCard.classList.toggle('active', permOption);

    const rBox = document.getElementById('chkRpBox');
    if (rBox) {
        rBox.classList.toggle('on', autoRestorePoint);
        rBox.innerHTML = autoRestorePoint ? SVG_CHECK : '';
    }

    const dBox = document.getElementById('chkDumpBox');
    if (dBox) {
        dBox.classList.toggle('on', attachDump);
        dBox.innerHTML = attachDump ? SVG_CHECK : '';
    }
}

function setLang(lang) {
    playSfx();
    currentLang = lang;
    const t = i18n[lang];
    document.getElementById('currentLangLabel').innerText = t.langName;

    const ids = [
        'navDash','navBackups','navTrace','navAnalyzer','navReport','navSettings',
        'lblKuser','lblReg','lblDrv',
        'lblSelectProf','lblCustomCard',
        'btnPermText','lblPermTick','btnRestoreText',
        'bakTitle','bakDesc','btnNewSnap','lblRpToggle','btnCreateRpNow',
        'trTitle','trDesc','trCat1Title','trCat1Sub','trCat2Title','trCat2Sub','trCat3Title','trCat3Sub','trCat4Title','trCat4Sub','btnTraceAction',
        'anDumpsHdr','btnPickDumps','btnClearDumps','btnRunAnalyze','btnSendToRep',
        'anLblRisk','anLblStop','anLblMod','anLblProc','anLblCause','anLblFix',
        'anTabBtn_evidence','anTabBtn_stack','anTabBtn_mod','anTabBtn_regs','anTabBtn_full',
        'btnCopyRep','btnExportTxt','btnPickDumpsRep',
        'repTitle','repSub','lblNick','lblErrDesc','lblDumpFiles','lblExtraFiles','btnPickFiles','btnClearFiles','lblDumpChk','btnSendRep',
        'setAudioHdr','setVolLbl','setSfxLbl','setNetLbl','btnCheckUpd','setCustHdr','lblTargetBuild','lblTargetUbr','btnSaveCust',
        'rpModalTitle','rpModalDesc','rpBtnCancel','rpBtnSkip','rpBtnCreate',
        'spLbl_os','spLbl_drv','spLbl_dbg','spLbl_rp','spLbl_net'
    ];
    ids.forEach(id => {
        const el = document.getElementById(id);
        if (el && t[id]) el.innerText = t[id];
    });
    if (lastAnalysis) {
        renderBsodResult(lastAnalysis);
    } else {
        const outEl = document.getElementById('anOutputBox');
        if (outEl) outEl.innerText = t.anEmptyHint;
    }

    document.getElementById('inpDiscordNick').placeholder = t.phNick;
    document.getElementById('inpErrorDesc').placeholder = t.phDesc;

    ['tr', 'en', 'ru'].forEach(k => {
        document.getElementById('langOpt_' + k).classList.toggle('selected', k === lang);
    });
    refreshState();
}

function switchTab(tabId, btnEl) {
    playSfx();
    document.querySelectorAll('.nav-tab').forEach(b => b.classList.remove('active'));
    btnEl.classList.add('active');
    document.querySelectorAll('.tab-view').forEach(v => v.classList.remove('active'));
    document.getElementById('view-' + tabId).classList.add('active');
    refreshState();
}

function selectProfile(p) {
    playSfx();
    selectedProfile = p;
    ['25h2', '24h2', 'win10', 'custom'].forEach(k => {
        document.getElementById('prof_' + k).classList.toggle('selected', k === p);
    });
}

function togglePermOption() {
    playSfx();
    permOption = !permOption;
    syncCheckUi();
}

function toggleRestorePointOpt() {
    playSfx();
    autoRestorePoint = !autoRestorePoint;
    syncCheckUi();
    updateSettings();
}

function doCreateSnapshot() {
    playSfx();
    fetch('/api/backup-create', { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            const t = i18n[currentLang];
            if (d && d.ok) {
                showToast(d.rpCreated ? t.msgSnapAndRpCreated : t.msgSnapCreated);
            } else {
                showToast(t.msgRestoreErr, true);
            }
            refreshState();
        });
}

function doRestoreSnap(fname) {
    playSfx();
    fetch('/api/backup-restore?file=' + encodeURIComponent(fname), { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            showToast(d.ok ? i18n[currentLang].msgRestoreOk : i18n[currentLang].msgRestoreErr, !d.ok);
            refreshState();
        });
}

function doDeleteSnap(fname) {
    playSfx();
    fetch('/api/backup-delete?file=' + encodeURIComponent(fname), { method: 'POST' })
        .then(() => {
            showToast(i18n[currentLang].msgSnapDeleted);
            refreshState();
        });
}

function doCreateRestorePointNow() {
    playSfx();
    showToast(i18n[currentLang].msgRpCreating);
    fetch('/api/restore-point', { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            showToast(d && d.ok ? i18n[currentLang].msgRpCreated : i18n[currentLang].msgRpFailed, !(d && d.ok));
        });
}

function toggleAudioMute() {
    playSfx();
    fetch('/api/audio-toggle', { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            document.getElementById('audioMuteBtn').classList.toggle('muted', d.muted);
        });
}

function onVolumeSlide(val) {
    fetch('/api/volume?val=' + val, { method: 'POST' });
}

function updateSettings() {
    const sfx = document.getElementById('chkSfx').checked ? 1 : 0;
    const net = document.getElementById('chkNet').checked ? 1 : 0;
    const rp = autoRestorePoint ? 1 : 0;
    fetch('/api/settings?sfx=' + sfx + '&net=' + net + '&rp=' + rp, { method: 'POST' });
}

function saveCustomBuild() {
    playSfx();
    const b = document.getElementById('inpCustomBuild').value || 26200;
    const u = document.getElementById('inpCustomUbr').value || 5050;
    document.getElementById('subCustomCard').innerText = b + '.' + u;
    fetch('/api/custom?build=' + b + '&ubr=' + u, { method: 'POST' });
    showToast(i18n[currentLang].msgCustomSaved + b + '.' + u);
}

function executePatchRequest(skipRp) {
    const b = document.getElementById('inpCustomBuild').value || 26200;
    const u = document.getElementById('inpCustomUbr').value || 5050;
    const url = '/api/patch?profile=' + selectedProfile + '&build=' + b + '&ubr=' + u + '&perm=' + (permOption ? 1 : 0) + (skipRp ? '&skiprp=1' : '');
    fetch(url, { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            const t = i18n[currentLang];
            if (d && d.ok) {
                showToast(t.msgPermOk);
            } else if (d && (d.err === 'VGTRAY_ACTIVE' || d.err === 'VGC_ACTIVE')) {
                showToast(t.msgVgcActive, true);
            } else if (d && d.err === 'DRIVER_NOT_FOUND') {
                showToast(t.msgDriverMissing, true);
            } else if (d && d.err === 'DRIVER_EXEC_FAILED') {
                showToast(t.msgDriverFailPrefix + (d.drvErr || 0) + ')', true);
            } else {
                showToast(t.msgDriverFailPrefix + ((d && d.drvErr) || 0) + ')', true);
            }
            refreshState();
        })
        .catch(() => {
            showToast(i18n[currentLang].msgDriverMissing, true);
            refreshState();
        });
}

function doApplyPatch() {
    playSfx();
    fetch('/api/check-restore-point')
        .then(r => r.json())
        .then(rp => {
            if (rp && rp.hasRestorePoint) {
                executePatchRequest(true);
            } else {
                document.getElementById('rpModal').classList.add('open');
            }
        })
        .catch(() => {
            executePatchRequest(true);
        });
}

function resolveRpModal(choice) {
    playSfx();
    document.getElementById('rpModal').classList.remove('open');
    if (choice === 'cancel') return;
    if (choice === 'skip') {
        executePatchRequest(true);
        return;
    }
    if (choice === 'create') {
        showToast(i18n[currentLang].msgRpCreating);
        fetch('/api/restore-point', { method: 'POST' })
            .then(r => r.json())
            .then(d => {
                if (d && d.ok) showToast(i18n[currentLang].msgRpCreated);
                else showToast(i18n[currentLang].msgRpFailed, true);
                executePatchRequest(true);
            })
            .catch(() => {
                executePatchRequest(true);
            });
    }
}

function doRestore() {
    playSfx();
    fetch('/api/restore', { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            showToast(d.ok ? i18n[currentLang].msgRestoreOk : i18n[currentLang].msgRestoreErr, !d.ok);
            refreshState();
        });
}

function doTraceClean() {
    playSfx();
    fetch('/api/trace-clean', { method: 'POST' })
        .then(r => r.json())
        .then(() => {
            showToast(i18n[currentLang].msgTraceOk);
        });
}

function toggleDumpAttach() {
    playSfx();
    attachDump = !attachDump;
    syncCheckUi();
    renderDumpLists();
}

function doPickFiles() {
    playSfx();
    fetch('/api/pick-files', { method: 'POST' })
        .then(() => setTimeout(refreshState, 300));
}

function doClearFiles() {
    playSfx();
    fetch('/api/clear-files', { method: 'POST' })
        .then(() => refreshState());
}

function removeCustomFile(idx) {
    playSfx();
    fetch('/api/remove-file?idx=' + idx, { method: 'POST' })
        .then(() => refreshState());
}

function doPickDumps() {
    playSfx();
    fetch('/api/pick-dumps', { method: 'POST' })
        .then(() => setTimeout(refreshState, 300));
}

function doClearDumps() {
    playSfx();
    selectedDumps.clear();
    hasUserToggledDumps = true;
    activeDumpPath = '';
    fetch('/api/clear-dumps', { method: 'POST' })
        .then(() => refreshState());
}

function toggleDumpSelectIdx(idx, ev) {
    if (ev) ev.stopPropagation();
    playSfx();
    if (idx < 0 || idx >= cachedDumps.length) return;
    const p = cachedDumps[idx].path;
    hasUserToggledDumps = true;
    if (selectedDumps.has(p)) selectedDumps.delete(p);
    else selectedDumps.add(p);
    renderDumpLists();
}

function focusDumpIdx(idx) {
    playSfx();
    if (idx < 0 || idx >= cachedDumps.length) return;
    const p = cachedDumps[idx].path;
    activeDumpPath = p;
    if (!selectedDumps.has(p)) {
        selectedDumps.add(p);
        hasUserToggledDumps = true;
    }
    renderDumpLists();
}

function renderDumpLists() {
    const t = i18n[currentLang];
    const anBox = document.getElementById('analyzerDumpList');
    const dumpBox = document.getElementById('dumpFilesList');
    const badge = document.getElementById('repSelCountBadge');
    const autoTx = document.getElementById('repAutoText');

    const selCount = cachedDumps.filter(x => selectedDumps.has(x.path)).length;
    if (badge) badge.innerText = selCount + ' .dmp';
    if (autoTx) autoTx.innerText = (attachDump && selCount > 0) ? t.repAutoReady : t.repAutoEmpty;

    if (anBox) {
        if (cachedDumps.length > 0) {
            anBox.innerHTML = cachedDumps.map((x, idx) => {
                const isSel = selectedDumps.has(x.path);
                const isFoc = (activeDumpPath === x.path);
                return '<div class="dump-item ' + (isFoc ? 'focused' : '') + '" onclick="focusDumpIdx(' + idx + ')">' +
                    '<div class="dump-chk ' + (isSel ? 'on' : '') + '" onclick="toggleDumpSelectIdx(' + idx + ', event)">' + (isSel ? SVG_CHECK : '') + '</div>' +
                    '<div class="dump-meta">' +
                        '<div class="dump-name-row">' +
                            '<span class="dump-fname" title="' + escHtml(x.path) + '">' + escHtml(x.name) + '</span>' +
                            '<span class="dump-tag">' + escHtml(x.source || 'Minidump') + '</span>' +
                        '</div>' +
                        '<div class="dump-sub">' + x.kb + ' KB | ' + escHtml(x.mtime || '-') + '</div>' +
                    '</div>' +
                '</div>';
            }).join('');
        } else {
            anBox.innerHTML = '<div style="font-size:11.5px;color:rgb(148,163,184);padding:8px;">' + escHtml(t.noDumpText) + '</div>';
        }
    }

    if (dumpBox) {
        if (cachedDumps.length > 0) {
            dumpBox.innerHTML = cachedDumps.map((x, idx) => {
                const isSel = selectedDumps.has(x.path);
                return '<div class="file-chip" style="cursor:pointer;" onclick="toggleDumpSelectIdx(' + idx + ', event)">' +
                    '<span style="display:flex;align-items:center;gap:6px;min-width:0;">' +
                        '<span class="dump-chk ' + (isSel ? 'on' : '') + '" style="width:13px;height:13px;">' + (isSel ? SVG_CHECK : '') + '</span>' +
                        '<span style="overflow:hidden;text-overflow:ellipsis;white-space:nowrap;">' + escHtml(x.name) + ' [' + escHtml(x.source || '') + ']</span>' +
                    '</span>' +
                    '<span style="opacity:0.65;flex-shrink:0;">' + x.kb + ' KB</span>' +
                '</div>';
            }).join('');
        } else {
            dumpBox.innerHTML = '<div>' + escHtml(t.noDumpText) + '</div>';
        }
    }
}
)HYVHTML";
    html += R"HYVHTML(
function getActiveOrSelectedDumpPath() {
    if (activeDumpPath && cachedDumps.some(x => x.path === activeDumpPath)) return activeDumpPath;
    for (const x of cachedDumps) {
        if (selectedDumps.has(x.path)) return x.path;
    }
    return cachedDumps.length > 0 ? cachedDumps[0].path : '';
}

function doAnalyzeSelectedDump() {
    playSfx();
    const target = getActiveOrSelectedDumpPath();
    if (!target) {
        showToast(i18n[currentLang].noDumpText, true);
        return;
    }
    activeDumpPath = target;
    if (!selectedDumps.has(target)) {
        selectedDumps.add(target);
        hasUserToggledDumps = true;
    }
    renderDumpLists();
    document.getElementById('anOutputBox').innerText = i18n[currentLang].anAnalyzing;
    fetch('/api/bsod-analyze?path=' + encodeURIComponent(target), { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            if (!d || !d.ok) {
                const err = (d && d.err) ? d.err : 'Unknown error';
                document.getElementById('anOutputBox').innerText = err;
                showToast(i18n[currentLang].anErr + err, true);
                return;
            }
            lastAnalysis = d;
            renderBsodResult(d);
            showToast(i18n[currentLang].anDone);
        })
        .catch(() => {
            showToast(i18n[currentLang].anErr + 'HTTP error', true);
        });
}

function renderBsodResult(d) {
    if (!d) return;
    const prioEl = document.getElementById('anPrioVal');
    const barEl = document.getElementById('anScoreBar');
    const riskCard = document.getElementById('anRiskCard');
    const riskTxt = (currentLang === 'tr') ? d.riskTr : ((currentLang === 'ru') ? d.riskRu : d.riskEn);
    const colMap = { P0: '#ef4444', P1: '#f97316', P2: '#f59e0b', P3: '#38bdf8' };
    const col = colMap[d.priority] || '#38bdf8';

    prioEl.innerText = d.priority + ' | ' + riskTxt + ' (' + d.riskScore + '/100)';
    prioEl.style.color = col;
    barEl.style.width = Math.max(8, Math.min(100, d.riskScore || 0)) + '%';
    barEl.style.backgroundColor = col;
    riskCard.style.borderColor = col + '66';

    document.getElementById('anStopVal').innerText = d.bugcheckHex || '--';
    document.getElementById('anStopSub').innerText = d.bugcheckName || '--';
    const modMain = d.faultingModule || d.faultingImage || '--';
    document.getElementById('anModVal').innerText = modMain;
    document.getElementById('anModSub').innerText = d.faultingSymbol || d.followupName || '--';
    document.getElementById('anProcVal').innerText = d.processName || '--';
    document.getElementById('anTimeSub').innerText = (d.dumpTime || '-') + ' | Build ' + (d.osBuild || '-');

    const cause = (currentLang === 'tr') ? d.causeTr : ((currentLang === 'ru') ? d.causeRu : d.causeEn);
    const fix = (currentLang === 'tr') ? d.fixTr : ((currentLang === 'ru') ? d.fixRu : d.fixEn);
    document.getElementById('anCauseText').innerText = cause || '-';
    document.getElementById('anFixText').innerText = fix || '-';

    renderAnTabContent();
}

function switchAnSubtab(tabKey, el) {
    playSfx();
    currentAnTab = tabKey;
    document.querySelectorAll('.bsod-subtab-btns .bsod-subtab').forEach(b => b.classList.remove('active'));
    if (el) el.classList.add('active');
    renderAnTabContent();
}

function renderAnTabContent() {
    const box = document.getElementById('anOutputBox');
    if (!lastAnalysis) {
        box.innerText = i18n[currentLang].anEmptyHint;
        return;
    }
    const d = lastAnalysis;
    if (currentAnTab === 'evidence') {
        const ev = (currentLang === 'tr') ? d.evidenceTr : ((currentLang === 'ru') ? d.evidenceRu : d.evidenceEn);
        let lines = [];
        if (ev) lines.push(ev);
        if (d.argsSummary) lines.push('[BUGCHECK PARAMS] ' + d.argsSummary);
        if (d.faultingImage || d.followupName) {
            lines.push('[IMAGE / FOLLOWUP] Image: ' + (d.faultingImage || '-') + ' | Followup: ' + (d.followupName || '-'));
        }
        if (d.exceptionCode || d.memoryAddr) {
            lines.push('[EXCEPTION / ADDR] ' + (d.exceptionCode || '-') + ' @ ' + (d.memoryAddr || '-'));
        }
        if (d.thirdPartyDrivers) lines.push('[3RD-PARTY LOADED] ' + d.thirdPartyDrivers);
        if (d.unloadedDrivers) lines.push('[UNLOADED] ' + d.unloadedDrivers);
        if (d.stackScan) lines.push('\n[KERNEL STACK POINTERS]\n' + d.stackScan);
        if (d.cdbSummary) lines.push('\n[WINDBG / CDB !ANALYZE -V]\n' + d.cdbSummary);
        box.innerText = lines.join('\n') || '-';
    } else if (currentAnTab === 'stack') {
        box.innerText = d.stack || '(No call stack frames captured)';
    } else if (currentAnTab === 'mod') {
        let modOut = '';
        if (d.thirdPartyDrivers) modOut += '[NON-INBOX / 3RD-PARTY DRIVERS]\n' + d.thirdPartyDrivers + '\n\n';
        modOut += '[UNLOADED MODULES]\n' + (d.unloaded || '(None)') +
                  '\n\n[LOADED MODULES]\n' + (d.modules || '(None)');
        box.innerText = modOut;
    } else if (currentAnTab === 'regs') {
        box.innerText = d.registers || '(No trap registers captured)';
    } else {
        box.innerText = d.fullReport || '';
    }
}

function copyCurrentBsod() {
    playSfx();
    if (!lastAnalysis || !lastAnalysis.fullReport) return;
    navigator.clipboard.writeText(lastAnalysis.fullReport).then(() => {
        showToast(i18n[currentLang].anCopied);
    });
}

function exportCurrentBsod() {
    playSfx();
    const target = getActiveOrSelectedDumpPath();
    if (!target) return;
    fetch('/api/bsod-export?path=' + encodeURIComponent(target), { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            if (d && d.ok) showToast(i18n[currentLang].anExported + d.savedPath);
            else showToast(i18n[currentLang].anErr + 'Export failed', true);
        });
}

function sendAnalyzedToReport() {
    playSfx();
    if (activeDumpPath && !selectedDumps.has(activeDumpPath)) {
        selectedDumps.add(activeDumpPath);
        hasUserToggledDumps = true;
    }
    attachDump = true;
    syncCheckUi();
    const descEl = document.getElementById('inpErrorDesc');
    if (descEl && !descEl.value.trim() && lastAnalysis && lastAnalysis.ok) {
        descEl.value = 'BSOD ' + lastAnalysis.bugcheckHex + ' (' + lastAnalysis.bugcheckName + ') - ' + (lastAnalysis.faultingModule || lastAnalysis.faultingImage) + ' [' + lastAnalysis.priority + ']';
    }
    const repBtn = document.getElementById('tabBtnReport');
    if (repBtn) switchTab('report', repBtn);
}

function doSendReport() {
    playSfx();
    const nick = encodeURIComponent(document.getElementById('inpDiscordNick').value.trim());
    const desc = encodeURIComponent(document.getElementById('inpErrorDesc').value.trim());
    const selList = cachedDumps.filter(x => selectedDumps.has(x.path)).map(x => x.path);
    const dumpsParam = encodeURIComponent(selList.join('|'));
    showToast(i18n[currentLang].msgReportSending);

    fetch('/api/report?nick=' + nick + '&desc=' + desc + '&dump=' + (attachDump ? 1 : 0) + '&dumps=' + dumpsParam, { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            if (d.ok) {
                showToast(i18n[currentLang].msgReportOk);
            } else {
                showToast(i18n[currentLang].webhookErr, true);
            }
        })
        .catch(() => {
            showToast(i18n[currentLang].webhookErr, true);
        });
}

function doCheckUpdate() {
    playSfx();
    fetch('/api/update-now', { method: 'POST' })
        .then(r => r.json())
        .then(d => {
            showToast(d.updated ? i18n[currentLang].msgUpdating : i18n[currentLang].msgUpToDate);
        });
}

function refreshState() {
    fetch('/api/state')
        .then(r => r.json())
        .then(d => {
            document.getElementById('valKernelBuild').innerText = d.kernelBuild;
            document.getElementById('valRegBuild').innerText = d.regBuild + '.' + d.regUbr;
            if (typeof d.autoRestorePoint === 'boolean') {
                autoRestorePoint = d.autoRestorePoint;
                syncCheckUi();
            }

            const drvBox = document.getElementById('valDrvState');
            const drvIcon = document.getElementById('valDrvIcon');
            const drvSub = document.getElementById('valDrvSub');
            if (drvBox) {
                if (d.driverFound) {
                    drvBox.innerText = 'hyv_early.sys';
                    drvBox.style.color = 'rgb(52,211,153)';
                    if (drvIcon) drvIcon.innerHTML = '<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="rgb(52,211,153)" stroke-width="1.75" stroke-linejoin="round"><polygon points="12 2 20 7 20 17 12 22 4 17 4 7" fill="rgb(52,211,153)" fill-opacity="0.16"/><polygon points="12 7 16 9.5 16 14.5 12 17 8 14.5 8 9.5"/></svg>';
                } else {
                    drvBox.innerText = 'hyv_early.sys (' + (currentLang === 'tr' ? 'Eksik' : (currentLang === 'ru' ? 'Отсутствует' : 'Missing')) + ')';
                    drvBox.style.color = '#ef4444';
                    if (drvIcon) drvIcon.innerHTML = '<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="#ef4444" stroke-width="1.75" stroke-linejoin="round"><polygon points="12 2 20 7 20 17 12 22 4 17 4 7" fill="#ef4444" fill-opacity="0.14"/><path d="M9 9l6 6M15 9l-6 6"/></svg>';
                }
            }
            if (drvSub) {
                const hvciLbl = d.hvciEnabled ? (currentLang === 'tr' ? 'HVCI: AÇIK' : (currentLang === 'ru' ? 'HVCI: ВКЛ' : 'HVCI: ON'))
                                              : (currentLang === 'tr' ? 'HVCI: KAPALI' : (currentLang === 'ru' ? 'HVCI: ВЫКЛ' : 'HVCI: OFF'));
                let subTxt = hvciLbl + (d.testSigning ? ' | TestSign' : '');
                const otherConfs = (d.conflicts || []).filter(x => x.toLowerCase() !== 'vgk');
                const warnItems = [];
                if (d.vgtrayActive) warnItems.push('vgtray.exe');
                for (const c of otherConfs) warnItems.push(c);
                if (warnItems.length > 0) {
                    const actLbl = currentLang === 'tr' ? 'Aktif' : (currentLang === 'ru' ? 'Активно' : 'Active');
                    subTxt += ' | ' + actLbl + ': ' + warnItems.join(', ');
                }
                drvSub.innerText = subTxt;
                drvSub.style.color = (warnItems.length > 0) ? '#f59e0b' : 'rgba(148,163,184,0.92)';
            }

            cachedDumps = Array.isArray(d.dumps) ? d.dumps : [];
            const validSet = new Set(cachedDumps.map(x => x.path));
            for (const p of Array.from(selectedDumps)) {
                if (!validSet.has(p)) selectedDumps.delete(p);
            }
            if (!hasUserToggledDumps && cachedDumps.length > 0 && selectedDumps.size === 0) {
                selectedDumps.add(cachedDumps[0].path);
            }
            if (!activeDumpPath && cachedDumps.length > 0) {
                activeDumpPath = cachedDumps[0].path;
            }
            renderDumpLists();

            const custBox = document.getElementById('customFilesList');
            if (d.customFiles && d.customFiles.length > 0) {
                custBox.innerHTML = d.customFiles.map((x, idx) =>
                    '<div class="file-chip"><span>' + escHtml(x.name) + ' (' + x.kb + ' KB)</span><span class="file-chip-rm" onclick="removeCustomFile(' + idx + ')">' + SVG_CLOSE + '</span></div>'
                ).join('');
            } else {
                custBox.innerHTML = '<div>' + escHtml(i18n[currentLang].noExtraText) + '</div>';
            }

            const bakBox = document.getElementById('backupsListContainer');
            if (bakBox) {
                if (d.backups && d.backups.length > 0) {
                    const t = i18n[currentLang];
                    bakBox.innerHTML = d.backups.map(b =>
                        '<div class="backup-row">' +
                            '<div class="backup-meta">' +
                                '<span class="backup-title">' + escHtml(b.label) + '</span>' +
                                '<span class="backup-sub">Kernel: ' + b.kb + ' | Reg: ' + b.rb + '.' + b.ubr + ' (' + escHtml(b.dv) + ') | ' + escHtml(b.date) + '</span>' +
                            '</div>' +
                            '<div style="display:flex;gap:8px;">' +
                                '<button class="btn-action btn-primary" style="height:30px;padding:0 12px;font-size:11.5px;border-radius:7px;" onclick="doRestoreSnap(\'' + escHtml(b.file) + '\')">' + t.btnSnapRestore + '</button>' +
                                '<button class="btn-action btn-secondary" style="height:30px;padding:0 10px;font-size:11.5px;border-radius:7px;color:rgb(248,113,113);" onclick="doDeleteSnap(\'' + escHtml(b.file) + '\')">' + t.btnSnapDelete + '</button>' +
                            '</div>' +
                        '</div>'
                    ).join('');
                } else {
                    bakBox.innerHTML = '<div style="font-size:12.5px;color:rgb(148,163,184);padding:12px;">' + escHtml(i18n[currentLang].noBackupsText) + '</div>';
                }
            }
        });
}
)HYVHTML";
    html += R"HYVHTML(
const canvas = document.getElementById('spaceCanvas');
const ctx = canvas.getContext('2d');
let stars = [];
let logicalW = window.innerWidth || 400;
let logicalH = window.innerHeight || 400;
let currentDpr = Math.max(1, window.devicePixelRatio || 1);

function seedStars(count) {
    stars = [];
    for (let i = 0; i < count; i++) {
        stars.push({
            x: Math.random() * logicalW,
            y: Math.random() * logicalH,
            z: Math.random() * 1.35 + 0.25,
            r: Math.random() * 1.15 + 0.3,
            phase: Math.random() * Math.PI * 2
        });
    }
}

function syncCanvasDimensions(reseedAll) {
    const w = window.innerWidth || 400;
    const h = window.innerHeight || 400;
    const dpr = Math.max(1, window.devicePixelRatio || 1);
    const changed = (w !== logicalW || h !== logicalH || dpr !== currentDpr);
    if (!changed && !reseedAll && canvas.width === Math.round(w * dpr)) return;
    const prevW = logicalW || w;
    const prevH = logicalH || h;
    logicalW = w;
    logicalH = h;
    currentDpr = dpr;
    canvas.width = Math.round(w * dpr);
    canvas.height = Math.round(h * dpr);
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
    if (reseedAll || stars.length === 0) {
        seedStars(160);
    } else if (prevW > 0 && prevH > 0) {
        const sx = w / prevW;
        const sy = h / prevH;
        for (let s of stars) {
            s.x *= sx;
            s.y *= sy;
        }
    }
}

window.addEventListener('resize', () => syncCanvasDimensions(false));
syncCanvasDimensions(true);

function renderSpace() {
    syncCanvasDimensions(false);
    ctx.fillStyle = 'rgb(5, 7, 11)';
    ctx.fillRect(0, 0, logicalW, logicalH);

    const g1 = ctx.createRadialGradient(logicalW * 0.22, logicalH * 0.16, 12, logicalW * 0.22, logicalH * 0.16, Math.max(320, logicalW * 0.42));
    g1.addColorStop(0, 'rgba(14, 165, 233, 0.055)');
    g1.addColorStop(1, 'rgba(5, 7, 11, 0)');
    ctx.fillStyle = g1;
    ctx.fillRect(0, 0, logicalW, logicalH);

    for (let s of stars) {
        s.y -= s.z * 0.2;
        s.phase += 0.02;
        if (s.y < 0) {
            s.y = logicalH;
            s.x = Math.random() * logicalW;
        }
        const alpha = 0.24 + 0.46 * Math.abs(Math.sin(s.phase));
        ctx.beginPath();
        ctx.arc(s.x, s.y, s.r, 0, Math.PI * 2);
        ctx.fillStyle = 'rgba(226, 238, 255, ' + alpha.toFixed(2) + ')';
        ctx.fill();
    }
    requestAnimationFrame(renderSpace);
}

function setChamberStep(idx, key, status, valText, noteText) {
    const row = document.getElementById('spRow_' + key);
    const val = document.getElementById('spVal_' + key);
    const slot = document.getElementById('roundSlot_' + idx);
    const cap = document.getElementById('chRound_' + idx);
    const primer = document.getElementById('chPrimer_' + idx);
    const drum = document.getElementById('revolverDrumGroup');
    const counter = document.getElementById('chamberCounter');
    const note = document.getElementById('splashStatusText');

    if (row) {
        row.classList.remove('active', 'ok', 'warn');
        if (status) row.classList.add(status);
    }
    if (val && typeof valText === 'string') val.innerText = valText;
    if (note && noteText) note.innerText = noteText;

    if (slot) {
        slot.classList.remove('loading', 'ok', 'warn');
        if (status === 'active') slot.classList.add('loading');
        else if (status === 'ok' || status === 'warn') slot.classList.add(status);
    }
    if (drum) {
        drum.style.transform = 'rotate(' + ((idx + 1) * 72) + 'deg)';
    }
    if (status === 'ok' || status === 'warn') {
        if (cap) cap.classList.add('loaded');
        if (primer) primer.setAttribute('fill', status === 'ok' ? '#34d399' : '#f59e0b');
        if (counter) counter.innerText = '0' + (idx + 1) + ' / 05';
    }
}

function waitMs(ms) {
    return new Promise(res => setTimeout(res, ms));
}

async function enterMainWorkspace() {
    const splash = document.getElementById('splashOverlay');
    const shell = document.getElementById('appShell');
    if (splash) splash.classList.add('fade-out');
    await waitMs(170);
    try { await fetch('/api/enter-main', { method: 'POST' }); } catch (e) {}
    const t0 = Date.now();
    while ((window.innerWidth < 950 || window.innerHeight < 600) && (Date.now() - t0) < 620) {
        await waitMs(25);
    }
    syncCanvasDimensions(true);
    if (splash) splash.style.display = 'none';
    if (shell) {
        shell.style.display = 'flex';
        refreshState();
        requestAnimationFrame(() => shell.classList.add('visible'));
    }
    setInterval(refreshState, 4000);
}

async function runSplashPreflight() {
    const t = i18n[currentLang];
    let pf = null;
    try {
        const res = await fetch('/api/preflight');
        pf = await res.json();
    } catch (e) {}

    if (pf && pf.ok) {
        setChamberStep(0, 'os', 'active', '...', t.spLbl_os);
        await waitMs(95);
        setChamberStep(0, 'os', 'ok', pf.kernelBuild + ' (' + pf.osArch + ')');

        await waitMs(75);
        setChamberStep(1, 'drv', 'active', '...', t.spLbl_drv);
        await waitMs(95);
        setChamberStep(1, 'drv', pf.driverFound ? 'ok' : 'warn', pf.driverFound ? (pf.isAdmin ? 'Admin | Ready' : 'Ready') : 'Missing');

        await waitMs(75);
        setChamberStep(2, 'dbg', 'active', '...', t.spLbl_dbg);
        await waitMs(95);
        const engTxt = (pf.dbgengReady ? 'dbgeng' : '-') + ' / ' + (pf.cdbReady ? 'cdb' : '-');
        setChamberStep(2, 'dbg', (pf.dbgengReady || pf.cdbReady) ? 'ok' : 'warn', engTxt);

        await waitMs(75);
        setChamberStep(3, 'rp', 'active', '...', t.spLbl_rp);
        await waitMs(95);
        setChamberStep(3, 'rp', pf.hasRestorePoint ? 'ok' : 'warn', pf.hasRestorePoint ? 'Mevcut' : 'Yok');

        await waitMs(75);
        setChamberStep(4, 'net', 'active', '...', t.spLbl_net);
        await waitMs(95);
        const netTxt = pf.internetOk ? ('Online | v' + pf.version) : ('Offline | v' + pf.version);
        setChamberStep(4, 'net', pf.internetOk ? 'ok' : 'warn', netTxt, t.spReady);
    } else {
        const keys = ['os', 'drv', 'dbg', 'rp', 'net'];
        keys.forEach((k, i) => setChamberStep(i, k, 'warn', 'Offline'));
    }
    await waitMs(220);
    await enterMainWorkspace();
}

syncCheckUi();
document.getElementById('anOutputBox').innerText = i18n[currentLang].anEmptyHint;
renderSpace();
runSplashPreflight();
</script>
</body>
</html>)HYVHTML";
    return html;
}

std::string url_decode(const std::string& in) {
    std::string out;
    for (size_t i = 0; i < in.length(); ++i) {
        if (in[i] == '%' && i + 2 < in.length()) {
            char hex[3] = { in[i + 1], in[i + 2], 0 };
            out += static_cast<char>(std::strtol(hex, nullptr, 16));
            i += 2;
        } else if (in[i] == '+') {
            out += ' ';
        } else {
            out += in[i];
        }
    }
    return out;
}

std::string get_query_param(const std::string& query, const std::string& key) {
    std::string k = key + "=";
    size_t pos = query.find(k);
    if (pos == std::string::npos) return "";
    size_t start = pos + k.length();
    size_t end = query.find('&', start);
    std::string raw = (end == std::string::npos) ? query.substr(start) : query.substr(start, end - start);
    return url_decode(raw);
}

void handle_http_client(SOCKET clientSock) {
    char buf[16384] = {0};
    int recvd = recv(clientSock, buf, sizeof(buf) - 1, 0);
    if (recvd <= 0) {
        closesocket(clientSock);
        return;
    }

    std::string req(buf, recvd);
    size_t sp1 = req.find(' ');
    size_t sp2 = (sp1 != std::string::npos) ? req.find(' ', sp1 + 1) : std::string::npos;
    std::string fullUri = (sp1 != std::string::npos && sp2 != std::string::npos) ? req.substr(sp1 + 1, sp2 - sp1 - 1) : "/";

    std::string path = fullUri;
    std::string query = "";
    size_t qPos = fullUri.find('?');
    if (qPos != std::string::npos) {
        path = fullUri.substr(0, qPos);
        query = fullUri.substr(qPos + 1);
    }

    if (path == "/logo.png") {
        const void* pngPtr = nullptr;
        DWORD pngSize = 0;
        if (get_rcdata_bytes(RES_ID_LOGO, pngPtr, pngSize)) {
            std::ostringstream hdr;
            hdr << "HTTP/1.1 200 OK\r\n"
                << "Content-Type: image/png\r\n"
                << "Content-Length: " << pngSize << "\r\n"
                << "Cache-Control: public, max-age=86400\r\n"
                << "Connection: close\r\n\r\n";
            std::string hStr = hdr.str();
            send(clientSock, hStr.c_str(), static_cast<int>(hStr.size()), 0);
            send(clientSock, reinterpret_cast<const char*>(pngPtr), static_cast<int>(pngSize), 0);
            closesocket(clientSock);
            return;
        }
    }

    std::string contentType = "application/json; charset=utf-8";
    std::string respBody = "{\"ok\":true}";

    if (path == "/") {
        contentType = "text/html; charset=utf-8";
        respBody = build_ui_html();
    } else if (path == "/api/drag") {
        PostMessageA(g_hWnd, WM_HYV_DRAG, 0, 0);
    } else if (path == "/api/minimize") {
        PostMessageA(g_hWnd, WM_HYV_MINIMIZE, 0, 0);
    } else if (path == "/api/close") {
        PostMessageA(g_hWnd, WM_HYV_CLOSE, 0, 0);
    } else if (path == "/api/sfx") {
        if (g_sfx_enabled) {
            PostMessageA(g_hWnd, WM_HYV_SFX, 0, 0);
        }
    } else if (path == "/api/audio-toggle") {
        g_audio_muted = !g_audio_muted;
        respBody = std::string("{\"muted\":") + (g_audio_muted ? "true" : "false") + "}";
    } else if (path == "/api/volume") {
        std::string v = get_query_param(query, "val");
        if (!v.empty()) {
            g_user_volume = std::clamp(std::atoi(v.c_str()), 0, 100);
            g_audio_muted = (g_user_volume == 0);
        }
    } else if (path == "/api/settings") {
        g_sfx_enabled = (get_query_param(query, "sfx") != "0");
        g_auto_net_shield = (get_query_param(query, "net") != "0");
        g_auto_restore_point = (get_query_param(query, "rp") == "1");
    } else if (path == "/api/custom") {
        g_custom_build = static_cast<uint32_t>(std::strtoul(get_query_param(query, "build").c_str(), nullptr, 10));
        g_custom_ubr = static_cast<uint32_t>(std::strtoul(get_query_param(query, "ubr").c_str(), nullptr, 10));
    } else if (path == "/api/preflight") {
        uint32_t kb = read_nt_build_number();
        uint32_t rb = read_registry_build();
        uint32_t ru = read_registry_ubr();
        std::string dv = read_registry_display_version();
        std::string drvPath = get_app_dir() + "hyv_early.sys";
        bool drvFound = is_driver_file_present(drvPath);
        bool ciEn = false, testSign = false, hvciEn = false;
        query_system_ci_flags(ciEn, testSign, hvciEn);
        auto conflicts = list_conflicting_active_drivers();
        bool dbgengOk = is_dbgeng_available();
        bool cdbOk = is_cdb_available();
        bool hasRp = has_windows_restore_point();
        bool internetOk = check_internet_connectivity(1800);
        if (internetOk) {
            std::string body = http_fetch_string(GITHUB_VERSION_RAW_URL);
            while (!body.empty() && (body.back() == '\r' || body.back() == '\n' || body.back() == ' ')) body.pop_back();
            if (!body.empty() && body.size() < 24) {
                g_remote_version = body;
                g_update_available = is_remote_version_newer(body, HYV_VERSION_STR);
            }
        }
        SYSTEM_INFO si;
        GetNativeSystemInfo(&si);
        bool isX64 = (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 ||
                      si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM64);
        std::ostringstream pf;
        pf << "{\"ok\":true"
           << ",\"version\":\"" << HYV_VERSION_STR << "\""
           << ",\"kernelBuild\":" << kb
           << ",\"regBuild\":" << rb
           << ",\"regUbr\":" << ru
           << ",\"dispVer\":\"" << json_escape(dv) << "\""
           << ",\"osArch\":\"" << (isX64 ? "x64" : "x86") << "\""
           << ",\"isAdmin\":" << (IsUserAnAdmin() ? "true" : "false")
           << ",\"driverFound\":" << (drvFound ? "true" : "false")
           << ",\"hvciEnabled\":" << (hvciEn ? "true" : "false")
           << ",\"testSigning\":" << (testSign ? "true" : "false")
           << ",\"dbgengReady\":" << (dbgengOk ? "true" : "false")
           << ",\"cdbReady\":" << (cdbOk ? "true" : "false")
           << ",\"hasRestorePoint\":" << (hasRp ? "true" : "false")
           << ",\"internetOk\":" << (internetOk ? "true" : "false")
           << ",\"updateAvailable\":" << (g_update_available ? "true" : "false")
           << ",\"remoteVersion\":\"" << json_escape(g_remote_version) << "\""
           << ",\"conflicts\":[";
        for (size_t ci = 0; ci < conflicts.size(); ++ci) {
            if (ci > 0) pf << ",";
            pf << "\"" << json_escape(conflicts[ci]) << "\"";
        }
        pf << "]}";
        respBody = pf.str();
    } else if (path == "/api/enter-main") {
        PostMessageA(g_hWnd, WM_HYV_ENTER_MAIN, 0, 0);
        respBody = "{\"ok\":true}";
    } else if (path == "/api/check-restore-point") {
        std::string latestDesc;
        bool hasRp = has_windows_restore_point(&latestDesc);
        respBody = std::string("{\"hasRestorePoint\":") + (hasRp ? "true" : "false") +
                   ",\"latestDesc\":\"" + json_escape(latestDesc) + "\"" +
                   ",\"autoRestorePoint\":" + (g_auto_restore_point.load() ? "true" : "false") + "}";
    } else if (path == "/api/patch") {
        std::string prof = get_query_param(query, "profile");
        uint32_t cb = static_cast<uint32_t>(std::strtoul(get_query_param(query, "build").c_str(), nullptr, 10));
        uint32_t cu = static_cast<uint32_t>(std::strtoul(get_query_param(query, "ubr").c_str(), nullptr, 10));
        bool permMode = (get_query_param(query, "perm") == "1");
        bool skipRp = (get_query_param(query, "skiprp") == "1");
        int res = apply_profile_patch(prof, cb, cu, permMode, skipRp);
        if (res == 0) {
            respBody = "{\"ok\":true}";
        } else if (res == 1) {
            respBody = "{\"ok\":false,\"err\":\"DRIVER_NOT_FOUND\"}";
        } else if (res == 2) {
            respBody = "{\"ok\":false,\"err\":\"VGTRAY_ACTIVE\"}";
        } else if (res == 4) {
            respBody = "{\"ok\":false,\"err\":\"DRIVER_BLOCKED_HVCI\",\"drvErr\":" + std::to_string(g_last_driver_err.load()) + "}";
        } else if (res == 5) {
            respBody = "{\"ok\":false,\"err\":\"DRIVER_UNSIGNED_OR_EXPIRED\",\"drvErr\":" + std::to_string(g_last_driver_err.load()) + "}";
        } else if (res == 3) {
            respBody = "{\"ok\":false,\"err\":\"DRIVER_EXEC_FAILED\",\"drvErr\":" + std::to_string(g_last_driver_err.load()) + "}";
        } else {
            respBody = "{\"ok\":false,\"err\":\"FAILED\"}";
        }
    } else if (path == "/api/restore") {
        bool ok = restore_original_system();
        respBody = std::string("{\"ok\":") + (ok ? "true" : "false") + "}";
    } else if (path == "/api/backup-create") {
        bool rpCreated = false;
        bool ok = create_manual_snapshot(&rpCreated);
        respBody = std::string("{\"ok\":") + (ok ? "true" : "false") +
                   ",\"rpCreated\":" + (rpCreated ? "true" : "false") + "}";
    } else if (path == "/api/backup-restore") {
        std::string f = get_query_param(query, "file");
        bool ok = restore_named_snapshot(f);
        respBody = std::string("{\"ok\":") + (ok ? "true" : "false") + "}";
    } else if (path == "/api/backup-delete") {
        std::string f = get_query_param(query, "file");
        bool ok = delete_named_snapshot(f);
        respBody = std::string("{\"ok\":") + (ok ? "true" : "false") + "}";
    } else if (path == "/api/restore-point") {
        bool ok = create_windows_restore_point();
        respBody = std::string("{\"ok\":") + (ok ? "true" : "false") + "}";
    } else if (path == "/api/trace-clean") {
        int cleaned = run_native_trace_cleaner();
        respBody = "{\"ok\":true,\"cleaned\":" + std::to_string(cleaned) + "}";
    } else if (path == "/api/pick-files") {
        SendMessageA(g_hWnd, WM_HYV_PICKFILES, 0, 0);
        respBody = "{\"ok\":true}";
    } else if (path == "/api/clear-files") {
        std::lock_guard<std::mutex> lock(g_files_mutex);
        g_custom_files.clear();
        respBody = "{\"ok\":true}";
    } else if (path == "/api/remove-file") {
        int idx = std::atoi(get_query_param(query, "idx").c_str());
        std::lock_guard<std::mutex> lock(g_files_mutex);
        if (idx >= 0 && static_cast<size_t>(idx) < g_custom_files.size()) {
            g_custom_files.erase(g_custom_files.begin() + idx);
        }
        respBody = "{\"ok\":true}";
    } else if (path == "/api/pick-dumps") {
        SendMessageA(g_hWnd, WM_HYV_PICKDUMPS, 0, 0);
        respBody = "{\"ok\":true}";
    } else if (path == "/api/clear-dumps") {
        std::lock_guard<std::mutex> lock(g_files_mutex);
        g_custom_dumps.clear();
        respBody = "{\"ok\":true}";
    } else if (path == "/api/bsod-analyze") {
        std::string target = get_query_param(query, "path");
        if (target.empty()) {
            auto dumps = scan_minidump_files();
            if (!dumps.empty()) target = dumps[0].full_path;
        }
        BsodAnalysisResult ar = analyze_bsod_dump(target);
        if (!ar.valid) {
            respBody = "{\"ok\":false,\"err\":\"" + json_escape(ar.error_msg) + "\"}";
        } else {
            std::ostringstream ajs;
            ajs << "{\"ok\":true"
                << ",\"fileName\":\"" << json_escape(ar.file_name) << "\""
                << ",\"dumpFormat\":\"" << json_escape(ar.dump_format) << "\""
                << ",\"dumpTime\":\"" << json_escape(ar.dump_time_str) << "\""
                << ",\"osBuild\":" << ar.os_build
                << ",\"cpuCount\":" << ar.cpu_count
                << ",\"bugcheckHex\":\"" << json_escape(ar.bugcheck_hex) << "\""
                << ",\"bugcheckName\":\"" << json_escape(ar.bugcheck_name) << "\""
                << ",\"faultingModule\":\"" << json_escape(ar.faulting_module) << "\""
                << ",\"faultingImage\":\"" << json_escape(ar.faulting_image) << "\""
                << ",\"faultingSymbol\":\"" << json_escape(ar.faulting_symbol) << "\""
                << ",\"followupName\":\"" << json_escape(ar.followup_name) << "\""
                << ",\"processName\":\"" << json_escape(ar.process_name) << "\""
                << ",\"failureBucket\":\"" << json_escape(ar.failure_bucket) << "\""
                << ",\"exceptionCode\":\"" << json_escape(ar.exception_code_str) << "\""
                << ",\"memoryAddr\":\"" << json_escape(ar.memory_addr_str) << "\""
                << ",\"argsSummary\":\"" << json_escape(ar.args_summary) << "\""
                << ",\"thirdPartyDrivers\":\"" << json_escape(ar.third_party_drivers_csv) << "\""
                << ",\"unloadedDrivers\":\"" << json_escape(ar.unloaded_drivers_csv) << "\""
                << ",\"priority\":\"" << json_escape(ar.priority) << "\""
                << ",\"riskScore\":" << ar.risk_score
                << ",\"riskTr\":\"" << json_escape(ar.risk_level_tr) << "\""
                << ",\"riskEn\":\"" << json_escape(ar.risk_level_en) << "\""
                << ",\"riskRu\":\"" << json_escape(ar.risk_level_ru) << "\""
                << ",\"evidenceTr\":\"" << json_escape(ar.evidence_tr) << "\""
                << ",\"evidenceEn\":\"" << json_escape(ar.evidence_en) << "\""
                << ",\"evidenceRu\":\"" << json_escape(ar.evidence_ru) << "\""
                << ",\"causeTr\":\"" << json_escape(ar.cause_tr) << "\""
                << ",\"causeEn\":\"" << json_escape(ar.cause_en) << "\""
                << ",\"causeRu\":\"" << json_escape(ar.cause_ru) << "\""
                << ",\"fixTr\":\"" << json_escape(ar.fix_tr) << "\""
                << ",\"fixEn\":\"" << json_escape(ar.fix_en) << "\""
                << ",\"fixRu\":\"" << json_escape(ar.fix_ru) << "\""
                << ",\"registers\":\"" << json_escape(ar.registers_text) << "\""
                << ",\"stack\":\"" << json_escape(ar.stack_text) << "\""
                << ",\"stackScan\":\"" << json_escape(ar.stack_scan_text) << "\""
                << ",\"modules\":\"" << json_escape(ar.modules_text) << "\""
                << ",\"unloaded\":\"" << json_escape(ar.unloaded_text) << "\""
                << ",\"cdbSummary\":\"" << json_escape(ar.cdb_summary_text) << "\""
                << ",\"fullReport\":\"" << json_escape(ar.full_report) << "\"}";
            respBody = ajs.str();
        }
    } else if (path == "/api/bsod-export") {
        std::string target = get_query_param(query, "path");
        if (target.empty()) {
            auto dumps = scan_minidump_files();
            if (!dumps.empty()) target = dumps[0].full_path;
        }
        BsodAnalysisResult ar = analyze_bsod_dump(target);
        std::string saved = export_bsod_report_to_file(ar);
        if (!saved.empty()) {
            respBody = "{\"ok\":true,\"savedPath\":\"" + json_escape(saved) + "\"}";
        } else {
            respBody = "{\"ok\":false}";
        }
    } else if (path == "/api/report") {
        std::string nick = get_query_param(query, "nick");
        std::string desc = get_query_param(query, "desc");
        bool attach = (get_query_param(query, "dump") == "1");
        std::string dumpsRaw = get_query_param(query, "dumps");
        std::vector<std::string> selectedDumps;
        size_t pos = 0;
        while (pos < dumpsRaw.size()) {
            size_t sep = dumpsRaw.find('|', pos);
            std::string item = (sep == std::string::npos) ? dumpsRaw.substr(pos) : dumpsRaw.substr(pos, sep - pos);
            if (!item.empty()) selectedDumps.push_back(item);
            if (sep == std::string::npos) break;
            pos = sep + 1;
        }
        std::string webhook = resolve_github_webhook_url();
        std::string errStatus;
        int analyzedCount = 0;
        bool ok = send_discord_multipart_report(webhook, nick, desc, attach, selectedDumps, errStatus, &analyzedCount);
        respBody = std::string("{\"ok\":") + (ok ? "true" : "false") +
                   ",\"status\":\"" + errStatus + "\",\"analyzedCount\":" + std::to_string(analyzedCount) + "}";
    } else if (path == "/api/update-now") {
        check_github_update_async();
        if (g_update_available) {
            bool updated = perform_self_update();
            respBody = std::string("{\"ok\":true,\"updated\":") + (updated ? "true" : "false") + "}";
        } else {
            respBody = "{\"ok\":true,\"updated\":false}";
        }
    } else if (path == "/api/state") {
        uint32_t kb = read_nt_build_number();
        uint32_t rb = read_registry_build();
        uint32_t ru = read_registry_ubr();
        std::string dv = read_registry_display_version();
        std::string drvPath = get_app_dir() + "hyv_early.sys";
        bool drvFound = is_driver_file_present(drvPath);
        LONG trustErr = TRUST_E_NOSIGNATURE;
        bool drvSigned = drvFound && verify_driver_authenticode_status(drvPath, trustErr);
        bool ciEn = false, testSign = false, hvciEn = false;
        query_system_ci_flags(ciEn, testSign, hvciEn);
        auto conflicts = list_conflicting_active_drivers();
        bool vgtrayActive = is_process_running_ci("vgtray.exe");
        bool fixedPresent = is_driver_file_present(get_app_dir() + "driver\\hyv_early_fixed.sys");
        auto dumps = scan_minidump_files();
        auto backups = list_backup_snapshots();

        std::ostringstream oss;
        oss << "{\"kernelBuild\":" << kb
            << ",\"regBuild\":" << rb
            << ",\"regUbr\":" << ru
            << ",\"dispVer\":\"" << json_escape(dv) << "\""
            << ",\"driverFound\":" << (drvFound ? "true" : "false")
            << ",\"driverSigned\":" << (drvSigned ? "true" : "false")
            << ",\"driverExpiredOrInvalid\":" << ((drvFound && !drvSigned) ? "true" : "false")
            << ",\"driverTrustErr\":" << static_cast<uint32_t>(trustErr)
            << ",\"hvciEnabled\":" << (hvciEn ? "true" : "false")
            << ",\"testSigning\":" << (testSign ? "true" : "false")
            << ",\"fixedDriverPresent\":" << (fixedPresent ? "true" : "false")
            << ",\"vgtrayActive\":" << (vgtrayActive ? "true" : "false")
            << ",\"conflicts\":[";
        for (size_t ci = 0; ci < conflicts.size(); ++ci) {
            if (ci > 0) oss << ",";
            oss << "\"" << json_escape(conflicts[ci]) << "\"";
        }
        oss << "]"
            << ",\"lastDriverErr\":" << g_last_driver_err.load()
            << ",\"autoRestorePoint\":" << (g_auto_restore_point.load() ? "true" : "false")
            << ",\"updateAvailable\":" << (g_update_available ? "true" : "false")
            << ",\"remoteVersion\":\"" << json_escape(g_remote_version) << "\""
            << ",\"dumps\":[";
        for (size_t i = 0; i < dumps.size() && i < 20; ++i) {
            if (i > 0) oss << ",";
            oss << "{\"name\":\"" << json_escape(dumps[i].name) << "\""
                << ",\"path\":\"" << json_escape(dumps[i].full_path) << "\""
                << ",\"source\":\"" << json_escape(dumps[i].source_tag) << "\""
                << ",\"mtime\":\"" << json_escape(dumps[i].mtime_str) << "\""
                << ",\"kb\":" << (dumps[i].size_bytes / 1024) << "}";
        }
        oss << "],\"customFiles\":[";
        {
            std::lock_guard<std::mutex> lock(g_files_mutex);
            for (size_t i = 0; i < g_custom_files.size(); ++i) {
                if (i > 0) oss << ",";
                oss << "{\"name\":\"" << json_escape(g_custom_files[i].name) << "\",\"kb\":" << (g_custom_files[i].size_bytes / 1024) << "}";
            }
        }
        oss << "],\"backups\":[";
        for (size_t i = 0; i < backups.size(); ++i) {
            if (i > 0) oss << ",";
            oss << "{\"file\":\"" << json_escape(backups[i].file_name) << "\""
                << ",\"label\":\"" << json_escape(backups[i].label) << "\""
                << ",\"date\":\"" << json_escape(backups[i].created_at) << "\""
                << ",\"kb\":" << backups[i].kernel_build
                << ",\"rb\":" << backups[i].reg_build
                << ",\"ubr\":" << backups[i].ubr
                << ",\"dv\":\"" << json_escape(backups[i].disp_ver) << "\"}";
        }
        oss << "]}";
        respBody = oss.str();
    }

    std::ostringstream hdr;
    hdr << "HTTP/1.1 200 OK\r\n"
        << "Content-Type: " << contentType << "\r\n"
        << "Content-Length: " << respBody.size() << "\r\n"
        << "Cache-Control: no-cache\r\n"
        << "Connection: close\r\n\r\n";

    std::string headerStr = hdr.str();
    send(clientSock, headerStr.c_str(), static_cast<int>(headerStr.size()), 0);
    send(clientSock, respBody.c_str(), static_cast<int>(respBody.size()), 0);
    closesocket(clientSock);
}

void start_local_http_server() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET srv = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = 0;

    bind(srv, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    int addrLen = sizeof(addr);
    getsockname(srv, reinterpret_cast<sockaddr*>(&addr), &addrLen);
    g_http_port = ntohs(addr.sin_port);

    listen(srv, SOMAXCONN);

    std::thread([srv]() {
        while (true) {
            SOCKET client = accept(srv, nullptr, nullptr);
            if (client == INVALID_SOCKET) break;
            std::thread(handle_http_client, client).detach();
        }
    }).detach();
}

struct ControllerCompletedHandler : ICoreWebView2CreateCoreWebView2ControllerCompletedHandler {
    ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl vtbl;
    ULONG refCount = 1;

    static HRESULT STDMETHODCALLTYPE QueryInterfaceImpl(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* This, REFIID, void** ppv) {
        *ppv = This;
        return S_OK;
    }
    static ULONG STDMETHODCALLTYPE AddRefImpl(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* This) {
        return ++static_cast<ControllerCompletedHandler*>(This)->refCount;
    }
    static ULONG STDMETHODCALLTYPE ReleaseImpl(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* This) {
        ULONG r = --static_cast<ControllerCompletedHandler*>(This)->refCount;
        if (r == 0) delete static_cast<ControllerCompletedHandler*>(This);
        return r;
    }
    static HRESULT STDMETHODCALLTYPE InvokeImpl(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*, HRESULT result, ICoreWebView2Controller* controller) {
        if (SUCCEEDED(result) && controller) {
            g_controller = controller;
            g_controller->lpVtbl->AddRef(g_controller);
            g_controller->lpVtbl->get_CoreWebView2(g_controller, &g_webview);

            RECT rc;
            GetClientRect(g_hWnd, &rc);
            g_controller->lpVtbl->put_Bounds(g_controller, rc);
            g_controller->lpVtbl->put_IsVisible(g_controller, TRUE);

            if (g_webview) {
                ICoreWebView2Settings* settings = nullptr;
                if (SUCCEEDED(g_webview->lpVtbl->get_Settings(g_webview, &settings)) && settings) {
                    settings->lpVtbl->put_AreDefaultContextMenusEnabled(settings, FALSE);
                    settings->lpVtbl->put_IsStatusBarEnabled(settings, FALSE);
                    settings->lpVtbl->put_AreDevToolsEnabled(settings, FALSE);
                    settings->lpVtbl->Release(settings);
                }

                wchar_t urlBuf[128];
                swprintf_s(urlBuf, L"http://127.0.0.1:%u/", g_http_port);
                g_webview->lpVtbl->Navigate(g_webview, urlBuf);
            }
        }
        return S_OK;
    }

    ControllerCompletedHandler() {
        vtbl.QueryInterface = QueryInterfaceImpl;
        vtbl.AddRef = AddRefImpl;
        vtbl.Release = ReleaseImpl;
        vtbl.Invoke = InvokeImpl;
        lpVtbl = &vtbl;
    }
};

struct EnvCompletedHandler : ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler {
    ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandlerVtbl vtbl;
    ULONG refCount = 1;

    static HRESULT STDMETHODCALLTYPE QueryInterfaceImpl(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* This, REFIID, void** ppv) {
        *ppv = This;
        return S_OK;
    }
    static ULONG STDMETHODCALLTYPE AddRefImpl(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* This) {
        return ++static_cast<EnvCompletedHandler*>(This)->refCount;
    }
    static ULONG STDMETHODCALLTYPE ReleaseImpl(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* This) {
        ULONG r = --static_cast<EnvCompletedHandler*>(This)->refCount;
        if (r == 0) delete static_cast<EnvCompletedHandler*>(This);
        return r;
    }
    static HRESULT STDMETHODCALLTYPE InvokeImpl(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*, HRESULT result, ICoreWebView2Environment* env) {
        if (SUCCEEDED(result) && env) {
            auto* ctrlHandler = new ControllerCompletedHandler();
            env->lpVtbl->CreateCoreWebView2Controller(env, g_hWnd, ctrlHandler);
        }
        return S_OK;
    }

    EnvCompletedHandler() {
        vtbl.QueryInterface = QueryInterfaceImpl;
        vtbl.AddRef = AddRefImpl;
        vtbl.Release = ReleaseImpl;
        vtbl.Invoke = InvokeImpl;
        lpVtbl = &vtbl;
    }
};

void init_webview2_in_window(HWND hWnd) {
    wchar_t tempPath[MAX_PATH] = {0};
    GetTempPathW(MAX_PATH, tempPath);
    std::wstring userDataDir = std::wstring(tempPath) + L"HyV_WebView2_Data";

    std::string loaderPath = get_runtime_res_dir() + "WebView2Loader.dll";
    HMODULE hLoader = LoadLibraryA(loaderPath.c_str());
    if (!hLoader) {
        std::string localLoader = get_app_dir() + "WebView2Loader.dll";
        hLoader = LoadLibraryA(localLoader.c_str());
    }
    if (!hLoader) {
        hLoader = LoadLibraryA("WebView2Loader.dll");
    }
    if (hLoader) {
        auto fnCreate = reinterpret_cast<PFN_CreateCoreWebView2EnvironmentWithOptions>(
            GetProcAddress(hLoader, "CreateCoreWebView2EnvironmentWithOptions")
        );
        if (fnCreate) {
            auto* envHandler = new EnvCompletedHandler();
            fnCreate(nullptr, userDataDir.c_str(), nullptr, envHandler);
            return;
        }
    }

    HKEY hKey = nullptr;
    wchar_t versionStr[128] = {0};
    DWORD sz = sizeof(versionStr);
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\WOW6432Node\\Microsoft\\EdgeUpdate\\Clients\\{F3017226-FE2A-4295-8BDF-00C3A9A7E4C5}", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegQueryValueExW(hKey, L"pv", nullptr, nullptr, reinterpret_cast<LPBYTE>(versionStr), &sz);
        RegCloseKey(hKey);
    }
    if (versionStr[0] != 0) {
        std::wstring ebPath = std::wstring(L"C:\\Program Files (x86)\\Microsoft\\EdgeWebView\\Application\\") + versionStr + L"\\EBWebView\\x64\\EmbeddedBrowserWebView.dll";
        HMODULE hEb = LoadLibraryW(ebPath.c_str());
        if (hEb) {
            typedef HRESULT (STDAPICALLTYPE *PFN_CreateWebViewEnvironmentWithOptionsInternal)(
                bool, int, PCWSTR, void*, ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*
            );
            auto fnInternal = reinterpret_cast<PFN_CreateWebViewEnvironmentWithOptionsInternal>(
                GetProcAddress(hEb, "CreateWebViewEnvironmentWithOptionsInternal")
            );
            if (fnInternal) {
                auto* envHandler = new EnvCompletedHandler();
                fnInternal(true, 0, userDataDir.c_str(), nullptr, envHandler);
            }
        }
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            SetTimer(hWnd, 1, 30, nullptr);
            return 0;

        case WM_SIZE:
            if (g_controller) {
                RECT rc;
                GetClientRect(hWnd, &rc);
                g_controller->lpVtbl->put_Bounds(g_controller, rc);
            }
            return 0;

        case WM_TIMER:
            if (wParam == 1) {
                update_audio_fade();
            } else if (wParam == 2 && g_animating_resize) {
                DWORD elapsed = GetTickCount() - g_anim_start_tick;
                double t = static_cast<double>(elapsed) / static_cast<double>(HYV_ANIM_DURATION_MS);
                if (t > 1.0) t = 1.0;
                double inv = 1.0 - t;
                double ease = 1.0 - (inv * inv * inv);

                int curW = HYV_SPLASH_W + static_cast<int>((HYV_MAIN_W - HYV_SPLASH_W) * ease + 0.5);
                int curH = HYV_SPLASH_H + static_cast<int>((HYV_MAIN_H - HYV_SPLASH_H) * ease + 0.5);

                HMONITOR hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
                MONITORINFO mi;
                mi.cbSize = sizeof(mi);
                int areaX = 0, areaY = 0;
                int areaW = GetSystemMetrics(SM_CXSCREEN);
                int areaH = GetSystemMetrics(SM_CYSCREEN);
                if (GetMonitorInfoA(hMon, &mi)) {
                    areaX = mi.rcWork.left;
                    areaY = mi.rcWork.top;
                    areaW = mi.rcWork.right - mi.rcWork.left;
                    areaH = mi.rcWork.bottom - mi.rcWork.top;
                }
                int curX = areaX + (areaW - curW) / 2;
                int curY = areaY + (areaH - curH) / 2;
                SetWindowPos(hWnd, nullptr, curX, curY, curW, curH, SWP_NOZORDER | SWP_NOACTIVATE);
                if (g_controller) {
                    RECT rc;
                    GetClientRect(hWnd, &rc);
                    g_controller->lpVtbl->put_Bounds(g_controller, rc);
                }

                if (t >= 1.0) {
                    KillTimer(hWnd, 2);
                    g_animating_resize = false;
                    g_is_main_mode = true;
                }
            }
            return 0;

        case WM_HYV_ENTER_MAIN:
            if (!g_is_main_mode && !g_animating_resize) {
                g_animating_resize = true;
                g_anim_start_tick = GetTickCount();
                SetTimer(hWnd, 2, 12, nullptr);
            }
            return 0;

        case MM_MCINOTIFY:
            if (wParam == MCI_NOTIFY_SUCCESSFUL) {
                mciSendStringA("seek hyv_bgm to start", nullptr, 0, nullptr);
                mciSendStringA("play hyv_bgm notify", nullptr, 0, hWnd);
            }
            return 0;

        case WM_HYV_DRAG:
            ReleaseCapture();
            SendMessageA(hWnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
            return 0;

        case WM_HYV_MINIMIZE:
            ShowWindow(hWnd, SW_MINIMIZE);
            return 0;

        case WM_HYV_CLOSE:
            DestroyWindow(hWnd);
            return 0;

        case WM_HYV_SFX: {
            char modeBuf[64] = {0};
            mciSendStringA("status hyv_sfx mode", modeBuf, sizeof(modeBuf), nullptr);
            if (std::strcmp(modeBuf, "playing") != 0) {
                mciSendStringA("seek hyv_sfx to start", nullptr, 0, nullptr);
                mciSendStringA("play hyv_sfx", nullptr, 0, nullptr);
            }
            return 0;
        }

        case WM_HYV_PICKFILES:
            pick_additional_files_dialog();
            return 0;

        case WM_HYV_PICKDUMPS:
            pick_custom_dumps_dialog();
            return 0;

        case WM_DESTROY:
            KillTimer(hWnd, 1);
            KillTimer(hWnd, 2);
            mciSendStringA("close hyv_bgm", nullptr, 0, nullptr);
            mciSendStringA("close hyv_sfx", nullptr, 0, nullptr);
            if (g_controller) {
                g_controller->lpVtbl->Close(g_controller);
                g_controller->lpVtbl->Release(g_controller);
                g_controller = nullptr;
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    if (!ensure_uac_admin()) {
        return 0;
    }

    SetProcessDPIAware();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    save_original_backup();
    init_onefile_resources();
    start_local_http_server();

    HICON hAppIcon = LoadIconA(hInstance, MAKEINTRESOURCEA(1));

    WNDCLASSEXA wc = { sizeof(WNDCLASSEXA) };
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hIcon = hAppIcon;
    wc.hIconSm = hAppIcon;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(5, 7, 11));
    wc.lpszClassName = "HyVWebView2WindowClass";
    RegisterClassExA(&wc);

    int winW = HYV_SPLASH_W;
    int winH = HYV_SPLASH_H;
    int scrW = GetSystemMetrics(SM_CXSCREEN);
    int scrH = GetSystemMetrics(SM_CYSCREEN);

    g_hWnd = CreateWindowExA(
        WS_EX_APPWINDOW,
        wc.lpszClassName,
        "HideYourVersion (HyV) v1.3",
        WS_POPUP | WS_VISIBLE | WS_MINIMIZEBOX | WS_SYSMENU,
        (scrW - winW) / 2,
        (scrH - winH) / 2,
        winW,
        winH,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (HMODULE hDwm = LoadLibraryA("dwmapi.dll")) {
        typedef HRESULT (WINAPI *PFN_DwmSetWindowAttribute)(HWND, DWORD, LPCVOID, DWORD);
        auto fnDwmAttr = reinterpret_cast<PFN_DwmSetWindowAttribute>(GetProcAddress(hDwm, "DwmSetWindowAttribute"));
        if (fnDwmAttr) {
            DWORD cornerPref = 2; // DWMWCP_ROUND
            fnDwmAttr(g_hWnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &cornerPref, sizeof(cornerPref));
        }
        FreeLibrary(hDwm);
    }

    if (hAppIcon) {
        SendMessageA(g_hWnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(hAppIcon));
        SendMessageA(g_hWnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(hAppIcon));
    }

    ShowWindow(g_hWnd, nCmdShow);
    UpdateWindow(g_hWnd);

    init_audio_engine(g_hWnd);
    init_webview2_in_window(g_hWnd);

    std::thread(check_github_update_async).detach();

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    CoUninitialize();
    return 0;
}

