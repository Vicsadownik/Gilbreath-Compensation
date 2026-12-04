#!/usr/bin/env python3
"""Lossless GIL1 encoding of checkpoint_*.txt. Usage: pack_checkpoint.py input.txt or input.gil."""
import struct,sys
from pathlib import Path
HEADER=struct.Struct('<4sQQQQB')
def pack(path):
    lines=path.read_text().splitlines(); p,n,S,c=map(int,lines[1].split()); a=list(map(int,lines[2].split())); assert len(a)==n and sum(a)==S
    h=max((i+1 for i,v in enumerate(a) if v>1),default=0); tail=a[h:]; b=bytearray((len(tail)+7)//8)
    for i,v in enumerate(tail): b[i//8]|=v<<(i%8)
    data=HEADER.pack(b'GIL1',p,n,S,h,c)+struct.pack(f'<{h}I',*a[:h])+b
    assert decode(data)[1]==a
    out=path.with_suffix('.gil');out.write_bytes(data); print(f'{out}: {n} elements, prefix={h}, bytes={len(data)}, raw uint32={4*n}')
def decode(data):
    magic,p,n,S,h,c=HEADER.unpack_from(data); assert magic==b'GIL1' and h<=n and len(data)==HEADER.size+4*h+(n-h+7)//8
    a=list(struct.unpack_from(f'<{h}I',data,HEADER.size))+[(data[HEADER.size+4*h+i//8]>>(i%8))&1 for i in range(n-h)];assert sum(a)==S
    return (p,n,S,c),a
def unpack(path):
    hdr,a=decode(path.read_bytes()); out=path.with_suffix('.restored.txt');out.write_text('# p n S coverage\n'+' '.join(map(str,hdr))+'\n'+''.join(f'{v} ' for v in a)+'\n');print(out)
if __name__=='__main__':
    for name in sys.argv[1:]:
        path=Path(name); (pack if path.suffix=='.txt' else unpack)(path)
