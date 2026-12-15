$ErrorActionPreference = "Stop"

$root = $env:GITHUB_WORKSPACE
if ([string]::IsNullOrWhiteSpace($root) -or -not (Test-Path -LiteralPath $root)) {
    throw "GITHUB_WORKSPACE is missing or does not exist."
}

$sourceExtensions = @(".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx", ".inl")
$assemblyExtensions = @(".asm", ".s", ".nasm")
$inlineAssemblyPattern = '(?i)(?:\b__asm(?:__)?\b|\b_asm\b|\basm\s*(?:volatile|__volatile__)?\s*(?:\(|\{)|(?:_emit|__emit)\b|__declspec\s*\(\s*naked\s*\)|__attribute__\s*\(\(\s*naked\s*\)\))'

$violations = [System.Collections.Generic.List[string]]::new()
$scannedSourceFiles = 0
$assemblyFiles = 0

$files = Get-ChildItem -LiteralPath $root -Recurse -File
foreach ($file in $files) {
    $relative = $file.FullName.Substring($root.Length).TrimStart([IO.Path]::DirectorySeparatorChar, [IO.Path]::AltDirectorySeparatorChar)
    if ($relative -match '^(?i)(?:\.git|out|vcpkg_installed|cmake-build-diagnostics)[\\/]') {
        continue
    }

    $extension = $file.Extension.ToLowerInvariant()
    if ($assemblyExtensions -contains $extension) {
        $assemblyFiles++
        $violations.Add("Standalone assembly file: $relative")
        continue
    }

    if ($sourceExtensions -notcontains $extension) {
        continue
    }

    $scannedSourceFiles++
    $lineNumber = 0
    $insideBlockComment = $false
    foreach ($line in [IO.File]::ReadLines($file.FullName)) {
        $lineNumber++
        $remaining = $line
        $code = ""

        while ($remaining.Length -gt 0) {
            if ($insideBlockComment) {
                $blockEnd = $remaining.IndexOf("*/")
                if ($blockEnd -lt 0) {
                    $remaining = ""
                    break
                }
                $remaining = $remaining.Substring($blockEnd + 2)
                $insideBlockComment = $false
                continue
            }

            $blockStart = $remaining.IndexOf("/*")
            $lineComment = $remaining.IndexOf("//")
            if ($lineComment -ge 0 -and ($blockStart -lt 0 -or $lineComment -lt $blockStart)) {
                $code += $remaining.Substring(0, $lineComment)
                $remaining = ""
                break
            }
            if ($blockStart -ge 0) {
                $code += $remaining.Substring(0, $blockStart)
                $remaining = $remaining.Substring($blockStart + 2)
                $insideBlockComment = $true
                continue
            }

            $code += $remaining
            $remaining = ""
        }

        $codeLine = $code.Trim()
        if ($codeLine.Length -eq 0) {
            continue
        }

        if ($codeLine -match $inlineAssemblyPattern) {
            $violations.Add(("{0}:{1}: {2}" -f $relative, $lineNumber, $codeLine))
        }
    }
}

Write-Host "Scanned C/C++ source files: $scannedSourceFiles"
Write-Host "Standalone assembly files: $assemblyFiles"

if ($violations.Count -gt 0) {
    Write-Host "Inline/standalone assembly violations:"
    $violations | ForEach-Object { Write-Host " - $_" }
    throw "x86/inline assembly scan failed with $($violations.Count) violation(s)."
}

Write-Host "PASS: no inline assembly or standalone assembly source files were found."
