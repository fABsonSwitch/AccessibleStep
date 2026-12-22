@echo off
title fABs Accessible Step
powershell.exe -NoProfile -File "%~dp0Install.ps1" -Rollback
pause
