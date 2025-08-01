#include "SensorManager.h"
#include <Windows.h>
#include <Wbemidl.h>
#include <comdef.h>
#pragma comment(lib, "wbemuuid.lib")

// Helper function to convert BSTR to std::string
std::string bstr_to_str(BSTR bstr) {
    _bstr_t b(bstr, false);
    return std::string(b);
}

// Main function to list all sensors
std::vector<SensorData> SensorManager::listSensors() {
    std::vector<SensorData> sensors;
    HRESULT hr = CoInitializeEx(0, COINIT_MULTITHREADED);
    if (FAILED(hr)) return sensors;

    IWbemLocator* pLoc = nullptr;
    hr = CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID*)&pLoc);
    if (FAILED(hr)) {
        CoUninitialize();
        return sensors;
    }

    IWbemServices* pSvc = nullptr;
    BSTR ns_root_wmi = SysAllocString(L"ROOT\\WMI");
    BSTR ns_root_cimv2 = SysAllocString(L"ROOT\\CIMV2");

    // Connect to ROOT\\WMI for Thermal sensors
    hr = pLoc->ConnectServer(ns_root_wmi, nullptr, nullptr, nullptr, 0, nullptr, nullptr, &pSvc);
    if (SUCCEEDED(hr)) {
        // --- Query for CPU Temperature ---
        IEnumWbemClassObject* pEnumerator = nullptr;
        BSTR query_temp = SysAllocString(L"SELECT * FROM MSAcpi_ThermalZoneTemperature");
        BSTR wql = SysAllocString(L"WQL");
        hr = pSvc->ExecQuery(wql, query_temp, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &pEnumerator);

        if (SUCCEEDED(hr)) {
            IWbemClassObject* pClassObj = nullptr;
            ULONG uReturn = 0;
            while (pEnumerator->Next(WBEM_INFINITE, 1, &pClassObj, &uReturn) == S_OK) {
                VARIANT vtProp;
                VariantInit(&vtProp);
                hr = pClassObj->Get(L"CurrentTemperature", 0, &vtProp, nullptr, nullptr);
                if (SUCCEEDED(hr) && (vtProp.vt == VT_UINT || vtProp.vt == VT_UI4)) {
                    double tempC = ((double)vtProp.uintVal / 10.0) - 273.15;
                    sensors.push_back({
                        "thermal_cpu", "thermal", "CurrentTemperature", "CPU Temp",
                        tempC, "°C",
                        tempC > 85.0 ? SensorStatus::CRITICAL : SensorStatus::OK,
                        "WMI (MSAcpi_ThermalZoneTemperature)",
                        std::chrono::system_clock::now()
                        });
                }
                VariantClear(&vtProp);
                pClassObj->Release();
            }
            pEnumerator->Release();
        }
        SysFreeString(query_temp);
        SysFreeString(wql);
        pSvc->Release(); // Release service pointer for this namespace
    }

    // Connect to ROOT\\CIMV2 for Battery sensors
    hr = pLoc->ConnectServer(ns_root_cimv2, nullptr, nullptr, nullptr, 0, nullptr, nullptr, &pSvc);
    if (SUCCEEDED(hr)) {
        // --- Query for Battery Status ---
        IEnumWbemClassObject* pEnumerator = nullptr;
        BSTR query_battery = SysAllocString(L"SELECT * FROM Win32_Battery");
        BSTR wql = SysAllocString(L"WQL");
        hr = pSvc->ExecQuery(wql, query_battery, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &pEnumerator);

        if (SUCCEEDED(hr)) {
            IWbemClassObject* pClassObj = nullptr;
            ULONG uReturn = 0;
            while (pEnumerator->Next(WBEM_INFINITE, 1, &pClassObj, &uReturn) == S_OK) {
                VARIANT vtCharge, vtStatus, vtName;
                VariantInit(&vtCharge);
                VariantInit(&vtStatus);
                VariantInit(&vtName);

                pClassObj->Get(L"EstimatedChargeRemaining", 0, &vtCharge, 0, 0);
                pClassObj->Get(L"BatteryStatus", 0, &vtStatus, 0, 0);
                pClassObj->Get(L"Name", 0, &vtName, 0, 0);

                if (vtCharge.vt == VT_UI1) { // Charge is BYTE (unsigned char)
                    sensors.push_back({
                        "battery_charge", "power", "EstimatedChargeRemaining", bstr_to_str(vtName.bstrVal),
                        (double)vtCharge.bVal, "%",
                        (double)vtCharge.bVal < 20.0 ? SensorStatus::WARN : SensorStatus::OK,
                        "WMI (Win32_Battery)",
                        std::chrono::system_clock::now()
                        });
                }
                VariantClear(&vtCharge);
                VariantClear(&vtStatus);
                VariantClear(&vtName);
                pClassObj->Release();
            }
            pEnumerator->Release();
        }
        SysFreeString(query_battery);
        SysFreeString(wql);
        pSvc->Release(); // Release service pointer for this namespace
    }

    SysFreeString(ns_root_wmi);
    SysFreeString(ns_root_cimv2);
    pLoc->Release();
    CoUninitialize();

    return sensors;
}