import json
from pathlib import Path
expected=["UART transmit","global masking","timer ISR","source masking","pending timer delivery","software before timer priority","all interrupt checks"]
lines=Path("uart.log").read_text().splitlines()
assert lines==["PASS: "+x for x in expected],lines
Path("coverage.json").write_text(json.dumps({"scenarios":{x:True for x in expected},"timer_interrupts":3,"software_interrupts":1},indent=2))
