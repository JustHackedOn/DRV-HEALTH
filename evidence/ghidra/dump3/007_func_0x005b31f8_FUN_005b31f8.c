// function: FUN_005b31f8 @ 005b31f8
// reason: func_0x005b31f8
// signature: undefined FUN_005b31f8()

void FUN_005b31f8(int param_1,int param_2)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_cdc;
  undefined1 *puStack_cd8;
  undefined1 *puStack_cd4;
  undefined4 local_cd0;
  undefined1 *puStack_ccc;
  undefined1 *puStack_cc8;
  undefined1 local_cb8 [3234];
  short local_16;
  undefined4 local_14;
  undefined1 local_d;
  int local_c;
  int local_8;
  
  local_14 = 0;
  puStack_cc8 = (undefined1 *)0x5b3217;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_2);
  puStack_ccc = &LAB_005b3335;
  local_cd0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_cd0;
  local_d = 0;
  puStack_cd8 = &LAB_005b330d;
  uStack_cdc = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_cdc;
  puStack_cd4 = &stack0xfffffffc;
  puStack_cc8 = &stack0xfffffffc;
  FUN_00403450(local_cb8,0xca2,0);
  if ((-1 < local_8) && (local_8 < 199)) {
    if ((&DAT_00c838b4)[local_8] != '\0') {
      *in_FS_OFFSET = uStack_cdc;
      goto LAB_005b3317;
    }
    FUN_00405310(&local_14,*(undefined4 *)(&DAT_010c69bc + local_8 * 4));
    iVar2 = FUN_00405548(local_14);
    if (500 < iVar2) {
      iVar2 = thunk_FUN_00405754(&local_14);
      local_16 = *(short *)(iVar2 + 0x1b2);
      if (local_16 == 1) {
        local_d = 1;
        *in_FS_OFFSET = uStack_cdc;
        goto LAB_005b3317;
      }
    }
    FUN_00402a6c(&DAT_0116c09c + local_8 * 0xca2,local_cb8,0xca2);
    if (local_c == 0) {
      FUN_00588a08(local_8,&local_c);
    }
  }
  local_d = FUN_005b2f34(local_c,local_8,local_cb8);
  *in_FS_OFFSET = uStack_cdc;
LAB_005b3317:
  puVar1 = puStack_cc8;
  *in_FS_OFFSET = local_cd0;
  puStack_cc8 = &LAB_005b333c;
  puStack_ccc = (undefined1 *)0x5b332c;
  FUN_00405278(&local_14,local_cd0,puVar1);
  puStack_ccc = (undefined1 *)0x5b3334;
  FUN_00405278(&local_c);
  return;
}


