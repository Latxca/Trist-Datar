# Trist Datar

A Windows 11-inspired interface concept by Aaron Sumler for a review-first data-destruction workflow.

## Safety boundary

The browser interface is intentionally a **non-destructive simulator**. It does not access the filesystem, accept arbitrary paths, delete files, overwrite sectors, or claim that data is unrecoverable. All records are hard-coded in browser memory and the progress action only animates a simulated zero-fill verification.

A real erasure tool cannot reliably prove who owns a PC. Windows account identity, administrator membership, and domain membership are useful authorization signals, but they are not proof of ownership. For protecting a file, use NTFS permissions and BitLocker/EFS rather than attempting to destroy the file.

## Windows preflight checker

`Trist-Datar-Preflight.ps1` is a read-only PowerShell checker. It reports the current Windows account, SID, administrator status, domain membership, and—if supplied—a file's ACL owner and rule count. It never changes permissions and never deletes or overwrites data.

Run from an elevated PowerShell window:

```powershell
Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
.\Trist-Datar-Preflight.ps1 -AllowedUser "CONTOSO\\aaron" -RequireDomain -Path "C:\\Protected\\example.txt"
```

Omit `-RequireDomain` for standalone PCs. The command exits with code `1` when a required check fails.

## Run the interface

Open `index.html` in a browser. No dependencies or build step are required.
