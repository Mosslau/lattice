"""Offline transport fixtures. Never opens a CAN device."""
import re
import struct
from pathlib import Path

DBC = Path(__file__).with_name("vehicle.dbc")
# ID: name, publisher, period ms, body format, signals, reference body
SPEC = {
    0x080: ("ClockSync", "Linux", 100, "<IH", "MasterUs Epoch", (100000, 1)),
    0x180: ("ChassisState", "F103", 20, "<hhBB", "LeftSpeed RightSpeed State FaultFlags", (-120, 130, 1, 0)),
    0x280: ("ControlShadow", "G431", 50, "<hhH", "SpeedRef SteerRef SampleId", (230, -1500, 15)),
}


def crc8(data):
    result = 0xff
    for byte in data:
        result ^= byte
        for _ in range(8):
            result = ((result << 1) ^ (0x1d if result & 0x80 else 0)) & 0xff
    return result ^ 0xff


def encode(mid, count, values=None):
    spec = SPEC[mid]
    body = struct.pack(spec[3], *(spec[5] if values is None else values)) + bytes([count])
    return body + bytes([crc8(mid.to_bytes(2, "big") + body)])


def receive(mid, data, previous=None):
    if mid not in SPEC or len(data) != 8:
        return "format"
    if crc8(mid.to_bytes(2, "big") + data[:7]) != data[7]:
        return "crc"
    if previous is not None and data[6] != (previous + 1) % 256:
        return "sequence"
    fields = struct.unpack(SPEC[mid][3], data[:6])
    if (mid == 0x180 and fields[2] > 2) or (mid == 0x280 and abs(fields[1]) > 9000):
        return "range"
    return "ok"


def check(test, reason):
    if not test:
        raise ValueError(reason)


def main():
    check(crc8(b"123456789") == 0x4b, "SAE-J1850 check")
    text = DBC.read_text(encoding="utf-8")
    parts = re.split(r"^BO_ ", text, flags=re.M)[1:]
    check(len(parts) == len(SPEC), "message count")
    try:
        import cantools
    except ImportError:
        db = None
        print("cantools unavailable; structural checks only for DBC")
    else:
        db = cantools.database.load_file(str(DBC), strict=True)
    for mid, (name, sender, period, fmt, names, sample) in SPEC.items():
        block, = [s for s in parts if s.startswith(f"{mid} {name}: 8 {sender}\n")]
        check(f'BA_ "GenMsgCycleTime" BO_ {mid} {period};' in text, "period")
        signals = re.findall(r" SG_ (\w+) : (\d+)\|(\d+)@1([+-]) \(1,0\)", block)
        expected = []
        offset = 0
        for field, code in zip(names.split() + ["Counter", "Crc8"], fmt[1:] + "BB"):
            width = struct.calcsize("<" + code) * 8
            expected.append((field, str(offset), str(width), "-" if code.islower() else "+"))
            offset += width
        check(signals == expected and offset == 64, name)
        data = encode(mid, 0)
        check(receive(mid, data, 255) == "ok", "rollover")
        check(receive(mid, data[:-1]) == "format", "short")
        check(receive(mid, data, 0) == "sequence", "duplicate")
        check(receive(mid, encode(mid, 2), 0) == "sequence", "gap")
        check(receive(mid, encode(mid, 1), 2) == "sequence", "old")
        for bit in range(64):
            bad = bytearray(data)
            bad[bit // 8] ^= 1 << (bit % 8)
            check(receive(mid, bad) == "crc", f"bit {bit}")
        if db is not None:
            msg = db.get_message_by_frame_id(mid)
            values = dict(zip(names.split(), sample))
            values.update(Counter=0, Crc8=data[-1])
            check(msg.encode(values) == data and msg.decode(data) == values, "cantools")
        print(f"{mid:03X} {name} {data.hex(' ')}")
    check(receive(0x181, data) == "format", "unknown")
    check(receive(0x180, data) == "crc", "wrong ID")
    check(receive(0x180, encode(0x180, 0, (0, 0, 3, 0))) == "range", "state")
    check(receive(0x280, encode(0x280, 0, (1, 9001, 0))) == "range", "angle")
    print("PASS; offline only")


if __name__ == "__main__":
    main()
