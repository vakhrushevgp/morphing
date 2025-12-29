#!/bin/bash

rm -rf build
set -e


NUM_CORES=$(sysctl -n hw.ncpu)

if [ ! -d "build" ]; then
    mkdir -p build
fi

cd build

cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_ARCHITECTURES="arm64" \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=10.15 \
    -G "Unix Makefiles"


echo "===== Сборка проекта"
make -j$NUM_CORES

echo "===== Сборка успешна!"

EXECUTABLE=""

if [ -f "./MseGlMorphing.app/Contents/MacOS/MseGlMorphing" ]; then
    EXECUTABLE="./MseGlMorphing.app/Contents/MacOS/MseGlMorphing"
elif [ -f "./MseGlMorphing" ]; then
    EXECUTABLE="./MseGlMorphing"
elif [ -f "MseGlMorphing" ]; then
    EXECUTABLE="MseGlMorphing"
else
    echo "==== Исполняемый файл не найден"
    echo "  ls -R"
    exit 1
fi

echo "Запуск приложения"
echo "================================="

export DYLD_FALLBACK_LIBRARY_PATH=/opt/homebrew/lib:/usr/local/lib

$EXECUTABLE

echo "================================="
