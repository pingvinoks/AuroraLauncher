#!/bin/bash
# Aurora Launcher: закрепить панель инстанса внизу и перезапустить форк.
set -e
APP="/Applications/Aurora Launcher.app"
CFG="$HOME/Library/Application Support/AuroraLauncher/auroralauncher.cfg"
pkill -TERM -f auroralauncher 2>/dev/null || true
sleep 2
python3 - "$CFG" <<'PY'
import base64,re,struct,sys
from pathlib import Path
p=Path(sys.argv[1]); t=p.read_text()
m=re.search(r'^MainWindowState=(.+)$',t,re.M)
s=m.group(1).strip().strip('"')
b=bytearray(base64.b64decode(s)); i=b.find(b'\xfc'); n,=struct.unpack_from('>i',b,i+1); q=i+5
for _ in range(n):
 off=q; _,=struct.unpack_from('>i',b,q); q+=4
 cnt,=struct.unpack_from('>i',b,q); q+=4
 names=[]
 for _ in range(cnt):
  l,=struct.unpack_from('>i',b,q); q+=4
  names.append(bytes(b[q:q+l]).decode('utf-16-be')); q+=l+17
 if 'instanceToolBar' in names: struct.pack_into('>i',b,off,3)  # QInternal::BottomDock
p.write_text(t[:m.start(1)]+base64.b64encode(bytes(b)).decode()+t[m.end(1):])
print('Aurora Launcher: панель инстанса снизу.')
PY
open "$APP"
