@echo off
REM Build script for Packet Analyzer DPI Engine
REM This script builds the working single-threaded version
REM Multi-threaded version requires GCC 7.3+ or MinGW-w64 with POSIX threads

echo Building DPI Engine - Working Version...
echo.

REM Check if include directory exists
if not exist include\ (
    echo Error: include directory not found
    exit /b 1
)

REM Build the working (single-threaded) version
g++ -std=c++17 -O2 -I include -o dpi_engine.exe ^
    src/main_working.cpp ^
    src/pcap_reader.cpp ^
    src/packet_parser.cpp ^
    src/sni_extractor.cpp ^
    src/types.cpp

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ===================================
    echo Build SUCCESSFUL!
    echo Output: dpi_engine.exe
    echo ===================================
    echo.
    echo Usage:
    echo   dpi_engine.exe input.pcap output.pcap [OPTIONS]
    echo.
    echo Options:
    echo   --block-ip ADDR           Block traffic from source IP
    echo   --block-app NAME          Block application (YouTube, Facebook, etc)
    echo   --block-domain DOMAIN     Block domain (substring match)
    echo.
    echo Example:
    echo   dpi_engine.exe test_dpi.pcap output.pcap --block-app YouTube
    echo.
) else (
    echo.
    echo Build FAILED with exit code %ERRORLEVEL%
    echo.
    exit /b %ERRORLEVEL%
)
