param(
    [switch]$Clean
)

$ErrorActionPreference = "Stop"

$BuildDir = "build"

Write-Host "=================================================="
Write-Host "Mini Automotive ECU - Build and Test"
Write-Host "=================================================="

if ($Clean) {
    Write-Host ""
    Write-Host "Cleaning build directory..."

    if (Test-Path $BuildDir) {
        Remove-Item $BuildDir -Recurse -Force
    }
}

Write-Host ""
Write-Host "[1/3] Configuring CMake..."
cmake -S . -B $BuildDir -G Ninja -DECU_BUILD_TESTS=ON -DECU_ENABLE_COVERAGE=OFF

if ($LASTEXITCODE -ne 0) {
    throw "CMake configuration failed."
}

Write-Host ""
Write-Host "[2/3] Building project..."
cmake --build $BuildDir

if ($LASTEXITCODE -ne 0) {
    throw "Build failed."
}

Write-Host ""
Write-Host "[3/3] Running tests..."
ctest --test-dir $BuildDir --output-on-failure

if ($LASTEXITCODE -ne 0) {
    throw "Tests failed."
}

Write-Host ""
Write-Host "=================================================="
Write-Host "Build and tests completed successfully."
Write-Host "=================================================="