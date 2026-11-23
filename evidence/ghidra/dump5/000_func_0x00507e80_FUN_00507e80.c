// function: FUN_00507e80 @ 00507e80
// reason: func_0x00507e80
// signature: undefined FUN_00507e80()

void FUN_00507e80(undefined4 *param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  char acStack_d1a [2];
  ushort uStack_d18;
  byte abStack_d15 [25];
  undefined4 uStack_cfc;
  undefined4 uStack_cf8;
  undefined1 *puStack_cf4;
  undefined1 *puStack_cf0;
  char local_cd8 [3181];
  byte local_6b [54];
  undefined1 local_35;
  undefined1 local_34 [12];
  uint local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_14 = 0;
  pcVar4 = local_cd8;
  for (iVar3 = 0x328; iVar3 != 0; iVar3 = iVar3 + -1) {
    *(undefined4 *)pcVar4 = *param_1;
    param_1 = param_1 + 1;
    pcVar4 = pcVar4 + 4;
  }
  *(undefined2 *)pcVar4 = *(undefined2 *)param_1;
  puStack_cf0 = (undefined1 *)0x507eb2;
  local_c = param_3;
  local_8 = param_2;
  FUN_00405738(param_2);
  puStack_cf4 = &LAB_005080e3;
  uStack_cf8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_cf8;
  bVar5 = local_6b[0] == 0xffffffff;
  uStack_cfc = 0x507ed2;
  puStack_cf0 = &stack0xfffffffc;
  FUN_0040335c(local_6b,&DAT_005080f4);
  if (bVar5) {
    local_10 = 100;
    if (*(int *)(PTR_DAT_007e5b6c + local_c * 0x5748 + 0x128) == 0x5d) {
      local_10 = 0;
    }
    if (*(int *)(PTR_DAT_007e5b6c + local_c * 0x5748 + 0x128) == 0xb) {
      local_10 = 0x32;
    }
  }
  else {
    local_10 = -1;
    if (local_cd8[0] != '\0') {
      local_20 = 0;
      local_18 = 0;
      uStack_cfc = 0x507f47;
      FUN_0050fb88(local_8,&local_14);
      local_1c = 1;
      do {
        if (acStack_d1a[local_1c * 0x42] != '\0') {
          uStack_cfc = 0x507f84;
          cVar2 = FUN_0050fc28(local_14,acStack_d1a[local_1c * 0x42 + 1],&local_35);
          if ((cVar2 != '\0') && ((*(ushort *)(acStack_d1a + local_1c * 0x42 + 2) & 4) == 4)) {
            local_18 = local_18 + 1;
            local_24 = (uint)(byte)acStack_d1a[local_1c * 0x42 + 5];
            local_28 = (uint)(byte)acStack_d1a[local_1c * 0x42 + 6];
            if (local_24 < (byte)acStack_d1a[local_1c * 0x42 + 6]) {
              local_20 = 0;
              break;
            }
            if (local_24 < 0x65) {
              if (acStack_d1a[local_1c * 0x42 + 6] == 'd') {
                local_34._0_10_ = ZEXT810(0);
              }
              else {
                local_34._0_10_ =
                     ((float10)(int)((uint)(byte)acStack_d1a[local_1c * 0x42 + 5] -
                                    (uint)(byte)acStack_d1a[local_1c * 0x42 + 6]) /
                     (float10)(int)(100 - (uint)(byte)acStack_d1a[local_1c * 0x42 + 6])) *
                     (float10)100.0;
              }
            }
            else {
              local_34._8_2_ = 0x4005;
              local_34._0_8_ = 0xc800000000000000;
            }
            if ((float10)local_20 < (float10)local_34._0_10_) {
              uStack_cfc = 0x5080a2;
              local_20 = FUN_00402d64();
            }
          }
        }
        local_1c = local_1c + 1;
      } while (local_1c != 0x1f);
      local_10 = local_20;
      if (local_18 == 0) {
        local_10 = 100;
      }
    }
  }
  puVar1 = puStack_cf0;
  *in_FS_OFFSET = uStack_cf8;
  puStack_cf0 = &LAB_005080ea;
  puStack_cf4 = (undefined1 *)0x5080da;
  FUN_00405278(&local_14,uStack_cf8,puVar1);
  puStack_cf4 = (undefined1 *)0x5080e2;
  FUN_00405278(&local_8);
  return;
}


