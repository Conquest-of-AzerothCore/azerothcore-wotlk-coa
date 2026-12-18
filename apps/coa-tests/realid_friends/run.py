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

# The invite lookup callback must never talk to the sender (no lookup outcome leaks). Active once Task 5 adds the file.
friends_cpp = S / 'src/server/coa/RealIdFriends.cpp'
if friends_cpp.exists():
    text = friends_cpp.read_text(encoding='utf-8')
    start = text.find('RealIdFriends::ResolveInvite(')
    assert start >= 0, 'RealIdFriends.cpp must define RealIdFriends::ResolveInvite'
    open_brace = text.index('{', start)
    depth, end = 0, open_brace
    while end < len(text):
        depth += (text[end] == '{') - (text[end] == '}')
        if depth == 0:
            break
        end += 1
    resolve_body = text[open_brace:end + 1]
    assert 'SendResult' not in resolve_body and 'SMSG_RESULT' not in resolve_body, \
        'ResolveInvite must not reply to the sender'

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
