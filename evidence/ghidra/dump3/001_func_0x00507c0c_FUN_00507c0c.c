// function: FUN_00507c0c @ 00507c0c
// reason: func_0x00507c0c
// signature: undefined FUN_00507c0c()

void FUN_00507c0c(undefined4 *param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_ce0;
  undefined1 *puStack_cdc;
  undefined1 *puStack_cd8;
  undefined4 local_cd4;
  undefined1 *puStack_cd0;
  undefined1 *puStack_ccc;
  int local_cbc;
  undefined4 local_cb6 [795];
  byte local_49 [53];
  int local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_cbc = 0;
  puVar3 = local_cb6;
  for (iVar2 = 0x328; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *param_1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = *(undefined2 *)param_1;
  puStack_ccc = (undefined1 *)0x507c41;
  local_c = param_3;
  local_8 = param_2;
  FUN_00405738(param_2);
  puStack_cd0 = &LAB_00507e55;
  local_cd4 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_cd4;
  puStack_cd8 = (undefined1 *)0x507c57;
  puStack_ccc = &stack0xfffffffc;
  iVar2 = FUN_00507798(local_c);
  if (iVar2 < 0) {
    bVar4 = local_49[0] == 0xffffffff;
    puStack_cd8 = (undefined1 *)0x507c78;
    FUN_0040335c(local_49,&DAT_00507e68);
    if (bVar4) {
      if ((PTR_DAT_007e60b8[local_c * 0x11] == '\0') ||
         (PTR_DAT_007e60b8[local_c * 0x11 + 4] != '\x17')) {
        puStack_cd8 = (undefined1 *)0x507cc3;
        iVar2 = FUN_005c2228(local_c);
        if (-1 < iVar2) {
          puStack_cd8 = (undefined1 *)0x507cd4;
          local_14 = FUN_005086d0(local_c,"FF_2203");
          local_14 = local_14 / 10;
          if (100 < local_14) {
            local_14 = 100;
          }
          local_14 = 100 - local_14;
        }
        if (PTR_DAT_007e5b6c[local_c * 0x5748 + 0xe2] == '\0') {
          local_10 = 0xffffffff;
        }
        else {
          local_10 = 100;
        }
        if (*(int *)(PTR_DAT_007e5b6c + local_c * 0x5748 + 0x128) == 0x5d) {
          local_10 = 0;
        }
        if (*(int *)(PTR_DAT_007e5b6c + local_c * 0x5748 + 0x128) == 0xb) {
          local_10 = 0x32;
        }
        puStack_cdc = &LAB_00507df4;
        uStack_ce0 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_ce0;
        puStack_cd8 = &stack0xfffffffc;
        if (*(int *)(PTR_DAT_007e5b6c + local_c * 0x5748 + 0x128) == -1) {
          puStack_cd8 = &stack0xfffffffc;
          FUN_004054f8(&local_cbc,PTR_DAT_007e5b6c + local_c * 0x5748 + 0x528,0x2711);
          if (((local_cbc == 0) && (PTR_DAT_007e60b8[local_c * 0x11] != '\0')) &&
             (PTR_DAT_007e60b8[local_c * 0x11 + 4] == '\b')) {
            local_10 = 0xffffffff;
          }
        }
        *in_FS_OFFSET = uStack_ce0;
      }
      else {
        puStack_cd8 = (undefined1 *)0x507cb3;
        local_10 = FUN_00549dc4(local_c);
      }
    }
    else if (DAT_007dc6b8 == 2) {
      puStack_cd8 = (undefined1 *)0x507e1b;
      local_10 = FUN_00507e80(local_cb6,local_8,local_c);
    }
    else {
      puStack_cd8 = (undefined1 *)0x507e31;
      local_10 = FUN_00508100(local_cb6,local_8,local_c);
    }
  }
  else {
    local_10 = 100;
  }
  puVar1 = puStack_ccc;
  *in_FS_OFFSET = local_cd4;
  puStack_ccc = &LAB_00507e5c;
  puStack_cd0 = (undefined1 *)0x507e4c;
  FUN_00405278(&local_cbc,local_cd4,puVar1);
  puStack_cd0 = (undefined1 *)0x507e54;
  FUN_00405278(&local_8);
  return;
}


