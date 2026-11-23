#!/usr/bin/env python3
"""Parse Delphi (TPF0) form resources out of HDSentinel.exe and emit:
   - a component tree per form
   - a flat list of string-valued properties (captions, hints, items...)
   This is pure static resource parsing; nothing is executed.
"""
import sys, json
import pefile

PATH = sys.argv[1] if len(sys.argv) > 1 else "HDSentinel.exe"
pe = pefile.PE(PATH)

VA_NULL, VA_LIST, VA_INT8, VA_INT16, VA_INT32 = 0, 1, 2, 3, 4
VA_EXTENDED, VA_STRING, VA_IDENT, VA_FALSE, VA_TRUE = 5, 6, 7, 8, 9
VA_BINARY, VA_SET, VA_LSTRING, VA_NIL, VA_COLLECTION = 10, 11, 12, 13, 14
VA_SINGLE, VA_CURRENCY, VA_DATE, VA_WSTRING, VA_INT64, VA_UTF8, VA_DOUBLE = 15, 16, 17, 18, 19, 20, 21


class R:
    def __init__(self, b):
        self.b = b
        self.i = 0

    def u8(self):
        v = self.b[self.i]; self.i += 1; return v

    def take(self, n):
        v = self.b[self.i:self.i+n]; self.i += n; return v

    def sstr(self):
        n = self.u8()
        return self.take(n).decode("latin-1")

    def at_end(self):
        return self.i >= len(self.b)


def read_value(r):
    t = r.u8()
    if t == VA_NULL:
        return None
    if t == VA_LIST:
        out = []
        while True:
            v = read_value(r)
            if v is None and r.b[r.i-1] == VA_NULL:
                break
            out.append(v)
        return out
    if t == VA_INT8:
        v = r.b[r.i]; r.i += 1
        return v - 256 if v > 127 else v
    if t == VA_INT16:
        v = int.from_bytes(r.take(2), "little", signed=True); return v
    if t == VA_INT32:
        v = int.from_bytes(r.take(4), "little", signed=True); return v
    if t == VA_INT64:
        v = int.from_bytes(r.take(8), "little", signed=True); return v
    if t == VA_EXTENDED:
        return {"_extended": r.take(10).hex()}
    if t in (VA_STRING, VA_LSTRING):
        return r.sstr()
    if t == VA_UTF8:
        n = r.u8(); return r.take(n).decode("utf-8", "replace")
    if t == VA_WSTRING:
        n = r.u8(); return r.take(n * 2).decode("utf-16-le", "replace")
    if t == VA_IDENT:
        return {"_ident": r.sstr()}
    if t == VA_FALSE:
        return False
    if t == VA_TRUE:
        return True
    if t == VA_BINARY:
        n = int.from_bytes(r.take(4), "little")
        raw = r.take(n)
        return {"_binary_len": n, "_binary_hex": raw[:32].hex()}
    if t == VA_SET:
        items = []
        while True:
            s = r.sstr()
            if s == "":
                break
            items.append(s)
        return {"_set": items}
    if t == VA_NIL:
        return None
    if t == VA_COLLECTION:
        items = []
        while True:
            if r.b[r.i] == VA_NULL:
                r.i += 1
                break
            r.u8()  # item marker (vaList)
            props = read_props(r)
            items.append({"props": props})
        return {"_collection": items}
    if t in (VA_SINGLE,):
        return {"_single": r.take(4).hex()}
    if t == VA_DOUBLE:
        return {"_double": r.take(8).hex()}
    if t == VA_CURRENCY:
        return {"_currency": r.take(8).hex()}
    if t == VA_DATE:
        return {"_date": r.take(8).hex()}
    # otherwise: short string with length prefix already consumed as type byte
    n = t
    return r.take(n).decode("latin-1")


STRINGY = {"caption", "text", "hint", "title", "lines", "items", "filter", "filterindex",
           "filename", "url", "shortcut", "helptopic", "columntext", "value", "filedescription"}


def read_props(r, end_on_null=True):
    props = []
    while True:
        if r.at_end():
            break
        if end_on_null:
            if r.b[r.i] == 0:
                r.i += 1
                break
        name = r.sstr()
        if name == "":
            break
        val = read_value(r)
        props.append((name, val))
        if not end_on_null:
            break
    return props


def read_object(r, depth=0):
    cls = r.sstr()
    name = r.sstr()
    props = read_props(r)
    children = []
    while not r.at_end() and r.b[r.i] != 0:
        children.append(read_object(r, depth + 1))
    if not r.at_end() and r.b[r.i] == 0:
        r.i += 1
    return {"cls": cls, "name": name, "props": props, "children": children}


forms = {}
for e in pe.DIRECTORY_ENTRY_RESOURCE.entries:
    if e.id == 10:  # RCDATA
        for ent in e.directory.entries:
            nm = ent.name.string.decode() if ent.name else str(ent.id)
            d = ent.directory.entries[0].data.struct
            blob = pe.get_data(d.OffsetToData, d.Size)
            if not blob.startswith(b"TPF0"):
                continue
            r = R(blob[4:])
            try:
                obj = read_object(r)
            except Exception as ex:
                forms[nm] = {"error": str(ex), "size": d.Size}
                continue
            forms[nm] = obj


def flat_strings(node, prefix="", out=None):
    if out is None:
        out = []
    path = f"{prefix}/{node['name']}({node['cls']})"
    for k, v in node["props"]:
        if isinstance(v, str) and k.lower() in STRINGY and v.strip():
            out.append((path, k, v))
        elif isinstance(v, list) and k.lower() in STRINGY:
            for s in v:
                if isinstance(s, str):
                    out.append((path, k, s))
    for c in node["children"]:
        flat_strings(c, path, out)
    return out


def classes(node, acc=None):
    if acc is None:
        acc = {}
    acc[node["cls"]] = acc.get(node["cls"], 0) + 1
    for c in node["children"]:
        classes(c, acc)
    return acc


summary = {}
all_classes = {}
with open("REA_HDSentinel_Report/evidence/raw/dfm_forms.txt", "w", encoding="utf-8") as f:
    for nm, obj in forms.items():
        if "error" in obj:
            f.write(f"### {nm}: ERROR {obj['error']}\n")
            continue
        cl = classes(obj, {})
        for k, v in cl.items():
            all_classes[k] = all_classes.get(k, 0) + v
        summary[nm] = {"root": obj["cls"], "components": sum(cl.values()), "classes": len(cl)}
        f.write(f"### {nm}  root={obj['cls']}  components={sum(cl.values())}\n")
        f.write("  classes: " + ", ".join(f"{k}x{v}" for k, v in sorted(cl.items(), key=lambda x: -x[1])) + "\n")
        for path, k, v in flat_strings(obj):
            v1 = v.replace("\r", "\\r").replace("\n", "\\n")
            f.write(f"    [{path}] {k} = {v1}\n")
        f.write("\n")

with open("REA_HDSentinel_Report/evidence/raw/dfm_summary.json", "w", encoding="utf-8") as f:
    json.dump({"forms": summary, "all_classes": dict(sorted(all_classes.items(), key=lambda x: -x[1]))}, f, indent=1)

print("forms:", len(forms))
for nm, s in sorted(summary.items()):
    print(f"  {nm:<24} root={s['root']:<20} comps={s['components']}")
print("\nAll component classes (count):")
for k, v in sorted(all_classes.items(), key=lambda x: -x[1]):
    print(f"  {k:<28} {v}")
