// function: DeviceIoControl @ 00407dec
// reason: api_DeviceIoControl
// signature: BOOL DeviceIoControl(HANDLE hDevice, DWORD dwIoControlCode, LPVOID lpInBuffer, DWORD nInBufferSize, LPVOID lpOutBuffer, DWORD nOutBufferSize, LPDWORD lpBytesReturned, LPOVERLAPPED lpOverlapped)

BOOL __stdcall
DeviceIoControl(HANDLE hDevice,DWORD dwIoControlCode,LPVOID lpInBuffer,DWORD nInBufferSize,
               LPVOID lpOutBuffer,DWORD nOutBufferSize,LPDWORD lpBytesReturned,
               LPOVERLAPPED lpOverlapped)

{
  BOOL BVar1;
  
                    /* WARNING: Could not recover jumptable at 0x00407dec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  BVar1 = DeviceIoControl(hDevice,dwIoControlCode,lpInBuffer,nInBufferSize,lpOutBuffer,
                          nOutBufferSize,lpBytesReturned,lpOverlapped);
  return BVar1;
}


