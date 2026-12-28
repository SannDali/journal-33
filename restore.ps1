param([switch]$Installer)
$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    $package = 'build\webview2.nupkg'
    if (!(Test-Path -LiteralPath $package)) {
        curl.exe -fsSL --retry 2 'https://api.nuget.org/v3-flatcontainer/microsoft.web.webview2/1.0.2903.40/microsoft.web.webview2.1.0.2903.40.nupkg' -o $package
        if ($LASTEXITCODE) { throw 'WebView2 download failed' }
    }
    if ((Get-FileHash $package -Algorithm SHA256).Hash -ne 'EF128016DD1E51C59178C827ED5B8AA3322C57AFA8675D930F8109505542AD74') {
        throw 'WebView2 SDK checksum mismatch. Delete build\webview2.nupkg and retry.'
    }
    tar.exe -xf $package build/native/include/WebView2.h build/native/x64/WebView2Loader.dll
    if ($LASTEXITCODE) { throw 'WebView2 extraction failed' }
    Copy-Item build\native\x64\WebView2Loader.dll . -Force
    if ($Installer) {
        New-Item -ItemType Directory -Force -Path installer\tools | Out-Null
        $loader = 'installer\tools\MicrosoftEdgeWebview2Setup.exe'
        curl.exe -fsSL --retry 2 'https://go.microsoft.com/fwlink/p/?LinkId=2124703' -o $loader
        if ($LASTEXITCODE) { throw 'WebView2 bootstrapper download failed' }
        $sig = Get-AuthenticodeSignature $loader
        if ($sig.Status -ne 'Valid' -or !$sig.SignerCertificate.Subject.StartsWith('CN=Microsoft Corporation,')) {
            throw 'Invalid Microsoft bootstrapper signature'
        }
    }
} finally {
    Pop-Location
}
