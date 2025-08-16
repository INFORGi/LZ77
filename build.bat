@echo off
setlocal

rem Переходим в каталог сборки
if not exist build mkdir build
cd build

rem Конфигурируем проект с помощью CMake
cmake ..

rem Собираем проект
cmake --build . --config Debug

rem Завершаем работу
endlocal
