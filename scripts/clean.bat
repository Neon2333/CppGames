@echo off

set "SOURCE_DIR=%~dp0.." #%~dp0 表示当前批处理文件所在目录，%~dp0.. 表示上级目录
set "BUILD_DIR_RELEASE=%~dp0..\build_Release"
set "BUILD_DIR_DEBUG=%~dp0..\build_Debug"

if exist "%BUILD_DIR_DEBUG%" rmdir /s /q "%BUILD_DIR_DEBUG%"
if exist "%BUILD_DIR_RELEASE%" rmdir /s /q "%BUILD_DIR_RELEASE%"

echo clean complete!
exit /b 0
