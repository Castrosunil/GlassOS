# Glass OS roadmap

## Implemented in the foundation

- Native Windows executable target
- DPI-aware Win32 shell window
- Direct3D 11 device initialization
- Original HLSL glass shader
- Desktop-sized always-on-top overlay foundation
- Decorative click-through behavior
- Quit hotkey: `Ctrl+Alt+Shift+G`
- External JSON-style configuration

## Next implementation stages

### Stage 1: visible glass surfaces

- Compile and load `shaders/glass.hlsl`
- Capture the desktop with DXGI Desktop Duplication
- Render a menu bar and dock into DirectComposition
- Add high-contrast and reduced-motion modes

### Stage 2: useful shell behavior

- Dock icons and application launching
- Active-window tracking
- Window grouping and minimize/restore actions
- Optional taskbar hiding with an explicit recovery path

### Stage 3: Glass OS utilities

- Quick Panel
- Search palette
- Widgets
- Screenshot utility
- Window overview
- Settings application

### Stage 4: product hardening

- Crash recovery helper
- Installer and uninstaller
- Startup registration
- GPU fallback mode
- Multi-monitor support
- Accessibility and keyboard navigation

## Decisions needed from the product owner

1. Should the dock initially replace the taskbar or run beside it?
2. Should Glass OS be mouse-first, keyboard-first, or equally optimized for both?
3. Which new features should be prioritized after the foundation?
4. Should weather and online services be disabled by default for privacy?
5. Is the first release intended for personal testing or public distribution?
