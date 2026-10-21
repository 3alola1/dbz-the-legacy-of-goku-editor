from pathlib import Path
import sys, struct
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'Build' / 'ArmTools'))
from keystone import Ks, KS_ARCH_ARM, KS_MODE_THUMB, KS_MODE_LITTLE_ENDIAN
root = Path(__file__).resolve().parents[1]
base = 0x09100000
source = (root / 'Source' / 'ingame_debugger.s').read_text()
texts = {'debug_label':'Game Debugger','help_label':'A Apply  B Back  L/R +/-10','state_format':'Room state: %d (0 = auto)','x_format':'Arrival X: %d','y_format':'Arrival Y: %d','face_down':'Facing: Down','face_up':'Facing: Up','face_left':'Facing: Left','face_right':'Facing: Right','action_character':'Apply: Character only','action_travel':'Apply: Travel only','action_both':'Apply: Character + travel'}
source = source.replace('TEXT_LITERALS', '\n'.join(k+':\n.hword '+','.join(str(ord(c)) for c in v)+',0' for k,v in texts.items()))
blob = bytes(Ks(KS_ARCH_ARM, KS_MODE_THUMB | KS_MODE_LITTLE_ENDIAN).asm(source, addr=base)[0])
assert blob[:8] == b'BFDEBUG1'
relocs = [at for at in range(0, len(blob)-3, 4) if base <= struct.unpack_from('<I', blob, at)[0] < base+len(blob)]
lines = ['// Generated from ingame_debugger.s by Tools/build_ingame_debugger.py.', '#pragma once', '#include <cstdint>', 'namespace fury::ingame {', 'inline constexpr uint32_t codeBase = 0x09100000;', 'inline constexpr uint8_t code[] = {']
lines += [' '+','.join('0x%02x'%v for v in blob[i:i+20])+',' for i in range(0,len(blob),20)]
lines += ['};','inline constexpr uint32_t codeRelocations[] = {'+','.join(str(n) for n in relocs)+'};','}']
(root / 'Source' / 'ingame_debugger_code.hpp').write_text('\n'.join(lines)+'\n')
(root / 'Build' / 'ingame-debugger.bin').write_bytes(blob)
print('ARM7TDMI debugger:',len(blob),'bytes;',len(relocs),'relocations')
