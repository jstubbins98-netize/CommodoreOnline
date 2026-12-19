# commodoreOnline!

A native 6502 port of MacOnline! for the stock Commodore 64. See [Manual.md](Manual.md) for loading, serial hardware and keys. This directory builds independently of the Macintosh sources.

The port adapts the original terminal parser, Internet dial validator and Wi-Fi command routines. The C64 front end uses direct screen RAM, the mixed-case character ROM, and KERNAL device 2. The linker reserves the two RS-232 buffer pages below $A000. The PRG starts at $0801 with a BASIC SYS stub. Use a standard memory configuration.

This is a 40-column ASCII terminal, not a native PETSCII graphics client. VT100 cursor movement, screen editing, inverse video and simplified PC line art are supported. The Mac menus, disk capture, clipboard, persistent preferences, some character glyphs and 80-column presentation are not reproduced. No native TCP stack is included.

## Build

Run `make` here with cc65 (tested with 2.19), Make and Python 3. The output in `build/` is a PRG and a 35-track D64 containing that PRG. `make check` also requires a host C compiler and Python py65 1.2. It runs the inherited parser and command checks and executes the actual PRG under a simulated 6502 with stubbed KERNAL calls. This does not model VIC-II timing, physical serial signaling or modem hardware.
