// Developed by Wei Shuai(cpuwolf @gmail.com), January 2026.
#include <windows.h>
#include <tchar.h>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

#pragma comment(lib, "version.lib")
#pragma comment(lib, "advapi32.lib")

    // Helper to convert wstring to lowercase for loose comparison
    std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), ::towlower);
    return s;
}

// Helper to get Company Name from a driver file (.sys)
std::wstring GetDriverCompany(const std::wstring& driverName) {
    wchar_t sysDir[MAX_PATH];
    GetSystemDirectoryW(sysDir, MAX_PATH);
    
    std::wstring fullPath = std::wstring(sysDir) + L"\\drivers\\" + driverName + L".sys";
    
    // Check if file exists
    DWORD dwHandle;
    DWORD dwSize = GetFileVersionInfoSizeW(fullPath.c_str(), &dwHandle);
    if (dwSize == 0) return L"File Not Found";

    std::vector<BYTE> verData(dwSize);
    if (!GetFileVersionInfoW(fullPath.c_str(), 0, dwSize, verData.data())) {
        return L"Access Denied/Read Error";
    }

    struct LANGANDCODEPAGE {
        WORD wLanguage;
        WORD wCodePage;
    } *lpTranslate;
    UINT cbTranslate;

    // Read the list of languages and code pages
    if (VerQueryValueW(verData.data(), L"\\VarFileInfo\\Translation", (LPVOID*)&lpTranslate, &cbTranslate)) {
        // Read the file description for each language and code page
        for (unsigned int i = 0; i < (cbTranslate / sizeof(struct LANGANDCODEPAGE)); i++) {
            wchar_t subBlock[50];
            _swprintf(subBlock, L"\\StringFileInfo\\%04x%04x\\CompanyName", 
                      lpTranslate[i].wLanguage, lpTranslate[i].wCodePage);

            void* lpBuffer;
            UINT dwBytes;
            if (VerQueryValueW(verData.data(), subBlock, &lpBuffer, &dwBytes)) {
                return std::wstring((wchar_t*)lpBuffer);
            }
        }
    }
    return L"Unknown";
}

// Parse REG_MULTI_SZ (Registry strings separated by nulls)
std::vector<std::wstring> ParseMultiSz(const std::vector<BYTE>& buffer) {
    std::vector<std::wstring> result;
    const wchar_t* p = reinterpret_cast<const wchar_t*>(buffer.data());
    
    // Safety check: ensure buffer ends with double null if valid
    while (p < reinterpret_cast<const wchar_t*>(buffer.data() + buffer.size()) && *p) {
        std::wstring s(p);
        if (!s.empty()) result.push_back(s);
        p += s.length() + 1;
    }
    return result;
}

void CheckFilters(HKEY hClassKey, const std::wstring& valName) {
    DWORD type, size;
    if (RegQueryValueExW(hClassKey, valName.c_str(), NULL, &type, NULL, &size) == ERROR_SUCCESS) {
        std::vector<BYTE> buffer(size);
        RegQueryValueExW(hClassKey, valName.c_str(), NULL, &type, buffer.data(), &size);

        if (type == REG_MULTI_SZ) {
            auto filters = ParseMultiSz(buffer);
            for (const auto& filter : filters) {
                std::wstring company = GetDriverCompany(filter);
                
                // Print finding
                std::wcout << L"    Filter: " << filter << L".sys" << std::endl;
                
                bool isMicrosoft = (company.find(L"Microsoft") != std::wstring::npos);
                
                if (!isMicrosoft && company != L"File Not Found") {
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_INTENSITY);
                    std::wcout << L"    [!] THIRD PARTY: " << company << std::endl;
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
                } else {
                    std::wcout << L"    Company: " << company << std::endl;
                }
            }
        }
    }
}

int main() {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Class", 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        std::wcout << L"Error: Run as Administrator to access Registry." << std::endl;
        return 1;
    }

    std::wcout << L"Scanning for USB/HID Filter Drivers..." << std::endl;
    
    DWORD index = 0;
    wchar_t subKeyName[256];
    DWORD subKeyLen = 256;

    while (RegEnumKeyExW(hKey, index++, subKeyName, &subKeyLen, NULL, NULL, NULL, NULL) == ERROR_SUCCESS) {
        HKEY hSubKey;
        if (RegOpenKeyExW(hKey, subKeyName, 0, KEY_READ, &hSubKey) == ERROR_SUCCESS) {
            
            // Read Class Name
            wchar_t classBuffer[256] = {0};
            DWORD bufSize = sizeof(classBuffer);
            RegQueryValueExW(hSubKey, L"Class", NULL, NULL, (LPBYTE)classBuffer, &bufSize);
            std::wstring className = classBuffer;

            // Read Class Desc
            wchar_t descBuffer[256] = {0};
            bufSize = sizeof(descBuffer);
            RegQueryValueExW(hSubKey, L"ClassDesc", NULL, NULL, (LPBYTE)descBuffer, &bufSize);
            std::wstring classDesc = descBuffer;

            // Check if it is USB or HID
            std::wstring combined = ToLower(className) + L" " + ToLower(classDesc);
            if (combined.find(L"usb") != std::wstring::npos || combined.find(L"hid") != std::wstring::npos) {
                
                // Check if filters exist before printing headers
                DWORD dummy;
                bool hasUpper = RegQueryValueExW(hSubKey, L"UpperFilters", NULL, NULL, NULL, &dummy) == ERROR_SUCCESS;
                bool hasLower = RegQueryValueExW(hSubKey, L"LowerFilters", NULL, NULL, NULL, &dummy) == ERROR_SUCCESS;

                if (hasUpper || hasLower) {
                    std::wcout << L"------------------------------------------------" << std::endl;
                    std::wcout << L"Class: " << className << L" (" << classDesc << L")" << std::endl;
                    
                    if (hasUpper) {
                        std::wcout << L"  [UpperFilters]" << std::endl;
                        CheckFilters(hSubKey, L"UpperFilters");
                    }
                    if (hasLower) {
                        std::wcout << L"  [LowerFilters]" << std::endl;
                        CheckFilters(hSubKey, L"LowerFilters");
                    }
                }
            }
            RegCloseKey(hSubKey);
        }
        subKeyLen = 256; // Reset for next loop
    }

    RegCloseKey(hKey);
    std::wcout << L"\nScan Complete." << std::endl;
    system("pause");
    return 0;
}