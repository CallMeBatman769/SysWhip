#include <iostream>
#include <Windows.h>
#include "globals.h"
#include <thread>
#include <chrono>


DWORD g_NtTerminateProcess = 0;

extern "C" NTSTATUS NTAPI NtTerminateProcess(
	HANDLE ProcessHandle,
	NTSTATUS ExitStatus
);

typedef NTSTATUS(NTAPI* pNtTerminateProcess)(
	HANDLE ProcessHandle,
	NTSTATUS ExitStatus
	);


DWORD GetSyscallNumber(HMODULE ntdllHandle, LPCSTR NtFunctionName)
{
	UINT_PTR NtAddress	= NULL;
	DWORD SysCallNumber = 0;

	NtAddress = (UINT_PTR)GetProcAddress(ntdllHandle, NtFunctionName);

	if (NULL == (PVOID)NtAddress)
	{
		std::cout << "Failed to get NtAddress of " << NtFunctionName << std::endl;
		return 0;
	}
	SysCallNumber = ((PBYTE)(NtAddress + 0x4))[0];
	return SysCallNumber;
}

int syscall(int pid)
{
	HMODULE NTDLL = GetModuleHandleA("NTDLL");
	if (NTDLL == NULL)
	{
		std::cout << "Failed to get ntdll handle: " << GetLastError() << std::endl;
		return 0;
	}
	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
	if (hProcess == NULL)
	{
		std::cout << "[-]Failed to open process: " << GetLastError() << std::endl;
		return 0;
	}
	
	

	g_NtTerminateProcess = GetSyscallNumber(NTDLL, (LPCSTR)"NtTerminateProcess");

	std::cout << "[*]NtTerminateProcess: " << g_NtTerminateProcess << std::endl;
	NTSTATUS status = NtTerminateProcess(
		hProcess,
		0
	);
	if (status != 0)
	{
		std::cout << "[-]Failed to terminate the process via a direct syscall!" << std::endl;
		return 0;
	}
	else
	{
		std::cout << "[+]Terminated Process via a direct syscall!" << std::endl;
		return 0;
	}

	return 0;
}

int TerminateWithNt(int PID)
{
	HMODULE ntdllHandle = GetModuleHandleA("ntdll.dll");

	if (!ntdllHandle)
	{
		std::cout << "[-] Failed to get handle to ntdll.dll" << std::endl;
		return 1;
	}

	auto NtTerminateProcessFunc = (pNtTerminateProcess)GetProcAddress(ntdllHandle, "NtTerminateProcess");
	
	if (!NtTerminateProcessFunc)
	{
		std::cout << "[-] Failed to get address of NtTerminateProcess" << std::endl;
		return 1;
	}

	HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, PID);

	if (!hProcess)
	{
		std::cout << "[-] Failed to open process with PID " << PID << std::endl;
		return 1;
	}
	NTSTATUS status = NtTerminateProcessFunc(hProcess, 0);
	if (status == 0)
	{
		std::cout << "[+] Terminated process using the NT API" << std::endl;
		return 0;
	}
	else
	{
		std::cout << "[-] Failed to terminate the process using the NT API" << std::endl;
		return 1;
	}
}

int TerminateWithWinAPI(int PID)
{
	HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, PID);
	if (!hProcess)
	{
		std::cout << "[-] Failed to open process with PID " << PID << std::endl;
		return 1;
	}
	if (TerminateProcess(hProcess, 0))
	{
		std::cout << "[+] Terminated process using the WinAPI" << std::endl;
		return 0;
	}
	else
	{
		std::cout << "[-] Failed to terminate the process using the WinAPI" << std::endl;
		return 1;
	}
}

int main()
{
	while (true)
	{
		system("cls");

		std::cout << "[!] Welcome to SysWhip![!]\n";
		std::cout << "Please choose your Termination method!(1, 2 or 3)\n\n";

		std::cout << "--------------------[ METHODS ]--------------------\n";
		std::cout << "1. Direct Syscall\n";
		std::cout << "2. Nt API\n";
		std::cout << "3. WinAPI\n\n";

		std::cout << ">>> ";

		std::string option;
		std::getline(std::cin, option);

		std::cout << "Please enter the PID of the process you want to terminate: ";

		std::string pidInput;
		std::getline(std::cin, pidInput);

		int PID = std::stoi(pidInput);

		if (option == "1")
		{
			syscall(PID);
		}
		else if (option == "2")
		{
			TerminateWithNt(PID);
		}
		else if (option == "3")
		{
			TerminateWithWinAPI(PID);
		}
		else
		{
			std::cout << "[-] Invalid option! Please choose 1, 2 or 3\n";
		}

		std::cout << "\nPress enter to continue.";
		std::string nothing;
		std::getline(std::cin, nothing);
	}

}