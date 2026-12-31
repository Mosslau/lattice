"""Integrate valid wheel and energy intervals from a V1.0 log."""
import argparse
import csv
import json
import math
from collections import Counter


def replay(rows, left, right):
    if not all(math.isfinite(v) and v > 0 for v in (left, right)):
        raise ValueError("positive metres per count required")
    quality = Counter()
    previous = None
    distance = displacement = energy = seconds = 0.0
    seen = set()
    for row in rows:
        quality["rows"] += 1
        try:
            session = row["session"].strip()
            seq, time, lc, rc = (int(row[k]) for k in
                                 ("seq", "t_ms", "left_count", "right_count"))
            voltage, current = float(row["voltage_v"]), float(row["current_a"])
            power = voltage * current
            if not session or min(seq, time) < 0 or not math.isfinite(power) or voltage <= 0:
                raise ValueError
        except (KeyError, TypeError, AttributeError, ValueError):
            quality["invalid"] += 1
            previous = None
            continue
        key = (session, seq)
        if key in seen:
            quality["duplicate"] += 1
            continue
        seen.add(key)
        if previous is not None:
            sid, n, t, l, r, w = previous
            if sid != session:
                quality["session_change"] += 1
            elif seq < n:
                quality["out_of_order"] += 1
                continue
            elif time <= t:
                quality["clock_reset"] += 1
            elif seq > n + 1:
                quality["sequence_gap_slots"] += seq - n - 1
            elif time - t > 100:
                quality["time_gap"] += 1
            else:
                dt = (time - t) / 1000
                delta = ((lc - l) * left + (rc - r) * right) / 2
                distance += abs(delta)
                displacement += delta
                energy += (power + w) * dt / 7200
                seconds += dt
                quality["intervals"] += 1
        previous = session, seq, time, lc, rc, power
    return dict(distance_m=distance, displacement_m=displacement,
                energy_wh=energy, valid_seconds=seconds, quality=dict(quality))


def self_test():
    def sample(n, t, count, sid="A"):
        return dict(session=sid, seq=n, t_ms=t, left_count=count,
                    right_count=count, voltage_v=10, current_a=2)
    rows = [sample(0, 0, 0), sample(1, 50, 10), sample(1, 50, 10),
            sample(3, 150, 30), sample(2, 100, 20), sample(4, 1, 0),
            sample(5, 51, -10), sample(0, 0, 0, "B"), {}, sample(1, 200, 20, "B")]
    result = replay(rows, 0.001, 0.003)
    assert math.isclose(result["distance_m"], 0.04)
    assert math.isclose(result["energy_wh"], 2/3600)
    assert result["displacement_m"] == 0
    assert result["quality"] == dict(rows=10, intervals=2, duplicate=1,
        sequence_gap_slots=1, out_of_order=1, clock_reset=1, session_change=1, invalid=1)
    assert replay([sample(0, 0, 0), sample(1, 200, 1)], 1, 1)["quality"]["time_gap"] == 1
    print("Replay self-test passed")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv_path", nargs="?")
    parser.add_argument("--left", type=float, help="left metres per count")
    parser.add_argument("--right", type=float, help="right metres per count")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        self_test()
    elif args.csv_path and args.left and args.right:
        with open(args.csv_path, encoding="utf-8-sig", newline="") as stream:
            print(json.dumps(replay(csv.DictReader(stream), args.left, args.right), indent=2))
    else:
        parser.error("provide a CSV and both --left and --right, or --self-test")
