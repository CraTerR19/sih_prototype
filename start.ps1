# ============================================================
#  TIDE Registry - One-Command Project Launcher
#  Starts all 3 microservices in separate windows, then opens
#  the frontend in your default browser.
# ============================================================

$Root    = $PSScriptRoot
$Venv    = "$Root\venv\Scripts\python.exe"
$Browser = "http://localhost:8000"

# Colour helpers
function Write-Header { param($msg) Write-Host "`n==> $msg" -ForegroundColor Cyan }
function Write-Ok     { param($msg) Write-Host "    [OK] $msg"  -ForegroundColor Green }
function Write-Warn   { param($msg) Write-Host "    [!]  $msg"  -ForegroundColor Yellow }

# Preflight checks
Write-Header "TIDE Registry Startup"

if (-not (Test-Path $Venv)) {
    Write-Warn "venv not found at $Venv"
    Write-Warn "Run: python -m venv venv && .\venv\Scripts\Activate.ps1 && pip install -r backend\requirements.txt"
    exit 1
}
Write-Ok "venv found"

# Launch M5 - Backend Hub (port 8000)
Write-Header "Starting M5 - Backend Hub  (port 8000)"
Start-Process powershell -ArgumentList @(
    "-NoExit", "-Command",
    "Write-Host 'M5 Backend Hub - port 8000' -ForegroundColor Cyan; Set-Location '$Root\backend'; & '$Venv' -m uvicorn api:app --reload --host 0.0.0.0 --port 8000"
)

# Launch M1 - AI/ML Intelligence (port 8001)
Write-Header "Starting M1 - AI/ML Service (port 8001)"
Start-Process powershell -ArgumentList @(
    "-NoExit", "-Command",
    "Write-Host 'M1 AI/ML Service - port 8001' -ForegroundColor Magenta; Set-Location '$Root\ai'; & '$Venv' -m uvicorn api:app --reload --host 0.0.0.0 --port 8001"
)

# Launch M2 - Digital Twin and GIS Engine (port 8002)
Write-Header "Starting M2 - Digital Twin  (port 8002)"
Start-Process powershell -ArgumentList @(
    "-NoExit", "-Command",
    "Write-Host 'M2 Digital Twin - port 8002' -ForegroundColor Yellow; Set-Location '$Root\digital-twin'; & '$Venv' -m uvicorn api:app --reload --host 0.0.0.0 --port 8002"
)

# Wait, then open browser
Write-Header "Waiting 3 s for services to bind..."
Start-Sleep -Seconds 3

Write-Ok "Opening browser at $Browser"
Start-Process $Browser

Write-Host ""
Write-Host "  All 3 services launched in separate windows." -ForegroundColor Green
Write-Host "  Backend    ->  http://localhost:8000" -ForegroundColor White
Write-Host "  AI/ML      ->  http://localhost:8001/docs" -ForegroundColor White
Write-Host "  DigTwin    ->  http://localhost:8002/docs" -ForegroundColor White
Write-Host ""
Write-Host "  Close individual windows (or Ctrl+C inside them) to stop each service." -ForegroundColor DarkGray
