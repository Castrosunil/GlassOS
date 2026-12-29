# Glass OS

Glass OS is an original Windows 10/11 desktop-shell prototype built around a soft, refractive interface. It is inspired by modern glass UI concepts, but it is a separate project with original branding, code, and visual design.

## Current status

Version 0.1 is a native Win32/Direct3D 11 foundation. It creates a layered desktop overlay with:

- A top menu-bar surface
- A bottom dock surface
- Original HLSL glass shading with tint, refraction, edge lighting, and blur
- Click-through overlay behavior for the decorative surfaces
- DPI-aware sizing
- JSON-like user configuration in `config/glassos.json`
- A quit shortcut: `Ctrl+Alt+Shift+G`

The current Linux workspace cannot run or compile the Windows executable. Build and test it on Windows with Visual Studio 2022 or the Visual Studio Build Tools and the Windows 10/11 SDK.

## Build on Windows

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
.\\build\\Release\\GlassOS.exe
```

The project intentionally starts as a shell prototype. It does not yet hide or replace the Windows taskbar, modify system settings, or install itself at startup.

## Planned modules

1. Desktop capture and composition
2. Dock icons, launch actions, magnification, and window grouping
3. Menu bar and system-status providers
4. Quick Panel and native Windows controls
5. Search palette and application indexing
6. Clock, calendar, weather, battery, and media widgets
7. Window overview and screenshot tools
8. Settings, themes, profiles, and recovery behavior
9. Installer, startup registration, crash recovery, and accessibility testing

## Design boundary

Glass OS is a clean-room implementation. BubuOS was used only as a high-level visual and product reference. This project does not copy BubuOS branding, proprietary application source, or its downloadable artwork.

## Visual reference gallery

The planned interface direction is documented in the [Glass OS reference gallery](docs/REFERENCE-GALLERY.md). It includes original concept mockups for the desktop shell, Quick Panel, and desktop widgets. These images are visual references, not screenshots of completed functionality.

![Glass OS desktop shell reference](assets/reference/glassos-desktop.png)
