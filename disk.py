"""Make a single-file standard 35-track Commodore 1541 disk."""
from pathlib import Path

counts = [0]+[21]*17+[19]*7+[18]*6+[17]*5
image = bytearray(256*sum(counts))
def sector(track, index):
    assert 1 <= track <= 35 and 0 <= index < counts[track]
    i = 256*(sum(counts[:track])+index)
    return memoryview(image)[i:i+256]

prg = Path('build/commodoreonline.prg').read_bytes()
blocks = (len(prg)+253)//254
free = {(t,i) for t in range(1,36) for i in range(counts[t])}
free -= {(18,0),(18,1)}
chain = sorted(s for s in free if s[0]!=18)[:blocks]
assert len(chain)==blocks
free.difference_update(chain)
for i, pos in enumerate(chain):
    b = sector(*pos)
    chunk = prg[254*i:254*(i+1)]
    b[:2] = bytes(chain[i+1] if i+1<blocks else (0,len(chunk)+1))
    b[2:2+len(chunk)] = chunk
bam = sector(18,0)
bam[:3] = bytes((18,1,65))
for t,i in free:
    bam[4*t] += 1
    bam[4*t+1+i//8] |= 1<<(i%8)
bam[144:171] = b'COMMODOREONLINE!\xa0\xa001\xa02A\xa0\xa0\xa0\xa0'
d = sector(18,1)
d[:5] = bytes((0,255,0x82,*chain[0]))
d[5:21] = b'COMMODOREONLINE!'
d[30:32] = blocks.to_bytes(2,'little')
# Verify the directory and read back via the on-disk chain, not allocation order.
readback = bytearray()
pos = tuple(d[3:5])
seen = set()
while pos[0]:
    assert pos not in seen and pos not in free
    seen.add(pos)
    b = sector(*pos)
    readback += b[2:256 if b[0] else b[1]+1]
    pos = tuple(b[:2])
assert readback == prg and len(image)==174848
Path('build/commodoreonline.d64').write_bytes(image)
print('D64 PRG readback passed:', blocks, 'blocks')
