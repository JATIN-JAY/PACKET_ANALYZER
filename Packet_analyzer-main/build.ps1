#!/usr/bin/env pwsh
# Build script for Packet Analyzer DPI Engine
# This script builds the working single-threaded version
# Multi-threaded version requires GCC 7.3+ or MinGW-w64 with POSIX threads

Write-Host "Building DPI Engine - Working Version..." -ForegroundColor Green
Write-Host ""

# Check if include directory exists
if (-not (Test-Path "include")) {
    Write-Host "Error: include directory not found" -ForegroundColor Red
    exit 1
}

# Build the working (single-threaded) version
Write-Host "Compiling..."
g++ -std=c++17 -O2 -I include -o dpi_engine.exe `
    src/main_working.cpp `
    src/pcap_reader.cpp `
    src/packet_parser.cpp `
    src/sni_extractor.cpp `
    src/types.cpp

if ($LASTEXITCODE -eq 0) {
    Write-Host ""
    Write-Host "===================================" -ForegroundColor Green
    Write-Host "Build SUCCESSFUL!" -ForegroundColor Green
    Write-Host "Output: dpi_engine.exe" -ForegroundColor Green
    Write-Host "===================================" -ForegroundColor Green
    Write-Host ""
    Write-Host "Usage:" -ForegroundColor Cyan
    Write-Host "  dpi_engine.exe input.pcap output.pcap [OPTIONS]" -ForegroundColor White
    Write-Host ""
    Write-Host "Options:" -ForegroundColor Cyan
    Write-Host "  --block-ip ADDR           Block traffic from source IP"
    Write-Host "  --block-app NAME          Block application (YouTube, Facebook, etc)"
    Write-Host "  --block-domain DOMAIN     Block domain (substring match)"
    Write-Host ""
    Write-Host "Example:" -ForegroundColor Cyan
    Write-Host "  dpi_engine.exe test_dpi.pcap output.pcap --block-app YouTube"
    Write-Host ""
} else {
    Write-Host ""
    Write-Host "Build FAILED with exit code $LASTEXITCODE" -ForegroundColor Red
    Write-Host ""
    exit $LASTEXITCODE
}
