#!/usr/bin/env bash
# Builds and runs the engine unit tests plus end-to-end CLI smoke tests.
# Used by `make test` and CI.
set -euo pipefail
cd "$(dirname "$0")"

echo "== building unit tests =="
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude \
    test_engine.cpp src/search_engine.cpp src/indexer.cpp src/utils.cpp \
    -o test_engine

echo "== running unit tests =="
./test_engine

echo "== CLI smoke tests =="
rm -rf data
mkdir -p data
printf 'the quick brown fox jumps over the lazy dog' > data/a.txt
printf 'the quick blue fox' > data/b.txt

out1=$(printf 'quick fox' | ./search_engine)
echo "$out1"
echo "$out1" | grep -q 'b.txt'

out2=$(printf '"QUICK BROWN"' | ./search_engine)
echo "$out2"
echo "$out2" | grep -q 'a.txt'
echo "$out2" | grep -vq 'b.txt'

# Without a ./data/ directory the CLI must fail with a helpful message.
mv data data_tmp
set +e
printf 'anything' | ./search_engine > /dev/null 2>&1
rc=$?
set -e
if [ "$rc" -eq 0 ]; then
    echo "expected nonzero exit when ./data/ is missing" >&2
    exit 1
fi

rm -rf data_tmp
echo "all smoke tests passed"
