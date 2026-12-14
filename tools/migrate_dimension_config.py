#!/usr/bin/env python3
"""Migrate worlds/<level>/dimension_config.json from the pre-26.20.3 payload shapes to the
dimension spec shape. Run once, with the server stopped. The original is kept as a backup named after the moment
of the run, the new file is written beside it, read back and checked, and only then put in
the original's place, so an interrupted run leaves the original as it was.

  {seed:N, generatorType:"Overworld"}   -> {seed:N, sky:{client:"overworld"}, terrain:{kind:"native", generator:"overworld"}}
  {seed:N, generatorType:"Void"}        -> {seed:N, sky:{client:"end", skylight:false, weather:false}, terrain:{kind:"native", generator:"void"}}
  {seed:N, layout:{plotSize..}}         -> left alone, and reported

Only legacy native recipes are rewritten; never infer a generator for plugin terrain.
"""
import json, os, re, shutil, sys, time

PLOT_STEPS = "Legacy plot layout left untouched. Export the world offline using its owning plugin."


def snbt_get(s, key, default=None):
    m = re.search(r'(?<![A-Za-z_])' + re.escape(key) + r':\s*("((?:[^"\\]|\\.)*)"|-?\d+)', s)
    if not m:
        return default
    return m.group(2) if m.group(2) is not None else int(m.group(1))


def migrate(snbt):
    """Returns the new payload, whether it changed, and a note for the operator."""
    if "terrain:" in snbt:
        return snbt, False, None
    seed = snbt_get(snbt, "seed", 0)
    if "layout:" in snbt:
        return snbt, False, PLOT_STEPS
    if "generatorType:" not in snbt:
        return snbt, False, None
    gen = (snbt_get(snbt, "generatorType", "Overworld") or "Overworld").lower().replace("theend", "end")
    if gen == "void":
        return '{seed:%d,sky:{client:"end",skylight:false,weather:false},terrain:{kind:"native",generator:"void"}}' % seed, True, None
    if gen == "flat":
        return '{seed:%d,terrain:{kind:"native",generator:"flat"}}' % seed, True, None
    timeless = gen in ("nether", "end")
    return '{seed:%d,sky:{client:"%s",skylight:%s,weather:%s},terrain:{kind:"native",generator:"%s"}}' % (
        seed, gen, "false" if timeless else "true", "false" if timeless else "true", gen), True, None


def write_checked(path, cfg):
    """Writes `cfg` to `path` without ever truncating it: the original is copied to a backup
    named after this run, which an earlier backup does not overwrite, the new content goes to a
    temporary file that is synced and read back, and a replace puts it in place last. Returns
    the backup's path."""
    stamp = time.strftime("%Y%m%d-%H%M%S")
    backup = f"{path}.{stamp}.bak"
    n = 1
    while os.path.exists(backup):
        n += 1
        backup = f"{path}.{stamp}-{n}.bak"
    shutil.copy2(path, backup)
    tmp = f"{path}.{os.getpid()}.tmp"
    try:
        with open(tmp, "w", encoding="utf-8") as f:
            json.dump(cfg, f, ensure_ascii=False, indent=2)
            f.flush()
            os.fsync(f.fileno())
        with open(tmp, encoding="utf-8") as f:
            if json.load(f) != cfg:
                raise RuntimeError("the written file does not read back as what was written")
        os.replace(tmp, path)
    finally:
        if os.path.exists(tmp):
            os.remove(tmp)
    return backup


def main(path):
    with open(path, encoding="utf-8") as f:
        cfg = json.load(f)
    changed = 0
    left = 0
    for name, info in cfg.get("dimensionList", {}).items():
        new, did, note = migrate(info.get("sNbt", ""))
        if did:
            print(f"{name}: {info['sNbt']}\n   -> {new}")
            info["sNbt"] = new
            changed += 1
        elif note:
            print(f"{name}: left as it is,\n{note}")
            left += 1
    if not changed:
        print("nothing to migrate" if not left else f"{left} entry needs a terrain pack; see above")
        return
    backup = write_checked(path, cfg)
    print(f"{changed} entries migrated; backup at {backup}")
    if left:
        print(f"{left} entry left as it is and needs a terrain pack; see above")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("usage: migrate_dimension_config.py worlds/<level>/dimension_config.json")
    main(sys.argv[1])
