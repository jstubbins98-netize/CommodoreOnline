# commodoreOnline!
 
A **NEW** terminal program for the Commodore 64 that allows you to connect to a BBS using either a telephone line or a WiFi modem emulator. See [Manual.md](Manual.md) for loading, serial hardware and keys.

This is a 40-column ASCII terminal, not a native PETSCII graphics client. VT100 cursor movement, screen editing, inverse video and simplified PC line art are supported.

## Build

Run `make` here with cc65 (tested with 2.19), Make and Python 3. The output in `build/` is a PRG and a 35-track D64 containing that PRG. `make check` also requires a host C compiler and Python py65 1.2. It runs the inherited parser and command checks and executes the actual PRG under a simulated 6502 with stubbed KERNAL calls. This does not model VIC-II timing, physical serial signaling or modem hardware.
