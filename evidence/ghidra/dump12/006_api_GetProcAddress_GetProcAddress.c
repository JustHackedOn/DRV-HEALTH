// function: GetProcAddress @ 00407f74
// reason: api_GetProcAddress
// signature: FARPROC GetProcAddress(HMODULE hModule, LPCSTR lpProcName)

FARPROC __stdcall GetProcAddress(HMODULE hModule,LPCSTR lpProcName)

{
  FARPROC pFVar1;
  
                    /* WARNING: Could not recover jumptable at 0x00407f74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  pFVar1 = GetProcAddress(hModule,lpProcName);
  return pFVar1;
}


