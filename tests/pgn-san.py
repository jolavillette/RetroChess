"""Build/run the PGN export test against the production sources.

gui/ChessPosition.cpp and gui/ChessGameHistory.cpp are compiled as they are;
the two RetroShare headers of ChessGameHistory.cpp are replaced by stubs.
Set RETROCHESS_TEST_QT_INCLUDE to a directory with Qt-compatible headers to
build without qmake (default: qmake + QtCore, like chess-presence.py).
"""
from pathlib import Path
import os
import subprocess
import shutil


def qt_core_flags(compiler):
    """Include/link flags for QtCore (Qt 5 or 6). qmake comes from
    RETROCHESS_QT_QMAKE, else next to g++, else qmake6/qmake on PATH."""
    qmake = os.environ.get('RETROCHESS_QT_QMAKE')
    if not qmake:
        qmake = str(compiler.with_name('qmake.exe' if os.name == 'nt' else 'qmake'))
        if not Path(qmake).exists():
            qmake = shutil.which('qmake6') or shutil.which('qmake') or qmake
    query = lambda key: subprocess.check_output([qmake, '-query', key], text=True).strip()
    headers, libs = query('QT_INSTALL_HEADERS'), query('QT_INSTALL_LIBS')
    major = query('QT_VERSION').split('.')[0]
    return ['-std=c++17' if major == '6' else '-std=c++14', '-I' + headers, '-I' + headers + '/QtCore',
            '-L' + libs, '-Wl,-rpath,' + libs, '-lQt%sCore' % major]


STUBS = {
    'gui/settings/rsharesettings.h': '''#pragma once
#include <QString>
#include <QVariant>
struct RshareSettingsStub {
    void setValueToGroup(const QString &, const QString &, const QVariant &) {}
    QVariant valueFromGroup(const QString &, const QString &, const QVariant &value) { return value; }
    void remove(const QString &) {}
    void sync() {}
};
static RshareSettingsStub settingsStub;
static RshareSettingsStub *const Settings = &settingsStub;
''',
    'retroshare/rsinit.h': '''#pragma once
#include <string>
struct RsAccounts { static std::string AccountDirectory() { return std::string(); } };
''',
}

root = Path(__file__).resolve().parents[1]
temporary = root / 'temp'
stubs = temporary / 'pgn-san-stubs'
for name, text in STUBS.items():
    (stubs / name).parent.mkdir(parents=True, exist_ok=True)
    (stubs / name).write_text(text)
test_exe = temporary / ('pgn-san-test.exe' if os.name == 'nt' else 'pgn-san-test')
compiler = Path(shutil.which('g++'))
flags = ['-fPIC', str(root / 'tests/pgn-san.cpp'), str(root / 'gui/ChessPosition.cpp'),
         str(root / 'gui/ChessGameHistory.cpp'), '-I' + str(stubs), '-I' + str(root)]
shim = os.environ.get('RETROCHESS_TEST_QT_INCLUDE')
if shim:
    flags += ['-std=c++17', '-I' + shim]
else:
    flags += qt_core_flags(compiler)
try:
    subprocess.run([str(compiler)] + flags + ['-o', str(test_exe)], check=True)
    subprocess.run([str(test_exe)], check=True)
finally:
    shutil.rmtree(stubs, ignore_errors=True)
    test_exe.unlink(missing_ok=True)
