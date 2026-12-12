param(
    [string]$Port = "",
    [string]$BaudRate = "921600",
    [int]$RetryTimes = 3,
    [uint32]$WaitAckTimeoutMs = 5000,
    [string]$DllPath = "",
    [string]$DryRun = "False"
)

$ErrorActionPreference = "Stop"
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

if ([string]::IsNullOrWhiteSpace($Port)) {
    if ($env:RESET_COM_PORT) {
        $Port = $env:RESET_COM_PORT
    } else {
        $Port = "COM109"
    }
}

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
if (-not $DllPath -and $env:PSMATE_DLL) {
    $DllPath = $env:PSMATE_DLL
}
if (-not $DllPath) {
    $candidates = @(
        (Join-Path $scriptDir '..\assets\DownloadLib.dll'),
        (Join-Path $scriptDir '..\DownloadLib.dll'),
        (Join-Path $scriptDir '..\..\DownloadLib.dll')
    )
    $DllPath = $candidates |
        Where-Object { Test-Path -LiteralPath $_ } |
        Select-Object -First 1
}
if ([string]::IsNullOrWhiteSpace($DllPath)) {
    Write-Output "ERROR: DownloadLib.dll not found. Pass -DllPath or set PSMATE_DLL."
    exit 2
}
$dllPath = [System.IO.Path]::GetFullPath($DllPath)
$dryRunEnabled = ($DryRun -eq "True")

Write-Output "RESET_SCRIPT=$PSCommandPath"
Write-Output "RESET_PORT=$Port"
Write-Output "RESET_BAUD=$BaudRate"
Write-Output "RESET_DLL=$dllPath"
Write-Output "RESET_MODE=DownloadLib.ReBoot"

try {
    Unblock-File -LiteralPath $dllPath -ErrorAction SilentlyContinue
    [System.Reflection.Assembly]::LoadFile($dllPath) | Out-Null

    $download = New-Object -TypeName "DownloadLib.Download"
    $download.SetTryAgainTimes($RetryTimes)
    $download.SetWaitAckTimeout($WaitAckTimeoutMs)

    $flags = [System.Reflection.BindingFlags]::Instance -bor `
             [System.Reflection.BindingFlags]::Public -bor `
             [System.Reflection.BindingFlags]::NonPublic

    $apiField = $download.GetType().GetField("downloadApi", $flags)
    if ($null -eq $apiField) {
        Write-Error "DownloadLib.DownloadApi field not found."
        exit 4
    }
    $api = $apiField.GetValue($download)
    $rebootMethod = $api.GetType().GetMethod("ReBoot", $flags)
    if ($null -eq $rebootMethod) {
        Write-Error "DownloadLib.DownloadApi.ReBoot not found."
        exit 4
    }

    Write-Output ("DLL_VERSION=0x{0:X8}" -f ([int]$download.GetVersion()))

    if ($dryRunEnabled) {
        Write-Output "DRY_RUN: Sequence = ConnectDevice(COMx, baud) expected 0x59/89 -> DownloadApi.ReBoot() expected 0x59/89 -> DisConnectDevice."
        Write-Output "DRY_RUN: No serial device opened; no reset was performed."
        exit 0
    }

    $connectCode = [int]$download.ConnectDevice([string]$Port, [string]$BaudRate)
    Write-Output ("CONNECT_CODE=" + $connectCode)
    if ($connectCode -ne 0x59) {
        Write-Output ("ERROR: ConnectDevice failed. Confirm the board is on " + $Port + " and not held by another terminal.")
        exit 3
    }

    try {
        $result = $api.ReBoot()
        $resultCode = [int]$result
        Write-Output ("RESET_CODE=" + $resultCode)
        if ($resultCode -ne 0x59) {
            Write-Output ("ERROR: ReBoot returned " + $resultCode + ". Reset was not confirmed.")
            exit 3
        }
        Write-Output "RESET_OK=1"
        Write-Output "RESET_VERIFY=PASS"
    } finally {
        try { $download.DisConnectDevice() } catch { }
    }
} catch {
    Write-Output ("ERROR: " + $_.Exception.Message)
    exit 1
}
