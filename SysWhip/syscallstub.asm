.data
extern g_NtTerminateProcess:DWORD

.code 
NtTerminateProcess proc
    mov r10, rcx
    mov eax, g_NtTerminateProcess
    syscall
    ret
NtTerminateProcess endp

end