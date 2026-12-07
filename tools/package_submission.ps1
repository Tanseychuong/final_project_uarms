<#
.SYNOPSIS
    Builds the Canvas submission: one folder named by the index number, then a .zip of it.

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File tools\package_submission.ps1 -IndexNumber 12345678

    Produces submission\12345678\ and submission\12345678.zip (both git-ignored).
    Build the Release exe first:
    MSBuild UARMS.sln -p:Configuration=Release -p:Platform=x64
#>
param(
    [Parameter(Mandatory = $true)][string]$IndexNumber
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$out = Join-Path $root "submission\$IndexNumber"

if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $out | Out-Null

# Copies items (wildcards allowed) into a numbered folder; a missing item is a warning, not an error.
function Copy-Into([string]$dest, [string[]]$items) {
    $target = Join-Path $out $dest
    New-Item -ItemType Directory -Force $target | Out-Null
    foreach ($i in $items) {
        $source = Join-Path $root $i
        if (Test-Path $source) { Copy-Item -Recurse -Force $source $target }
        else { Write-Warning "Not found, skipped: $i" }
    }
}

# 1. UML diagrams (Figures 1-7: PDF + editable draw.io source + PNG exports)
Copy-Into '1_UML_Diagrams' @('docs\UARMS_UML_Diagrams_2.pdf', 'docs\UARMS_UML_Diagrams.drawio', 'docs\UARMS_UML_Diagrams-*.png')
# 2. Database diagram (Figure 8)
Copy-Into '2_Database_Diagram' @('docs\UARMS_ER_Diagram_2.pdf', 'docs\UARMS_ER_Diagram.drawio', 'docs\UARMS_ER_Diagram.drawio.png')
# 3. C++/CLI source code (everything needed to build: solution, project, sources, Connector/NET DLLs)
Copy-Into '3_Source_Code' @('UARMS.sln', 'src', 'lib', '.clang-format', '.editorconfig', 'README.md')
New-Item -ItemType Directory -Force (Join-Path $out '3_Source_Code\config') | Out-Null
Copy-Item (Join-Path $root 'config\db.example.ini') (Join-Path $out '3_Source_Code\config')
# 4. SQL scripts and backup
Copy-Into '4_Database_SQL' @('database\schema.sql', 'database\seed.sql', 'database\users.sql', 'database\uarms_backup.sql')

# 5. Ready-to-run Release build, if one exists (exe, exe.config and the MySQL DLLs)
$release = Join-Path $root 'bin\Release'
if (Test-Path (Join-Path $release 'uarms.exe')) {
    $bin = Join-Path $out '5_Executable'
    New-Item -ItemType Directory -Force $bin | Out-Null
    Copy-Item (Join-Path $release 'uarms.exe'), (Join-Path $release 'uarms.exe.config'), (Join-Path $release '*.dll') $bin
    New-Item -ItemType Directory -Force (Join-Path $bin 'config') | Out-Null
    Copy-Item (Join-Path $root 'config\db.example.ini') (Join-Path $bin 'config')
} else {
    Write-Warning "bin\Release\uarms.exe not found: build Release first to include a ready-to-run exe."
}

$zip = Join-Path $root "submission\$IndexNumber.zip"
if (Test-Path $zip) { Remove-Item -Force $zip }
Compress-Archive -Path $out -DestinationPath $zip
Write-Host "Created $out"
Write-Host "Created $zip"
