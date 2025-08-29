cd build && ninja && cd .. && \
echo "=== Testing correctness first ===" && \
./build/1brc-cpp < ../1brc.data/measurements-10.txt && \
echo -e "\n=== Starting benchmarks ===" && \
hyperfine --warmup 1 --min-runs 3 \
  -n "10 measurements" "./build/1brc-cpp < ../1brc.data/measurements-10.txt" \
  -n "10k measurements" "./build/1brc-cpp < ../1brc.data/measurements-100000.txt" && \
echo -e "\n=== Extracting larger datasets ===" && \
(cd ../1brc.data && 7z x measurements-1000000.7z -y) && \
(cd ../1brc.data && 7z x measurements-10000000.7z -y) && \
hyperfine --warmup 1 --min-runs 3 \
  -n "1M measurements" "./build/1brc-cpp < ../1brc.data/measurements-1000000.txt" \
  -n "10M measurements" "./build/1brc-cpp < ../1brc.data/measurements-10000000.txt"