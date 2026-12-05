<#
.SYNOPSIS
    Builds the Canvas submission: one folder named by the index number, then a .zip of it.

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File tools\package_submission.ps1 -IndexNumber 12345678

    Produces submission\12345678\ and submission\12345678.zip (both git-ignored).
#>
param(
    [Parameter(Mandatory = $true)][string]$IndexNumber
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$out = Join-Path $root "submission\$IndexNumber"

if (Test-Path $out) { Remove-Item -Recurse -Force $out }
New-Item -ItemType Directory -Force $out | Out-Null

function Copy-Into([string]$dest, [string[]]$items) {
    $target = Join-Path $out $dest
    New-Item -ItemType Directory -Force $target | Out-Null
    foreach ($i in $items) { Copy-Item -Recurse -Force (Join-Path $root $i) $target }
}

# 1. UML diagrams (PDF + editable draw.io source)
Copy-Into '1_UML_Diagrams' @('docs\uml\UARMS_UML_Diagrams.pdf', 'docs\uml\UARMS_UML.drawio', 'docs\report\01_UML_Design.pdf')
# 2. Database diagram
Copy-Into '2_Database_Diagram' @('docs\database\UARMS_ER_Diagram.pdf', 'docs\database\UARMS_ER_Diagram.png',
                                 'docs\database\UARMS_ER_Diagram.drawio')
# 3. C++ source code (all files needed to build)
Copy-Into '3_Source_Code' @('src', 'CMakeLists.txt', 'CMakePresets.json', '.clang-format', '.editorconfig', 'README.md')
New-Item -ItemType Directory -Force (Join-Path $out '3_Source_Code\config') | Out-Null
Copy-Item (Join-Path $root 'config\db.example.ini') (Join-Path $out '3_Source_Code\config')
# 4. SQL scripts and backup
Copy-Into '4_Database_SQL' @('database\schema.sql', 'database\seed.sql', 'database\users.sql', 'database\uarms_backup.sql')
# 5. Reports
Copy-Into '5_Report' @('docs\report\02_System_Description.pdf', 'docs\report\03_Project_Report.pdf')

# Ready-to-run Release build, if one exists (exe + MySQL DLLs). Build it first: cmake --build --preset release
$exe = Join-Path $root 'build\Release\uarms.exe'
if (Test-Path $exe) {
    $bin = Join-Path $out '6_Executable'
    New-Item -ItemType Directory -Force $bin | Out-Null
    Copy-Item (Join-Path $root 'build\Release\*.exe'), (Join-Path $root 'build\Release\*.dll') $bin
    New-Item -ItemType Directory -Force (Join-Path $bin 'config') | Out-Null
    Copy-Item (Join-Path $root 'config\db.example.ini') (Join-Path $bin 'config')
}

$zip = Join-Path $root "submission\$IndexNumber.zip"
if (Test-Path $zip) { Remove-Item -Force $zip }
Compress-Archive -Path $out -DestinationPath $zip
Write-Host "Created $out"
Write-Host "Created $zip"
