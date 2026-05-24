param(
    [switch]$Clean,
    [int]$LineThreshold = 80,
    [int]$BranchThreshold = 70
)

$ErrorActionPreference = "Stop"

$BuildDir = "build"

Write-Host "=================================================="
Write-Host "Mini Automotive ECU - Coverage"
Write-Host "=================================================="

if ($Clean) {
    Write-Host ""
    Write-Host "Cleaning coverage build directory..."

    if (Test-Path $BuildDir) {
        Remove-Item $BuildDir -Recurse -Force
    }
}

Write-Host ""
Write-Host "[1/4] Configuring CMake with coverage..."
cmake -S . -B $BuildDir -G Ninja -DECU_BUILD_TESTS=ON -DECU_ENABLE_COVERAGE=ON

if ($LASTEXITCODE -ne 0) {
    throw "CMake configuration failed."
}

Write-Host ""
Write-Host "[2/4] Building project..."
cmake --build $BuildDir

if ($LASTEXITCODE -ne 0) {
    throw "Build failed."
}

Write-Host ""
Write-Host "[3/4] Running tests..."
ctest --test-dir $BuildDir --output-on-failure

if ($LASTEXITCODE -ne 0) {
    throw "Tests failed."
}

Write-Host ""
Write-Host "[4/4] Coverage report with thresholds:"
Write-Host "Line coverage threshold:   $LineThreshold%"
Write-Host "Branch coverage threshold: $BranchThreshold%"

gcovr -r . $BuildDir `
    --txt-metric branch `
    --exclude '.*firmware/tests/.*' `
    --fail-under-line $LineThreshold `
    --fail-under-branch $BranchThreshold

if ($LASTEXITCODE -ne 0) {
    throw "Coverage threshold failed."
}

Write-Host ""
Write-Host "=================================================="
Write-Host "Coverage completed successfully."
Write-Host "=================================================="