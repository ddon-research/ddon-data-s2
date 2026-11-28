# Checks the two how-to snippets on real files (count/list only).
import struct, sys

def table_head(path):
    with open(path, 'rb') as f:
        version, count = struct.unpack('<II', f.read(8))
    print(path, 'version', version, 'count', count)

def archive_head(path):
    with open(path, 'rb') as f:
        magic, version, num = struct.unpack('<4sHH', f.read(8))
        print(path, magic, 'version', version, 'entries or ids', num)
        if magic == b'ARCS':
            ids = struct.unpack('<%dQ' % num, f.read(8 * num))
            for i in ids:
                print('  0x%016x' % i)

table_head('D:/DDON_02030004/nativePC/rom/ui/gui_cmn/ui/00_param/achievement.acv')
archive_head('D:/DDON_02030004/nativePC/rom/equip_preset_job07/rom/wp/wp302000.arc')
