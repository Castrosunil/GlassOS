# Building Glass OS on Windows

## Local build

Install Visual Studio 2022 with the **Desktop development with C++** workload and a Windows 10 or Windows 11 SDK. Then open PowerShell in the repository directory:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

The executable will be located at `build\\Release\\GlassOS.exe`.

## GitHub build

Push the repository to GitHub. The workflow at `.github/workflows/windows-build.yml` runs on a Microsoft-hosted Windows runner. It builds the x64 Release executable and uploads `GlassOS-Windows-x64.zip` as a workflow artifact.

To download it, open the repository's **Actions** tab, select **Build Glass OS for Windows**, open a completed workflow run, and download the artifact.

## Current prototype scope

The first build validates the native application shell, Direct3D 11 device initialization, desktop-sized overlay, configuration layout, quit shortcut, and shader source packaging. Desktop capture, actual shader composition, dock controls, system settings integration, widgets, search, installer packaging, and taskbar recovery are planned modules and should be implemented and tested on Windows before public distribution.

## Safety during development

The prototype does not hide the Windows taskbar, register itself at startup, inject into other processes, or change system settings. Keep those behaviors disabled until they have explicit recovery and accessibility tests.
