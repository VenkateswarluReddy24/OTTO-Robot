"""Source-level checks; not compilation or physical verification."""
from pathlib import Path
import re
root = Path(__file__).resolve().parents[1]
a=(root/'firmware/Otto9_Walker/Otto9_Walker.ino').read_text()
b=(root/'firmware/DirectServo_Walker/DirectServo_Walker.ino').read_text()
checks={
 'Otto9 dependency retained': '#include <Otto9.h>' in a,
 'Servo dependency retained': '#include <Servo.h>' in b,
 'both setup/loop defined': all('void setup()' in s and 'void loop()' in s for s in [a,b]),
 'both echo timeouts bounded': all('pulseIn(' in s and '25000UL' in s for s in [a,b]),
 'both range guards': 'cm >= 2.0f && cm <= 400.0f' in a and 'cm >= 2 && cm <= 400' in b,
 'Otto9 invalid measurement holds neutral': 'if (distance < 0 || distance > 400.0f)' in a and 'Otto.home();' in a,
 'direct invalid measurement holds neutral': 'if (distance < 0)' in b and 'Invalid ultrasonic reading; holding neutral.' in b,
 'direct forward movement requires validation': 'if (!safeToAdvance()) return;\n\n    forwardStep();' in b,
 'no false clear-path sentinel': 'return 999' not in b,
 'baseline direction constants': all(x in a for x in ['FORWARD_DIR  = 1','BACKWARD_DIR = -1','LEFT_DIR     = 1']),
 'baseline movement angles': all(x in b for x in ['FORWARD_ANGLE  = 115','BACKWARD_ANGLE = 65','NEUTRAL_ANGLE  = 90']),
 'no common secret pattern': not re.search(r'(?:AKIA[0-9A-Z]{16}|gh[pousr]_[A-Za-z0-9_]{20,}|-----BEGIN [A-Z ]*PRIVATE KEY-----)',a+b),
}
for name, ok in checks.items(): print(f'{"PASS" if ok else "FAIL"}: {name}')
assert all(checks.values())
print('Static checks passed. Build and physical verification pending.')
