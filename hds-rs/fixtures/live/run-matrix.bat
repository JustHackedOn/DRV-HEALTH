@echo off
cd /d "G:\REA\Hard Disk Sentinel\REA_HDSentinel_Report\hds-rs"
".\target\debug\examples\smart_matrix.exe" > fixtures\live\matrix.txt 2>&1
