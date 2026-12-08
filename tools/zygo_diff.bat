@echo off
python "%~dp0zygo_diff.py" %*
if "%~1"=="" pause
