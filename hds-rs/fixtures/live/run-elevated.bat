@echo off
cd /d "G:\REA\Hard Disk Sentinel\REA_HDSentinel_Report\hds-rs"
echo === environment === > fixtures\live\probe.txt
whoami >> fixtures\live\probe.txt 2>&1
net session >nul 2>&1 && echo ELEVATED=yes >> fixtures\live\probe.txt || echo ELEVATED=no >> fixtures\live\probe.txt
fsutil dirty query C: >> fixtures\live\probe.txt 2>&1
echo === probe === >> fixtures\live\probe.txt
".\target\debug\hds.exe" probe --out fixtures\live\win.json >> fixtures\live\probe.txt 2>&1
echo probe-exit=%ERRORLEVEL% >> fixtures\live\probe.txt
".\target\debug\hds.exe" report > fixtures\live\report.txt 2>&1
".\target\debug\hds.exe" report --json > fixtures\live\report.json 2>&1
