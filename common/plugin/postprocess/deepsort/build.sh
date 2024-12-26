mkdir -p build
cd build
cmake .. -DWITH_CROSS_COMPILE=ON
make -j`nproc`
cd ..
rm -rf build
