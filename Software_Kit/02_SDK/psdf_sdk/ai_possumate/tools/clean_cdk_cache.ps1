#Requires -Version 5.1
<#
.SYNOPSIS
Remove CDK build caches from all project cdk directories.

.DESCRIPTION
Scans the project tree for directories named cdk or cdk_* and removes all
contents except after_build.sh and *.cdkproj files.

.EXAMPLE
.\clean_cdk_cache.ps1

.EXAMPLE
.\clean_cdk_cache.ps1 -ProjectRoot D:\path\to\sdk\project

.EXAMPLE
.\clean_cdk_cache.ps1 -WhatIf
#>
[CmdletBinding(SupportsShouldProcess = $true, ConfirmImpact = 'Low')]
param(
    [string]$ProjectRoot,
    [switch]$CloseCdk
)

$ErrorActionPreference = 'Stop'

if ([string]::IsNullOrWhiteSpace($ProjectRoot)) {
    $scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
    $candidateRoots = @(
        (Join-Path $scriptDir 'project'),
        (Join-Path $scriptDir '..\project'),
        (Join-Path $scriptDir '..\..\project')
    )

    $ProjectRoot = $candidateRoots |
        Where-Object { Test-Path -LiteralPath $_ -PathType Container } |
        Select-Object -First 1
}

function Test-UnderRoot {
    param(
        [Parameter(Mandatory = $true)][string]$Path,
        [Parameter(Mandatory = $true)][string]$Root
    )

    $prefix = $Root.TrimEnd('\') + '\'
    return $Path.StartsWith($prefix, [System.StringComparison]::OrdinalIgnoreCase)
}

function Test-PreservedFile {
    param([System.IO.FileInfo]$File)

    return ($File.Name -eq 'after_build.sh') -or
           ($File.Extension -eq '.cdkproj')
}

function Stop-CdkProcesses {
    $names = @('cdk', 'cdk_cefsubprocess', 'clangd')

    foreach ($name in $names) {
        $pathPattern = switch ($name) {
            'cdk' { '*\C-Sky\CDK\cdk.exe' }
            'cdk_cefsubprocess' { '*\C-Sky\CDK\cdk_cefsubprocess.exe' }
            'clangd' { '*\C-Sky\CDK\clangd.exe' }
        }
        $processes = @(Get-Process -Name $name -ErrorAction SilentlyContinue)
        foreach ($process in $processes) {
            $matchesPath = $true
            if ($process.Path) {
                $matchesPath = $process.Path -like $pathPattern
            }
            if (-not $matchesPath) {
                continue
            }

            try {
                Stop-Process -Id $process.Id -Force -ErrorAction Stop
                Write-Warning "Stopped $name process $($process.Id) to release cache locks."
            } catch {
                Write-Warning "Could not stop $name process $($process.Id): $($_.Exception.Message)"
            }
        }
    }
}

function Stop-CdkClangd {
    $processes = @(Get-Process -Name 'clangd' -ErrorAction SilentlyContinue)

    foreach ($process in $processes) {
        $isCdkClangd = $true
        if ($process.Path) {
            $isCdkClangd = $process.Path -like '*C-Sky\CDK\clangd.exe'
        }

        if (-not $isCdkClangd) {
            continue
        }

        try {
            Stop-Process -Id $process.Id -Force -ErrorAction Stop
            Write-Warning "Stopped CDK clangd process $($process.Id) to release cache locks."
        } catch {
            Write-Warning "Could not stop clangd process $($process.Id): $($_.Exception.Message)"
        }
    }
}

function Grant-CacheDeleteAccess {
    param(
        [Parameter(Mandatory = $true)][string]$LiteralPath
    )

    $sid = [Security.Principal.WindowsIdentity]::GetCurrent().User
    $items = @(Get-ChildItem -LiteralPath $LiteralPath -Recurse -Force -ErrorAction SilentlyContinue)
    $items += Get-Item -LiteralPath $LiteralPath -Force

    foreach ($item in $items) {
        try {
            if ($item.Attributes -band [System.IO.FileAttributes]::ReadOnly) {
                $item.Attributes = $item.Attributes -band (-bnot [System.IO.FileAttributes]::ReadOnly)
            }
        } catch {
        }

        try {
            $acl = Get-Acl -LiteralPath $item.FullName
            $rule = New-Object System.Security.AccessControl.FileSystemAccessRule($sid, 'FullControl', 'Allow')
            $acl.AddAccessRule($rule)
            Set-Acl -LiteralPath $item.FullName -AclObject $acl -ErrorAction Stop
        } catch {
            Write-Warning "Could not grant delete access to $($item.FullName): $($_.Exception.Message)"
            return $false
        }
    }

    return $true
}

function Remove-CacheItem {
    param(
        [Parameter(Mandatory = $true)][string]$LiteralPath
    )

    for ($attempt = 1; $attempt -le 3; $attempt++) {
        try {
            Remove-Item -LiteralPath $LiteralPath -Recurse -Force -ErrorAction Stop
            return $true
        } catch {
            if ($attempt -eq 1 -and (Grant-CacheDeleteAccess -LiteralPath $LiteralPath)) {
                Stop-CdkClangd
                Start-Sleep -Milliseconds 750
                continue
            }

            if ($attempt -eq 3) {
                break
            }

            Stop-CdkClangd
            Start-Sleep -Milliseconds 750
        }
    }

    Write-Warning "Failed to remove cache item: $LiteralPath"
    return $false
}

if (-not (Test-Path -LiteralPath $ProjectRoot -PathType Container)) {
    throw "Project root not found: $ProjectRoot"
}

$resolvedRoot = (Resolve-Path -LiteralPath $ProjectRoot).Path.TrimEnd('\')

if ($CloseCdk -and -not $WhatIfPreference) {
    Stop-CdkProcesses
    Start-Sleep -Seconds 2
}

$cdkDirectories = Get-ChildItem -LiteralPath $resolvedRoot -Directory -Recurse -Force |
    Where-Object {
        ($_.Name -eq 'cdk' -or $_.Name -like 'cdk_*') -and
        (Get-ChildItem -LiteralPath $_.FullName -Filter '*.cdkproj' -File -Force |
            Select-Object -First 1)
    } |
    Sort-Object FullName

$processedCount = 0
$removedDirectoryCount = 0
$removedFileCount = 0
$preservedFileCount = 0
$whatIfItemCount = 0
$failedItems = @()

foreach ($cdkDirectory in $cdkDirectories) {
    if (-not (Test-UnderRoot -Path $cdkDirectory.FullName -Root $resolvedRoot)) {
        throw "Refusing to process path outside project root: $($cdkDirectory.FullName)"
    }

    $processedCount++

    $removeTargets = @(Get-ChildItem -LiteralPath $cdkDirectory.FullName -Force |
        Where-Object {
            if ($_.PSIsContainer) {
                $true
            } else {
                -not (Test-PreservedFile -File $_)
            }
        })

    foreach ($target in $removeTargets) {
        if (-not (Test-UnderRoot -Path $target.FullName -Root $cdkDirectory.FullName)) {
            throw "Refusing to remove path outside cdk directory: $($target.FullName)"
        }

        if ($PSCmdlet.ShouldProcess($target.FullName, 'Remove')) {
            if (Remove-CacheItem -LiteralPath $target.FullName) {
                if ($target.PSIsContainer) {
                    $removedDirectoryCount++
                } else {
                    $removedFileCount++
                }
            } else {
                $failedItems += $target.FullName
            }
        } else {
            $whatIfItemCount++
        }
    }

    $preservedFileCount += @(Get-ChildItem -LiteralPath $cdkDirectory.FullName -File -Force |
        Where-Object { Test-PreservedFile -File $_ }).Count
}

Write-Output "Processed $processedCount cdk directories."
Write-Output "Removed $removedDirectoryCount directories and $removedFileCount files."
Write-Output "Preserved $preservedFileCount after_build.sh / *.cdkproj files."

if ($whatIfItemCount -gt 0) {
    Write-Output "WhatIf mode: $whatIfItemCount items were not removed."
}

if ($failedItems.Count -gt 0) {
    Write-Output "Failed to remove $($failedItems.Count) cache items:"
    $failedItems | ForEach-Object { Write-Output "  $_" }
    Write-Warning "Save CDK work, close CDK, then rerun; or run clean_cdk_cache.cmd -CloseCdk to force-stop CDK processes."
    exit 1
}
