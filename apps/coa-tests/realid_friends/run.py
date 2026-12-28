import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

H = Path(__file__).resolve().parent
S = H.parents[2]

def body(path):
    text = (S / path).read_text(encoding='utf-8')
    return '\n'.join(line for line in text.splitlines() if not line.lstrip().startswith('#include')) + '\n'

core_cpp = (S / 'src/server/coa/RealIdCore.cpp').read_text(encoding='utf-8')
assert 'PresencePrivacy::RealIdHidden' in core_cpp, 'RealIdCore.cpp must call PresencePrivacy::RealIdHidden'

friends_cpp = S / 'src/server/coa/RealIdFriends.cpp'
text = friends_cpp.read_text(encoding='utf-8')

def function_body(source, qualified_name):
    definition = re.search(r'^\S[^\n;]*' + re.escape(qualified_name) + r'\(', source, re.M)
    assert definition, f'RealIdFriends.cpp must define {qualified_name}'
    open_brace = source.index('{', definition.end())
    depth, end = 0, open_brace
    while end < len(source):
        depth += (source[end] == '{') - (source[end] == '}')
        if depth == 0:
            break
        end += 1
    assert depth == 0 and end < len(source), f'{qualified_name} body braces never balance'
    return source[open_brace:end + 1]

resolve_body = function_body(text, 'RealIdFriends::ResolveInvite')
for forbidden in ('SendResult', 'SMSG_RESULT', 'PlayerOf(senderAccount)', 'Listener(senderAccount)'):
    assert forbidden not in resolve_body, f'ResolveInvite must not reply to the sender ({forbidden})'

def strip_comments(source):
    source = re.sub(r'/\*.*?\*/', '', source, flags=re.S)
    return re.sub(r'//[^\n]*', '', source)

code_text = strip_comments(text)
poll_body = function_body(code_text, 'RealIdFriends::PollPresence')
for token in ('SMSG_FRIEND_UPDATE', 'Tracker.Diff'):
    assert code_text.count(token) == 1 and poll_body.count(token) == 1, \
        f'{token} must be used exactly once in RealIdFriends.cpp, inside PollPresence'
core_files = {S / 'src/server/coa/RealIdCore.h', S / 'src/server/coa/RealIdCore.cpp'}
for source in sorted((S / 'src').rglob('*')):
    if source.suffix not in ('.cpp', '.h', '.hpp') or source in core_files or source == friends_cpp:
        continue
    body_text = strip_comments(source.read_text(encoding='utf-8', errors='replace'))
    for token in ('SMSG_FRIEND_UPDATE', 'EncodeFriendUpdate', 'Tracker.Diff'):
        assert token not in body_text, f'{source.relative_to(S)} uses {token}'
    assert not re.search(r'\b0x0*5[dD]6\b', body_text), f'{source.relative_to(S)} uses the SMSG_FRIEND_UPDATE value'
assert 'EncodeFriendUpdate' not in code_text, 'RealIdFriends.cpp must send records only through Tracker.Diff'
scripts_text = strip_comments((S / 'src/server/coa/RealIdFriendsScripts.cpp').read_text(encoding='utf-8'))
assert scripts_text.count('PollPresence(') == 1, 'PollPresence must be called only from the world-update timer'

code = '#undef NDEBUG\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <cassert>\n#include <limits>\n#include <string>\n#include <vector>\n#include <optional>\n#include <map>\n#include <deque>\n'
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
