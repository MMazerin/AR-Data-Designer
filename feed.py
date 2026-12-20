import argparse
import os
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


def excel(path, sheet=1):
    with zipfile.ZipFile(path) as book:
        def read(name):
            return ET.fromstring(book.read("xl/" + name))

        strings = []
        if "xl/sharedStrings.xml" in book.namelist():
            strings = ["".join(s.itertext()) for s in read("sharedStrings.xml")]
        for row in read(f"worksheets/sheet{sheet}.xml").findall(".//{*}row"):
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
                yield cells


def field(record, path):
    if isinstance(record, dict) and path in record:
        return record[path]
    for part in path.split("."):
        record = record[int(part)] if isinstance(record, list) else record[part]
    return record


def load(source, label="label", value="value", root="", sheet=1):
    if source.startswith(("https://", "http://")):
        req = urllib.request.Request(source)
        token = os.environ.get("MMAR_TOKEN")
        if token:
            if not source.startswith("https://"):
                raise ValueError("HTTPS")
            # Refuse redirects when sending a credential.
            class DirectOnly(urllib.request.HTTPRedirectHandler):
                def redirect_request(self, *args):
                    return None
            req.add_unredirected_header("Authorization", "Bearer " + token)
            opener = urllib.request.build_opener(DirectOnly)
        else:
            opener = urllib.request.build_opener()
        with opener.open(req, timeout=5) as response:
            body = response.read(4_000_001)
            if len(body) > 4_000_000:
                raise ValueError
            data = json.loads(body)
    elif source.lower().endswith(".xlsx"):
        rows = iter(excel(source, sheet))
        headers = {title: key for key, title in next(rows).items()}
        x = headers.get(label, "A" if label == "label" else None)
        y = headers.get(value, "B" if value == "value" else None)
        if x == y or not x or not y:
            raise ValueError
        return [(row[x], row[y]) for row in rows]
    elif source.lower().endswith(".csv"):
        with open(source, encoding="utf-8-sig", newline="") as stream:
            sep = ";" if ";" in stream.readline() else ","
            stream.seek(0)
            data = list(csv.DictReader(stream, delimiter=sep))
    else:
        data = json.loads(Path(source).read_text(encoding="utf-8-sig"))
    if root:
        data = field(data, root)
    return [(field(item, label), field(item, value)) for item in data]


def update(source, target, **options):
    if not source.startswith(("https://", "http://")) and Path(source).resolve() == target.resolve():
        raise ValueError
    rows = load(source, **options)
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


def main():
    parser = argparse.ArgumentParser(description="Flux local Unreal / Local Unreal feed", add_help=False)
    parser.add_argument("-h", "--help", action="help", help="Aide / Help")
    parser.add_argument("source", help="Fichier ou URL / File or URL")
    parser.add_argument("target", type=Path, help="Fichier .tsv / .tsv file")
    parser.add_argument("--label", default="label", help="Champ du nom / Name field")
    parser.add_argument("--value", default="value", help="Champ du nombre / Numeric field")
    parser.add_argument("--root", default="", help="Chemin du tableau JSON / JSON array path")
    parser.add_argument("--sheet", default=1, type=int, help="Numéro XML Excel / Excel XML number")
    parser.add_argument("--interval", default=2, type=float, help="Intervalle en secondes / Interval in seconds")
    parser.add_argument("--once", action="store_true", help="Un passage / One pass")
    args = parser.parse_args()
    if args.target.suffix.lower() != ".tsv" or not 0.2 <= args.interval <= 86400:
        sys.exit("Sortie .tsv et intervalle de 0.2 à 86400 s requis / Require .tsv output and interval of 0.2 to 86400 s")
    previous = None
    while True:
        try:
            update(args.source, args.target, label=args.label, value=args.value, root=args.root, sheet=args.sheet)
            status = "À jour / Updated"
            code = 0
        except Exception as error:
            status = "Échec, données conservées / Failed, data retained - " + type(error).__name__
            code = 1
        if status != previous:
            print(status, flush=True)
            previous = status
        if args.once:
            return code
        time.sleep(args.interval)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        pass
