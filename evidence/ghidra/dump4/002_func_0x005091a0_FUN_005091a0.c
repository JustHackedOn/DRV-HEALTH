// function: FUN_005091a0 @ 005091a0
// reason: func_0x005091a0
// signature: undefined FUN_005091a0()

/* WARNING: Removing unreachable block (ram,0x00509cde) */

void FUN_005091a0(uint param_1,undefined4 *param_2)

{
  byte bVar1;
  undefined1 *puVar2;
  char cVar3;
  short sVar4;
  short sVar5;
  uint uVar6;
  undefined4 uVar7;
  ushort uVar9;
  int iVar8;
  int iVar10;
  ushort extraout_var;
  ushort extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  undefined2 extraout_var_05;
  undefined2 extraout_var_06;
  undefined2 extraout_var_07;
  undefined2 extraout_var_08;
  undefined2 extraout_var_09;
  undefined2 extraout_var_10;
  undefined2 extraout_var_11;
  undefined2 uVar11;
  undefined2 extraout_var_12;
  undefined2 extraout_var_13;
  undefined2 extraout_var_14;
  ushort extraout_var_15;
  ushort extraout_var_16;
  undefined2 extraout_var_17;
  undefined2 extraout_var_18;
  undefined2 extraout_var_19;
  int extraout_EDX;
  undefined2 extraout_var_20;
  int extraout_EDX_00;
  int extraout_EDX_01;
  undefined2 extraout_var_21;
  undefined2 extraout_var_22;
  undefined2 extraout_var_23;
  undefined2 extraout_var_24;
  undefined2 extraout_var_25;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  undefined2 extraout_var_26;
  undefined2 extraout_var_27;
  undefined2 uVar13;
  undefined2 extraout_var_28;
  undefined4 uVar12;
  undefined2 extraout_var_29;
  char *pcVar14;
  undefined4 *in_FS_OFFSET;
  bool bVar15;
  float10 in_ST0;
  float10 fVar16;
  float10 fVar17;
  float10 in_ST1;
  float10 fVar18;
  float10 in_ST2;
  float10 fVar19;
  float10 in_ST3;
  float10 fVar20;
  float10 in_ST4;
  float10 fVar21;
  float10 in_ST5;
  float10 fVar22;
  float10 in_ST6;
  char acStack_d26 [2];
  ushort uStack_d24;
  byte abStack_d22 [14];
  undefined4 local_d14;
  undefined4 local_d10;
  undefined4 local_d0c;
  undefined4 local_d08;
  undefined4 local_d04;
  uint local_d00;
  undefined4 local_cfc;
  undefined4 local_cf8;
  undefined4 local_cf4;
  undefined4 local_cf0;
  undefined4 local_cec;
  undefined4 local_ce8;
  char local_ce4 [3169];
  byte local_83;
  byte local_77 [47];
  undefined4 uStack_48;
  undefined2 uStack_44;
  ushort local_42;
  short local_40;
  short local_3e;
  undefined2 local_3c;
  undefined2 uStack_3a;
  undefined4 uStack_38;
  undefined1 *local_34;
  undefined1 *puStack_30;
  ushort uStack_2c;
  undefined1 uStack_2a;
  char local_29;
  uint local_28;
  undefined1 *local_24;
  int local_14;
  undefined4 local_c;
  uint local_8;
  
  iVar10 = 0x1a1;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  LOCK();
  UNLOCK();
  local_24 = (undefined1 *)0x0;
  pcVar14 = local_ce4;
  for (iVar10 = 0x328; puVar2 = local_24, iVar10 != 0; iVar10 = iVar10 + -1) {
    *(undefined4 *)pcVar14 = *param_2;
    param_2 = param_2 + 1;
    pcVar14 = pcVar14 + 4;
  }
  *(undefined2 *)pcVar14 = *(undefined2 *)param_2;
  local_c = local_24;
  local_24 = (undefined1 *)0x5091d8;
  local_8 = param_1;
  FUN_00405738(puVar2);
  uStack_2c = (ushort)*in_FS_OFFSET;
  uStack_2a = (undefined1)((uint)*in_FS_OFFSET >> 0x10);
  *in_FS_OFFSET = &uStack_2c;
  local_28 = 100;
  local_29 = '\0';
  bVar15 = local_77[0] == 0xffffffff;
  puStack_30 = (undefined1 *)0x509203;
  local_24 = &stack0xfffffffc;
  FUN_0040335c(local_77,&DAT_0050a9ec);
  if (bVar15) {
    if ((PTR_DAT_007e60b8[local_8 * 0x11] == '\0') ||
       (PTR_DAT_007e60b8[local_8 * 0x11 + 4] != '\x17')) {
      if ((PTR_DAT_007e5b6c[(uint)local_83 * 0x5748 + 0xe3] != '\0') ||
         (PTR_DAT_007e5b6c[(uint)local_83 * 0x5748 + 0xe2] != '\0')) {
        local_34 = &LAB_00509369;
        uStack_38 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_38;
        puStack_30 = &stack0xfffffffc;
        if (*(int *)(PTR_DAT_007e5b6c + (uint)local_83 * 0x5748 + 0x128) == -1) {
          local_3c = 0x9322;
          uStack_3a = 0x50;
          puStack_30 = &stack0xfffffffc;
          FUN_004054f8(&local_ce8,PTR_DAT_007e5b6c + (uint)local_83 * 0x5748 + 0x528,0x2711);
        }
        puVar2 = puStack_30;
        *in_FS_OFFSET = uStack_38;
        puStack_30 = (undefined1 *)0x50937b;
        FUN_0050878c(local_8,uStack_38,puVar2);
      }
    }
    else {
      puStack_30 = (undefined1 *)0x50923e;
      FUN_00549e14(local_8);
    }
  }
  else if (local_ce4[0] != '\0') {
    local_14 = 0;
    local_34 = (undefined1 *)0x0;
    uStack_2c = 0x4005;
    puStack_30 = (undefined1 *)0x5093cb;
    FUN_0050fb88(local_c,&local_3c);
    iVar10 = 1;
    do {
      fVar17 = in_ST1;
      fVar19 = in_ST2;
      fVar20 = in_ST3;
      fVar21 = in_ST4;
      fVar22 = in_ST5;
      fVar16 = in_ST6;
      if (acStack_d26[iVar10 * 0x42] != '\0') {
        puStack_30 = (undefined1 *)0x509408;
        cVar3 = FUN_0050fc28(CONCAT22(uStack_3a,local_3c),acStack_d26[iVar10 * 0x42 + 1],
                             (int)&uStack_38 + 3);
        fVar17 = in_ST1;
        fVar19 = in_ST2;
        fVar20 = in_ST3;
        fVar21 = in_ST4;
        fVar22 = in_ST5;
        fVar16 = in_ST6;
        if (cVar3 != '\0') {
          if (acStack_d26[iVar10 * 0x42 + 1] == '\x01') {
            puStack_30 = (undefined1 *)0x509442;
            cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
            fVar17 = in_ST1;
            fVar19 = in_ST2;
            fVar20 = in_ST3;
            fVar21 = in_ST4;
            fVar22 = in_ST5;
            fVar16 = in_ST6;
            if (cVar3 == '\0') goto switchD_005095a7_caseD_b0;
          }
          if (((*(ushort *)(acStack_d26 + iVar10 * 0x42 + 2) & 1) == 1) &&
             (local_ce4[iVar10 * 0x42 + -2] != '\0')) {
            puStack_30 = (undefined1 *)0x509498;
            cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
            if (cVar3 != '\0') goto LAB_0050a99c;
          }
          sVar4 = (ushort)(byte)acStack_d26[iVar10 * 0x42 + 0xc] * 0x100 +
                  (ushort)(byte)acStack_d26[iVar10 * 0x42 + 0xb];
          local_3e = sVar4;
          sVar5 = (ushort)(byte)acStack_d26[iVar10 * 0x42 + 10] * 0x100 +
                  (ushort)(byte)acStack_d26[iVar10 * 0x42 + 9];
          local_40 = sVar5;
          local_42 = (ushort)(byte)acStack_d26[iVar10 * 0x42 + 8] * 0x100 +
                     (ushort)(byte)acStack_d26[iVar10 * 0x42 + 7];
          bVar1 = acStack_d26[iVar10 * 0x42 + 1];
          uVar11 = (undefined2)((uint)iVar10 >> 0x10);
          fVar17 = in_ST1;
          fVar19 = in_ST2;
          fVar20 = in_ST3;
          fVar21 = in_ST4;
          fVar22 = in_ST5;
          fVar16 = in_ST6;
          if (bVar1 < 0xbc) {
            if (bVar1 == 0xbb) {
              puStack_30 = (undefined1 *)0x509e28;
              FUN_0040a110(local_c,&local_cfc);
              puStack_30 = (undefined1 *)0x509e38;
              iVar8 = FUN_0040588c("MTRON",local_cfc);
              if (iVar8 < 1) {
                puStack_30 = (undefined1 *)0x509e8c;
                cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                sVar4 = local_3e;
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3ff8;
                  local_34 = (undefined1 *)0xa3d70a3d;
                  uStack_38 = 0x70a3d70a;
                  local_3c = 0x14;
                  uStack_3a = 0;
                  uVar7 = CONCAT22(extraout_var_23,local_40);
                  local_40 = -0x614a;
                  local_3e = 0x50;
                  FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_07,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  fVar16 = in_ST6;
                }
              }
              else {
                local_d00 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                fVar17 = ((float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) *
                         (float10)(byte)acStack_d26[iVar10 * 0x42 + 4]) / (float10)100.0;
                local_34 = SUB104(fVar17,0);
                puStack_30 = (undefined1 *)((unkuint10)fVar17 >> 0x20);
                uStack_2c = (ushort)((unkuint10)fVar17 >> 0x40);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST5;
              }
            }
            else if (bVar1 < 0xae) {
              if (bVar1 == 0xad) {
                puStack_30 = (undefined1 *)0x5098e9;
                cVar3 = FUN_004e2f5c(local_8,local_c);
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)local_8;
                  uStack_2c = 0;
                  uStack_2a = 0;
                  local_29 = '\0';
                  uStack_38 = 0x509906;
                  iVar8 = FUN_0051dc50(local_ce4,0xad,local_c);
                  if (0 < iVar8) {
                    if (iVar8 < 3000) {
                      fVar16 = ((float10)iVar8 / (float10)3000.0) * (float10)100.0;
                      uStack_38 = 0x50992c;
                      fVar17 = in_ST0;
                      fVar19 = in_ST1;
                      fVar20 = in_ST2;
                      fVar21 = in_ST3;
                      fVar22 = in_ST4;
                      in_ST6 = in_ST5;
                      iVar8 = FUN_00402d64();
                      local_28 = 100 - iVar8;
                      in_ST0 = fVar16;
                      in_ST1 = fVar17;
                      in_ST2 = fVar19;
                      in_ST3 = fVar20;
                      in_ST4 = fVar21;
                      in_ST5 = fVar22;
                    }
                    else {
                      local_28 = 0;
                    }
                    local_29 = '\x01';
                  }
                }
                puStack_30 = (undefined1 *)0x50994f;
                cVar3 = FUN_004e2360(local_ce4,local_c);
                if (cVar3 != '\0') {
                  uStack_2c = (ushort)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  uStack_2a = 0;
                  local_29 = '\0';
                  local_34 = (undefined1 *)0x509977;
                  uVar6 = FUN_004e2418(local_8,local_ce4,local_c);
                  if ((-1 < (int)uVar6) && ((int)uVar6 < 0x65)) {
                    local_29 = '\x01';
                    local_28 = uVar6;
                  }
                }
                puStack_30 = (undefined1 *)0x50999e;
                cVar3 = FUN_004dd868(local_ce4,local_c);
                if (cVar3 != '\0') {
                  local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  local_29 = '\x01';
                  if (local_28 == 99) {
                    puStack_30 = (undefined1 *)local_8;
                    uStack_2c = 0;
                    uStack_2a = 0;
                    local_29 = '\0';
                    uStack_38 = 0x5099da;
                    local_24 = (undefined1 *)FUN_0051dc50(local_ce4,9,local_c);
                    if (extraout_EDX == 0) {
                      if (local_24 < (undefined1 *)0x2d0) {
LAB_005099f3:
                        local_28 = 100;
                      }
                    }
                    else if (extraout_EDX < 0) goto LAB_005099f3;
                  }
                }
                puStack_30 = (undefined1 *)0x509a02;
                cVar3 = FUN_004e2254(local_8);
                if (cVar3 != '\0') {
                  if (acStack_d26[iVar10 * 0x42 + 6] == '\0') {
                    uVar6 = (uint)((byte)acStack_d26[iVar10 * 0x42 + 4] >> 1);
                  }
                  else {
                    uVar6 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4] -
                            (uint)(byte)acStack_d26[iVar10 * 0x42 + 6];
                  }
                  if ((-1 < (int)uVar6) && ((int)uVar6 < 0x65)) {
                    local_29 = '\x01';
                    local_28 = uVar6;
                  }
                }
                puStack_30 = (undefined1 *)0x509a8a;
                cVar3 = FUN_004d8ac4(local_ce4,local_c,local_8);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x509aa2;
                  cVar3 = FUN_005baac0(local_ce4,0xca);
                  fVar17 = in_ST1;
                  fVar19 = in_ST2;
                  fVar20 = in_ST3;
                  fVar21 = in_ST4;
                  fVar22 = in_ST5;
                  fVar16 = in_ST6;
                  if (((cVar3 == '\0') && (acStack_d26[iVar10 * 0x42 + 6] != '\0')) &&
                     ((byte)acStack_d26[iVar10 * 0x42 + 4] < 0x65)) {
                    local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                    local_29 = '\x01';
                  }
                }
              }
              else if (bVar1 < 0xb) {
                if (bVar1 == 10) {
                  puStack_30 = (undefined1 *)0x4000;
                  local_34 = (undefined1 *)0xc0000000;
                  uStack_38 = 0;
                  local_3c = 0x3c;
                  uStack_3a = 0;
                  local_40 = -0x6783;
                  local_3e = 0x50;
                  FUN_005085ac(sVar4,CONCAT22(uVar11,sVar5),CONCAT22(uVar11,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  fVar16 = in_ST6;
                }
                else if (bVar1 == 5) {
                  puStack_30 = (undefined1 *)0x509673;
                  cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                  fVar17 = in_ST1;
                  fVar19 = in_ST2;
                  fVar20 = in_ST3;
                  fVar21 = in_ST4;
                  fVar22 = in_ST5;
                  fVar16 = in_ST6;
                  if (cVar3 != '\0') {
                    puStack_30 = (undefined1 *)local_8;
                    uStack_2c = (ushort)local_ce4;
                    uStack_2a = (undefined1)((uint)local_ce4 >> 0x10);
                    local_29 = (char)((uint)local_ce4 >> 0x18);
                    uStack_38 = 0x5096a4;
                    FUN_0051dafc(&local_42,acStack_d26[iVar10 * 0x42 + 1],local_c);
                    uStack_38 = 0x5096b2;
                    FUN_0040a110(local_c,&local_cec);
                    uStack_38 = 0x5096c2;
                    iVar8 = FUN_0040588c("SAMSUNG_SSD",local_cec);
                    if (iVar8 < 1) {
                      uStack_38 = 0x5096d1;
                      uVar6 = FUN_004debac(local_8,local_c);
                      if ((char)uVar6 == '\0') {
                        uStack_38 = 0x3fff;
                        local_3c = 0;
                        uStack_3a = 0x8000;
                        local_40 = 0;
                        local_3e = 0;
                        uStack_44 = 0x46;
                        local_42 = 0;
                        uStack_48 = 0x509763;
                        FUN_005085ac(uVar6 & 0xffff0000,(uint)extraout_var_15 << 0x10,
                                     (uint)extraout_var << 0x10);
                        in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0
                        ;
                        local_34 = SUB104(in_ST0,0);
                        puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                        uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                        local_14 = local_14 + (uint)local_42;
                        in_ST0 = in_ST1;
                        fVar17 = in_ST2;
                        fVar19 = in_ST3;
                        fVar20 = in_ST4;
                        fVar21 = in_ST5;
                        fVar22 = in_ST6;
                        fVar16 = in_ST6;
                        goto switchD_005095a7_caseD_b0;
                      }
                    }
                    uStack_38 = 0x5096e3;
                    uVar7 = FUN_004dd71c(local_ce4,local_c);
                    uVar9 = (ushort)((uint)uVar7 >> 0x10);
                    if ((char)uVar7 == '\0') {
                      uStack_38 = 0x3ff8;
                      local_3c = 0xa3d;
                      uStack_3a = 0xa3d7;
                      local_40 = -0x28f6;
                      local_3e = 0x70a3;
                      uStack_44 = 0x46;
                      local_42 = 0;
                      uStack_48 = 0x509736;
                      FUN_005085ac(CONCAT22(uVar9,0x70a3),CONCAT22(extraout_var_16,0xd70a),
                                   (uint)extraout_var_00 << 0x10);
                      in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                      local_34 = SUB104(in_ST0,0);
                      puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                      uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                      in_ST0 = in_ST1;
                      fVar17 = in_ST2;
                      fVar19 = in_ST3;
                      fVar20 = in_ST4;
                      fVar21 = in_ST5;
                      fVar22 = in_ST6;
                      fVar16 = in_ST6;
                    }
                    else {
                      uStack_38 = 0x3fff;
                      local_3c = 0;
                      uStack_3a = 0x8000;
                      local_40 = 0;
                      local_3e = 0;
                      uStack_44 = 0x46;
                      local_42 = 0;
                      uStack_48 = 0x509706;
                      FUN_005085ac((uint)uVar9 << 0x10,(uint)extraout_var_16 << 0x10,
                                   (uint)extraout_var_00 << 0x10);
                      in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                      local_34 = SUB104(in_ST0,0);
                      puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                      uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                      in_ST0 = in_ST1;
                      fVar17 = in_ST2;
                      fVar19 = in_ST3;
                      fVar20 = in_ST4;
                      fVar21 = in_ST5;
                      fVar22 = in_ST6;
                      fVar16 = in_ST6;
                    }
                  }
                }
                else if (bVar1 == 7) {
                  puStack_30 = (undefined1 *)0x509786;
                  FUN_0040a110(local_c,&local_cf0);
                  puStack_30 = (undefined1 *)0x509796;
                  iVar8 = FUN_0040588c("FUJITSU",local_cf0);
                  fVar18 = in_ST0;
                  if ((iVar8 == 0) && ((acStack_d26[iVar10 * 0x42 + 2] & 0x10U) != 0)) {
                    puStack_30 = (undefined1 *)0x5097b9;
                    cVar3 = FUN_005b31f8(local_8,local_c);
                    sVar4 = local_3e;
                    fVar18 = in_ST0;
                    if (cVar3 == '\0') {
                      puStack_30 = (undefined1 *)0x3ffe;
                      local_34 = (undefined1 *)0x80000000;
                      uStack_38 = 0;
                      local_3c = 0x14;
                      uStack_3a = 0;
                      uVar7 = CONCAT22(extraout_var_17,local_40);
                      local_40 = -0x6824;
                      local_3e = 0x50;
                      fVar18 = in_ST1;
                      in_ST1 = in_ST2;
                      in_ST2 = in_ST3;
                      in_ST3 = in_ST4;
                      in_ST4 = in_ST5;
                      in_ST5 = in_ST6;
                      FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_01,local_42));
                      in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                      local_34 = SUB104(in_ST0,0);
                      uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                      in_ST6 = in_ST5;
                    }
                  }
                  puStack_30 = (undefined1 *)0x5097f3;
                  FUN_0040a110(local_c,&local_cf4);
                  puStack_30 = (undefined1 *)0x509803;
                  iVar8 = FUN_0040588c("TOSHIBA",local_cf4);
                  in_ST0 = fVar18;
                  fVar17 = in_ST1;
                  fVar19 = in_ST2;
                  fVar20 = in_ST3;
                  fVar21 = in_ST4;
                  fVar22 = in_ST5;
                  fVar16 = in_ST6;
                  if (0 < iVar8) {
                    puStack_30 = (undefined1 *)0x509819;
                    FUN_0040a110(local_c,&local_cf8);
                    puStack_30 = (undefined1 *)0x509829;
                    iVar8 = FUN_0040588c(&DAT_0050aa30,local_cf8);
                    sVar4 = local_3e;
                    in_ST0 = fVar18;
                    fVar17 = in_ST1;
                    fVar19 = in_ST2;
                    fVar20 = in_ST3;
                    fVar21 = in_ST4;
                    fVar22 = in_ST5;
                    fVar16 = in_ST6;
                    if (0 < iVar8) {
                      puStack_30 = (undefined1 *)0x3fff;
                      local_34 = (undefined1 *)0x80000000;
                      uStack_38 = 0;
                      local_3c = 0x1e;
                      uStack_3a = 0;
                      uVar7 = CONCAT22(extraout_var_18,local_40);
                      local_40 = -0x67b0;
                      local_3e = 0x50;
                      FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_02,local_42));
                      fVar18 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * fVar18;
                      local_34 = SUB104(fVar18,0);
                      puStack_30 = (undefined1 *)((unkuint10)fVar18 >> 0x20);
                      uStack_2c = (ushort)((unkuint10)fVar18 >> 0x40);
                      in_ST0 = in_ST1;
                      fVar17 = in_ST2;
                      fVar19 = in_ST3;
                      fVar20 = in_ST4;
                      fVar21 = in_ST5;
                      fVar22 = in_ST6;
                      fVar16 = in_ST6;
                    }
                  }
                }
              }
              else if (bVar1 == 0xa8) {
                puStack_30 = (undefined1 *)0x5098a9;
                cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                sVar4 = local_3e;
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3fff;
                  local_34 = (undefined1 *)0x80000000;
                  uStack_38 = 0;
                  local_3c = 0x14;
                  uStack_3a = 0;
                  uVar7 = CONCAT22(extraout_var_19,local_40);
                  local_40 = -0x6730;
                  local_3e = 0x50;
                  FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_03,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  fVar16 = in_ST6;
                }
              }
              else if (bVar1 == 0xa9) {
                puStack_30 = (undefined1 *)0x50a75d;
                cVar3 = FUN_004e1cdc(local_8,local_ce4,local_c);
                if ((cVar3 != '\0') && (local_29 == '\0')) {
                  puStack_30 = (undefined1 *)0x50a778;
                  iVar8 = FUN_004e4d24(local_8,local_ce4,local_c);
                  if (iVar8 == 1) {
                    local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 7];
                    local_29 = '\x01';
                  }
                }
                puStack_30 = (undefined1 *)0x50a79f;
                cVar3 = FUN_004e29f0(local_ce4);
                if (cVar3 != '\0') {
                  local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 7];
                  local_29 = '\x01';
                }
                puStack_30 = (undefined1 *)0x50a7cd;
                cVar3 = FUN_004e1b58(local_8,local_ce4,local_c);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if ((cVar3 != '\0') && ((byte)acStack_d26[iVar10 * 0x42 + 4] < 0x65)) {
                  local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  local_29 = '\x01';
                }
              }
            }
            else {
              switch(bVar1) {
              case 0xaf:
                puStack_30 = (undefined1 *)0x509b16;
                cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                sVar4 = local_3e;
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3fff;
                  local_34 = (undefined1 *)0x80000000;
                  uStack_38 = 0;
                  local_3c = 0x1e;
                  uStack_3a = 0;
                  uVar7 = CONCAT22(extraout_var_20,local_40);
                  local_40 = -0x64c3;
                  local_3e = 0x50;
                  FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_04,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  fVar16 = in_ST6;
                }
                break;
              case 0xb1:
                puStack_30 = (undefined1 *)0x509b59;
                cVar3 = FUN_004dc78c(local_ce4,local_c);
                if (cVar3 == '\0') {
                  puStack_30 = (undefined1 *)0x509b6b;
                  cVar3 = FUN_004dc9cc(local_ce4,local_c);
                  if (cVar3 != '\0') goto LAB_00509ba9;
                  puStack_30 = (undefined1 *)0x509b7d;
                  cVar3 = FUN_004dcb2c(local_ce4,local_c);
                  if (cVar3 != '\0') goto LAB_00509ba9;
                  puStack_30 = (undefined1 *)0x509b8f;
                  cVar3 = FUN_004dcd4c(local_ce4,local_c);
                  if (cVar3 != '\0') goto LAB_00509ba9;
                  puStack_30 = (undefined1 *)0x509ba1;
                  cVar3 = FUN_004dd240(local_ce4,local_c);
                  if (cVar3 != '\0') goto LAB_00509ba9;
                }
                else {
LAB_00509ba9:
                  local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  if ((0x59 < local_28) && (local_28 < 100)) {
                    puStack_30 = (undefined1 *)0x509bd7;
                    iVar8 = FUN_0040588c("_840_",local_c);
                    if (0 < iVar8) {
                      puStack_30 = (undefined1 *)local_8;
                      uStack_2c = 0;
                      uStack_2a = 0;
                      local_29 = 0;
                      uStack_38 = 0x509bf4;
                      local_24 = (undefined1 *)FUN_0051dc50(local_ce4,9,local_c);
                      if (extraout_EDX_00 == 0) {
                        if (local_24 < (undefined1 *)0x2d0) {
LAB_00509c0d:
                          local_28 = 100;
                        }
                      }
                      else if (extraout_EDX_00 < 0) goto LAB_00509c0d;
                    }
                  }
                  if ((local_28 == 99) && (local_42 < 0x14)) {
                    local_28 = 100;
                  }
                  local_29 = '\x01';
                }
                puStack_30 = (undefined1 *)0x509c3a;
                cVar3 = FUN_004de058(local_ce4,local_c);
                if (cVar3 != '\0') {
                  local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  local_29 = '\x01';
                }
                puStack_30 = (undefined1 *)0x509c68;
                cVar3 = FUN_004e41f8(local_8,local_ce4,local_c);
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)local_8;
                  uStack_2c = 0;
                  uStack_2a = 0;
                  local_29 = '\0';
                  uStack_38 = 0x509c85;
                  uVar6 = FUN_0051dc50(local_ce4,0xb1,local_c);
                  if ((-1 < (int)uVar6) && ((int)uVar6 < 0x65)) {
                    local_29 = '\x01';
                    local_28 = uVar6;
                  }
                }
                puStack_30 = (undefined1 *)0x509caf;
                cVar3 = FUN_004e0090(local_8,local_ce4,local_c);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)local_8;
                  uStack_2c = 0;
                  uStack_2a = 0;
                  local_29 = '\0';
                  uStack_38 = 0x509cd0;
                  FUN_0051dc50(local_ce4,0xe7,local_c);
                  fVar17 = in_ST1;
                  fVar19 = in_ST2;
                  fVar20 = in_ST3;
                  fVar21 = in_ST4;
                  fVar22 = in_ST5;
                  fVar16 = in_ST6;
                  if (((extraout_EDX_01 != 0) && (extraout_EDX_01 < 0)) &&
                     ((byte)acStack_d26[iVar10 * 0x42 + 4] < 0x65)) {
                    local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                    local_29 = '\x01';
                  }
                }
                break;
              case 0xb4:
                puStack_30 = (undefined1 *)0x509d2d;
                cVar3 = FUN_004e49dc(local_8,local_ce4,local_c);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if ((cVar3 != '\0') && ((byte)acStack_d26[iVar10 * 0x42 + 4] < 0x65)) {
                  local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  local_29 = '\x01';
                }
                break;
              case 0xb7:
                puStack_30 = (undefined1 *)0x509d89;
                cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                sVar4 = local_3e;
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3ffe;
                  local_34 = (undefined1 *)0x80000000;
                  uStack_38 = 0;
                  local_3c = 0x10;
                  uStack_3a = 0;
                  uVar7 = CONCAT22(extraout_var_21,local_40);
                  local_40 = -0x6250;
                  local_3e = 0x50;
                  FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_05,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  local_14 = local_14 + (uint)(local_42 >> 1);
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  fVar16 = in_ST6;
                }
                break;
              case 0xb8:
                puStack_30 = (undefined1 *)0x509de5;
                cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                sVar4 = local_3e;
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3fff;
                  local_34 = (undefined1 *)0x80000000;
                  uStack_38 = 0;
                  local_3c = 0x28;
                  uStack_3a = 0;
                  uVar7 = CONCAT22(extraout_var_22,local_40);
                  local_40 = -0x61f4;
                  local_3e = 0x50;
                  FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_06,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  fVar16 = in_ST6;
                }
              }
            }
          }
          else if (bVar1 < 0xd2) {
            if (bVar1 == 0xd1) {
              puStack_30 = (undefined1 *)0x50a271;
              cVar3 = FUN_005b2f34(local_c,local_8,local_ce4);
              fVar17 = in_ST1;
              fVar19 = in_ST2;
              fVar20 = in_ST3;
              fVar21 = in_ST4;
              fVar22 = in_ST5;
              fVar16 = in_ST6;
              if (cVar3 != '\0') {
                puStack_30 = (undefined1 *)0x50a28a;
                cVar3 = FUN_005b3348(local_8,local_ce4,local_c);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  local_d00 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  if ((float10)(byte)acStack_d26[iVar10 * 0x42 + 4] <
                      (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34))) {
                    local_d00 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                    fVar17 = (float10)local_d00;
                    local_34 = SUB104(fVar17,0);
                    puStack_30 = (undefined1 *)((unkuint10)fVar17 >> 0x20);
                    uStack_2c = (ushort)((unkuint10)fVar17 >> 0x40);
                  }
                  break;
                }
              }
            }
            else {
              switch(bVar1) {
              case 0xc4:
                puStack_30 = (undefined1 *)0x509ee2;
                cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                sVar4 = local_3e;
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3ffe;
                  local_34 = (undefined1 *)0x99999999;
                  uStack_38 = 0x9999999a;
                  local_3c = 0x1e;
                  uStack_3a = 0;
                  uVar7 = CONCAT22(extraout_var_24,local_40);
                  local_40 = -0x60f4;
                  local_3e = 0x50;
                  FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_08,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  fVar16 = in_ST6;
                }
                break;
              case 0xc5:
                puStack_30 = (undefined1 *)0x509f38;
                cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                sVar4 = local_3e;
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3ffe;
                  local_34 = (undefined1 *)0x99999999;
                  uStack_38 = 0x9999999a;
                  local_3c = 0x30;
                  uStack_3a = 0;
                  uVar7 = CONCAT22(extraout_var_25,local_40);
                  local_40 = -0x609e;
                  local_3e = 0x50;
                  FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_09,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  puStack_30 = (undefined1 *)0x509f78;
                  fVar16 = in_ST6;
                  iVar8 = FUN_0040588c(&DAT_0050aa68,local_c);
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  if (0 < iVar8) {
                    puStack_30 = (undefined1 *)0x509f92;
                    iVar8 = FUN_005139bc(local_ce4,5,0);
                    in_ST0 = in_ST1;
                    fVar17 = in_ST2;
                    fVar19 = in_ST3;
                    fVar20 = in_ST4;
                    fVar21 = in_ST5;
                    fVar22 = in_ST6;
                    if ((extraout_EDX_02 == 0) && (iVar8 == 0)) {
                      puStack_30 = (undefined1 *)0x509fb6;
                      iVar8 = FUN_005139bc(local_ce4,0xc6,0);
                      in_ST0 = in_ST1;
                      fVar17 = in_ST2;
                      fVar19 = in_ST3;
                      fVar20 = in_ST4;
                      fVar21 = in_ST5;
                      fVar22 = in_ST6;
                      if (extraout_EDX_03 == 0) {
                        if (iVar8 == 0) {
LAB_00509fcc:
                          if (99 < local_42) {
                            puStack_30 = (undefined1 *)0x509fe9;
                            uVar6 = FUN_005139bc(local_ce4,0xc4,0);
                            in_ST0 = in_ST1;
                            fVar17 = in_ST2;
                            fVar19 = in_ST3;
                            fVar20 = in_ST4;
                            fVar21 = in_ST5;
                            fVar22 = in_ST6;
                            if (extraout_EDX_04 == 0) {
                              if (99 < uVar6) {
LAB_00509fff:
                                uVar6 = (uint)local_42;
                                puStack_30 = (undefined1 *)0x50a018;
                                iVar8 = FUN_005139bc(local_ce4,0xc4,0);
                                local_14 = local_14 + uVar6 + iVar8;
                                in_ST0 = in_ST1;
                                fVar17 = in_ST2;
                                fVar19 = in_ST3;
                                fVar20 = in_ST4;
                                fVar21 = in_ST5;
                                fVar22 = in_ST6;
                              }
                            }
                            else if (-1 < extraout_EDX_04) goto LAB_00509fff;
                          }
                        }
                      }
                      else if (extraout_EDX_03 < 1) goto LAB_00509fcc;
                    }
                  }
                }
                break;
              case 0xc6:
                puStack_30 = (undefined1 *)0x50a03e;
                cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x50a057;
                  cVar3 = FUN_005b2f34(local_c,local_8,local_ce4);
                  uVar11 = extraout_var_10;
                  uVar13 = extraout_var_26;
                  if (cVar3 != '\0') {
                    puStack_30 = (undefined1 *)0x50a066;
                    cVar3 = FUN_00529644(local_8,local_c);
                    fVar17 = in_ST1;
                    fVar19 = in_ST2;
                    fVar20 = in_ST3;
                    fVar21 = in_ST4;
                    fVar22 = in_ST5;
                    fVar16 = in_ST6;
                    uVar11 = extraout_var_11;
                    uVar13 = extraout_var_27;
                    if (cVar3 == '\0') break;
                  }
                  sVar4 = local_3e;
                  puStack_30 = (undefined1 *)0x3fff;
                  local_34 = (undefined1 *)0x80000000;
                  uStack_38 = 0;
                  local_3c = 0x46;
                  uStack_3a = 0;
                  uVar7 = CONCAT22(uVar13,local_40);
                  local_40 = -0x5f73;
                  local_3e = 0x50;
                  FUN_005085ac(sVar4,uVar7,CONCAT22(uVar11,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  local_14 = local_14 + (uint)local_42;
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  fVar16 = in_ST6;
                }
                break;
              case 0xca:
                puStack_30 = (undefined1 *)0x50a0b3;
                cVar3 = FUN_004d8ac4(local_ce4,local_c,local_8);
                if ((cVar3 == '\0') || (100 < local_42)) {
                  puStack_30 = (undefined1 *)0x50a0f3;
                  cVar3 = FUN_0051c7b0(local_8,acStack_d26[iVar10 * 0x42 + 1],local_c);
                  sVar4 = local_3e;
                  fVar17 = in_ST0;
                  if (cVar3 != '\0') {
                    puStack_30 = (undefined1 *)0x3ffe;
                    local_34 = (undefined1 *)0x80000000;
                    uStack_38 = 0;
                    local_3c = 10;
                    uStack_3a = 0;
                    uVar7 = CONCAT22(extraout_var_28,local_40);
                    local_40 = -0x5eea;
                    local_3e = 0x50;
                    fVar17 = in_ST1;
                    in_ST1 = in_ST2;
                    in_ST2 = in_ST3;
                    in_ST3 = in_ST4;
                    in_ST4 = in_ST5;
                    in_ST5 = in_ST6;
                    FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_12,local_42));
                    in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                    local_34 = SUB104(in_ST0,0);
                    uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                    in_ST6 = in_ST5;
                  }
                }
                else {
                  local_28 = 100 - local_42;
                  fVar17 = in_ST0;
                }
                puStack_30 = (undefined1 *)0x50a130;
                cVar3 = FUN_004e0884(local_8,local_ce4,local_c);
                if (cVar3 != '\0') {
                  local_28 = (uint)local_42;
                }
                if (100 < local_42) {
                  puStack_30 = (undefined1 *)0x50a150;
                  FUN_0040a110(local_c,&local_d04);
                  puStack_30 = (undefined1 *)0x50a160;
                  iVar8 = FUN_0040588c("CRUCIAL",local_d04);
                  if (0 < iVar8) {
                    puStack_30 = (undefined1 *)0x50a172;
                    FUN_0040a110(local_c,&local_d08);
                    puStack_30 = (undefined1 *)0x50a182;
                    iVar8 = FUN_0040588c("CT128",local_d08);
                    if (0 < iVar8) {
                      local_28 = 0;
                    }
                  }
                }
                puStack_30 = (undefined1 *)0x50a19c;
                cVar3 = FUN_004e2cec(local_8,local_ce4,local_c);
                in_ST0 = fVar17;
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if ((cVar3 != '\0') && ((byte)acStack_d26[iVar10 * 0x42 + 4] < 0x65)) {
                  local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  local_29 = '\x01';
                }
                break;
              case 0xcb:
                puStack_30 = (undefined1 *)0x50a200;
                FUN_0040a110(local_c,&local_d0c);
                puStack_30 = (undefined1 *)0x50a210;
                iVar8 = FUN_0040588c("MAXTOR",local_d0c);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if ((0 < iVar8) && ((acStack_d26[iVar10 * 0x42 + 2] & 1U) != 0)) {
                  puStack_30 = (undefined1 *)0x3ff6;
                  local_34 = (undefined1 *)0x83126e97;
                  uStack_38 = 0x8d4fdf3b;
                  local_3c = 0x50;
                  uStack_3a = 0;
                  uVar12 = CONCAT22(uVar11,local_40);
                  uVar7 = CONCAT22((short)((uint)(iVar10 * 0x21) >> 0x10),local_3e);
                  local_40 = -0x5dae;
                  local_3e = 0x50;
                  FUN_005085ac(uVar7,uVar12,CONCAT22(extraout_var_13,local_42));
                  in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
                  local_34 = SUB104(in_ST0,0);
                  puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
                  uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar17 = in_ST2;
                  fVar19 = in_ST3;
                  fVar20 = in_ST4;
                  fVar21 = in_ST5;
                  fVar22 = in_ST6;
                  fVar16 = in_ST6;
                }
              }
            }
          }
          else if (bVar1 < 0xe9) {
            if (bVar1 == 0xe8) {
              puStack_30 = (undefined1 *)0x50a337;
              cVar3 = FUN_004e2bf4(local_8,local_ce4,local_c);
              if (cVar3 != '\0') {
                uVar6 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                puStack_30 = (undefined1 *)0x50a362;
                FUN_0040a110(local_c,&local_d10);
                puStack_30 = (undefined1 *)0x50a372;
                iVar8 = FUN_0040588c("_PSSD",local_d10);
                if (iVar8 < 1) {
                  puStack_30 = (undefined1 *)0x50a384;
                  FUN_0040a110(local_c,&local_d14);
                  puStack_30 = (undefined1 *)0x50a394;
                  iVar8 = FUN_0040588c(" PSSD",local_d14);
                  if (0 < iVar8) goto LAB_0050a3a4;
                  puStack_30 = (undefined1 *)0x50a3a0;
                  cVar3 = FUN_0052950c(local_8);
                  if (cVar3 != '\0') goto LAB_0050a3a4;
                }
                else {
LAB_0050a3a4:
                  if ((uVar6 == 0) && (acStack_d26[iVar10 * 0x42 + 6] == '\x05')) {
                    uVar6 = local_28;
                  }
                }
                local_28 = uVar6;
                local_29 = '\x01';
              }
              puStack_30 = (undefined1 *)0x50a3df;
              cVar3 = FUN_004d8ac4(local_ce4,local_c,local_8);
              if (cVar3 == '\0') {
                puStack_30 = (undefined1 *)0x50a3ee;
                cVar3 = FUN_004e2b44(local_8,local_c);
                if (cVar3 == '\0') {
                  puStack_30 = (undefined1 *)0x50a403;
                  cVar3 = FUN_004e33d8(local_ce4,local_c,local_8);
                  if (cVar3 == '\0') {
                    puStack_30 = (undefined1 *)0x50a418;
                    cVar3 = FUN_004e09b0(local_8,local_ce4,local_c);
                    fVar17 = in_ST1;
                    fVar19 = in_ST2;
                    fVar20 = in_ST3;
                    fVar21 = in_ST4;
                    fVar22 = in_ST5;
                    fVar16 = in_ST6;
                    if (cVar3 == '\0') goto switchD_005095a7_caseD_b0;
                  }
                }
              }
              fVar17 = in_ST1;
              fVar19 = in_ST2;
              fVar20 = in_ST3;
              fVar21 = in_ST4;
              fVar22 = in_ST5;
              fVar16 = in_ST6;
              if (local_29 == '\0') {
                local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                local_29 = '\x01';
              }
            }
            else if (bVar1 == 0xe6) {
              puStack_30 = (undefined1 *)0x50a2f6;
              cVar3 = FUN_004e190c(local_8,local_ce4,local_c);
              fVar17 = in_ST1;
              fVar19 = in_ST2;
              fVar20 = in_ST3;
              fVar21 = in_ST4;
              fVar22 = in_ST5;
              fVar16 = in_ST6;
              if ((cVar3 != '\0') && (local_29 == '\0')) {
                local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                local_29 = '\x01';
              }
            }
            else if (bVar1 == 0xe7) {
              puStack_30 = (undefined1 *)0x50a585;
              cVar3 = FUN_005b31f8(local_8,local_c);
              fVar17 = in_ST1;
              fVar19 = in_ST2;
              fVar20 = in_ST3;
              fVar21 = in_ST4;
              fVar22 = in_ST5;
              fVar16 = in_ST6;
              if (cVar3 != '\0') {
                puStack_30 = (undefined1 *)0x50a59d;
                cVar3 = FUN_0051c7b0(local_8,0xe7,local_c);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x50a5b3;
                  cVar3 = FUN_004e1810(local_ce4,local_c);
                  if (cVar3 == '\0') {
                    puStack_30 = (undefined1 *)0x50a5c3;
                    cVar3 = FUN_004de7e4(local_8);
                    if (cVar3 == '\0') {
                      puStack_30 = (undefined1 *)0x50a5d6;
                      cVar3 = FUN_004e25f4(local_ce4);
                      if (cVar3 == '\0') {
                        puStack_30 = (undefined1 *)0x50a5ec;
                        cVar3 = FUN_004e26b8(local_8,local_ce4);
                        if (cVar3 == '\0') {
                          puStack_30 = (undefined1 *)0x50a605;
                          cVar3 = FUN_004deca8(local_8,local_ce4,local_c);
                          if (cVar3 == '\0') {
                            puStack_30 = (undefined1 *)0x50a617;
                            cVar3 = FUN_004dfd30(local_ce4,local_c);
                            if (cVar3 == '\0') {
                              puStack_30 = (undefined1 *)0x50a62c;
                              cVar3 = FUN_004dfe40(local_8,local_ce4,local_c);
                              if (cVar3 == '\0') {
                                puStack_30 = (undefined1 *)0x50a641;
                                cVar3 = FUN_004df368(local_8,local_ce4,local_c);
                                if (cVar3 == '\0') {
                                  puStack_30 = (undefined1 *)0x50a656;
                                  cVar3 = FUN_004e0090(local_8,local_ce4,local_c);
                                  if (cVar3 == '\0') {
                                    puStack_30 = (undefined1 *)0x50a66b;
                                    cVar3 = FUN_004e4a74(local_8,local_ce4,local_c);
                                    if (cVar3 == '\0') {
                                      puStack_30 = (undefined1 *)0x50a680;
                                      cVar3 = FUN_004db914(local_8,local_ce4,local_c);
                                      fVar17 = in_ST1;
                                      fVar19 = in_ST2;
                                      fVar20 = in_ST3;
                                      fVar21 = in_ST4;
                                      fVar22 = in_ST5;
                                      fVar16 = in_ST6;
                                      if (cVar3 == '\0') goto switchD_005095a7_caseD_b0;
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                  local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  puStack_30 = (undefined1 *)(uint)(byte)acStack_d26[iVar10 * 0x42 + 1];
                  local_34 = (undefined1 *)(uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                  uStack_2c = (ushort)(byte)acStack_d26[iVar10 * 0x42 + 7];
                  uStack_2a = 0;
                  local_29 = '\0';
                  local_3c = 0xa6e7;
                  uStack_3a = 0x50;
                  cVar3 = FUN_00508f34(local_8,local_ce4,local_c);
                  if (cVar3 != '\0') {
                    local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 7];
                  }
                  local_3c = 0xa711;
                  uStack_3a = 0x50;
                  cVar3 = FUN_004df368(local_8,local_ce4,local_c);
                  if (cVar3 == '\0') {
                    local_3c = 0xa726;
                    uStack_3a = 0x50;
                    cVar3 = FUN_004deca8(local_8,local_ce4,local_c);
                    if (cVar3 == '\0') {
                      local_3c = 0xa73b;
                      uStack_3a = 0x50;
                      cVar3 = FUN_004db914(local_8,local_ce4,local_c);
                      fVar17 = in_ST1;
                      fVar19 = in_ST2;
                      fVar20 = in_ST3;
                      fVar21 = in_ST4;
                      fVar22 = in_ST5;
                      fVar16 = in_ST6;
                      if (cVar3 == '\0') goto switchD_005095a7_caseD_b0;
                    }
                  }
                  local_29 = '\x01';
                  fVar17 = in_ST1;
                  fVar19 = in_ST2;
                  fVar20 = in_ST3;
                  fVar21 = in_ST4;
                  fVar22 = in_ST5;
                  fVar16 = in_ST6;
                }
              }
            }
          }
          else if (bVar1 == 0xe9) {
            puStack_30 = (undefined1 *)0x50a453;
            cVar3 = FUN_005b31f8(local_8,local_c);
            fVar17 = in_ST1;
            fVar19 = in_ST2;
            fVar20 = in_ST3;
            fVar21 = in_ST4;
            fVar22 = in_ST5;
            fVar16 = in_ST6;
            if (cVar3 != '\0') {
              puStack_30 = (undefined1 *)0x50a463;
              cVar3 = FUN_004e3764(local_8);
              fVar17 = in_ST1;
              fVar19 = in_ST2;
              fVar20 = in_ST3;
              fVar21 = in_ST4;
              fVar22 = in_ST5;
              fVar16 = in_ST6;
              if (cVar3 != '\0') {
                puStack_30 = (undefined1 *)0x50a479;
                cVar3 = FUN_004e1810(local_ce4,local_c);
                fVar17 = in_ST1;
                fVar19 = in_ST2;
                fVar20 = in_ST3;
                fVar21 = in_ST4;
                fVar22 = in_ST5;
                fVar16 = in_ST6;
                if (cVar3 == '\0') {
                  puStack_30 = (undefined1 *)0x50a48f;
                  cVar3 = FUN_004da2e8(local_ce4,local_c);
                  fVar17 = in_ST1;
                  fVar19 = in_ST2;
                  fVar20 = in_ST3;
                  fVar21 = in_ST4;
                  fVar22 = in_ST5;
                  fVar16 = in_ST6;
                  if (cVar3 == '\0') {
                    puStack_30 = (undefined1 *)0x50a4a5;
                    cVar3 = FUN_004dfd30(local_ce4,local_c);
                    fVar17 = in_ST1;
                    fVar19 = in_ST2;
                    fVar20 = in_ST3;
                    fVar21 = in_ST4;
                    fVar22 = in_ST5;
                    fVar16 = in_ST6;
                    if (cVar3 == '\0') {
                      puStack_30 = (undefined1 *)0x50a4be;
                      cVar3 = FUN_004dfe40(local_8,local_ce4,local_c);
                      fVar17 = in_ST1;
                      fVar19 = in_ST2;
                      fVar20 = in_ST3;
                      fVar21 = in_ST4;
                      fVar22 = in_ST5;
                      fVar16 = in_ST6;
                      if (cVar3 == '\0') {
                        puStack_30 = (undefined1 *)0x50a4d7;
                        cVar3 = FUN_004e09b0(local_8,local_ce4,local_c);
                        fVar17 = in_ST1;
                        fVar19 = in_ST2;
                        fVar20 = in_ST3;
                        fVar21 = in_ST4;
                        fVar22 = in_ST5;
                        fVar16 = in_ST6;
                        if (cVar3 == '\0') {
                          puStack_30 = (undefined1 *)0x50a4e7;
                          cVar3 = FUN_004e2254(local_8);
                          fVar17 = in_ST1;
                          fVar19 = in_ST2;
                          fVar20 = in_ST3;
                          fVar21 = in_ST4;
                          fVar22 = in_ST5;
                          fVar16 = in_ST6;
                          if ((cVar3 == '\0') && (local_29 == '\0')) {
                            local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                            puStack_30 = (undefined1 *)(uint)(byte)acStack_d26[iVar10 * 0x42 + 1];
                            local_34 = (undefined1 *)(uint)(byte)acStack_d26[iVar10 * 0x42 + 4];
                            uStack_2c = (ushort)(byte)acStack_d26[iVar10 * 0x42 + 7];
                            uStack_2a = 0;
                            local_29 = 0;
                            local_3c = 0xa558;
                            uStack_3a = 0x50;
                            cVar3 = FUN_00508f34(local_8,local_ce4,local_c);
                            if (cVar3 != '\0') {
                              local_28 = (uint)(byte)acStack_d26[iVar10 * 0x42 + 7];
                            }
                            local_29 = '\x01';
                            fVar17 = in_ST1;
                            fVar19 = in_ST2;
                            fVar20 = in_ST3;
                            fVar21 = in_ST4;
                            fVar22 = in_ST5;
                            fVar16 = in_ST6;
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
          else if (((bVar1 == 0xff) && (PTR_DAT_007e60b8[local_8 * 0x11] != '\0')) &&
                  (PTR_DAT_007e60b8[local_8 * 0x11 + 4] == '\x1a')) {
            puStack_30 = (undefined1 *)0x50a84b;
            iVar8 = FUN_00402c58(&DAT_0050aac0,PTR_DAT_007e58ec + local_8 * 0x65);
            sVar4 = local_3e;
            fVar17 = in_ST1;
            fVar19 = in_ST2;
            fVar20 = in_ST3;
            fVar21 = in_ST4;
            fVar22 = in_ST5;
            fVar16 = in_ST6;
            if (0 < iVar8) {
              puStack_30 = (undefined1 *)0x3fff;
              local_34 = (undefined1 *)0x80000000;
              uStack_38 = 0;
              local_3c = 0x50;
              uStack_3a = 0;
              uVar7 = CONCAT22(extraout_var_29,local_40);
              local_40 = -0x5792;
              local_3e = 0x50;
              FUN_005085ac(sVar4,uVar7,CONCAT22(extraout_var_14,local_42));
              in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
              local_34 = SUB104(in_ST0,0);
              puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
              uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
              in_ST0 = in_ST1;
              fVar17 = in_ST2;
              fVar19 = in_ST3;
              fVar20 = in_ST4;
              fVar21 = in_ST5;
              fVar22 = in_ST6;
              fVar16 = in_ST6;
            }
          }
        }
      }
switchD_005095a7_caseD_b0:
      iVar10 = iVar10 + 1;
      in_ST1 = fVar17;
      in_ST2 = fVar19;
      in_ST3 = fVar20;
      in_ST4 = fVar21;
      in_ST5 = fVar22;
      in_ST6 = fVar16;
    } while (iVar10 != 0x1f);
    if (local_14 - 0x47U < 0x1d) {
      puStack_30 = (undefined1 *)0x3ffe;
      local_34 = (undefined1 *)0xfd70a3d7;
      uStack_38 = 0xa3d70a4;
      local_d00 = local_14 - 0x46;
      fVar17 = (((float10)(int)local_d00 / (float10)30.0) * (float10)100.0) / (float10)10.0;
      uStack_44 = SUB102(fVar17,0);
      local_42 = (ushort)((unkuint10)fVar17 >> 0x10);
      local_40 = (short)((unkuint10)fVar17 >> 0x20);
      local_3e = (short)((unkuint10)fVar17 >> 0x30);
      local_3c = (undefined2)((unkuint10)fVar17 >> 0x40);
      uStack_48 = 0x50a8d7;
      FUN_00434130();
      in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
      local_34 = SUB104(in_ST0,0);
      puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
      uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
    }
    else if (local_14 - 100U < 0x44d) {
      puStack_30 = (undefined1 *)0x3ffe;
      local_34 = (undefined1 *)0xfd70a3d7;
      uStack_38 = 0xa3d70a4;
      fVar17 = (float10)local_14 / (float10)10.0;
      uStack_44 = SUB102(fVar17,0);
      local_42 = (ushort)((unkuint10)fVar17 >> 0x10);
      local_40 = (short)((unkuint10)fVar17 >> 0x20);
      local_3e = (short)((unkuint10)fVar17 >> 0x30);
      local_3c = (undefined2)((unkuint10)fVar17 >> 0x40);
      uStack_48 = 0x50a906;
      FUN_00434130(local_14 + -0x4b1);
      in_ST0 = (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) * in_ST0;
      local_34 = SUB104(in_ST0,0);
      puStack_30 = (undefined1 *)((unkuint10)in_ST0 >> 0x20);
      uStack_2c = (ushort)((unkuint10)in_ST0 >> 0x40);
    }
    if ((0x4b0 < local_14) &&
       ((float10)9.0 < (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)))) {
      local_34 = (undefined1 *)0x0;
      puStack_30 = (undefined1 *)0x90000000;
      uStack_2c = 0x4002;
    }
    if ((float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34)) < (float10)0.0) {
      local_34 = (undefined1 *)0x0;
      puStack_30 = (undefined1 *)0x0;
      uStack_2c = 0;
    }
    if ((float10)100.0 < (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34))) {
      local_34 = (undefined1 *)0x0;
      puStack_30 = (undefined1 *)0xc8000000;
      uStack_2c = 0x4005;
    }
    if ((float10)(int)local_28 < (float10)CONCAT28(uStack_2c,CONCAT44(puStack_30,local_34))) {
      local_34 = SUB104((float10)(int)local_28,0);
      uStack_2c = (ushort)((unkuint10)(float10)(int)local_28 >> 0x40);
    }
    puStack_30 = (undefined1 *)0x50a991;
    FUN_004fa3f8(local_8,&local_34);
    puStack_30 = (undefined1 *)0x50a999;
    FUN_00402d64();
  }
LAB_0050a99c:
  puVar2 = local_24;
  *in_FS_OFFSET = CONCAT13(local_29,CONCAT12(uStack_2a,uStack_2c));
  local_24 = &LAB_0050a9e1;
  local_28 = 0x50a9b9;
  FUN_0040529c(&local_d14,5,puVar2);
  local_28 = 0x50a9c9;
  FUN_0040529c(&local_cfc,6);
  local_28 = 0x50a9d1;
  FUN_00405278(&local_3c);
  local_28 = 0x50a9d9;
  FUN_00405278(&local_c);
  return;
}


