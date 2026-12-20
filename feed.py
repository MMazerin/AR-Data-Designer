import csv
import json
import sys
import time
import urllib.request
import zipfile
import xml.etree.ElementTree as ET
from pathlib import Path
from decimal import Decimal
from tempfile import NamedTemporaryFile


def excel(path):
    with zipfile.ZipFile(path) as book:
        def read(name):
            return ET.fromstring(book.read("xl/" + name))

        strings = []
        if "xl/sharedStrings.xml" in book.namelist():
            strings = ["".join(s.itertext()) for s in read("sharedStrings.xml")]
        for row in read("worksheets/sheet1.xml").findall(".//{*}row"):
            cells = {}
            for c in row.findall("{*}c"):
                key = c.get("r").rstrip("0123456789")
                v = c.findtext("{*}v", "")
                if c.get("t") == "s":
                    v = strings[int(v)]
                elif c.get("t") == "inlineStr":
                    v = "".join(c.itertext())
                cells[key] = v
            if any(cells.values()):
                yield cells["A"], cells["B"]


def load(source):
    if source.startswith(("https://", "http://")):
        with urllib.request.urlopen(source, timeout=5) as response:
            data = json.load(response)
    elif source.lower().endswith(".xlsx"):
        return list(excel(source))[1:]
    elif source.lower().endswith(".csv"):
        with open(source, encoding="utf-8-sig", newline="") as stream:
            sep = ";" if ";" in stream.readline() else ","
            stream.seek(0)
            data = list(csv.DictReader(stream, delimiter=sep))
    else:
        data = json.loads(Path(source).read_text(encoding="utf-8-sig"))
    return [(item["label"], item["value"]) for item in data]


def update(source, target):
    if not source.startswith(("https://", "http://")) and Path(source).resolve() == target.resolve():
        raise ValueError
    rows = load(source)
    if not 1 <= len(rows) <= 64:
        raise ValueError
    lines = []
    for name, raw in rows:
        number = Decimal(str(raw).replace(",", "."))
        if not isinstance(name, str) or not name.strip() or not name.isprintable():
            raise ValueError
        if not number.is_finite() or abs(number) > 10**12:
            raise ValueError
        lines.append(f"{name.strip()}\t{number:.2f}\n")
    payload = "".join(lines).encode("utf-8-sig")
    if target.exists() and target.read_bytes() == payload:
        return
    target.parent.mkdir(parents=True, exist_ok=True)
    with NamedTemporaryFile(dir=target.parent, delete=False) as f:
        f.write(payload)
    temp = Path(f.name)
    try:
        temp.replace(target)
    finally:
        temp.unlink(missing_ok=True)


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("Source et sortie requises / Source and output required: feed.py SOURCE chart.tsv")
    while True:
        try:
            update(sys.argv[1], Path(sys.argv[2]))
            print("À jour / Updated", flush=True)
        except Exception as error:
            print("Lecture ou écriture impossible / Read or write failed", type(error).__name__, flush=True)
        time.sleep(2)
