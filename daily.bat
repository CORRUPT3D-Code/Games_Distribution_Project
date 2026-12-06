@echo off
if "%~1"==":Frontend" goto :Frontend

for /l %%n in (1, 2, 3, 4, 5) do call :Frontend %%n || goto :End

:Frontend
:: User runs the FrontEnd
cmd /c "%~f0" "%~dp0\FrontEnd\phase2\frontend.exe" "%~dp0\FrontEnd\phase2\data\users.txt" "%~dp0\FrontEnd\phase2\data\games.txt" "%~dp0\FrontEnd\phase2\data\collection.txt" "%~dp0\FrontEnd\phase2\transactions\session%~1.atf"
goto :eof

:: Automated FrontEnd run. Adds outputs from FrontEnd/phase3/outputs to the user's session1.atf file
:End
:: Runs the BackEnd 
python3 "%~dp0\BackEnd\phase4\sqa\__main__.py"
goto :eof