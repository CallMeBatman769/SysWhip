# SysWhip

SysWhip is a C++ Windows internals research tool that demonstrates different ways of interacting with the Windows process termination mechanism through multiple abstraction layers.

The purpose of SysWhip is to compare how the same operation can be performed using different parts of the Windows API stack:

* High-level WinAPI
* Windows Native API (NT API)
* Direct syscall invocation

By using the same functionality through different layers, SysWhip helps researchers and developers understand the differences between these approaches and how security software observes API activity.

## Features

### Multiple termination methods

SysWhip currently supports three process termination methods:

### 1. WinAPI

Uses the documented Windows API:

```cpp
TerminateProcess()
```

This represents the highest-level and most common approach for interacting with Windows.

### 2. NT API

Calls the Native API function exported by `ntdll.dll`:

```cpp
NtTerminateProcess()
```

This bypasses the higher-level WinAPI layer and communicates closer to the Windows NT interface.

### 3. Direct Syscall

Extracts the syscall number from `ntdll.dll` and invokes `NtTerminateProcess` through a custom syscall stub.

This demonstrates how user-mode applications can interact with the Windows kernel syscall interface more directly.

## Purpose

SysWhip was created for:

* Learning Windows internals
* Understanding API abstraction layers
* Researching endpoint security visibility
* Testing security monitoring in controlled environments

The project can help analyze how different security solutions observe and classify operations performed through different Windows interfaces.

## Technical Details

* Language: C++
* Platform: Windows x64
* APIs used:

  * WinAPI
  * Native API (`ntdll.dll`)
  * Direct syscall mechanism

## Usage

1. Start SysWhip.
2. Select a termination method:

   * `1` - Direct Syscall
   * `2` - NT API
   * `3` - WinAPI
3. Enter the PID of the target process.
4. SysWhip will attempt to terminate the selected process using the chosen method.

## Disclaimer

SysWhip is intended for educational purposes, Windows internals research, and authorized security testing only.

Only test against systems and processes where you have permission to perform security research.
