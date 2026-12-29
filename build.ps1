param([string]$Vise="$env:LOCALAPPDATA\Temp\glass-vise-sdk", [string]$Compiler="clang++.exe")
# VISE MIT eb3991de3c08a5c76374113cb79ac1ba35ed3c96, LLVM-MinGW x64 UCRT
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$flags=@('-std=c++20','-O2','-fms-extensions','-ffunction-sections','-fdata-sections','-static',"-I$Vise/core/include","-I$Vise/sdk/include","-I$Vise/shared/include")
New-Item -ItemType Directory -Force ./build | Out-Null
$objects=@()
foreach($path in @('modshop_tables.cpp','fault_guard.cpp',"$Vise/core/src/inline_hook.cpp","$Vise/core/src/jump_hook.cpp","$Vise/core/src/thread_suspend.cpp","$Vise/core/src/hook_memory.cpp")){
    $object="./build/"+[IO.Path]::GetFileNameWithoutExtension($path)+'.o'
    & $Compiler @flags -c $path -o $object
    if($LASTEXITCODE){throw "Compile failed for $path"}
    $objects+=$object
}
& $Compiler @flags tests.cpp @objects -o ./build/test.exe
if($LASTEXITCODE){throw 'Test build failed'}
& ./build/test.exe
if($LASTEXITCODE){throw 'Tests failed'}
& $Compiler @flags -shared ViceVehicleArmor.cpp @objects '-Wl,--gc-sections' -s -o ./ViceVehicleArmor.asi
if($LASTEXITCODE){throw 'ASI build failed'}

& $Compiler @flags loadtest.cpp -o ./build/loadtest.exe
if($LASTEXITCODE){throw 'Load test compile failed'}
& ./build/loadtest.exe .\ViceVehicleArmor.asi
if($LASTEXITCODE){throw 'Small-stack thread test failed'}




