source deps/build/Release/generators/conanbuild.sh
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=deps/build/Release/generators/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release 
cmake --build build -j4
source deps/build/Release/generators/deactivate_conanbuild.sh

