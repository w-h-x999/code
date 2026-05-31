# C++ 编译和运行脚本
param(
    [string]$FilePath
)

$FileName = [System.IO.Path]::GetFileNameWithoutExtension($FilePath)
$Directory = [System.IO.Path]::GetDirectoryName($FilePath)
$ExePath = Join-Path $Directory "$FileName.exe"

Write-Host "正在编译: $FileName.cpp" -ForegroundColor Cyan
g++ -o $ExePath $FilePath

if ($LASTEXITCODE -eq 0) {
    Write-Host "编译成功! 正在运行..." -ForegroundColor Green
    & $ExePath
} else {
    Write-Host "编译失败!" -ForegroundColor Red
}
