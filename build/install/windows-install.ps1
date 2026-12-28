# windows-install.ps1 -- the PowerShell inside windows-install.bat
# (build/mkinstall.py puts it there; the .bat runs it with -File, passing its
# own path and the files dropped on it). Windows PowerShell 5.1; ASCII
# only, as it reads a .ps1 without a byte-order mark as the ANSI code page.
#
# It does what linux-install.sh does: find the disc image (the arguments, or
# the files in the game folder or the one above it; a .bin, .cue or .zip
# converted to a temporary .iso first), check its size and SHA-256, then
# write each file of the list at the end of the .bat, check it, and move it
# into place. Then it does what --prepare and --verify do (the .bat gives
# the mode in KISSSRC_MODE). Neither needs a disc image.
param(
    [Parameter(Mandatory = $true)][string]$Self,
    [Parameter(ValueFromRemainingArguments = $true)][string[]]$Images
)
$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $Self

# Converted images (.disc-<n>.iso.part), removed however the script ends.
$script:temps = @()
function Remove-Temps {
    foreach ($t in $script:temps) { Remove-Item -LiteralPath $t -Force -ErrorAction SilentlyContinue }
}

# Any other error: say it, and still remove the converted images.
trap {
    Write-Host ''
    Write-Host "windows-install: $_" -ForegroundColor Red
    if ($out) { $out.Close() }
    if ($streams) { foreach ($s in $streams.Values) { $s.Close() } }
    Remove-Temps
    exit 1
}

function Fail($msg) {
    Write-Host ''
    Write-Host "windows-install: $msg" -ForegroundColor Red
    Remove-Temps
    exit 1
}

function Get-Sha256($path) {
    return (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash.ToLowerInvariant()
}

# The list: every line after the marker line.
$text = [IO.File]::ReadAllText($Self)
$marker = '__KISS_INSTALL' + '_DATA__'
$at = $text.IndexOf("`n" + $marker)
if ($at -lt 0) { Fail 'the file list is missing from the .bat' }
$lines = $text.Substring($at + 1 + $marker.Length) -split "`r?`n" | Where-Object { $_ -ne '' }

# The mode: the .bat sets KISSSRC_MODE from its first argument (--prepare,
# --verify), so that PowerShell does not read the option as a parameter.
$mode = $env:KISSSRC_MODE
if (-not $mode) { $mode = 'install' }
function Get-GamePath($name) {
    return Join-Path $here ($name.Replace('/', [IO.Path]::DirectorySeparatorChar))
}

# --prepare: the name of each retail file (the list's F lines) as the game
# directory has it. Windows finds a file with other capitals too: the names
# matter if the folder goes to a different system later.
function Invoke-Prepare {
    $renamed = 0
    foreach ($l in $lines) {
        $p = $l.Split(' ')
        if ($p[0] -ne 'F') { continue }
        $d = $here
        foreach ($part in $p[1].Split('/')) {
            if (Test-Path -LiteralPath $d -PathType Container) {
                $names = @(Get-ChildItem -LiteralPath $d -Force | ForEach-Object { $_.Name })
                if (-not ($names -ccontains $part)) {
                    $same = @($names | Where-Object { $_ -ieq $part })
                    if ($same.Count) {
                        # (in two steps: Windows refuses a change of capitals only for a folder)
                        $tmp = Join-Path $d "$part.part"
                        Move-Item -LiteralPath (Join-Path $d $same[0]) -Destination $tmp
                        Move-Item -LiteralPath $tmp -Destination (Join-Path $d $part)
                        Write-Host "$($same[0]): now $part"
                        $renamed++
                    }
                }
            }
            $d = Join-Path $d $part
        }
    }
    $save = Join-Path $here 'Save'
    if (-not (Test-Path -LiteralPath $save)) { New-Item -ItemType Directory -Path $save | Out-Null }
    Write-Host "prepare: $renamed names changed."
    return $true
}

# --verify: RETAIL.sha256 lists the retail files.
function Invoke-Verify {
    $list = Join-Path $here 'RETAIL.sha256'
    if (-not (Test-Path -LiteralPath $list -PathType Leaf)) {
        Write-Host 'RETAIL.sha256 is not here' -ForegroundColor Red
        return $false
    }
    $ok = 0
    $miss = 0
    $diff = 0
    foreach ($l in [IO.File]::ReadAllLines($list)) {
        $m = [regex]::Match($l, '^([0-9a-f]{64}) [ *](.+?)\r?$')
        if (-not $m.Success) { continue }
        $rel = $m.Groups[2].Value
        $path = Get-GamePath $rel
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
            Write-Host "  MISSING    $rel" -ForegroundColor Red
            $miss++
        } elseif ((Get-Sha256 $path) -ne $m.Groups[1].Value) {
            Write-Host "  DIFFERENT  $rel" -ForegroundColor Red
            $diff++
        } else {
            Write-Host "  OK         $rel"
            $ok++
        }
    }
    Write-Host "verify: $ok OK, $miss MISSING, $diff DIFFERENT"
    if ($miss + $diff) {
        Write-Host 'Some retail files are not correct. docs\INSTALL.md ("Manual install") tells what to do.' -ForegroundColor Red
        return $false
    }
    Write-Host 'verify: all the retail files are correct.' -ForegroundColor Green
    return $true
}

if ($mode -eq 'prepare') { if (Invoke-Prepare) { exit 0 } else { exit 1 } }
if ($mode -eq 'verify') { if (Invoke-Verify) { exit 0 } else { exit 1 } }

# The images (D: a disc's .iso), their redump .bin sizes (R) and the sets
# the game installs from (S <name> <id>...).
$imgs = @{}
$sets = @()
foreach ($l in $lines) {
    $p = $l.Split(' ')
    if ($p[0] -eq 'D') {
        $imgs[$p[1]] = @{ Size = [int64]$p[2]; Sha = $p[3]; Name = $l.Split(' ', 5)[4]; Raw = [int64]-1; Path = $null }
    } elseif ($p[0] -eq 'R') {
        $imgs[$p[1]].Raw = [int64]$p[2]
    } elseif ($p[0] -eq 'S') {
        $sets += , @($p[1..($p.Count - 1)])
    }
}
function Test-Complete {
    foreach ($s in $sets) {
        $ok = $true
        foreach ($id in $s[1..($s.Count - 1)]) { if (-not $imgs[$id].Path) { $ok = $false } }
        if ($ok) { return $true }
    }
    return $false
}

# A redump image: a .bin, or the one .bin of a .zip, of 2352-byte MODE1 or
# MODE2 sectors. Open-Raw gives @(size, stream) (stream $null with -SizeOnly);
# a .zip without exactly one .bin has size 0, so it matches no disc.
Add-Type -AssemblyName System.IO.Compression.FileSystem
function Open-Raw($path, [switch]$SizeOnly) {
    if ($path.ToLowerInvariant().EndsWith('.zip')) {
        try { $zip = [IO.Compression.ZipFile]::OpenRead($path) } catch { return @([int64]0, $null) }
        $bins = @($zip.Entries | Where-Object { $_.FullName.ToLowerInvariant().EndsWith('.bin') })
        if ($bins.Count -ne 1) { $zip.Dispose(); return @([int64]0, $null) }
        if ($SizeOnly) { $size = $bins[0].Length; $zip.Dispose(); return @($size, $null) }
        return @($bins[0].Length, $bins[0].Open())
    }
    $size = ([IO.FileInfo]$path).Length
    if ($SizeOnly) { return @($size, $null) }
    return @($size, [IO.File]::OpenRead($path))
}

# The .iso of a redump image: the 2048 bytes of user data of each sector,
# after its 16-byte sync and header -- and, on a MODE2 track (form 1;
# the Europe disc is MODE1), its 8-byte subheader.
function Convert-Raw($path, $out) {
    $r = Open-Raw $path
    $src = $r[1]
    $dst = [IO.File]::Create($out)
    try {
        $S = 2352
        $buf = New-Object byte[] ($S * 512)
        $k = 0
        while ($true) {
            $have = 0
            while ($have -lt $buf.Length) {       # a zip stream can read short
                $n = $src.Read($buf, $have, $buf.Length - $have)
                if ($n -le 0) { break }
                $have += $n
            }
            if ($have -eq 0) { break }
            if ($have % $S) { Fail "$(Split-Path -Leaf $path): not whole 2352-byte sectors" }
            # the track's mode, as its first sector's header gives it
            if ($k -eq 0) { if ($buf[15] -eq 2) { $k = 24 } else { $k = 16 } }
            for ($i = 0; $i -lt $have; $i += $S) { $dst.Write($buf, $i + $k, 2048) }
            if ($have -lt $buf.Length) { break }
        }
    } finally {
        $dst.Close()
        $src.Close()
    }
}

# Which image a file is, if any: by size, then SHA-256 (computed once).
function Use-Image($path, $label) {
    $size = ([IO.FileInfo]$path).Length
    $sum = $null
    foreach ($id in @($imgs.Keys)) {
        $d = $imgs[$id]
        if ($d.Path -or $size -ne $d.Size) { continue }
        if (-not $sum) {
            Write-Host "checking $label ..."
            $sum = Get-Sha256 $path
        }
        if ($sum -eq $d.Sha) {
            $d.Path = $path
            Write-Host "  $($d.Name)"
            return $true
        }
    }
    if ($sum) { Write-Host '  the size of an image, but not its contents (a bad copy?)' }
    return $false
}

if (-not $Images -or $Images.Count -eq 0) {
    # .iso first: one is used as it is, the others need converting.
    $Images = @()
    $up = Split-Path -Parent $here
    foreach ($pat in '*.iso', '*.bin', '*.zip') {
        foreach ($dir in @($here, $up)) {
            if ($dir) { $Images += @(Get-ChildItem -LiteralPath $dir -Filter $pat -File | ForEach-Object { $_.FullName }) }
        }
    }
}
foreach ($img in $Images) {
    if (Test-Complete) { break }
    if (-not (Test-Path -LiteralPath $img -PathType Leaf)) { Fail "$img`: no such file" }
    $label = Split-Path -Leaf $img
    $lower = $img.ToLowerInvariant()
    if ($lower.EndsWith('.cue')) {
        $cue = [IO.File]::ReadAllText($img)
        $m = [regex]::Match($cue, '(?m)^\s*FILE\s+"([^"]+)"')
        if (-not $m.Success -or $cue -notmatch '(?i)TRACK\s+01\s+MODE[12]/2352') {
            Write-Host "  $label`: not a one-track MODE1/2352 or MODE2/2352 cue sheet; skipped"
            continue
        }
        $img = Join-Path (Split-Path -Parent $img) $m.Groups[1].Value
        if (-not (Test-Path -LiteralPath $img -PathType Leaf)) { Fail "$label names $($m.Groups[1].Value), which is not beside it" }
        $lower = '.bin'
    }
    if ($lower.EndsWith('.bin') -or $lower.EndsWith('.zip')) {
        $size = (Open-Raw $img -SizeOnly)[0]
        foreach ($id in @($imgs.Keys)) {
            $d = $imgs[$id]
            if ($d.Path -or $size -ne $d.Raw) { continue }
            $tmp = Join-Path $here ".disc-$($script:temps.Count).iso.part"
            $script:temps += $tmp
            Write-Host "converting $label to an .iso ..."
            Convert-Raw $img $tmp
            if (-not (Use-Image $tmp "$label (converted)")) { Remove-Item -LiteralPath $tmp -Force }
            break
        }
    } else {
        [void](Use-Image $img $label)
    }
}
if (-not (Test-Complete)) {
    Write-Host 'One of these discs is needed, and none was found:' -ForegroundColor Red
    foreach ($s in $sets) {
        Write-Host "  $($s[0]):"
        foreach ($id in $s[1..($s.Count - 1)]) {
            $d = $imgs[$id]
            if ($d.Path) { Write-Host "    found:   $($d.Name)" }
            else { Write-Host "    missing: $($d.Name) ($($d.Size) bytes, SHA-256 $($d.Sha))" }
        }
    }
    Write-Host '  (a disc as an .iso, or redump''s .bin/.cue or .zip of it)'
    Fail 'drop the disc image on windows-install.bat, or put it in this folder'
}

function Test-Done($path, $size, $sha) {
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { return $false }
    if (([IO.FileInfo]$path).Length -ne $size) { return $false }
    return (Get-Sha256 $path) -eq $sha
}

$streams = @{}
foreach ($id in $imgs.Keys) { if ($imgs[$id].Path) { $streams[$id] = [IO.File]::OpenRead($imgs[$id].Path) } }
$buf = New-Object byte[] (1MB)
$ways = @{}
$vid = $null
$out = $null
$written = 0
$kept = 0
try {
    foreach ($l in $lines) {
        $p = $l.Split(' ')
        if ($p[0] -eq 'V') { $vid = $p[1]; continue }     # a retail file, and (W) where it is
        if ($p[0] -eq 'W') {
            $q = $p[2].Split(':')
            if ($streams.ContainsKey($q[0]) -and -not $ways.ContainsKey($vid)) { $ways[$vid] = $q }
            continue
        }
        if ($p[0] -ne 'F') { continue }
        $name = $p[1]
        $size = [int64]$p[2]
        $sha = $p[3]
        $dest = Get-GamePath $name
        $part = "$dest.part"
        if (Test-Done $dest $size $sha) { $kept++; continue }
        Write-Host $name
        $q = $ways[$p[5]]
        $src = $streams[$q[0]]
        $src.Position = [int64]$q[1]
        $left = [int64]$q[2]
        $dir = Split-Path -Parent $dest
        if (-not (Test-Path -LiteralPath $dir)) { New-Item -ItemType Directory -Path $dir | Out-Null }
        $out = [IO.File]::Create($part)
        while ($left -gt 0) {
            $n = $src.Read($buf, 0, [int][Math]::Min($left, [int64]$buf.Length))
            if ($n -le 0) { Fail 'an image ended early' }
            $out.Write($buf, 0, $n)
            $left -= $n
        }
        $out.Close()
        $out = $null
        if (-not (Test-Done $part $size $sha)) {
            Remove-Item -LiteralPath $part -Force
            Fail "$name came out wrong (a disk error?); the files before it are in place"
        }
        Move-Item -LiteralPath $part -Destination $dest -Force
        $written++
    }
} finally {
    if ($out) { $out.Close() }
    foreach ($s in $streams.Values) { $s.Close() }
    Remove-Temps                    # once nothing has them open
}
Write-Host ''
Write-Host "copied: $written files written, $kept already in place."
# Then the same steps as the manual install: --prepare, then --verify.
Write-Host 'preparing ...'
if (-not (Invoke-Prepare)) { Fail 'could not prepare the files' }
Write-Host 'verifying ...'
if (-not (Invoke-Verify)) { Fail 'the retail files are not correct' }

# The registry. The retail launcher (the legacy build's psycho.exe) reads
# there where the game is and what the setup installed; these are the
# values of the retail setup. The modern build reads and writes nothing in
# the registry (docs/MODERN.md, M-3). Its launcher, PsychoLauncher.exe,
# tells which build this is.
$modern = Test-Path -LiteralPath (Join-Path $here 'PsychoLauncher.exe')
$user = $false
if (-not $modern) {
    try {
        $k = [Microsoft.Win32.Registry]::CurrentUser.CreateSubKey('Software\Third Law Interactive\Psycho Circus Launcher\1.0')
        try {
            $k.SetValue('InstallPath', $here, [Microsoft.Win32.RegistryValueKind]::String)
            $k.SetValue('PatchRez', 'KPCPatch.rez', [Microsoft.Win32.RegistryValueKind]::String)
            foreach ($n in 'RezInstalled', 'MoviesInstalled', 'MusicInstalled') {
                $k.SetValue($n, 1, [Microsoft.Win32.RegistryValueKind]::DWord)
            }
            $user = $true
        } finally { $k.Close() }
    } catch {
        $user = $false
    }
}

Write-Host ''
Write-Host 'done.' -ForegroundColor Green
if ($modern) {
    Write-Host 'Start the game with psycho.exe (or windows-run.bat): it starts the game directly.'
    Write-Host 'The launcher is PsychoLauncher.exe.'
    Write-Host 'Nothing was written to the registry: the game needs nothing there.'
} else {
    Write-Host 'Start the game with windows-run.bat.'
    if ($user) { Write-Host 'The game is registered for this Windows user (the launcher, psycho.exe, needs it).' }
    else { Write-Host 'Could not write the game into the registry.' -ForegroundColor Yellow }
}
exit 0
