@echo off

echo Cleaning build folder...
rmdir /s /q build

echo Configuring project...
cmake -S . -B build

echo Building project...
cmake --build build --config Release

echo Done!
pause