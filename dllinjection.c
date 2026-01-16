#include<stdio.h>
#include<windows.h>

const char* k = "+";
const char* e = "-";
const char* i = "*";

DWORD PID,TID = NULL;
HANDLE hprocess,hthread = NULL;
LPVOID rbuffer = NULL;
HMODULE hkernel32 = NULL;
wchar_t dllpath[MAX_PATH] = L"C:\\Users\\LENOVO\\Desktop\\mir\\project\\output\\mydll.dll";
size_t dllpathsize = sizeof(dllpath);

int main(int argc , char *argv[])
{
    if(argc < 2)
    {
        printf("%s usage: %s <PID>",e,argv[0]);
        return EXIT_FAILURE;
    }
    PID = atoi(argv[1]);
    printf("%s trying to open handle to a process %ld \n",k,PID);

    hprocess = OpenProcess(PROCESS_ALL_ACCESS,FALSE,PID);
    if (hprocess == NULL)
    {   
        printf("%s couldnt get a process handle (%ld), error : (%ld)",e,PID,GetLastError());
        return EXIT_FAILURE;
    }
    printf("%s got a handle to a process!\n\\---0x%p \n",k,hprocess);

    rbuffer = VirtualAllocEx(hprocess,NULL,dllpathsize,(MEM_COMMIT | MEM_RESERVE),PAGE_READWRITE);
    printf("%s allocated buffer to the memory  with PAGE_READWRITE \n",k);

    WriteProcessMemory(hprocess,rbuffer,dllpath,dllpathsize,NULL);
    printf("%s wrote %zu-bytes of memory\n",k,dllpath);

    hkernel32 = GetModuleHandleW(L"kernel32");

    if(hkernel32 == NULL)
    {
        printf("%s failed to get handle to kernal32.dll , error : %ld",e,GetLastError());
        CloseHandle(hprocess);
        return EXIT_FAILURE;
    }

    printf("%s got the handle to kerneld32.dll ---0x%p\n",k,hkernel32);
    LPTHREAD_START_ROUTINE startthis = (LPTHREAD_START_ROUTINE)GetProcAddress(hkernel32,"LoadLibraryW");
    printf("%s got the address of loadlibraryw ---0x%p\n",k,startthis);

    hthread = CreateRemoteThread(hprocess,NULL,0,startthis,rbuffer,0,&TID);

    if(hthread == NULL)
    {
        printf("%s failed to get a handle to the thread\n %ld",e,GetLastError());
        CloseHandle(hprocess);
        return EXIT_FAILURE;
    }

    printf("%s got a handle to the thread \n\\---0x%p\n",k,hthread);
    WaitForSingleObject(hthread,INFINITE);
    printf("%s thread finished executing\n",k);

    printf("%s cleaning up \n",i);
    CloseHandle(hprocess);
    CloseHandle(hthread);
    printf("%s finished",i);


    




    return EXIT_SUCCESS;

}
