"""Abstract arbitration only. A state label never enables a physical output."""
from itertools import product

STATES = ("disabled", "manual", "auto", "handover", "locked")


def transition(state, fault=False, takeover=False, stopped=False, new_manual=False,
               reset=False, auto_ready=False, auto_request=False):
    if fault or state not in STATES:
        return "locked"
    if state == "locked":
        return "disabled" if stopped and reset else "locked"
    if state == "auto" and takeover:
        return "handover"
    if state in ("disabled", "handover"):
        return "manual" if stopped and new_manual else state
    if state == "manual" and stopped and auto_ready and auto_request and not takeover:
        return "auto"
    return state


if __name__ == "__main__":
    for s in STATES:
        for flags in product((False, True), repeat=6):
            assert transition(s, True, *flags) == "locked"
    assert transition("auto", takeover=True, new_manual=True) == "handover"
    assert transition("handover", new_manual=True) == "handover"
    assert transition("handover", stopped=True, new_manual=True) == "manual"
    assert transition("locked", stopped=True, reset=True, new_manual=True) == "disabled"
    assert transition("manual", stopped=True, auto_ready=True, auto_request=True) == "auto"
    print("Arbitration examples and 320 fault combinations passed")
