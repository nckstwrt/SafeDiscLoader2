#include "version.h"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        
        // Some games unload this DLL while its code is still in use, which crashes
        // them on exit, so keep it loaded until the process is gone
        HMODULE pinned;
        GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                           reinterpret_cast<LPCSTR>(&DllMain), &pinned);

        //DisableThreadLibraryCalls(hModule);
        //CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Load, hModule, NULL, NULL);
        
        Load(hModule);
        break;
    case DLL_PROCESS_DETACH:
        // FreeLibrary(version_dll);
        break;
    }
    return TRUE;
}
