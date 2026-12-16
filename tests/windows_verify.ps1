# AICL Windows verification on VMsever (foreground, visible).
# Installs silently (user-level), runs CLI checks, packs a standalone EXE,
# launches the IDE, screenshots, and writes a log next to this script.
$ErrorActionPreference = "Continue"
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$log = Join-Path $here "aicl_verify.log"
Start-Transcript -Path $log -Force | Out-Null
Write-Host "=== AICL Windows verification ==="
Write-Host "Host: $env:COMPUTERNAME  User: $env:USERNAME"
[System.Environment]::OSVersion.VersionString

$setup = Join-Path $here "AICL-Setup-0.1.0.exe"
Write-Host "--- Installing (silent, user-level) ---"
$p = Start-Process -FilePath $setup -ArgumentList "/S" -Wait -PassThru
Write-Host "Installer exit code: $($p.ExitCode)"

$inst = Join-Path $env:LOCALAPPDATA "Programs\AICL"
Write-Host "Install dir: $inst"
Get-ChildItem $inst | Select-Object Name, Length | Format-Table -AutoSize
$aicl = Join-Path $inst "aicl.exe"
$ide = Join-Path $inst "AICL-IDE.exe"

Write-Host "--- aicl version ---"
& $aicl version
Write-Host "--- run hello.aijs ---"
& $aicl run (Join-Path $inst "examples\hello.aijs")
Write-Host "--- run hello.aicl (identical format) ---"
& $aicl run (Join-Path $inst "examples\hello.aicl")
Write-Host "--- run natural_language.aicl ---"
& $aicl run (Join-Path $inst "examples\natural_language.aicl")
Write-Host "--- run fibonacci.aicl ---"
& $aicl run (Join-Path $inst "examples\fibonacci.aicl")
Write-Host "--- check ---"
& $aicl check (Join-Path $inst "examples\hello.aijs")
Write-Host "--- config show (default HIGH, no plaintext key) ---"
& $aicl config show
Write-Host "--- build bytecode + exec ---"
$bc = Join-Path $here "hello_win.aicb"
& $aicl build (Join-Path $inst "examples\hello.aicl") -o $bc
& $aicl exec $bc
Write-Host "--- pack standalone EXE + run it ---"
$packed = Join-Path $here "hello_packed.exe"
& $aicl pack (Join-Path $inst "examples\hello.aijs") -o $packed
& $packed
Write-Host "Packed exit code: $LASTEXITCODE"

Write-Host "--- launching AICL IDE ---"
$ideProc = Start-Process -FilePath $ide -ArgumentList ('"' + (Join-Path $inst "examples\hello.aijs") + '"') -PassThru
Start-Sleep -Seconds 4
if ($ideProc.HasExited) {
    Write-Host "IDE EXITED EARLY with code $($ideProc.ExitCode)"
} else {
    Write-Host "IDE running, PID $($ideProc.Id), title: $($ideProc.MainWindowTitle)"
}
Start-Sleep -Seconds 2
try {
    Add-Type -AssemblyName System.Windows.Forms
    Add-Type -AssemblyName System.Drawing
    $bounds = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
    $bmp = New-Object System.Drawing.Bitmap $bounds.Width, $bounds.Height
    $gfx = [System.Drawing.Graphics]::FromImage($bmp)
    $gfx.CopyFromScreen($bounds.Location, [System.Drawing.Point]::Empty, $bounds.Size)
    $shot = Join-Path $here "aicl_ide_screenshot.png"
    $bmp.Save($shot, [System.Drawing.Imaging.ImageFormat]::Png)
    Write-Host "Screenshot: $shot"
} catch {
    Write-Host "Screenshot failed: $_"
}
Write-Host "=== verification done (IDE left open for owner to see) ==="
Stop-Transcript | Out-Null
Write-Host ""
Write-Host "Log written to $log — window stays open, close it when done."
