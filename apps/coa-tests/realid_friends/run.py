import os
from pathlib import Path
import shutil
import subprocess
import tempfile

H = Path(__file__).resolve().parent
S = H.parents[2]

def body(path):
    text = (S / path).read_text(encoding='utf-8')
    return '\n'.join(line for line in text.splitlines() if not line.lstrip().startswith('#include')) + '\n'

core_cpp = (S / 'src/server/coa/RealIdCore.cpp').read_text(encoding='utf-8')
# One rule, one place: the visibility decision must go through the shared policy.
assert 'PresencePrivacy::RealIdHidden' in core_cpp, 'RealIdCore.cpp must call PresencePrivacy::RealIdHidden'

code = '#include <cstdint>\n#include <cassert>\n#include <string>\n#include <vector>\n#include <optional>\n#include <map>\n#include <deque>\n'
code += 'using uint32 = std::uint32_t;\n'
code += body('src/server/game/Entities/Player/AscensionPresencePrivacyPolicy.h')
code += body('src/server/coa/RealIdCore.h')
code += body('src/server/coa/RealIdCore.cpp')
code += (H / 'cases.cpp').read_text(encoding='utf-8')

compiler = shutil.which(os.environ.get('CXX', 'cl.exe' if os.name == 'nt' else 'c++'))
assert compiler, 'A C++20 compiler is required'
with tempfile.TemporaryDirectory(prefix='realid-friends-') as directory:
    out = Path(directory)
    cpp = out / 'check.cpp'
    exe = out / ('check.exe' if os.name == 'nt' else 'check')
    cpp.write_text(code, encoding='utf-8')
    if Path(compiler).stem.lower() == 'cl':
        flags = ['/nologo', '/std:c++20', '/EHsc', '/W4', '/WX', str(cpp), '/Fe' + str(exe)]
    else:
        flags = ['-std=c++20', '-Wall', '-Wextra', '-Werror', str(cpp), '-o', str(exe)]
    subprocess.run([compiler, *flags], cwd=out, check=True, timeout=180)
    subprocess.run([str(exe)], cwd=out, check=True, timeout=30)
print('RealId friends: privacy matrix and wire format passed')
