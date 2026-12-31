"""Check the published R5 design and run offline examples. No hardware access."""
from pathlib import Path
import math
import re
import subprocess
import sys
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[2]
HW = ROOT / "hardware/v1.0"


def read(path):
    return (ROOT / path).read_text(encoding="utf-8")


def table(path):
    data = {}
    for line in read(path).splitlines():
        if re.match(r"^\| [A-Z]\d\d ", line):
            row = [c.strip() for c in line.strip("|").split("|")]
            assert row[0] not in data
            data[row[0]] = row
    return data


def budget():
    items = table(HW / "procurement.md")
    bill = table(HW / "BOM.md")
    html = read(HW / "budget.html")
    assert len(items) == 39 and bill.keys() == items.keys()
    batches = [0]*4
    mass = 0
    for key, row in bill.items():
        n = int(row[3][:-1])
        amount = n * int(row[4])
        assert amount == int(row[5]) and n * int(row[6]) == int(row[7]), key
        assert items[key][4] == row[3]
        assert items[key][5] == ("电机含" if key == "S04" else f"¥{amount}")
        batches[int(row[2])-1] += amount
        mass += int(row[7])
        line, = [s for s in html.splitlines() if f"<td>{key}<br>" in s]
        assert f'data-batch="{row[2]}"' in line
        assert re.findall(r'value=(\d+)>', line) == [str(n), row[4], row[6]], key
    assert batches == [346, 704, 681, 569] and mass == 1805
    total = sum(batches) + math.ceil(sum(batches)/10)
    assert total == 2530
    for inc in (0, 250, 1000, 1200, 1500):
        total += inc
        for file in ("README.md", "docs/roadmap.md"):
            assert f"{total:,}" in read(file)
    print("39 items, four batches, mass and cumulative budgets passed")


def design():
    for name, pattern, count in (
        ("docs/v1.0/review.md", r"R5-(\d\d)", 18),
        (HW / "acceptance.md", r"T(\d\d)", 26),
        (HW / "interface-board.md", r"TP(\d\d)", 14),
    ):
        seq = re.findall(r"^\| "+pattern+r" ", read(name), re.M)
        assert list(map(int, seq)) == list(range(1, count+1)), (name, seq)
    for speed in (0.2, 0.3):
        ratio = 1 + math.tan(math.radians(25)) * 220 / (2*260)
        rpm = math.ceil(speed * 60 * ratio * 1.2 / (math.pi * .065))
        assert f"≥{rpm} rpm" in read(HW / "acceptance.md")
    ET.parse(ROOT / "mechanical/v1.0/image/envelope.svg")
    robot = ET.parse(ROOT / "mechanical/v5.0/lattice.example.urdf")
    links = {x.get("name") for x in robot.findall("link")}
    parents = {j.find("child").get("link"): j.find("parent").get("link")
               for j in robot.findall("joint")}
    assert len(parents) == len(robot.findall("joint")) == len(links)-1
    assert links-set(parents) == {"base_footprint"}
    for link in links:
        seen = set()
        while link != "base_footprint":
            assert link not in seen
            seen.add(link)
            link = parents[link]
    print("18 work items, 26 tests, 14 test points, steering and XML passed")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O")
    budget()
    design()
    for script, args in (
        ("testing/v1.0/replay.py", ["--self-test"]),
        ("control/v1.0/step.py", ["--self-test"]),
        ("communication/v2.0/verify.py", []),
        ("communication/v3.0/verify.py", []),
        ("edge-ai/v4.0/verify.py", []),
        ("control/v5.0/verify.py", []),
    ):
        subprocess.run([sys.executable, str(ROOT/script), *args], check=True, cwd=ROOT)
