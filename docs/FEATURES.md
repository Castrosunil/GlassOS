# Glass OS feature specification

Glass OS is planned as a modular Windows shell rather than a replacement operating system kernel.

## Shell surfaces

The menu bar provides an application title, clock, and system-status area. The dock provides pinned applications, running-application indicators, hover magnification, and minimize/restore actions. Both surfaces use the Glass OS shader and can be disabled independently.

## Quick Panel

The Quick Panel will expose user-approved shortcuts for volume, brightness, network state, dark mode, quiet mode, and media controls. Controls should call documented Windows APIs and show an error state when Windows denies an operation.

## Search

The search palette will support applications, settings, files, and calculator expressions. It should use Windows Search where available and provide a slower local fallback. Search indexing must remain opt-in and must not upload local file names.

## Widgets

The first widget set is clock, calendar, battery, media, and weather. Online weather must be disabled by default until the user enables it. The settings page must show which network endpoints are contacted.

## Window management

The overview will list visible windows with previews, support virtual-desktop grouping where Windows permits it, and pause capture for protected or full-screen applications.

## Recovery and accessibility

The shell must have a visible quit path, a taskbar-recovery path, keyboard navigation, high-contrast rendering, reduced-motion behavior, and a safe mode that starts without hiding or replacing the taskbar.
