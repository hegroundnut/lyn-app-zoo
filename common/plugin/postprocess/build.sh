mkdir -p build
cd build
cmake .. -DWITH_CROSS_COMPILE=OFF
make -j`nproc`
cd ..
rm -rf build
