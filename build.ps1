# Clean build folder
if (Test-Path build) {
    Remove-Item -Recurse -Force build
}

# Configure project
cmake -S . -B build

# Build project
cmake --build build --config Release