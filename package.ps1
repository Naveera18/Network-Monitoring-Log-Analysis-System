# package.ps1 - build binaries, run tests, and create submission.zip
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $MyInvocation.MyCommand.Definition
Set-Location $root

Write-Host "Packaging workspace at: $root"

# Clean previous artifact
if (Test-Path submission.zip) { Remove-Item submission.zip -Force }

# Build main executable using g++ fallback
$mainExe = "NetworkLogAnalyzer.exe"
Write-Host "Building main executable..."
$buildCmd = "g++ -std=c++17 src/Analyzer.cpp src/Dashboard.cpp src/Exporter.cpp src/main.cpp src/Parser.cpp src/Search.cpp src/RuntimeConfig.cpp -Iinclude -o $mainExe"
Write-Host $buildCmd
Invoke-Expression $buildCmd
if (-not (Test-Path $mainExe)) { Write-Error "Build failed: $mainExe not found"; exit 1 }

# Build tests if tests exist
$testSrc = "tests/test_basic.cpp"
$testExe = "tests/test_basic.exe"
if (Test-Path $testSrc) {
    Write-Host "Building tests..."
    $testBuildCmd = "g++ -std=c++17 $testSrc src/Parser.cpp src/Analyzer.cpp src/RuntimeConfig.cpp -Iinclude -o $testExe"
    Write-Host $testBuildCmd
    Invoke-Expression $testBuildCmd
    if (-not (Test-Path $testExe)) { Write-Warning "Test build failed or not produced: $testExe" }
    else {
        Write-Host "Running tests..."
        & $testExe
        if ($LASTEXITCODE -ne 0) { Write-Error "Tests failed with exit code $LASTEXITCODE"; exit $LASTEXITCODE }
    }
} else { Write-Host "No tests found at $testSrc - skipping tests." }

# Files to include in the zip
$include = @(
    'src',
    'include',
    'CMakeLists.txt',
    'README.md',
    'LICENSE',
    'data',
    'docs',
    '.github'
)

# Add reports and demo outputs if present
if (Test-Path 'reports') { $include += 'reports' }
if (Test-Path 'demo outputs') { $include += 'demo outputs' }

Write-Host "Creating submission.zip..."
Compress-Archive -Path $include -DestinationPath submission.zip -Force

if (Test-Path submission.zip) { Write-Host "Created submission.zip successfully."; exit 0 } else { Write-Error "Failed to create submission.zip"; exit 1 }
