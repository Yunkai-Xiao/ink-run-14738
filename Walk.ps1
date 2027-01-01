[CmdletBinding()]
param([string]$GameFolder='', [string]$Output='', [switch]$Fast, [switch]$Compact)
$ErrorActionPreference='Stop'
if (!$GameFolder) { $GameFolder=Join-Path $PSScriptRoot 'Windows' }
if (!$Output) { $Output=Join-Path $PSScriptRoot 'test-output' }
$exe=Join-Path $GameFolder 'InkRun/Binaries/Win64/InkRun-Win64-Shipping.exe'
if (!(Test-Path -LiteralPath $exe)) {throw 'Unpack the Windows archive first.'}
$session=Join-Path ([IO.Path]::GetFullPath($Output)) ([Guid]::NewGuid().ToString('N'))
$saved=Join-Path $session 'Saved'
New-Item -ItemType Directory -Path $saved|Out-Null
$flags=@('-game','-windowed','-d3d11','-ForceRes','-RenderOffscreen','-NoScreenMessages','-NoSteam','-NoP4','-unattended','-NoAnalytics','-nosplash','-InkWalk',('-UserDir="'+$session+'"'))
$flags+='-nosound'
if($Fast){$flags+='-InkFast'}
if($Compact){$flags+=@('-ResX=1024','-ResY=768')}else{$flags+=@('-ResX=1280','-ResY=720')}
$p=Start-Process -FilePath $exe -WorkingDirectory $GameFolder -ArgumentList $flags -WindowStyle Hidden -PassThru
if(!$p.WaitForExit(360000)){throw "Timeout $($p.Id)"}
$p.Refresh()
if($p.ExitCode -ne 0){throw "Game exit $($p.ExitCode)"}
$names=@('Walk.csv','Hits.csv')
$count=15
$filter='*.png'
foreach($name in $names){
    $file=Join-Path $saved $name
    $baseline=Join-Path $PSScriptRoot "evidence/$name"
    if([Convert]::ToBase64String([IO.File]::ReadAllBytes($file)) -cne [Convert]::ToBase64String([IO.File]::ReadAllBytes($baseline))){throw "Mismatch $file"}
}
$png=@(Get-ChildItem -LiteralPath $saved -Filter $filter)
if($png.Count -ne [int]$count){throw "Expected $count images. Have $($png.Count)."}
Write-Output "PASS $count images and matching data in $saved"

