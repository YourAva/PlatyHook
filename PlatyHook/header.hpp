#include <Windows.h>
#include <iostream>
#include <string>

#define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
#define okay(msg, ...) printf("[+] " msg "\n", ##__VA_ARGS__)
#define info(msg, ...) printf("[i] " msg "\n", ##__VA_ARGS__)
#define warn(msg, ...) printf("[-] " msg "\n", ##__VA_ARGS__)

struct HOOK_ENTRY
{
    void* target;
    void* detour;
    byte* old_instructions;
    size_t old_instructions_size;
};

BOOL hijack_me(std::string password) {
    std::cout << "[hijack_me()] Password: " << password << "\n";
    return FALSE;
}

BOOL get_me_running(std::string password) {
    std::cout << "[get_me_running()] Password: " << password << "\n";
    return TRUE;
}

NTSTATUS create_hook(LPVOID lpToRun, LPVOID lpTarget) {
    byte patch[14] = { 0xFF, 0x25,0x00,0x00,0x00,0x00 };
    DWORD oldProtect;
    byte oldData[14];

    okay("Found the memory address of get_me_running\n\t\\__%p", lpToRun);
    okay("Found the memory address of hijack_me\n\t\\__%p", lpTarget);

    memcpy(patch + 6, &lpToRun, sizeof(lpToRun));
    okay("JMP Injection has been wrote to patch[14]");

    VirtualProtect(lpTarget, sizeof(patch), PAGE_EXECUTE_READWRITE, &oldProtect);

    memcpy(lpTarget, patch, sizeof(patch));

    /*VirtualProtect(lpTarget, sizeof(patch), oldProtect, &oldProtect);*/

    return STATUS_SUCCESS;
}