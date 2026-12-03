Set-Location SAGE
Set-Location Compiler
Clear-Host
gcc *.c -o Compiler.exe
if ($LASTEXITCODE -eq 0) {
    .\Compiler.exe
    Move-Item -Path .\output.bin -Destination ..\output.bin -Force
}

Set-Location ..
Clear-Host
gcc *.c -o Emulator.exe
if ($LASTEXITCODE -eq 0) {
    .\Emulator.exe
}