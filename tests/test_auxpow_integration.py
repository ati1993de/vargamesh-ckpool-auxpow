"""Static source integration guards; not a native block-submission test."""
import json
from pathlib import Path

source = Path("src/stratifier.c").read_text()
start = source.index("test_blocksolve(const")
end = source.index("/* Entered with instance_lock held */", start)
block = source[start:end]
assert "network_diff = wb->network_diff * 0.999" in block
assert "current_workbase->network_diff" not in block
assert block.index("local_block_submit(") < block.index("child_candidates:") < block.index("vmesh_submit_candidate(")
assert block.count("goto child_candidates;") == 2  # child-only proof is not skipped
assert "json_load_file(ckp->vmeshstate, JSON_REJECT_DUPLICATES" in source
assert "json_load_file(ckp->multiauxstate, JSON_REJECT_DUPLICATES" in source
assert "json_integer_value(jsize) != 16 || json_integer_value(jnonce) != 0" in source
assert "auxpow_run_helper(ckp->vmeshsubmit, path)" in source
assert "auxpow_run_helper(ckp->multiauxsubmit, path)" in source
assert "system(command)" not in source
example = json.loads(Path("examples/ckpool-vmesh.example.conf").read_text())
assert example["serverurl"] == ["127.0.0.1:3333"]
assert not {"donaddress", "donrate", "donation"} & example.keys()
print("PASS: submitted-workbase target, BTC first / child independent, strict metadata, literal execution, private example")
