"""Offline policy checks only. No model, device or network access."""
from math import isfinite


def evaluate(durations, promoted=False, previous_ok=True, confirmed=True):
    fallback = "disable" if not previous_ok else ("restore" if promoted else "drop")
    if not confirmed:
        return fallback
    late = 0
    for ms in durations:
        if not isfinite(ms) or ms < 0:
            return fallback
        late = late + 1 if ms > 50 else 0
        if late >= 3:
            return fallback
    return "observe"


if __name__ == "__main__":
    assert evaluate([51, 52, 50, 80, 81]) == "observe"
    assert evaluate([51, 52, 53]) == "drop"
    assert evaluate([51, 52, 53], True) == "restore"
    assert evaluate([float("nan")], True, False) == "disable"
    assert evaluate([], True, confirmed=False) == "restore"
    print("A/B policy examples passed")
