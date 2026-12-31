"""Single-step metrics on a reviewed, uniformly sampled trace."""
import csv
import json
import math
import statistics
import sys


def metrics(samples, t0, threshold):
    if not (threshold > 0 and math.isfinite(threshold) and math.isfinite(t0)):
        raise ValueError("invalid step parameters")
    if not samples or any(not math.isfinite(v) for row in samples for v in row):
        raise ValueError("missing or nonfinite samples")
    if any(not 0 < b[0] - a[0] <= 10 for a, b in zip(samples, samples[1:])):
        raise ValueError("sample order or gap")
    before = [v for t, v in samples if t0-100 <= t < t0]
    tail = [v for t, v in samples if t >= samples[-1][0]-100]
    if len(before) < 10 or samples[0][0] > t0-100 or samples[-1][0] < t0+200:
        raise ValueError("short trace")
    start = statistics.median(before)
    span = statistics.median(tail)-start
    if abs(span) <= threshold or any(max(x)-min(x) > 2*threshold for x in (before, tail)):
        raise ValueError("insufficient amplitude or unstable baseline/plateau")
    trace = [(t-t0, (v-start)/span) for t, v in samples if t >= t0]
    t10, t90 = (next(t for t, y in trace if y >= level) for level in (.1, .9))
    onset = next((t for i, (t, _) in enumerate(trace[:-2])
                  if min(y for _, y in trace[i:i+3])*abs(span) > threshold), None)
    if onset is None:
        raise ValueError("no sustained motion")
    return dict(dead_ms=onset, t10_ms=t10, t90_ms=t90, rise_ms=t90-t10,
                overshoot_pct=100*(max(y for _, y in trace)-1), final=start+span)


if __name__ == "__main__":
    if sys.argv[1:] == ["--self-test"]:
        for sign in (-1, 1):
            data = [(t, sign*max(0, min(100, t-120))) for t in range(0, 401, 10)]
            assert metrics(data, 100, 1)["rise_ms"] == 80
            try:
                metrics(data[:7]+data[8:], 100, 1)
            except ValueError:
                continue
            raise AssertionError("gap accepted")
        print("Step self-test passed")
    else:
        with open(sys.argv[1], encoding="utf-8-sig") as f:
            rows = list(csv.DictReader(f))
        if any(r.get("valid", "1") != "1" for r in rows):
            raise ValueError("invalid measurement")
        print(json.dumps(metrics([(float(r["t_ms"]), float(r["y"])) for r in rows],
                                 float(sys.argv[2]), float(sys.argv[3]))))
