// function: FUN_00508100 @ 00508100
// reason: func_0x00508100
// signature: undefined FUN_00508100()

void FUN_00508100(undefined4 *param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  undefined4 *in_FS_OFFSET;
  bool bVar5;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 fVar6;
  float10 fVar7;
  char acStack_d20 [16];
  undefined4 uStack_d10;
  undefined4 uStack_d0c;
  undefined4 uStack_d08;
  undefined8 local_d04;
  undefined4 uStack_cfc;
  undefined1 *puStack_cf8;
  undefined1 *puStack_cf4;
  undefined4 local_ce4;
  char local_cde [3169];
  byte local_7d;
  byte local_71 [53];
  uint local_3c;
  undefined1 local_35;
  undefined1 local_34 [16];
  int local_24;
  int local_20;
  uint local_1c;
  uint local_18;
  undefined4 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_ce4 = 0;
  local_14 = 0;
  pcVar4 = local_cde;
  for (iVar3 = 0x328; iVar3 != 0; iVar3 = iVar3 + -1) {
    *(undefined4 *)pcVar4 = *param_1;
    param_1 = param_1 + 1;
    pcVar4 = pcVar4 + 4;
  }
  *(undefined2 *)pcVar4 = *(undefined2 *)param_1;
  puStack_cf4 = (undefined1 *)0x508138;
  local_c = param_3;
  local_8 = param_2;
  FUN_00405738(param_2);
  puStack_cf8 = &LAB_00508578;
  uStack_cfc = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_cfc;
  if ((PTR_DAT_007e60b8[local_c * 0x11] == '\0') || (PTR_DAT_007e60b8[local_c * 0x11 + 4] != '\x17')
     ) {
    bVar5 = local_71[0] == 0xffffffff;
    local_d04 = (double)CONCAT44(0x508195,(undefined4)local_d04);
    puStack_cf4 = &stack0xfffffffc;
    FUN_0040335c(local_71,&DAT_0050858c);
    if (bVar5) {
      if (PTR_DAT_007e5b6c[(uint)local_7d * 0x5748 + 0xe2] == '\0') {
        local_10 = -1;
      }
      else {
        local_10 = 100;
      }
      if (*(int *)(PTR_DAT_007e5b6c + (uint)local_7d * 0x5748 + 0x128) == 0x5d) {
        local_10 = 0;
      }
      if (*(int *)(PTR_DAT_007e5b6c + (uint)local_7d * 0x5748 + 0x128) == 0xb) {
        local_10 = 0x32;
      }
    }
    else {
      local_10 = -1;
      if (local_cde[0] != '\0') {
        local_18 = (uint)(byte)PTR_DAT_007e6504[local_c * 0x60 + 0x24];
        local_1c = (uint)(byte)PTR_DAT_007e6504[local_c * 0x60 + 0x21];
        local_d04 = (double)CONCAT44(0x508257,(undefined4)local_d04);
        cVar2 = FUN_0050fd74(local_c);
        if (cVar2 != '\0') {
          local_18 = 6;
          local_1c = 6;
        }
        if (local_18 == 0) {
          if (local_1c == 0) {
            local_34._8_2_ = 0x4004;
            local_34._0_8_ = 0xc800000000000000;
          }
          else {
            local_34._0_10_ = ZEXT810(0);
            if ((PTR_DAT_007e6504[local_c * 0x60 + 0x25] != '\0') &&
               (PTR_DAT_007e6504[local_c * 0x60 + 0x22] == PTR_DAT_007e6504[local_c * 0x60 + 0x25]))
            {
              local_34._8_2_ = 0x4004;
              local_34._0_8_ = 0xc800000000000000;
            }
          }
        }
        else if (local_1c == 0) {
          local_34._0_10_ = ZEXT810(0);
        }
        else {
          local_34._0_10_ = ((float10)(int)local_18 / (float10)(int)local_1c) * (float10)50.0;
          in_ST6 = in_ST5;
        }
        if ((float10)50.0 < (float10)local_34._0_10_) {
          local_34._8_2_ = 0x4004;
          local_34._0_8_ = 0xc800000000000000;
        }
        if (*(int *)(PTR_DAT_007e6504 + local_c * 0x60 + 8) == 0x100) {
          local_34._8_2_ = 0x4004;
          local_34._0_8_ = 0xc800000000000000;
        }
        local_24 = 0;
        local_d04 = (double)CONCAT44(0x50836f,(undefined4)local_d04);
        fVar6 = in_ST6;
        cVar2 = FUN_0051c7b0(local_c,199,0);
        if (((cVar2 != '\0') && ((&DAT_00c1c368)[local_c * 0x648] != '\0')) &&
           (-1 < (int)((byte)(&DAT_00c1c368)[local_c * 0x648] - 1))) {
          local_20 = 0;
          local_3c = (uint)(byte)(&DAT_00c1c368)[local_c * 0x648];
          do {
            local_d04 = (double)CONCAT44(0x5083ac,(undefined4)local_d04);
            FUN_0040d438();
            local_d04 = (double)in_ST0;
            uStack_d08 = *(undefined4 *)(&DAT_00c1c374 + local_20 * 0x20 + local_c * 0x648);
            uStack_d0c = *(undefined4 *)(&DAT_00c1c370 + local_20 * 0x20 + local_c * 0x648);
            uStack_d10 = 0x5083d4;
            fVar7 = fVar6;
            iVar3 = FUN_004a60fc();
            if ((iVar3 < 0x1f) && ((&DAT_00c1c378)[local_20 * 0x20 + local_c * 0x648] == -0x39)) {
              local_24 = local_24 + 1;
            }
            local_20 = local_20 + 1;
            local_3c = local_3c - 1;
            in_ST0 = in_ST1;
            in_ST1 = in_ST2;
            in_ST2 = in_ST3;
            in_ST3 = in_ST4;
            in_ST4 = in_ST5;
            in_ST5 = in_ST6;
            in_ST6 = fVar6;
            fVar6 = fVar7;
          } while (local_3c != 0);
        }
        if (0x19 < local_24) {
          local_24 = 0x19;
        }
        local_34._0_10_ = ((float10)local_34._0_10_ + (float10)25.0) - (float10)local_24;
        local_24 = 0x19;
        local_20 = 1;
        do {
          if ((acStack_d20[local_20 * 0x42] != '\0') && (acStack_d20[local_20 * 0x42 + 1] == '\b'))
          {
            local_d04 = (double)CONCAT44(0x508472,(undefined4)local_d04);
            cVar2 = FUN_0050fc28(local_14,acStack_d20[local_20 * 0x42 + 1],&local_35);
            if (cVar2 != '\0') {
              local_d04 = (double)CONCAT44(0x50849d,(undefined4)local_d04);
              FUN_0050c414(CONCAT31((int3)((uint)(local_20 * 0x21) >> 8),
                                    acStack_d20[local_20 * 0x42 + 6]),
                           acStack_d20[local_20 * 0x42 + 4]);
              local_d04 = (double)CONCAT44(0x5084a8,(undefined4)local_d04);
              local_24 = FUN_00402d64();
            }
          }
          local_20 = local_20 + 1;
        } while (local_20 != 0x1f);
        local_34._0_10_ = (float10)local_34._0_10_ + (float10)local_24;
        local_d04 = (double)CONCAT44(0x5084cc,(undefined4)local_d04);
        local_24 = FUN_00402d64();
        if (local_24 < 0) {
          local_24 = 0;
        }
        if (100 < local_24) {
          local_24 = 100;
        }
        local_d04 = (double)CONCAT44(0x5084f2,(undefined4)local_d04);
        cVar2 = FUN_005b31f8(local_c,local_8);
        if ((cVar2 != '\0') && (PTR_DAT_007e6504[local_c * 0x60 + 0x4e] != '\0')) {
          local_d04 = (double)CONCAT44(0x508516,(undefined4)local_d04);
          iVar3 = FUN_00527260(local_c,1);
          if (iVar3 == 0) {
            local_d04 = (double)CONCAT44(0x508528,(undefined4)local_d04);
            FUN_00512968(local_c,&local_ce4);
            local_d04 = (double)CONCAT44(0x508538,(undefined4)local_d04);
            iVar3 = FUN_0040588c(&DAT_005085a4,local_ce4);
            if ((iVar3 == 0) && (0x50 < local_24)) {
              local_24 = 0x50;
            }
          }
        }
        local_10 = local_24;
      }
    }
  }
  else {
    local_d04 = (double)CONCAT44(0x50817b,(undefined4)local_d04);
    puStack_cf4 = &stack0xfffffffc;
    local_10 = FUN_00549dc4(local_c);
  }
  puVar1 = puStack_cf4;
  *in_FS_OFFSET = uStack_cfc;
  puStack_cf4 = &LAB_0050857f;
  puStack_cf8 = (undefined1 *)0x508567;
  FUN_00405278(&local_ce4,uStack_cfc,puVar1);
  puStack_cf8 = (undefined1 *)0x50856f;
  FUN_00405278(&local_14);
  puStack_cf8 = (undefined1 *)0x508577;
  FUN_00405278(&local_8);
  return;
}


