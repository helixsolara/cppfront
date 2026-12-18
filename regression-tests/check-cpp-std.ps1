# Checks cppfront's -cpp-std option with MSVC: an unknown value is refused, no
# option leaves the output without a target, and generated code with a target
# compiles as that standard or newer and stops with an error as an older one.
# Files go to -BuildDir, outside the repo.
#
# Run it from a Developer PowerShell (cl.exe on PATH):
#   powershell -NoProfile -ExecutionPolicy Bypass -File regression-tests\check-cpp-std.ps1 -Cppfront path\to\cppfront.exe

param(
    [Parameter(Mandatory = $true)]
    [string] $Cppfront,
    [string] $BuildDir = (Join-Path ([IO.Path]::GetTempPath()) 'cppfront-cpp-std-tests')
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$include = Join-Path (Split-Path $PSScriptRoot -Parent) 'include'
$Cppfront = (Resolve-Path -LiteralPath $Cppfront).Path
New-Item -ItemType Directory -Force $BuildDir | Out-Null
$source = Join-Path $BuildDir 'target.cpp2'
[IO.File]::WriteAllText($source, "main: () = { }`n")
$script:failures = 0

function Assert-That([bool] $Condition, [string] $What) {
    if ($Condition) {
        Write-Output "ok    $What"
    }
    else {
        Write-Output "FAIL  $What"
        $script:failures++
    }
}

# Native programs write errors to stderr, which 'Stop' would turn into a throw
function Invoke-Native([string] $Program, [string[]] $Arguments) {
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        $text = (& $Program @Arguments 2>&1 | Out-String)
        return @{ Code = $LASTEXITCODE; Text = $text }
    }
    finally {
        $ErrorActionPreference = $previous
    }
}

function Get-Generated([string[]] $Options) {
    $output = Join-Path $BuildDir 'target.cpp'
    $run = Invoke-Native $Cppfront (@($source, '-o', $output) + $Options)
    if ($run.Code) { throw "cppfront failed with $Options : $($run.Text)" }
    return [IO.File]::ReadAllText($output)
}

function Invoke-Compile([string] $Standard) {
    $cpp = Join-Path $BuildDir 'target.cpp'
    $object = Join-Path $BuildDir 'target.obj'
    return Invoke-Native 'cl.exe' @('/nologo', '/c', "/std:$Standard", '/EHsc', "/I$include", "/Fo$object", $cpp)
}

$bad = Invoke-Native $Cppfront @($source, '-o', (Join-Path $BuildDir 'bad.cpp'), '-cpp-std', '17')
Assert-That ($bad.Code -ne 0 -and $bad.Text -match 'takes 20, 23 or 26') 'an unknown standard is refused'

Assert-That ((Get-Generated @()) -notmatch 'CPP2_TARGET_STD') 'no option, no target'

foreach ($case in @(
        @{ Target = '20'; Standard = 'c++20';     Compiles = $true },
        @{ Target = '23'; Standard = 'c++latest'; Compiles = $true },
        @{ Target = '23'; Standard = 'c++20';     Compiles = $false },
        @{ Target = '26'; Standard = 'c++latest'; Compiles = $true },
        @{ Target = '26'; Standard = 'c++20';     Compiles = $false })) {
    $text = Get-Generated @('-cpp-std', $case.Target)
    Assert-That ($text -match "#define CPP2_TARGET_STD\s+$($case.Target)") "target $($case.Target) is recorded"
    $compile = Invoke-Compile $case.Standard
    if ($case.Compiles) {
        Assert-That ($compile.Code -eq 0) "target $($case.Target) compiles as $($case.Standard)"
    }
    else {
        Assert-That ($compile.Code -ne 0 -and $compile.Text -match "-cpp-std $($case.Target)") `
            "target $($case.Target) is refused as $($case.Standard)"
    }
}

if ($script:failures) { exit 1 }
