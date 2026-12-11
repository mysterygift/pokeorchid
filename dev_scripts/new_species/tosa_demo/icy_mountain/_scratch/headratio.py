"""Head (skull part) height / front height, from a 3D design script's front pose."""
import importlib.util, sys
spec = importlib.util.spec_from_file_location("x", sys.argv[1]); mod = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mod)
owner = mod.d._front.geometry()[0]
heads = set(sys.argv[2].split(",")) if len(sys.argv) > 2 else {"head"}
rows = [y for y in range(64) if any(owner[y][x] for x in range(64))]
hr = [y for y in range(64) if any(owner[y][x] is not None and getattr(owner[y][x], "name", "") in heads for x in range(64))]
print("front h", rows[-1] - rows[0] + 1, "head h", hr[-1] - hr[0] + 1, "ratio %.2f" % ((hr[-1] - hr[0] + 1) / (rows[-1] - rows[0] + 1)))
