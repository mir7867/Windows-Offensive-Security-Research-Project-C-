#include <windows.h>

 BOOL WINAPI DllMain(HINSTANCE hMODULE,DWORD Reason,LPVOID lpvReserved)  
{
   
    switch(Reason) 
    { 
        case DLL_PROCESS_ATTACH: 
            MessageBoxW(NULL,L"hi this is mir",L"suiii",MB_ICONQUESTION | MB_OK);
             break;

    }
    return TRUE; 
}