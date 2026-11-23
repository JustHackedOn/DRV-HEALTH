// function: FUN_005d5a68 @ 005d5a68
// reason: func_0x005d5a68
// signature: undefined FUN_005d5a68()

void FUN_005d5a68(int param_1,undefined4 param_2,undefined1 param_3)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_23c;
  undefined1 *puStack_238;
  undefined1 *puStack_234;
  undefined4 local_224;
  undefined1 local_220 [3];
  byte abStack_21d [477];
  int local_40;
  uint local_3c;
  uint local_38;
  int local_34;
  int local_30;
  double local_2c;
  int local_20;
  uint local_1c;
  undefined4 local_18;
  int local_14;
  undefined1 local_d;
  undefined4 local_c;
  int local_8;
  
  local_224 = 0;
  puStack_234 = (undefined1 *)0x5d5a8b;
  local_d = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_2);
  puStack_238 = &LAB_005d5c91;
  uStack_23c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_23c;
  local_14 = -1;
  puStack_234 = &stack0xfffffffc;
  local_18 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  FUN_005d4918(local_c,&local_18);
  cVar2 = FUN_005d5880(local_c,0,local_220);
  if (cVar2 != '\0') {
    local_20 = FUN_005d59c8(local_220,local_d);
    if (-1 < local_20) {
      local_1c = (uint)abStack_21d[local_20 * 0x10];
      FUN_0042029c(local_18,0,&local_224);
      local_30 = FUN_0040a9fc(local_224,0);
      local_38 = local_1c;
      local_20 = FUN_005ac52c(PTR_DAT_007e61ac + local_8 * 0xca2,local_d);
      if ((-1 < local_20) && (local_20 < 0x1e)) {
        local_3c = (uint)(byte)PTR_DAT_007e61ac[local_20 * 0x42 + local_8 * 0xca2 + -0x3e];
        local_1c = local_3c;
        FUN_0040d438();
        local_34 = FUN_00402d70();
        cVar2 = FUN_005201cc(local_8);
        if ((cVar2 != '\0') && (10000.0 < *(double *)(PTR_DAT_007e6a58 + local_8 * 10 + 2))) {
          local_34 = FUN_00402d70();
        }
        local_1c = (uint)(byte)PTR_DAT_007e61ac[local_20 * 0x42 + local_8 * 0xca2 + -0x3c];
        if ((int)local_3c < (int)local_1c) {
          local_14 = -2;
        }
        else if ((((int)local_3c < (int)local_38) && (local_30 < local_34)) &&
                ((int)local_1c < (int)local_3c)) {
          local_2c = (double)(int)(local_3c - local_1c) /
                     ((double)(int)(local_38 - local_3c) / (double)(local_34 - local_30));
          local_40 = FUN_00402d64();
          local_40 = local_40 + local_34;
          local_14 = local_40;
        }
      }
    }
  }
  FUN_00404448(local_18);
  puVar1 = puStack_234;
  *in_FS_OFFSET = uStack_23c;
  puStack_234 = &LAB_005d5c98;
  puStack_238 = (undefined1 *)0x5d5c88;
  FUN_00405278(&local_224,uStack_23c,puVar1);
  puStack_238 = (undefined1 *)0x5d5c90;
  FUN_00405278(&local_c);
  return;
}


