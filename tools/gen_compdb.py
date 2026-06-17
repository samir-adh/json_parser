import json, os, glob

CXX = os.environ.get('CXX', 'g++')
CXXFLAGS = os.environ.get('CXXFLAGS', '-std=c++17 -Wall -Wextra -Iinclude')
BUILD_DIR = os.environ.get('BUILD_DIR', 'build')
SRC_DIR = os.environ.get('SRC_DIR', 'src')
TEST_DIR = os.environ.get('TEST_DIR', 'tests')
GTEST_DIR = os.environ.get('GTEST_DIR', 'googletest')

entries = []

gtest_inc = ''
if os.path.isdir(GTEST_DIR):
    gtest_inc = f'-I{GTEST_DIR}/googletest/include -I{GTEST_DIR}/googlemock/include'

for src in sorted(glob.glob(f'{SRC_DIR}/*.cpp')):
    obj = f'{BUILD_DIR}/{os.path.basename(src).replace(".cpp", ".o")}'
    entries.append({
        'directory': os.getcwd(),
        'command': f'{CXX} {CXXFLAGS} {gtest_inc} -c {src} -o {obj}',
        'file': src
    })

if os.path.isdir(GTEST_DIR):
    for src in sorted(glob.glob(f'{TEST_DIR}/*.cpp')):
        obj = f'{BUILD_DIR}/{os.path.basename(src).replace(".cpp", ".o")}'
        entries.append({
            'directory': os.getcwd(),
            'command': f'{CXX} {CXXFLAGS} {gtest_inc} -c {src} -o {obj}',
            'file': src
        })

json.dump(entries, open('compile_commands.json', 'w'), indent=2)
print(f'Generated compile_commands.json with {len(entries)} entries')
