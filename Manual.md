# commodoreOnline! • A Commodore 64 User’s Manual

With your Commodore 64, a suitable modem and a bulletin board address, you can read the club notices without leaving your desk. The computer does the typing and displaying. The modem makes the call.

**If your modem is already working**, go straight to [Calling a board](#calling-a-board). If this is your first evening with a modem, start below and try the rehearsal before you dial.

## Contents

1. [Getting ready](#getting-ready) — equipment, disk and emulator
2. [A tour of the screen](#a-tour-of-the-screen) — keys, prompts and a rehearsal
3. [Talking to the modem](#talking-to-the-modem) — F3 and F5
4. [Calling a board](#calling-a-board) — F1 and F2
5. [While you are connected](#while-you-are-connected) — typing, display choices, F6 and F7
6. [Ending a call](#ending-a-call) — F4 and F8
7. [How the program works](#how-the-program-works) — from keystroke to screen
8. [If something goes wrong](#if-something-goes-wrong) — checks in order
9. [Keep this beside the keyboard](#keep-this-beside-the-keyboard) — quick reference

## Getting ready

### What to connect

With the power **off**, attach a C64 user-port modem, or a proper C64 user-port serial interface and an external modem. For Internet calls use a Hayes-compatible Wi-Fi modem or a serial bridge that understands `ATDThost:port`. **Never connect RS-232 voltages directly to the user port.** A Macintosh serial cable is not a C64 interface.

Set the modem for **300 baud, 8 data bits, no parity, one stop bit**, full duplex, no flow control. If it uses 1200 baud, open **F5** after loading, change **Baud rate** to **1200** and select **Apply changes**. Use the modem’s regular C64 KERNAL mode, not a high-speed cartridge or UP9600 driver. Set it for ASCII, not PETSCII conversion.

### Load the program

Place the commodoreOnline! disk in drive 8. In an emulator, attach `commodoreonline.d64` to drive 8. Type each line and press RETURN:

```basic
LOAD"*",8,1
RUN
```

You can also load `commodoreonline.prg` directly with an emulator’s autostart command. The screen has 24 lines for the terminal and one yellow line for commands. Loading the disk does not connect an emulator to the Internet. You need to enable user-port serial emulation and connect it to a modem or compatible bridge.

### Which way are you calling?

| If the operator gives you… | You need… | Use… |
|---|---|---|
| A host name or IPv4 address and a TCP port | A network modem or bridge that accepts Hayes dialing commands | **F1** |
| A telephone number | A compatible telephone modem and a suitable telephone line | **F2** |
| Only a Web or SSH address | Ask whether the board also offers a dial-up or Telnet address | Neither address goes in F1 |

A **bulletin board system**, or **BBS**, is the computer at the other end. Its **system operator**, or **Sysop**, can tell you the hours, charges, sign-on procedure and terminal choices. Ask for a 40-column text menu if one is available.

On a real Commodore, use the **user port**, not the round serial socket for the disk drive. In an emulator, select the emulated user port rather than a SwiftLink cartridge. Point it at the endpoint provided by your serial bridge. A direct connection to a board without modem emulation won’t understand the program’s dialing commands. In that case the bridge may put you straight at a greeting; don’t send it a modem test.

## A tour of the screen

A three-note chord welcomes you when the program starts. The blue border surrounds a black screen. The first 24 rows belong to the terminal. The last row, in yellow, belongs to you. It normally looks like this:

```text
300   F1 Dial F3 AT F5 Settings F7 Help
```

The first number tells you the speed between **your Commodore and your modem**. It doesn’t tell you whether you’re connected. After a change of speed, read the yellow line rather than the opening greeting, which still shows the starting speed. A reverse-video square marks the typing position unless the board hides it.

The four function keys at the right of the keyboard do eight jobs. Press **F1** alone for F1. Hold **SHIFT** and press **F1** for F2. The other pairs work the same way: **SHIFT–F3** is F4, **SHIFT–F5** is F6, and **SHIFT–F7** is F8. Press **F5** alone to open the Settings screen. Leave SHIFT LOCK up unless you want to reverse a cursor key’s direction.

### A rehearsal that places no call

1. Press **F7**. Read the first line of help. Tap the space bar for the second line and once more to return. Those two spaces don’t go down the wire.
2. Press **F1**. When `Host:` appears, type `club.example`. Notice that the letters appear on the yellow line, not in the terminal.
3. Press **DEL** once. The last letter disappears. Type it again. Now press **RUN/STOP**. The ordinary yellow line returns. Nothing has been dialed.
4. Press **F6**. The opening message disappears and the cursor returns to the top left. You haven’t turned off the modem. Press **F7** whenever you need the key guide again.

### Making entries on the yellow line

Each prompt starts with its present entry. **RETURN** accepts it; typing adds to the end. To replace an entry, use **DEL** to back up over it first. The editor doesn’t move through a word with the cursor keys. If a long name disappears at the left, only the end is being shown. The rest is still there. Once the field is full, extra letters aren’t added.

**RUN/STOP** abandons the field you’re editing. It does not undo fields you’ve already accepted. For example, if you accept a new host and cancel at `Port:`, no call goes out, but the new host will be there next time. Outside a prompt, RUN/STOP sends Control-C instead.

## Talking to the modem

Before you dial, the modem listens for orders. This is **command mode**. After it connects, it ordinarily passes your typing to the board. This is **data mode**. The Commodore doesn’t lock out the dialing keys during a call. Use modem tests and setup commands only when you know the modem is listening, or the board may receive them as ordinary text.

### F3 — Ask for attention

Press **F3** once. The yellow line says `Waiting for modem...`. The program sends the letters `AT` and a carriage return. Give it about three seconds. Don’t press another function key during the test; doing so ends the check.

| What you see | What it means |
|---|---|
| `Modem OK - F7 Help` | The modem returned `OK` or the numeric result `0`. The serial link works. |
| `Modem ERROR - check settings` | The modem returned `ERROR` or `4`. It answered, but didn’t accept the command. Check its mode and handbook. |
| `No OK - check modem and speed` | No recognized answer arrived in time. Check the port, speed and whether the modem suppresses replies. |

You may also see `AT` printed above the answer. That’s the modem repeating the command. The test looks for a complete reply line, not the letters `OK` buried in a greeting. It doesn’t test the telephone line, Wi-Fi password or Internet connection.

### F5 — Fit the program to your equipment

Press **F5** to open the Settings screen. The highlighted row shows where you are. The yellow line explains that choice. Here’s what you’ll see the first time:

```text
   commodoreOnline!          SETTINGS
  ------------------------------------
   User port                    8-N-1

   > Baud rate               300
     Local echo              Off
     Automatic line feed     Off
     Sound effects           On

     Wi-Fi modem setup...

     Apply changes
     Cancel

   CRSR up/down: move   left/right: set
   RETURN: select     RUN/STOP: cancel
```

1. Use the **vertical CRSR** key to move down. Hold **SHIFT** with it to move up. Moving up from the first row takes you straight to **Cancel**.
2. On any of the first four rows, press **horizontal CRSR** or **RETURN** to switch between the two choices. You can change several rows in one visit.
3. Highlight **Apply changes** and press **RETURN** to use the displayed values for this session. Or choose **Cancel** and press **RETURN**, or simply press **RUN/STOP**, to discard your edits. The old letter shortcuts are no longer used.

The terminal keeps receiving while the menu is open. When you return, you’ll see the latest screen, not a frozen copy. If you’re reading a long bulletin, pause at the board’s page prompt first. **Wi-Fi modem setup** is a separate action. Apply any pending changes and reopen F5 before starting it.

#### Baud rate

The program starts at **300 baud**. On the first row, press **RETURN** to display **1200**. Move down five rows to **Apply changes** and press **RETURN**. When the speed changes, the program closes and reopens the serial channel. This changes the Commodore, not the modem. Arrange for both to use the same speed before pressing F3. Don’t switch speeds during a call.

A call can be quite readable at 300. At 1200 a long message arrives about four times as fast, but elaborate moving displays can tax the Commodore. If letters disappear during a busy screen, try 300 at both ends and ask the board for plain text.

#### Local echo

An **echo** is a copy of what you type. Most boards send one back, so local echo starts **off**. If you type `HELLO` and see `HHEELLLLOO`, the Commodore and the other end are probably both printing your letters. Open **F5**, set **Local echo** to **Off**, then choose **Apply changes**.

If your typing is invisible at an ordinary command prompt but the board answers you, try turning echo on. **An invisible password is normal.** Don’t turn echo on to see a password. Local echo changes what is printed here; it doesn’t send a second copy of the letter.

#### Automatic line feed

Think of a typewriter. A **carriage return** (CR) takes you back to the left margin. A **line feed** (LF) rolls the paper up one line. Some boards send both. Others send only CR, so that each line prints over the one before it.

In **F5**, set **Automatic line feed** to **On** and choose **Apply changes** to make a received CR move down a line as well. If you now see a blank line between every two lines, switch it off again. Automatic LF starts **off** and doesn’t change what your RETURN key sends.

#### Sound effects

Your Commodore’s SID sound chip plays a short chord at startup. Press **F5**, move down three rows to **Sound effects**, and press **RETURN** to switch between **On** and **Off**. Select **Apply changes**. Turning sound off silences all cues, including the board’s bell. **Cancel** keeps the previous setting. Sound starts on each time you run the program.

| Sound | What happened |
|---|---|
| A bright **Ding!** | The board sent a bell character (ASCII 7), the F3 modem test succeeded, or you applied settings with sound on. |
| A short tick | You opened Settings or cleared the terminal with F6. |
| Two notes together | F1 or F2 sent a dial command. Wait for `CONNECT` before signing on. |
| A low note | F4 sent the hang-up command. Check the modem’s reply. |
| A low, rough tone | The modem test failed or timed out, or an Internet dialing entry was rejected. Read the yellow line. |

The SID lets each note fade on its own while the Commodore continues to check the keyboard and serial port. A board may ring the bell to call your attention to a prompt. Several bell characters arriving together may sound like a single ding.

#### Wi-Fi modem setup

1. Hang up. Open **F5** and check that **Local echo** is **Off**. If you need to change it, choose **Apply changes** and reopen **F5**.
2. Highlight **Wi-Fi modem setup** and press **RETURN**. The `Setup:` prompt offers `AT+CONFIG`. This is an example, not a universal Wi-Fi command. Check your modem handbook before pressing RETURN.
3. If necessary, erase the example with **DEL**. Enter one printable ASCII command beginning with `AT`, from 2 to 63 characters. Press **RETURN** once. The program supplies the final carriage return. **RUN/STOP** returns to Settings without sending the command.
4. The yellow prompt closes. From now on the questions in the main part of the screen come from **your modem**. Follow its instructions to select a network, enter the password, choose Telnet mode if required, and save and exit. Don’t put a password in the setup command field. Some modems print what you type, even with local echo off.
5. Wait for the modem to report a network connection. Press **F6** if you need to clear private information from view. Once the modem is back in command mode, try **F3** and then make a call.

Each visit to Wi-Fi modem setup begins with `AT+CONFIG` again. The modem, not the Commodore, must remember its network settings. If the modem uses a Web setup page, follow its handbook instead. If you use a Raspberry Pi running **tcpser**, join Wi-Fi on the Pi, use a proper C64 serial interface, and set tcpser to the same baud rate as the C64. Skip Wi-Fi modem setup and begin with F3.

## Calling a board

### F1 — An Internet call

Suppose your club newsletter lists `bbs.example.org:2323`. The colon separates the **host** from the **TCP port**. The address here is fictitious. Copy the two parts of your own board’s listing onto separate lines:

| Prompt | Example | How to enter it |
|---|---|---|
| `Host:` | `bbs.example.org` | Type the name alone and press RETURN. |
| `Port:` | `2323` | If `23` is already showing, type another `23` and press RETURN. |
| `Dial prefix:` | `ATDT` | Keep the suggested prefix if it suits your modem. **This RETURN places the call.** |

For these entries the Commodore sends one line:

```text
ATDTbbs.example.org:2323
```

You needn’t type the colon yourself. The modem looks up the host and makes the connection. No telephone setup or reset command is sent first. Your equipment may print something like this:

```text
CONNECT 300
Welcome to the Macintosh & Commodore Club
First name or NEW:
```

The greeting and the way you sign on differ from board to board. Follow the directions on your screen. If the operator gives only a Web address, don’t guess a port. Ask for the board’s Telnet address.

**Rules for the three entries**

- **Host:** Up to 127 characters. Use a name with letters, digits and interior hyphens, or an IPv4 address such as `192.0.2.5`. Each part of a name between dots may contain up to 63 characters. Leave out `telnet://`, slashes, spaces and port numbers. IPv6 addresses aren’t accepted.
- **Port:** One to five decimal digits, with a value from 1 to 65535. The starting value, **23**, is customary for Telnet. Use the number the operator publishes. This has nothing to do with 300 or 1200 baud.
- **Dial prefix:** One to 31 printable characters. Some modems use `ATD` instead of `ATDT`. Enter only the part that goes before the host name. The program doesn’t check whether the modem understands it.

If an entry fails the check, no command is sent. Read the yellow line, press a key to dismiss the message, and press F1 again to correct the entry. To repeat a successful call after hanging up, press **F1** and confirm all three entries with **RETURN**.

### F2 — A telephone call

Connect a telephone modem to a suitable line. Check charges before dialing. Press **SHIFT–F1**. At `Phone:` enter the number, including any necessary area code or outside-line digit. Review it before pressing **RETURN**. The Commodore adds `ATDT` before your entry and a carriage return after it. For example, `5550142` becomes `ATDT5550142`.

The entry holds 34 printable characters. It isn’t checked against a telephone directory. Use pauses and punctuation only as directed by your modem handbook. An empty entry places no call. The telephone number is separate from the Internet host, and changing F1’s prefix doesn’t change F2. For pulse dialing or another special command, type the complete command directly in the terminal while the modem is idle.

### Reading the answer

| Typical reply | What to do |
|---|---|
| `CONNECT` | Wait for the greeting. If the line stays quiet, try RETURN once. |
| `BUSY` | Try again later. There’s no automatic redial. |
| `NO DIALTONE` | Check the telephone line and modem. A network modem may use a different message. |
| `NO CARRIER` | The connection failed or ended. Check the number or network address before trying again. |
| `ERROR` | Check the command and the modem’s operating mode. |

## While you are connected

### Choose a screen the board can draw

If asked, choose **40 columns**, **24 lines**, **ASCII** and a plain-text or VT100 menu. Try ANSI if the board offers a layout made for 40 columns. An 80-column picture won’t shrink to fit. A PETSCII-only board expects different character codes even though you are using a Commodore.

For your first visit, look for the board’s own help command. A `?` is common, but read the menu first. At a `More?` prompt, follow the board’s directions for advancing one page. Text that scrolls past the top isn’t kept in a scrollback file. Have pencil and paper handy for addresses and meeting dates.

### What the keys send

| Key in the terminal | What the other end receives |
|---|---|
| Letter, unshifted | Lowercase ASCII. Hold SHIFT for an uppercase letter. Case can matter in passwords. |
| RETURN | A carriage return. Some boards act on a single letter without waiting for RETURN. |
| DEL | Backspace, ASCII 8. The board decides whether to erase the letter. |
| Left arrow above CTRL | Escape, ASCII 27. It’s not the cursor-left key. |
| CRSR keys | A cursor command. SHIFT reverses the direction of each cursor key. |
| RUN/STOP | Control-C, which some boards use to interrupt a listing. It doesn’t hang up. |

**F6 — Clear and start the display afresh.** Press **SHIFT–F5** if a picture has left the cursor in the wrong place. F6 clears the terminal, restores the full scrolling area, makes the cursor visible, and turns normal wrapping back on. It doesn’t disconnect you, erase the modem’s settings or ask the board to repeat a page. Use the board’s own redisplay command for that.

**F7 — Read the key guide.** Press **F7** for the first group of shortcuts. Tap SPACE for the second and SPACE again to leave. While you read, incoming text can still scroll. F7 is help for the Commodore program, not a request for help from the board.

**Privacy.** Ordinary Telnet does not encrypt what you type. Use a password reserved for that board. Never send a Wi-Fi password at a board’s sign-on prompt.

## Ending a call

### F4 — Hang up

1. Use the board’s own sign-off command first. Let it finish saving any message you’ve written.
2. If the modem is still connected, press **SHIFT–F3**. Leave the keyboard alone while `Hanging up...` shows.
3. The program waits about a second and a half, sends `+++` without a RETURN, waits about as long again, then sends `ATH0` and a carriage return. The pauses help a Hayes modem distinguish the escape signal from ordinary typing.
4. Check the modem’s reply or connection indicator. The return of the yellow shortcut line only means the command was sent. If a telephone call is still in progress, follow the modem handbook to release the line.

### F8 — Return to BASIC

Press **SHIFT–F7**. At `Quit to BASIC? Y/N`, press the **unshifted Y key** to leave or **N** to stay. No RETURN is necessary. The program closes the serial channel, restores the character set and border and background colors, and clears the display. It doesn’t send a hang-up command. Finish the call first.

The program writes no preferences or session log to disk. The telephone number, host, port, dial prefix and display choices last only while the program runs. Write down the useful ones, not your passwords.

## How the program works

### Follow one letter on its round trip

Suppose a board asks `Read messages?` and you press the unshifted **Y** key.

1. The Commodore keyboard supplies a character in its own code, called **PETSCII**. The program converts the key to the ASCII letter `y` before sending it.
2. The Commodore’s built-in operating routines, called the **KERNAL**, send that character through logical file 2 to device 2, the user-port serial channel. The disk drive is device 8; it takes no part in this exchange.
3. With **8-N-1**, a start bit, eight data bits and one stop bit travel for each character. There’s no parity bit. Ten bits per character gives about 30 characters a second at 300 baud or 120 at 1200, before delays. A full 40-by-24 screen contains 960 positions. Sending one character for each would take about 32 seconds or 8 seconds respectively.
4. A telephone modem carries the conversation over the line. A Wi-Fi modem handles the network address and TCP connection, and may handle Telnet negotiation. The C64 itself has no TCP/IP or SSH client in this program.
5. If the board echoes your `y`, it makes the return trip and appears on the screen. With local echo on you see a copy even before the board answers. That’s why seeing your typing alone doesn’t prove a connection.

### Why some characters never appear

The terminal distinguishes printing characters from instructions. For instance, a board can send Escape followed by `[2;3H` and then `Welcome`. You see **Welcome** beginning on row 2, column 3. You don’t see the positioning command. The program remembers an unfinished instruction between arrivals, so the board needn’t send the whole instruction at once.

| Instruction from the board | Effect on your screen |
|---|---|
| Backspace, tab, carriage return, line feed | Move left, move to the next eight-column tab stop, return to the margin, or advance a line. |
| Erase, insert or delete | Clear part of a line or page, or move existing characters and lines aside. |
| Set a scrolling region | Keep a heading in place while the lines below it move. |
| Save or restore the cursor | Leave a position temporarily and come back to it. |
| Reverse video | Exchange light and dark in a character cell. |
| Cursor or status inquiry | The program can answer automatically, without your typing anything. |

The board can also change how the arrow keys report direction. For example, cursor up usually sends Escape, `[`, then `A`. In application cursor mode it sends Escape, `O`, then `A`. F6 restores normal reporting.

### How the screen keeps up

The program holds a working copy of the 960 terminal characters and an attribute byte for each. It reads up to 32 incoming characters at a time before drawing changes. When only one position has changed it can redraw that position rather than the whole row. When the page scrolls, the yellow line stays put. The program continues checking the serial channel while waiting for keys, even during most prompts.

The display uses the C64’s built-in mixed-case letters. Common IBM PC box and shading characters are approximated with marks such as `+`, `-` and `#`. Some characters appear as `?`. The display shows inverse text but not ANSI colors, boldface or underlining. This is a text terminal, not a complete PC graphics display. It doesn’t include disk capture, binary file transfer or a clipboard.

### A note for the curious programmer

The disk contains a machine-language program with a short BASIC starting line. It loads at `$0801`; `RUN` uses `SYS 2061` to enter the program. Screen memory starts at `$0400` and color memory at `$D800`. The first 960 screen bytes hold the terminal; the next 40 hold the status line. The build leaves `$9E00` through `$9FFF` available for the KERNAL’s two serial buffers. No disk overlay is needed during a call.

## If something goes wrong

Start at the Commodore and work toward the board. Change one thing at a time. If **F3** gets an `OK` but **F1** cannot reach a board, check the network and the board address before changing the serial speed.

| Symptom | First thing to try |
|---|---|
| `FILE NOT FOUND` | Check that the supplied D64 is in drive 8, or autostart the PRG. |
| `Port closed - F5 to retry` | Open **F5**, check the baud rate and choose **Apply changes** to retry. |
| No answer to F3 | Check power, the user-port interface, 300 versus 1200, and command mode. In an emulator, check serial forwarding separately. |
| Random letters instead of `OK` | Match the speed and 8-N-1 format at both ends. Disable PETSCII translation on the modem. |
| Setup returns `ERROR` | Verify the modem’s menu command. The suggested command isn’t supported by every model. |
| F1 rejects a host | Remove the colon and port from the host field. Enter the port at the next prompt. |
| The modem answers but a call fails | Check Wi-Fi association, board hours, spelling, TCP port and the modem’s dial prefix. |
| A menu looks torn in half | Ask for 40-column text. F6 clears the display but cannot convert an 80-column menu. |
| Every letter appears twice | In **F5**, set **Local echo** to **Off** and select **Apply changes**. |
| Lines overlap or are double-spaced | Turn automatic LF on for overlapping lines, off for double spacing. |
| A message is disappearing too quickly | Use the board’s page-at-a-time option. There’s no local scrollback. |
| DEL moves left without erasing | Choose Backspace or ASCII 8 in the board’s preferences if offered. |
| Function keys don’t work as expected | Finish the current prompt first. Check SHIFT LOCK and your emulator’s keyboard mapping. |

---

## Keep this beside the keyboard

Hold SHIFT with an odd-numbered function key for the even number beside it.

| Key | What it does |
|---|---|
| F1 | Dial an Internet board. |
| F2 | Dial a telephone number with ATDT. |
| F3 | Test the modem. |
| F4 | Send the Hayes escape sequence and ATH0 with pauses. |
| F5 | Settings, including sound effects: CRSR up/down selects a row. Left/right changes a value. RETURN selects an action. Choose Apply changes or press RUN/STOP to cancel. |
| F6 | Clear the screen and reset the terminal. |
| F7 | Read the two-line key guide, one keypress at a time. |
| F8 | Quit to BASIC. Press Y to confirm. Hang up first. |
| Left arrow above CTRL | Send Escape. |
| Cursor keys | Send terminal arrow sequences. |
| DEL | Send Backspace, or erase the last letter in a prompt. |
| RUN/STOP | Cancel a prompt; in the terminal send Control-C. |

If each letter appears twice, turn off local echo. If the board prints over the same line, try automatic line feed. If text goes missing, reduce both ends to 300 baud. Settings last for this session only.
