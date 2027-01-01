#!/usr/bin/env python3
"""Preuzima HaGeZi liste i pravi data/biglist.bin (sortirani FNV-1a 64 hesevi)."""
import struct, sys, urllib.request
from pathlib import Path

BASE = "https://raw.githubusercontent.com/hagezi/dns-blocklists/main/wildcard/"
LISTS = ["light-onlydomains.txt", "gambling.medium-onlydomains.txt"]
OUT = Path(__file__).resolve().parent.parent / "data" / "biglist.bin"

def fnv1a(s):
    h = 0xcbf29ce484222325
    for b in s.encode():
        h = ((h ^ b) * 0x100000001b3) & 0xffffffffffffffff
    return h

domains = set()
for name in LISTS:
    text = urllib.request.urlopen(BASE + name, timeout=60).read().decode()
    found = {l.strip().lower() for l in text.splitlines() if l.strip() and not l.startswith("#")}
    if len(found) < 1000:
        sys.exit(f"{name}: sumnjivo malo domena ({len(found)}), prekidam")
    print(name, len(found))
    domains |= found

hashes = sorted({fnv1a(d) for d in domains})
OUT.parent.mkdir(exist_ok=True)
OUT.write_bytes(struct.pack(f"<{len(hashes)}Q", *hashes))
print(f"ukupno {len(hashes)} domena, {OUT.stat().st_size // 1024} KB -> {OUT}")
if "connectivitycheck.gstatic.com" in domains: print("PAZNJA: connectivitycheck je na listi")
for d in sys.argv[1:]:
    p = d.split(".")
    print(d, any(".".join(p[i:]) in domains for i in range(len(p) - 1)))
