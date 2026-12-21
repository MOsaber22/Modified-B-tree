$ErrorActionPreference = "Stop"
Push-Location $PSScriptRoot
try {
    New-Item -ItemType Directory -Force build | Out-Null
    $originalPath = $env:Path
    $compiler = "g++"
    if (Test-Path "C:\msys64\ucrt64\bin\g++.exe") {
        $env:Path = "C:\msys64\ucrt64\bin;$env:Path"
        $compiler = "C:\msys64\ucrt64\bin\g++.exe"
    }
    $sources = (Get-ChildItem -Path src -Filter *.cpp).FullName
    & $compiler -std=c++17 -Wall -Wextra -pedantic -static -Iinclude main.cpp @sources -o build/btree.exe
    if ($LASTEXITCODE -ne 0) { throw "Build failed" }
    & ./build/btree.exe
    if ($LASTEXITCODE -ne 0) { throw "Program exited with code $LASTEXITCODE" }
}
finally {
    if ($originalPath) { $env:Path = $originalPath }
    Pop-Location
}

