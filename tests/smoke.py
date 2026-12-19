"""Run the actual PRG under a 6502 CPU, stubbing only ROM device calls."""
from pathlib import Path
from py65.devices.mpu6502 import MPU

cpu = MPU(pc=2061)
ram = cpu.memory
prg = Path('build/commodoreonline.prg').read_bytes()
assert prg[:2] == b'\x01\x08' and b'\x9e2061' in prg[:14]
ram[2049:2047+len(prg)] = prg[2:]
ram[1] = 55
channel = 0
rx = bytearray()
tx = bytearray()
rates = []

def screen():
    return ''.join(chr(c+96 if 1<=c<=26 else c) for c in (v & 127 for v in ram[1024:2024]))

def run(keys=b''):
    global channel
    keys = bytearray(keys)
    for _ in range(2000000):
        pc = cpu.pc
        if pc < 0xff00:
            assert pc >= 0x0800, hex(pc)
            cpu.step()
            continue
        cpu.p &= ~cpu.CARRY
        if pc == 0xffbd:
            addr = cpu.x + 256*cpu.y
            rates.append(ram[addr:addr+2])
        elif pc == 0xffba:
            assert cpu.x == 2
        elif pc == 0xffc0:
            cpu.p |= cpu.CARRY
            cpu.a = 240
        elif pc == 0xffc6: channel = 2
        elif pc == 0xffc9: channel = 3
        elif pc == 0xffcc: channel = 0
        elif pc == 0xffd2:
            if channel == 3:
                tx.append(cpu.a)
        elif pc == 0xffe4:
            if channel == 2: cpu.a = rx.pop(0) if rx else 0
            elif keys: cpu.a = keys.pop(0)
            elif rx: cpu.a = 0
            else: return
            cpu.FlagsNZ(cpu.a)
        elif pc == 0xffde:
            t = cpu.processorCycles // 16500
            cpu.a, cpu.x, cpu.y = t&255, t>>8&255, t>>16
        elif pc != 0xffc3: raise AssertionError(hex(pc))
        ram[pc]=0x60
        cpu.step()
    raise AssertionError('timeout')

run()
assert 'commodoreOnline!' in screen() and rates == [[6,0]], (screen(), rates)
def voice(n):
    v=0xd400+7*n
    return ram[v]+256*ram[v+1],ram[v+4],ram[v+5],ram[v+6]
assert ram[0xd418]==11 and [voice(i)[0] for i in range(3)]==[8909,11225,13349]
run(b'\x86')
assert tx == b'AT\r' and 'Waiting' in screen()
rx.extend(b'AT\r\nOK\r\n')
run()
assert voice(0)==(17818,17,10,0) and voice(1)[0]==47840
assert 'Modem OK' in screen(),(screen()[-40:],rx,cpu.processorCycles)
run(b'\x85BBS.EXAMPLE.ORG\r\r\r')
assert voice(0)[0]==5960
assert tx.endswith(b'ATDTbbs.example.org:23\r'),tx
menu,down,up,right,left = b'\x87',b'\x11',b'\x91',b'\x1d',b'\x9d'
before = bytes(tx)
run(menu)
assert 'SETTINGS' in screen() and 'Baud rate' in screen() and '300' in screen()
assert ram[1024+6*40+3] == 128+ord('>')
run(b'BELW')
assert '300' in screen() and screen().count('Off')==2
run(right+down+left+down+b'\r')
assert '1200' in screen() and screen().count(' On ')==3 and rates==[[6,0]]
rx.extend(b'\r\nIncoming')
run()
assert 'SETTINGS' in screen() and 'Incoming' not in screen()
run(b'\x03')
assert 'Incoming' in screen() and '300' in screen()[-40:] and tx==before
run(menu+up+b'\r')
assert 'F5 Settings' in screen()
run(menu+right+down*5+b'\r')
assert rates[-1] == [8,0] and '1200' in screen()
run(menu+down*4+b'\r')
assert 'Setup: AT+CONFIG' in screen()
run(b'\x03')
assert 'SETTINGS' in screen() and tx==before
run(b'\r\r')
assert tx.endswith(b'AT+CONFIG\r'),tx
run(b'\x89' + b'5551234\r')
assert tx.endswith(b'ATDT5551234\r')
run(b'\x8b')
rx.extend(b'\x1b[2;3HWelcome')
run()
assert screen()[42:49] == 'Welcome', screen()
print('6502 PRG startup, display, serial settings, modem test and dialing passed')
run(b'\x85\x03')
assert tx.endswith(b'ATDT5551234\r') and 'F1 Dial' in screen()
run(menu+down+right+down+right+down*3+b'\rX')
assert tx.endswith(b'x') and 'Welcomex' in screen()
run(b'\x8a')
assert tx.endswith(b'+++ATH0\r')
print('Cancel, local echo and hang-up passed')

run(menu+down*4+b'\r')
assert 'Turn local echo off first' in screen() and screen().count(' On ')==3
run(b'\x03')
rx.extend(b'\rNext')
run()
assert screen()[80:84]=='Next'
print('Settings navigation, live reception, apply, cancel and Wi-Fi guard passed')

assert voice(0)[0]==4455
rx.extend(b'\x07')
run()
assert voice(0)==(17818,17,10,0)
change_sound=menu+down*3+right
run(change_sound+b'\x03')
assert ram[0xd418]==11
run(change_sound+down*2+b'\r')
rx.extend(b'\x07')
run()
assert not any(ram[0xd400:0xd419])
run(change_sound+down*2+b'\r')
assert ram[0xd418]==11 and voice(0)[0]==17818
run(b'\x86')
rx.extend(b'ERROR\r')
run()
assert voice(0)[0]==3340
print('SID startup, dialing, bell, alerts, mute and re-enable passed')
