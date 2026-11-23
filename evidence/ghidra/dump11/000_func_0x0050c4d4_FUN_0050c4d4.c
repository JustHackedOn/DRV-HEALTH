// function: FUN_0050c4d4 @ 0050c4d4
// reason: func_0x0050c4d4
// signature: undefined FUN_0050c4d4()

void FUN_0050c4d4(int param_1,undefined4 *param_2,byte param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float10 fVar6;
  char cVar7;
  int iVar8;
  char *pcVar9;
  undefined4 *in_FS_OFFSET;
  bool bVar10;
  float10 in_ST0;
  float10 fVar11;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  char acStack_d16 [2];
  ushort uStack_d14;
  byte abStack_d12 [6];
  undefined4 uStack_d0c;
  undefined4 uStack_d08;
  undefined1 *puStack_d04;
  undefined1 *puStack_d00;
  undefined4 uStack_cfc;
  undefined1 *puStack_cf8;
  undefined1 *puStack_cf4;
  undefined4 local_ce4;
  undefined4 local_ce0;
  undefined4 local_cdc;
  undefined4 local_cd8;
  char local_cd4 [3169];
  byte local_73;
  byte local_67 [54];
  undefined1 local_31;
  undefined4 local_30;
  undefined1 local_2c [16];
  int local_1c;
  int local_18;
  uint local_14;
  uint local_10;
  byte local_9;
  int local_8;
  
  local_ce4 = 0;
  local_ce0 = 0;
  local_cdc = 0;
  local_cd8 = 0;
  local_30 = 0;
  pcVar9 = local_cd4;
  for (iVar8 = 0x328; iVar8 != 0; iVar8 = iVar8 + -1) {
    *(undefined4 *)pcVar9 = *param_2;
    param_2 = param_2 + 1;
    pcVar9 = pcVar9 + 4;
  }
  *(undefined2 *)pcVar9 = *(undefined2 *)param_2;
  puStack_cf4 = (undefined1 *)0x50c51e;
  local_9 = param_3;
  local_8 = param_1;
  FUN_00405738(param_4);
  puStack_cf8 = &LAB_0050c99c;
  uStack_cfc = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_cfc;
  bVar10 = local_67[0] == 0xffffffff;
  puStack_d00 = (undefined1 *)0x50c53e;
  puStack_cf4 = &stack0xfffffffc;
  FUN_0040335c(local_67,&DAT_0050c9b0);
  if (bVar10) {
    if ((PTR_DAT_007e60b8[local_8 * 0x11] == '\0') ||
       (PTR_DAT_007e60b8[local_8 * 0x11 + 4] != '\x17')) {
      if ((PTR_DAT_007e5b6c[(uint)local_73 * 0x5748 + 0xe3] == '\0') &&
         (PTR_DAT_007e5b6c[(uint)local_73 * 0x5748 + 0xe2] == '\0')) {
        local_10 = 0xffffffff;
      }
      else {
        local_10 = 100;
        if (*(int *)(PTR_DAT_007e5b6c + (uint)local_73 * 0x5748 + 0x128) == 0x5d) {
          local_10 = 0;
        }
        if (*(int *)(PTR_DAT_007e5b6c + (uint)local_73 * 0x5748 + 0x128) == 0xb) {
          local_10 = 0x32;
        }
        puStack_d04 = &LAB_0050c69c;
        uStack_d08 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_d08;
        puStack_d00 = &stack0xfffffffc;
        if (*(int *)(PTR_DAT_007e5b6c + local_8 * 0x5748 + 0x128) == -1) {
          uStack_d0c = 0x50c655;
          puStack_d00 = &stack0xfffffffc;
          FUN_004054f8(&local_cd8,PTR_DAT_007e5b6c + local_8 * 0x5748 + 0x528,0x2711);
          if (((local_cd8 == 0) && (PTR_DAT_007e60b8[local_8 * 0x11] != '\0')) &&
             (PTR_DAT_007e60b8[local_8 * 0x11 + 4] == '\b')) {
            local_10 = 0xffffffff;
          }
        }
        puVar1 = puStack_d00;
        *in_FS_OFFSET = uStack_d08;
        puStack_d00 = (undefined1 *)0x50c6ae;
        local_14 = FUN_0050878c(local_8,uStack_d08,puVar1);
        if ((int)local_14 < (int)local_10) {
          local_10 = local_14;
        }
      }
    }
    else {
      puStack_d00 = (undefined1 *)0x50c579;
      local_10 = FUN_00549e14(local_8);
    }
  }
  else {
    local_10 = 0xffffffff;
    if (local_cd4[0] != '\0') {
      puStack_d00 = (undefined1 *)0x50c6ea;
      FUN_0040a110(param_4,&local_cdc);
      puStack_d00 = (undefined1 *)0x50c6fa;
      iVar8 = FUN_0040588c("MTRON",local_cdc);
      if (0 < iVar8) {
        local_1c = 1;
        do {
          if ((acStack_d16[local_1c * 0x42] != '\0') && (acStack_d16[local_1c * 0x42 + 1] == -0x45))
          {
            local_10 = (uint)(byte)acStack_d16[local_1c * 0x42 + 4];
            goto LAB_0050c96e;
          }
          local_1c = local_1c + 1;
        } while (local_1c != 0x1f);
      }
      local_2c._0_10_ = ZEXT810(0);
      local_18 = 0;
      puStack_d00 = (undefined1 *)0x50c76c;
      FUN_0050fb88(param_4,&local_30);
      local_1c = 1;
      do {
        fVar11 = in_ST0;
        if (acStack_d16[local_1c * 0x42] != '\0') {
          puStack_d00 = (undefined1 *)0x50c7a9;
          cVar7 = FUN_0050fc28(local_30,acStack_d16[local_1c * 0x42 + 1],&local_31);
          fVar11 = in_ST0;
          if (cVar7 != '\0') {
            if (acStack_d16[local_1c * 0x42 + 1] == '\x01') {
              puStack_d00 = (undefined1 *)0x50c7e3;
              cVar7 = FUN_0051c7b0(local_8,acStack_d16[local_1c * 0x42 + 1],param_4);
              fVar11 = in_ST0;
              if (cVar7 == '\0') goto LAB_0050c8f6;
            }
            fVar11 = in_ST0;
            if ((*(ushort *)(acStack_d16 + local_1c * 0x42 + 2) & (ushort)local_9) ==
                (ushort)local_9) {
              if (*(char *)((int)&local_cd8 + local_1c * 0x42 + 2) != '\0') {
                local_10 = 0;
                goto LAB_0050c96e;
              }
              fVar2 = in_ST1;
              fVar3 = in_ST2;
              fVar4 = in_ST3;
              fVar5 = in_ST4;
              fVar6 = in_ST5;
              if (acStack_d16[local_1c * 0x42 + 1] == -0x18) {
                puStack_d00 = (undefined1 *)0x50c853;
                FUN_0040a110(param_4,&local_ce0);
                puStack_d00 = (undefined1 *)0x50c863;
                iVar8 = FUN_0040588c("_PSSD",local_ce0);
                if (iVar8 < 1) {
                  puStack_d00 = (undefined1 *)0x50c875;
                  FUN_0040a110(param_4,&local_ce4);
                  puStack_d00 = (undefined1 *)0x50c885;
                  iVar8 = FUN_0040588c(" PSSD",local_ce4);
                  if (iVar8 < 1) {
                    puStack_d00 = (undefined1 *)0x50c891;
                    cVar7 = FUN_0052950c(local_8);
                    fVar2 = in_ST1;
                    fVar3 = in_ST2;
                    fVar4 = in_ST3;
                    fVar5 = in_ST4;
                    fVar6 = in_ST5;
                    if (cVar7 == '\0') goto LAB_0050c8bd;
                  }
                }
                fVar2 = in_ST1;
                fVar3 = in_ST2;
                fVar4 = in_ST3;
                fVar5 = in_ST4;
                fVar6 = in_ST5;
                if ((acStack_d16[local_1c * 0x42 + 4] == '\0') &&
                   (fVar11 = in_ST0, acStack_d16[local_1c * 0x42 + 6] == '\x05')) goto LAB_0050c8f6;
              }
LAB_0050c8bd:
              in_ST5 = in_ST6;
              in_ST4 = fVar6;
              in_ST3 = fVar5;
              in_ST2 = fVar4;
              in_ST1 = fVar3;
              fVar11 = fVar2;
              puStack_d00 = (undefined1 *)0x50c8e4;
              FUN_0050c414(CONCAT31((int3)((uint)(local_1c * 0x21) >> 8),
                                    acStack_d16[local_1c * 0x42 + 6]),
                           acStack_d16[local_1c * 0x42 + 4]);
              local_2c._0_10_ = (float10)local_2c._0_10_ + in_ST0 * (float10)100.0;
              local_18 = local_18 + 1;
              in_ST6 = in_ST5;
            }
          }
        }
LAB_0050c8f6:
        local_1c = local_1c + 1;
        in_ST0 = fVar11;
      } while (local_1c != 0x1f);
      if (local_18 < 1) {
        local_2c._8_2_ = 0x4005;
        local_2c._0_8_ = 0xc800000000000000;
      }
      else {
        local_2c._0_10_ = (float10)local_2c._0_10_ / (float10)local_18;
      }
      if ((float10)local_2c._0_10_ < (float10)0.0) {
        local_2c._0_10_ = ZEXT810(0);
      }
      if ((float10)100.0 < (float10)local_2c._0_10_) {
        local_2c._8_2_ = 0x4005;
        local_2c._0_8_ = 0xc800000000000000;
      }
      puStack_d00 = (undefined1 *)0x50c96b;
      local_10 = FUN_00402d64();
    }
  }
LAB_0050c96e:
  puVar1 = puStack_cf4;
  *in_FS_OFFSET = uStack_cfc;
  puStack_cf4 = &LAB_0050c9a3;
  puStack_cf8 = (undefined1 *)0x50c98b;
  FUN_0040529c(&local_ce4,4,puVar1);
  puStack_cf8 = (undefined1 *)0x50c993;
  FUN_00405278(&local_30);
  puStack_cf8 = (undefined1 *)0x50c99b;
  FUN_00405278(&param_4);
  return;
}


