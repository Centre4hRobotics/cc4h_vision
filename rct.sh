run-clang-tidy -p build/debug-all/ -j $(nproc) -source-filter='^(?!.*extern/).*'
