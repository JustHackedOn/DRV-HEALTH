// function: FUN_004c9b30 @ 004c9b30
// reason: detect.dll
// signature: undefined FUN_004c9b30()

void FUN_004c9b30(undefined4 param_1,undefined4 param_2,undefined4 param_3,DWORD param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  LPSTR lpCommandLine;
  int unaff_EBX;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 in_stack_ffffff78;
  undefined4 in_stack_ffffff7c;
  undefined4 in_stack_ffffff80;
  LPSECURITY_ATTRIBUTES lpProcessAttributes;
  LPSECURITY_ATTRIBUTES lpThreadAttributes;
  HANDLE hObject;
  DWORD dwCreationFlags;
  LPVOID lpEnvironment;
  LPCSTR lpCurrentDirectory;
  LPSTARTUPINFOA lpStartupInfo;
  LPPROCESS_INFORMATION lpProcessInformation;
  undefined8 uStack_2c;
  undefined4 local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int local_14;
  undefined4 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = 0x11;
  do {
    local_14 = local_14 + -1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  local_10 = (undefined4 *)0x0;
  local_1c = (undefined1 *)0x4c9b56;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_1);
  local_1c = (undefined1 *)0x4c9b5e;
  FUN_00405738(local_c);
  local_20 = &LAB_004c9e4d;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  uStack_2c = (double)CONCAT44(0x4c9b71,(HANDLE)uStack_2c);
  local_1c = &stack0xfffffffc;
  cVar2 = FUN_0049ff04();
  if (cVar2 == '\0') {
    uStack_2c = (double)CONCAT44(0x4c9b7f,(HANDLE)uStack_2c);
    (**(code **)(*(int *)*local_10 + 0x44))();
  }
  else {
    uStack_2c = (double)CONCAT44(0x4c9b8e,(HANDLE)uStack_2c);
    FUN_004a2b28(1,&stack0xffffffe8);
    uStack_2c = (double)CONCAT44(0x4c9b96,(HANDLE)uStack_2c);
    iVar3 = FUN_00405548(unaff_EBX);
    if (*(char *)(unaff_EBX + -1 + iVar3) != '\\') {
      uStack_2c = (double)CONCAT44(0x4c9bad,(HANDLE)uStack_2c);
      FUN_00405550(&stack0xffffffe8,&DAT_004c9e64);
    }
    uStack_2c = (double)CONCAT44(0x4c9bb2,(HANDLE)uStack_2c);
    FUN_0040d438();
    uStack_2c = (double)in_ST0;
    FUN_0040e108("yymmddhhnnsszzz.",&local_20);
    uStack_2c._4_4_ = local_20;
    uStack_2c._0_4_ = (HANDLE)0x4c9bd3;
    uVar4 = FUN_00403470(100000000);
    uStack_2c._0_4_ = (HANDLE)0x4c9bdb;
    FUN_0040a854(uVar4,&stack0xffffff80);
    uStack_2c = (double)CONCAT44(uStack_2c._4_4_,in_stack_ffffff80);
    FUN_00405608(&local_20,3);
    FUN_004c9af0(&local_1c);
    iVar3 = FUN_00405548(local_1c);
    if (local_1c[iVar3 + -1] != '\\') {
      FUN_00405550(&local_1c,&DAT_004c9e64);
    }
    FUN_00405550(&local_1c,local_20);
    FUN_00405310((int)&uStack_2c + 4,"detect.bin");
    FUN_00405594(&stack0xffffff7c,unaff_EBX,uStack_2c._4_4_);
    cVar2 = FUN_0040ae04(in_stack_ffffff7c);
    if (cVar2 == '\0') {
      FUN_00405310((int)&uStack_2c + 4,"detect.dll");
    }
    FUN_00405608(&local_24,8);
    FUN_00405608(&stack0xffffff78,4);
    FUN_004c67f8(in_stack_ffffff78,0,0xffffffff);
    FUN_00403450(&stack0xffffff94,0x44,0);
    lpProcessInformation = (LPPROCESS_INFORMATION)&stack0xffffff84;
    lpStartupInfo = (LPSTARTUPINFOA)&stack0xffffff94;
    lpCurrentDirectory = (LPCSTR)0x0;
    lpEnvironment = (LPVOID)0x0;
    dwCreationFlags = 0;
    hObject = (HANDLE)0xffffffff;
    lpThreadAttributes = (LPSECURITY_ATTRIBUTES)0x0;
    lpProcessAttributes = (LPSECURITY_ATTRIBUTES)0x0;
    lpCommandLine = (LPSTR)FUN_00405748(local_24);
    local_8c = 0x4c9cf8;
    CreateProcessA((LPCSTR)0x0,lpCommandLine,lpProcessAttributes,lpThreadAttributes,(BOOL)hObject,
                   dwCreationFlags,lpEnvironment,lpCurrentDirectory,lpStartupInfo,
                   lpProcessInformation);
    WaitForSingleObject(lpThreadAttributes,param_4);
    TerminateProcess(lpThreadAttributes,0);
    CloseHandle(lpThreadAttributes);
    CloseHandle(hObject);
    (**(code **)(*(int *)*local_10 + 0x44))();
    cVar2 = FUN_0040ae04(local_1c);
    if (cVar2 == '\0') {
      FUN_00405608(&local_94,3);
      uStack_2c = (double)CONCAT44(0x4c9e15,(HANDLE)uStack_2c);
      FUN_004c67f8(local_94,0,0xffffffff);
    }
    else {
      (**(code **)(*(int *)*local_10 + 0x68))((int *)*local_10,local_1c);
      iVar3 = (**(code **)(*(int *)*local_10 + 0x14))();
      if (0 < iVar3) {
        uStack_2c = (double)CONCAT44(0x4c9d65,(HANDLE)uStack_2c);
        iVar3 = (**(code **)(*(int *)*local_10 + 0x14))();
        uStack_2c = (double)CONCAT44(0x4c9d75,(HANDLE)uStack_2c);
        (**(code **)(*(int *)*local_10 + 0xc))((int *)*local_10,iVar3 + -1,&local_14);
        uStack_2c = (double)CONCAT44(0x4c9d7d,(HANDLE)uStack_2c);
        iVar3 = FUN_00405548(local_14);
        if (100 < iVar3) {
          uStack_2c = (double)CONCAT44(&local_8c,0x4c9d9b);
          FUN_004057a8(local_14,1,0x61);
          uStack_2c = (double)CONCAT44(0x4c9dae,(HANDLE)uStack_2c);
          FUN_00405594(&local_14,local_8c,&DAT_004c9f1c);
        }
        uStack_2c = (double)CONCAT44("    Host: ",local_8);
        FUN_00405608(&local_90,4);
        uStack_2c = (double)CONCAT44(0x4c9dde,(HANDLE)uStack_2c);
        FUN_004c67f8(local_90,0,0xffffffff);
      }
      uStack_2c = (double)CONCAT44(0x4c9de6,(HANDLE)uStack_2c);
      FUN_0040b0e0(local_1c);
    }
  }
  puVar1 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_004c9e54;
  local_20 = (undefined1 *)0x4c9e32;
  FUN_0040529c(&local_94,6,puVar1);
  local_20 = (undefined1 *)0x4c9e3f;
  FUN_0040529c((int)&uStack_2c + 4,6);
  local_20 = (undefined1 *)0x4c9e4c;
  FUN_0040529c(&local_c,2);
  return;
}


