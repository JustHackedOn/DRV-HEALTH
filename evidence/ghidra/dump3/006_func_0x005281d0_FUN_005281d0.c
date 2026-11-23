// function: FUN_005281d0 @ 005281d0
// reason: func_0x005281d0
// signature: undefined FUN_005281d0()

void FUN_005281d0(int param_1,undefined4 param_2,undefined4 param_3,int param_4,char *param_5,
                 undefined1 *param_6,undefined4 param_7,undefined4 param_8)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  char local_1d;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  puStack_24 = (undefined1 *)0x5281e7;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_2);
  puStack_24 = (undefined1 *)0x5281ef;
  FUN_00405738(local_10);
  puStack_28 = &LAB_00528327;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  if ((PTR_DAT_007e60b8[local_8 * 0x11] == '\0') || (PTR_DAT_007e60b8[local_8 * 0x11 + 4] != '\x17')
     ) {
    puStack_24 = &stack0xfffffffc;
    cVar2 = FUN_005789e8(local_8);
    if (cVar2 == '\0') {
      local_1c = FUN_004cf9e0(local_c,local_10,param_6,param_4,param_5,param_7,param_8);
      local_18 = extraout_EDX_00;
      if ((*param_5 == '\0') && (PTR_DAT_007e5b60[local_8] != '\0')) {
        local_1d = '\x01';
        iVar3 = FUN_0040588c("MAXTOR",local_c);
        if (0 < iVar3) {
          iVar3 = FUN_0040588c("ATLAS",local_c);
          if (0 < iVar3) {
            local_1d = '\0';
          }
        }
        if ((param_4 == 1) || (param_4 == 0xe10)) {
          local_1d = '\0';
        }
        if (local_1d != '\0') {
          local_1c = FUN_004063ec(param_7,param_8);
          local_18 = extraout_EDX_01;
        }
      }
    }
    else {
      local_1c = FUN_004063ec(param_7,param_8);
      *param_6 = 1;
      *param_5 = '\x01';
      local_18 = extraout_EDX;
    }
  }
  else {
    local_1c = param_7;
    local_18 = param_8;
    *param_6 = 0;
    *param_5 = '\x01';
    puStack_24 = &stack0xfffffffc;
  }
  puVar1 = puStack_24;
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0052832e;
  puStack_28 = (undefined1 *)0x528326;
  FUN_0040529c(&local_10,2,puVar1);
  return;
}


