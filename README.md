# Trist Datar

Version 1.2 of a native Windows 11-inspired C++ application by Aaron Sumler for a review-first data-protection workflow.

## Safety boundary

The native interface is intentionally a **non-destructive simulator**. It does not access the filesystem, accept arbitrary paths, delete files, overwrite sectors, or claim that data is unrecoverable. All records are held in application memory and the progress action only animates a simulated zero-fill verification.

A real erasure tool cannot reliably prove who owns a PC. Windows account identity, administrator membership, and domain membership are useful authorization signals, but they are not proof of ownership. For protecting a file, use NTFS permissions and BitLocker/EFS rather than attempting to destroy the file.

## Windows preflight checker

`Trist-Datar-Preflight.ps1` is a read-only PowerShell checker. It reports the current Windows account, SID, administrator status, domain membership, and—if supplied—a file's ACL owner and rule count. It never changes permissions and never deletes or overwrites data.

Run from an elevated PowerShell window:

```powershell
Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
.\Trist-Datar-Preflight.ps1 -AllowedUser "CONTOSO\\aaron" -RequireDomain -Path "C:\\Protected\\example.txt"
```

Omit `-RequireDomain` for standalone PCs. The command exits with code `1` when a required check fails.

## Build the Windows executable

The project now uses a native Win32 UI; the former HTML, CSS, and JavaScript prototype files have been removed.

Build on Windows with Visual Studio or a MinGW CMake generator:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

The executable is `build\\Release\\TristDatar.exe` for a Visual Studio generator. This release is version 1.2.0.
