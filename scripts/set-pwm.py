#!/usr/bin/env python3
"""Set Teensy pin 2 high time in microseconds at 50 Hz, or use 0 to stop."""
import argparse
import os
from pathlib import Path
import select
import struct

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('width_us', type=int)
args = parser.parse_args()
if args.width_us != 0 and not 900 <= args.width_us <= 2100:
    parser.error('use 0 or a pulse width from 900 through 2100 microseconds')

candidates = []
for entry in Path('/sys/class/hidraw').glob('hidraw*'):
    identity = (entry / 'device/uevent').read_text()
    if 'HID_NAME=Teensyduino Teensy CMSIS-DAP' in identity and '/input0' in identity:
        candidates.append('/dev/' + entry.name)
if len(candidates) != 1:
    raise SystemExit(f'Expected one Teensy Raw HID interface, found {candidates}')

command = struct.pack('<BH', 0x82, args.width_us)
fd = os.open(candidates[0], os.O_RDWR | os.O_NONBLOCK)
try:
    os.write(fd, bytes([0]) + command.ljust(64, b'\0'))
    if not select.select([fd], [], [], 2)[0]:
        raise SystemExit('Probe did not respond within 2 seconds')
    response = os.read(fd, 64)
finally:
    os.close(fd)
if response[:2] != bytes([0x82, 0]):
    raise SystemExit(f'PWM command rejected: {response[:2].hex()}')
print(f'Pin 2: {args.width_us} us at 50 Hz' if args.width_us else 'Pin 2: stopped (low)')
