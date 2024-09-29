@echo off

set filePath=ext\project_path.hpp

IF NOT EXIST "%filePath%" (
    echo #pragma once > "%filePath%"
) ELSE ()