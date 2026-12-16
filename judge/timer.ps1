# Interview countdown for Windows: powershell -File judge\timer.ps1 [minutes]
param([int]$Minutes = 60)
$end = (Get-Date).AddMinutes($Minutes)
while ($true) {
    $left = [int]($end - (Get-Date)).TotalSeconds
    if ($left -le 0) { Write-Host "`rTIME UP! Stop coding, commit and push.                    "; [console]::beep(800, 800); break }
    $note = if ($left -le 600) { "  (last 10 minutes: wrap up, test edge cases)" } else { "" }
    Write-Host -NoNewline ("`r{0:D2}:{1:D2} remaining{2}   " -f [int][math]::Floor($left / 60), ($left % 60), $note)
    Start-Sleep -Seconds 1
}
