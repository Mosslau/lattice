"""Offline synthetic queue and ingestion checks. No device or network access."""
import json
import sqlite3
from pathlib import Path
from tempfile import TemporaryDirectory

KEY = "vehicle_id,node_id,boot_session_id,seq_num"
CAPACITY = 3  # intentionally tiny to force wrap
COLUMNS = "vehicle_id TEXT,node_id TEXT,boot_session_id TEXT,seq_num INTEGER,body TEXT"


def enqueue(db, row):
    with db:
        ticket = db.execute("SELECT ticket FROM cursor_state").fetchone()[0]
        slot = ticket % CAPACITY
        if db.execute("SELECT 1 FROM queue WHERE slot=?", (slot,)).fetchone():
            return False
        db.execute("INSERT INTO queue VALUES(?,?,?,?,?,?,?)", (slot, ticket, *row))
        db.execute("UPDATE cursor_state SET ticket=ticket+1")
        return True


def ingest(cloud, row):
    with cloud:
        inserted = cloud.execute(
            f"INSERT INTO samples VALUES(?,?,?,?,?) ON CONFLICT({KEY}) DO NOTHING", row)
        if inserted.rowcount:
            return "stored"
        old = cloud.execute(
            f"SELECT body FROM samples WHERE ({KEY})=(?,?,?,?)", row[:-1]).fetchone()
        if old[0] == row[-1]:
            return "duplicate"
        cloud.execute("INSERT OR IGNORE INTO conflicts VALUES(?,?,?,?,?)", row)
        return "conflict"


def transmit(edge, cloud, ack=True):
    ticket, *row = edge.execute(
        f"SELECT ticket,{KEY},body FROM queue ORDER BY ticket LIMIT 1").fetchone()
    result = ingest(cloud, row)
    if ack:
        with edge:
            edge.execute("DELETE FROM queue WHERE ticket=?", (ticket,))
    return result


def sample(seq, session="run1/a", current=1):
    body = dict(t_ms=50*seq, left_count=seq*10, right_count=seq*11,
                voltage_v=7.4, current_a=current)
    return ("lab", "f103", session, seq, json.dumps(body, sort_keys=True))


def check(path):
    edge = sqlite3.connect(path)
    cloud = sqlite3.connect(":memory:")
    edge.executescript(f"""
        CREATE TABLE queue(slot INTEGER PRIMARY KEY,ticket INTEGER,{COLUMNS});
        CREATE TABLE cursor_state(ticket INTEGER);
        INSERT INTO cursor_state VALUES(0);
    """)
    cloud.executescript(f"""
        CREATE TABLE samples({COLUMNS},PRIMARY KEY({KEY}));
        CREATE TABLE conflicts({COLUMNS},PRIMARY KEY({KEY},body));
    """)
    for i in range(CAPACITY):
        assert enqueue(edge, sample(i))
    assert not enqueue(edge, sample(3))
    edge.execute("DELETE FROM queue")  # interrupted before commit
    edge.close()
    edge = sqlite3.connect(path)
    assert edge.execute("SELECT count(*) FROM queue").fetchone()[0] == 3
    assert transmit(edge, cloud, ack=False) == "stored"
    edge.close()
    edge = sqlite3.connect(path)
    assert transmit(edge, cloud) == "duplicate"
    assert enqueue(edge, sample(4))
    for _ in range(3):
        assert transmit(edge, cloud) == "stored"
    assert edge.execute("SELECT count(*) FROM queue").fetchone()[0] == 0
    for _ in range(2):
        assert ingest(cloud, sample(0, current=-1)) == "conflict"
    assert cloud.execute("SELECT count(*) FROM conflicts").fetchone()[0] == 1
    assert ingest(cloud, sample(0)) == "duplicate"
    assert ingest(cloud, sample(0, session="run2/a")) == "stored"
    assert cloud.execute("SELECT count(*) FROM samples").fetchone()[0] == 5
    assert (512*1024//4096-3)*((4096-128)//128) == 3875
    edge.close()
    cloud.close()
    print("PASS synthetic R5-11: 5 samples, 1 isolated conflict, 1 overflow gap")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O to enable validation")
    with TemporaryDirectory() as folder:
        check(Path(folder) / "queue.db")
