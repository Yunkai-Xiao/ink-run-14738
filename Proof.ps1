param([switch]$Negative)
$ErrorActionPreference='Stop'
$vs=Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio\Installer\vswhere.exe'
$install=& $vs -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if(!$install){throw 'Install VS 2022 C++ build tools'}
$env:VC_SETUP=Join-Path $install 'VC\Auxiliary\Build\vcvars64.bat'
$case='Proof'
$env:CASE_FILE=Join-Path $PSScriptRoot "tests/$case.cpp"
$session=Join-Path $PSScriptRoot ('test-output/'+[guid]::NewGuid().ToString('N'))
New-Item -Path $session -ItemType Directory|Out-Null
Push-Location $session
try {
  & cmd.exe /d /c 'call "%VC_SETUP%" >nul && cl /nologo /std:c++20 /EHsc /O2 /utf-8 "%CASE_FILE%" /Fe:Trial.exe'
  if($LASTEXITCODE -ne 0){throw 'C++ compile failed'}
  if($Negative){& .\Trial.exe --negative}else{& .\Trial.exe}
  $code=$LASTEXITCODE
  Write-Output "Result directory $session"
  exit $code
} finally {Pop-Location}
