@echo off

SET REST_DIR=c:\Libs\cpprestsdk_x64-windows\
SET QTDIR=c:\Libs\Qt\5.15.3\5.15.3\msvc2019_64
SET TORCH_DIR=C:\Libs\libtorch

SET PATH=%PATH%;%QTDIR%\bin;%QTDIR%\binx64
SET PATH=%PATH%;%REST_DIR%\bin;%REST_DIR%\debug\bin;%TORCH_DIR%;

start BingoHeadSuite.sln
