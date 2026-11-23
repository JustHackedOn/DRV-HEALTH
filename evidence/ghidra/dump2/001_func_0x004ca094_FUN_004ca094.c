// function: FUN_004ca094 @ 004ca094
// reason: func_0x004ca094
// signature: undefined FUN_004ca094()

void FUN_004ca094(undefined4 param_1,char param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  int iVar2;
  LPCSTR pCVar3;
  LPSTR pCVar4;
  undefined4 *in_FS_OFFSET;
  LPSECURITY_ATTRIBUTES p_Var5;
  LPSECURITY_ATTRIBUTES p_Var6;
  BOOL BVar7;
  DWORD DVar8;
  LPVOID pvVar9;
  undefined4 uVar10;
  _STARTUPINFOA *p_Var11;
  _PROCESS_INFORMATION *p_Var12;
  undefined4 uStack_1ac;
  undefined1 *puStack_1a8;
  undefined1 *puStack_1a4;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined1 local_188 [256];
  _PROCESS_INFORMATION local_88;
  _STARTUPINFOA local_78;
  _SECURITY_ATTRIBUTES local_34;
  undefined4 local_28;
  undefined4 local_24;
  DWORD local_20;
  char local_19;
  HANDLE local_18;
  HANDLE local_14;
  undefined4 local_10;
  char local_9;
  undefined4 local_8;
  
  local_19c = 0;
  local_198 = 0;
  local_194 = 0;
  local_190 = 0;
  local_18c = 0;
  local_24 = 0;
  local_28 = 0;
  puStack_1a4 = (undefined1 *)0x4ca0d5;
  local_10 = param_3;
  local_9 = param_2;
  local_8 = param_1;
  FUN_00405738(param_3);
  puStack_1a8 = &LAB_004ca3f7;
  uStack_1ac = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1ac;
  puStack_1a4 = &stack0xfffffffc;
  if (local_9 != '\0') {
    puStack_1a4 = &stack0xfffffffc;
    FUN_00498614(*(undefined4 *)PTR_DAT_007e6464);
  }
  local_34.nLength = 0xc;
  local_34.bInheritHandle = -1;
  local_34.lpSecurityDescriptor = (LPVOID)0x0;
  CreatePipe(&local_14,&local_18,&local_34,0);
  *in_FS_OFFSET = &stack0xfffffe48;
  FUN_00403450(&local_78,0x44,0);
  local_78.cb = 0x44;
  local_78.dwFlags = 0x101;
  local_78.wShowWindow = 0;
  local_78.hStdInput = GetStdHandle(0xfffffff6);
  local_78.hStdOutput = local_18;
  local_78.hStdError = local_18;
  FUN_0040b230(local_8,&local_24);
  iVar2 = FUN_0040588c(&DAT_004ca410,local_24);
  if (0 < iVar2) {
    FUN_00405310(&local_24,&DAT_004ca41c);
  }
  iVar2 = FUN_00405548(local_10);
  if (0 < iVar2) {
    FUN_00405310(&local_24,local_10);
  }
  FUN_0040a110(local_24,&local_18c);
  iVar2 = FUN_0040588c("\\PEX\\",local_18c);
  if (iVar2 < 1) {
    FUN_0040a110(local_24,&local_190);
    iVar2 = FUN_0040588c("\\LSI2\\",local_190);
    if (iVar2 < 1) {
      iVar2 = FUN_00405548(local_10);
      if (iVar2 < 1) {
        FUN_0040a110(local_8,&local_194);
        iVar2 = FUN_0040588c("DETA.DLL",local_194);
        if (iVar2 < 1) {
          p_Var12 = &local_88;
          p_Var11 = &local_78;
          pCVar3 = (LPCSTR)0x0;
          pvVar9 = (LPVOID)0x0;
          DVar8 = 0;
          BVar7 = -1;
          p_Var6 = (LPSECURITY_ATTRIBUTES)0x0;
          p_Var5 = (LPSECURITY_ATTRIBUTES)0x0;
          pCVar4 = (LPSTR)FUN_00405748(local_8);
          BVar7 = CreateProcessA((LPCSTR)0x0,pCVar4,p_Var5,p_Var6,BVar7,DVar8,pvVar9,pCVar3,p_Var11,
                                 p_Var12);
          local_19 = '\x01' - (BVar7 == 0);
        }
        else {
          p_Var12 = &local_88;
          p_Var11 = &local_78;
          FUN_0049d6a0(&local_198);
          pCVar3 = (LPCSTR)FUN_00405748(local_198);
          pvVar9 = (LPVOID)0x0;
          DVar8 = 0;
          BVar7 = -1;
          p_Var6 = (LPSECURITY_ATTRIBUTES)0x0;
          p_Var5 = (LPSECURITY_ATTRIBUTES)0x0;
          pCVar4 = (LPSTR)FUN_00405748(local_8);
          BVar7 = CreateProcessA((LPCSTR)0x0,pCVar4,p_Var5,p_Var6,BVar7,DVar8,pvVar9,pCVar3,p_Var11,
                                 p_Var12);
          local_19 = '\x01' - (BVar7 == 0);
        }
        goto LAB_004ca2c7;
      }
    }
  }
  p_Var12 = &local_88;
  p_Var11 = &local_78;
  pCVar3 = (LPCSTR)FUN_00405748(local_24);
  pvVar9 = (LPVOID)0x0;
  DVar8 = 0;
  BVar7 = -1;
  p_Var6 = (LPSECURITY_ATTRIBUTES)0x0;
  p_Var5 = (LPSECURITY_ATTRIBUTES)0x0;
  pCVar4 = (LPSTR)FUN_00405748(local_8);
  BVar7 = CreateProcessA((LPCSTR)0x0,pCVar4,p_Var5,p_Var6,BVar7,DVar8,pvVar9,pCVar3,p_Var11,p_Var12)
  ;
  local_19 = '\x01' - (BVar7 == 0);
LAB_004ca2c7:
  CloseHandle(local_18);
  if (local_19 == '\0') {
    FUN_00405278(param_4);
    FUN_00404cc0();
    puVar1 = puStack_1a4;
    *in_FS_OFFSET = uStack_1ac;
    puStack_1a4 = &LAB_004ca3fe;
    puStack_1a8 = (undefined1 *)0x4ca3e1;
    FUN_0040529c(&local_19c,5,puVar1);
    puStack_1a8 = (undefined1 *)0x4ca3ee;
    FUN_0040529c(&local_28,2);
    puStack_1a8 = (undefined1 *)0x4ca3f6;
    FUN_00405278(&local_10);
    return;
  }
  uVar10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &stack0xfffffe3c;
  FUN_00405278(&local_28);
  do {
    BVar7 = ReadFile(local_14,local_188,0xff,&local_20,(LPOVERLAPPED)0x0);
    local_19 = '\x01' - (BVar7 == 0);
    if (local_20 != 0) {
      local_188[local_20] = 0;
      FUN_004054f8(&local_19c,local_188,0x100);
      FUN_00405550(&local_28,local_19c);
    }
  } while ((local_19 != '\0') && (local_20 != 0));
  WaitForSingleObject(local_88.hProcess,0xffffffff);
  *in_FS_OFFSET = uVar10;
  CloseHandle(local_88.hThread);
  CloseHandle(local_88.hProcess);
  return;
}


