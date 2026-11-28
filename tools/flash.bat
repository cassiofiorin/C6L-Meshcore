@echo off
REM Grava o MeshCore v1.18.0 no M5Stack Unit C6L (ESP32-C6).
REM
REM Uso:
REM   tools\flash.bat <porta> [modo] [--erase]
REM
REM   porta : COM5, COM7 ...
REM   modo  : repeater (padrao) ^| companion-usb ^| companion-ble ^| room-server
REM   --erase : apaga a flash inteira antes (obrigatorio vindo do Meshtastic)
REM
REM Exemplos:
REM   tools\flash.bat COM5
REM   tools\flash.bat COM5 companion-ble
REM   tools\flash.bat COM5 repeater --erase

setlocal enabledelayedexpansion

set "PORT=%~1"
set "MODE=%~2"
set "ERASE=0"
if "%MODE%"=="" set "MODE=repeater"
for %%A in (%*) do if /I "%%~A"=="--erase" set "ERASE=1"

if "%PORT%"=="" (
  echo Uso: tools\flash.bat ^<porta^> [repeater^|companion-usb^|companion-ble^|room-server] [--erase]
  exit /b 1
)

set "ROOT=%~dp0.."

if /I "%MODE%"=="repeater"        set "BIN=%ROOT%\firmware_repeater\m5stack_unit_c6l_repeater.bin"
if /I "%MODE%"=="companion-usb"   set "BIN=%ROOT%\firmware_companion_radio_usb\m5stack_unit_c6l_companion_radio_usb.bin"
if /I "%MODE%"=="companion-ble"   set "BIN=%ROOT%\firmware_companion_radio\m5stack_unit_c6l_companion_radio_ble.bin"
if /I "%MODE%"=="room-server"     set "BIN=%ROOT%\firmware_room_server\m5stack_unit_c6l_room_server.bin"

if not defined BIN (
  echo Modo invalido: %MODE% ^(use repeater ^| companion-usb ^| companion-ble ^| room-server^)
  exit /b 1
)
if not exist "%BIN%" (
  echo Binario nao encontrado: %BIN%
  exit /b 1
)

where esptool.py >nul 2>nul
if %ERRORLEVEL%==0 (
  set "ESPTOOL=esptool.py"
) else (
  where esptool >nul 2>nul
  if %ERRORLEVEL%==0 (
    set "ESPTOOL=esptool"
  ) else (
    python -c "import esptool" >nul 2>nul
    if !ERRORLEVEL!==0 (
      set "ESPTOOL=python -m esptool"
    ) else (
      echo esptool nao encontrado. Instale com: pip install esptool
      exit /b 1
    )
  )
)

echo modo   : %MODE%
echo porta  : %PORT%
echo binario: %BIN%

if "%ERASE%"=="1" (
  echo --- erase_flash ---
  %ESPTOOL% --chip esp32c6 -p %PORT% -b 460800 --before default_reset --after hard_reset erase_flash
  if errorlevel 1 exit /b 1
)

echo --- write_flash 0x0 ---
%ESPTOOL% --chip esp32c6 -p %PORT% -b 460800 --before default_reset --after hard_reset ^
  write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB ^
  0x0 "%BIN%"
if errorlevel 1 exit /b 1

echo.
echo Pronto. Abra o console (115200 8N1) e confira: ver / board / get radio
endlocal
