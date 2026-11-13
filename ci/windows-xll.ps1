# Build the QuantLibXL XLL (VS 2026 / v145, x64, static runtime) on a DX1
# Windows runner.  Called by the windows-xll job in .gitlab-ci.yml.
#
# Boost: if BOOST_ROOT is set and contains stage\lib, it is used as is;
# otherwise Boost ${BOOST_VERSION} is downloaded from ${BOOST_URL_BASE}
# and the required libraries are built (same recipe as
# .github/workflows/build-xll.yml).

$ErrorActionPreference = 'Stop'
$root = $env:CI_PROJECT_DIR
Set-Location $root

function Invoke-Checked([string]$what, [scriptblock]$cmd) {
	& $cmd
	if ($LASTEXITCODE -ne 0) { throw "$what failed with exit code $LASTEXITCODE" }
}

Write-Host '== Environment'
[Environment]::OSVersion.VersionString
$PSVersionTable.PSVersion.ToString()
foreach ($t in 'git', 'cmake', 'python', 'curl.exe', '7z') {
	$c = Get-Command $t -ErrorAction SilentlyContinue
	if ($c) { Write-Host "$t : $($c.Source)" } else { Write-Host "$t : not found" }
}
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) { throw "vswhere.exe not found; Visual Studio build tools are not installed in this image" }
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
$vsVersion = & $vswhere -latest -products * -property catalog_productLineVersion
Write-Host "Visual Studio: $vs ($vsVersion)"
if (-not $vs) { throw "No Visual Studio installation with the C++ tools found" }

# Import the x64 developer environment into this PowerShell session.
$vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvarsall.bat'
cmd /c "`"$vcvars`" amd64 >nul && set" | ForEach-Object {
	if ($_ -match '^([^=]+)=(.*)$') { [Environment]::SetEnvironmentVariable($matches[1], $matches[2]) }
}
$cl = (Get-Command cl.exe -ErrorAction SilentlyContinue).Source
if (-not $cl) { throw "cl.exe not found after vcvarsall" }
Write-Host "cl.exe: $cl"

Write-Host '== Submodules'
Invoke-Checked 'submodule init' { git submodule init ore }
if ($env:ORE_READ_TOKEN) {
	Write-Host 'Fetching submodules with ORE_READ_TOKEN'
	$oreUrl = git config -f .gitmodules submodule.ore.url
	git config submodule.ore.url ($oreUrl -replace '^https://', "https://oauth2:$($env:ORE_READ_TOKEN)@")
} else {
	Write-Host 'ORE_READ_TOKEN not set; fetching submodules with the CI job token'
}
Invoke-Checked 'submodule update ore' { git submodule update ore }
Invoke-Checked 'submodule update QuantLib' { git -C ore submodule update --init QuantLib }
git submodule status --recursive

Write-Host '== Boost'
$boostDir = $env:BOOST_ROOT
if ($boostDir -and (Test-Path (Join-Path $boostDir 'stage\lib'))) {
	Write-Host "Using prebuilt Boost at $boostDir"
} else {
	$v = $env:BOOST_VERSION
	$u = $v -replace '\.', '_'
	$boostDir = Join-Path $root 'boost'
	$url = "$($env:BOOST_URL_BASE)/$v/source/boost_$u.7z"
	Write-Host "Downloading $url"
	Invoke-Checked 'Boost download' { curl.exe -fL -o boost.7z $url }
	Invoke-Checked 'Boost extract' { 7z x boost.7z "-o$root" -bso0 }
	Move-Item (Join-Path $root "boost_$u") $boostDir
	Push-Location $boostDir
	# Boost's bootstrap and b2 do not recognise v145; see build-xll.yml.
	Invoke-Checked 'Boost bootstrap' { cmd /c 'bootstrap.bat msvc' }
	$clJam = $cl -replace '\\', '/'
	$vcvarsJam = $vcvars -replace '\\', '/'
	Set-Content user-config.jam "using msvc : 14.3 : `"$clJam`" : <setup>`"$vcvarsJam`" <setup-options>amd64 ;"
	Invoke-Checked 'Boost build' {
		.\b2 "-j$($env:NUMBER_OF_PROCESSORS)" "--user-config=$boostDir\user-config.jam" toolset=msvc-14.3 `
			address-model=64 architecture=x86 link=static runtime-link=static threading=multi variant=release `
			--stagedir=stage --with-filesystem --with-serialization --with-system --with-thread `
			--with-date_time --with-chrono --with-atomic --with-timer stage
	}
	Pop-Location
}

Write-Host '== Configure'
$build = Join-Path $root 'build\ci-vs2026-x64-static'
Invoke-Checked 'cmake configure' {
	cmake -S $root -B $build -G 'Visual Studio 18 2026' -A x64 -DRUN_GENSRC=ON `
		-DMSVC_LINK_DYNAMIC_RUNTIME=OFF -DBoost_USE_STATIC_RUNTIME=ON `
		-DQL_BUILD_EXAMPLES=OFF -DQL_BUILD_TEST_SUITE=OFF -DQL_ENABLE_SESSIONS=ON `
		"-DBOOST_INCLUDEDIR=$boostDir" "-DBOOST_LIBRARYDIR=$boostDir\stage\lib"
}

Write-Host '== Build'
Invoke-Checked 'cmake build' { cmake --build $build --config Release --target QuantLibXL -- /m /v:m /nologo }

$xllName = "QuantLibXL-v145-x64-mt-s-$($env:QLXL_VERSION -replace '\.', '_').xll"
$xll = Join-Path $build "xll\$xllName"
if (-not (Test-Path $xll)) {
	Get-ChildItem -Recurse (Join-Path $build 'xll') -ErrorAction SilentlyContinue | Select-Object FullName, Length
	throw "XLL not produced: $xll"
}
New-Item -ItemType Directory -Force (Join-Path $root 'dist') | Out-Null
Copy-Item $xll (Join-Path $root 'dist')
Write-Host "Produced $xllName ($([math]::Round((Get-Item $xll).Length / 1MB, 2)) MB)"
