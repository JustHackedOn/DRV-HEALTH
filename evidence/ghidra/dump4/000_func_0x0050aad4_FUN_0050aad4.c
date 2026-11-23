// function: FUN_0050aad4 @ 0050aad4
// reason: func_0x0050aad4
// signature: undefined FUN_0050aad4()

/* WARNING: Removing unreachable block (ram,0x0050b624) */

void FUN_0050aad4(int param_1,undefined4 *param_2)

{
  byte bVar1;
  undefined1 *puVar2;
  char cVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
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
  undefined2 uVar9;
  undefined2 extraout_var_12;
  undefined2 extraout_var_13;
  undefined2 extraout_var_14;
  undefined2 extraout_var_15;
  undefined2 extraout_var_16;
  undefined4 uVar10;
  undefined2 extraout_var_17;
  undefined2 extraout_var_18;
  undefined2 extraout_var_19;
  undefined1 *extraout_EDX;
  undefined2 extraout_var_20;
  undefined1 *extraout_EDX_00;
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
  undefined2 uVar11;
  undefined2 extraout_var_28;
  undefined2 extraout_var_29;
  char *pcVar12;
  uint *in_FS_OFFSET;
  bool bVar13;
  float10 in_ST0;
  float10 fVar14;
  float10 fVar15;
  float10 in_ST1;
  float10 fVar16;
  float10 in_ST2;
  float10 fVar17;
  float10 in_ST3;
  float10 fVar18;
  float10 in_ST4;
  float10 fVar19;
  float10 in_ST5;
  float10 fVar20;
  float10 in_ST6;
  char acStack_d2e [2];
  ushort uStack_d2c;
  byte abStack_d2a [14];
  undefined4 local_d1c;
  undefined4 local_d18;
  undefined4 local_d14;
  undefined4 local_d10;
  undefined4 local_d0c;
  uint local_d08;
  undefined4 local_d04;
  undefined4 local_d00;
  undefined4 local_cfc;
  undefined4 local_cf8;
  undefined4 local_cf4;
  undefined4 local_cf0;
  char local_cec [3169];
  byte local_8b;
  byte local_7f [53];
  ushort uStack_4a;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined2 local_3c;
  undefined2 uStack_3a;
  uint uStack_38;
  ushort uStack_34;
  undefined2 uStack_32;
  undefined1 *puStack_30;
  char *local_2c;
  undefined1 *local_28;
  undefined1 *puStack_24;
  uint uVar21;
  int local_14;
  undefined4 local_c;
  int local_8;
  
  iVar8 = 0x1a2;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  LOCK();
  UNLOCK();
  puStack_24 = (undefined1 *)0x0;
  pcVar12 = local_cec;
  for (iVar8 = 0x328; puVar2 = puStack_24, iVar8 != 0; iVar8 = iVar8 + -1) {
    *(undefined4 *)pcVar12 = *param_2;
    param_2 = param_2 + 1;
    pcVar12 = pcVar12 + 4;
  }
  *(undefined2 *)pcVar12 = *(undefined2 *)param_2;
  local_c = puStack_24;
  puStack_24 = (undefined1 *)0x50ab0c;
  local_8 = param_1;
  FUN_00405738(puVar2);
  local_28 = &LAB_0050c31a;
  local_2c = (char *)*in_FS_OFFSET;
  *in_FS_OFFSET = (uint)&local_2c;
  uVar21 = 100;
  uStack_40 = uStack_40 & 0xffffff;
  bVar13 = local_7f[0] == 0xffffffff;
  puStack_30 = (undefined1 *)0x50ab37;
  puStack_24 = &stack0xfffffffc;
  FUN_0040335c(local_7f,&DAT_0050c32c);
  if (bVar13) {
    if ((PTR_DAT_007e60b8[local_8 * 0x11] == '\0') ||
       (PTR_DAT_007e60b8[local_8 * 0x11 + 4] != '\x17')) {
      if ((PTR_DAT_007e5b6c[(uint)local_8b * 0x5748 + 0xe3] != '\0') ||
         (PTR_DAT_007e5b6c[(uint)local_8b * 0x5748 + 0xe2] != '\0')) {
        uStack_34 = 0xacaf;
        uStack_32 = 0x50;
        uStack_38 = *in_FS_OFFSET;
        *in_FS_OFFSET = (uint)&uStack_38;
        puStack_30 = &stack0xfffffffc;
        if (*(int *)(PTR_DAT_007e5b6c + (uint)local_8b * 0x5748 + 0x128) == -1) {
          local_3c = 0xac68;
          uStack_3a = 0x50;
          puStack_30 = &stack0xfffffffc;
          FUN_004054f8(&local_cf0,PTR_DAT_007e5b6c + (uint)local_8b * 0x5748 + 0x528,0x2711);
        }
        puVar2 = puStack_30;
        *in_FS_OFFSET = uStack_38;
        puStack_30 = (undefined1 *)0x50acc1;
        FUN_0050878c(local_8,uStack_38,puVar2);
      }
    }
    else {
      puStack_30 = (undefined1 *)0x50ab72;
      FUN_00549e14(local_8);
    }
  }
  else if (local_cec[0] != '\0') {
    local_3c = 0;
    uStack_3a = 0;
    uStack_38 = 0xc8000000;
    uStack_34 = 0x4005;
    local_14 = 0;
    puStack_30 = (undefined1 *)0x50ad11;
    FUN_0050fb88(local_c,&uStack_44);
    iVar8 = 1;
    do {
      fVar15 = in_ST1;
      fVar17 = in_ST2;
      fVar18 = in_ST3;
      fVar19 = in_ST4;
      fVar20 = in_ST5;
      fVar14 = in_ST6;
      if (acStack_d2e[iVar8 * 0x42] != '\0') {
        if (acStack_d2e[iVar8 * 0x42 + 1] == '\x01') {
          puStack_30 = (undefined1 *)0x50ad62;
          cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
          fVar15 = in_ST1;
          fVar17 = in_ST2;
          fVar18 = in_ST3;
          fVar19 = in_ST4;
          fVar20 = in_ST5;
          fVar14 = in_ST6;
          if (cVar3 == '\0') goto switchD_0050aeed_caseD_b0;
        }
        puStack_30 = (undefined1 *)0x50ad88;
        cVar3 = FUN_0050fc28(uStack_44,acStack_d2e[iVar8 * 0x42 + 1],(int)&uStack_40 + 2);
        fVar15 = in_ST1;
        fVar17 = in_ST2;
        fVar18 = in_ST3;
        fVar19 = in_ST4;
        fVar20 = in_ST5;
        fVar14 = in_ST6;
        if (cVar3 != '\0') {
          if (((*(ushort *)(acStack_d2e + iVar8 * 0x42 + 2) & 1) == 1) &&
             (local_cec[iVar8 * 0x42 + -2] != '\0')) {
            puStack_30 = (undefined1 *)0x50adde;
            cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
            if (cVar3 != '\0') goto LAB_0050c2dc;
          }
          sVar4 = (ushort)(byte)acStack_d2e[iVar8 * 0x42 + 0xc] * 0x100 +
                  (ushort)(byte)acStack_d2e[iVar8 * 0x42 + 0xb];
          uStack_48 = CONCAT22(sVar4,(undefined2)uStack_48);
          sVar5 = (ushort)(byte)acStack_d2e[iVar8 * 0x42 + 10] * 0x100 +
                  (ushort)(byte)acStack_d2e[iVar8 * 0x42 + 9];
          uStack_48 = CONCAT22(sVar4,sVar5);
          uStack_4a = (ushort)(byte)acStack_d2e[iVar8 * 0x42 + 8] * 0x100 +
                      (ushort)(byte)acStack_d2e[iVar8 * 0x42 + 7];
          bVar1 = acStack_d2e[iVar8 * 0x42 + 1];
          uVar9 = (undefined2)((uint)iVar8 >> 0x10);
          fVar15 = in_ST1;
          fVar17 = in_ST2;
          fVar18 = in_ST3;
          fVar19 = in_ST4;
          fVar20 = in_ST5;
          fVar14 = in_ST6;
          if (bVar1 < 0xbc) {
            if (bVar1 == 0xbb) {
              puStack_30 = (undefined1 *)0x50b76e;
              FUN_0040a110(local_c,&local_d04);
              puStack_30 = (undefined1 *)0x50b77e;
              iVar6 = FUN_0040588c("MTRON",local_d04);
              if (iVar6 < 1) {
                puStack_30 = (undefined1 *)0x50b7d2;
                cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3ffb;
                  uStack_34 = 0xcccc;
                  uStack_32 = 0xcccc;
                  uStack_38 = 0xcccccccd;
                  local_3c = 0x28;
                  uStack_3a = 0;
                  uStack_40 = 0x50b7fc;
                  FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_23,(undefined2)uStack_48),
                               CONCAT22(extraout_var_07,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  fVar14 = in_ST6;
                }
              }
              else {
                local_d08 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                fVar15 = ((float10)CONCAT28(uStack_34,
                                            CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                         (float10)(byte)acStack_d2e[iVar8 * 0x42 + 4]) / (float10)100.0;
                local_3c = SUB102(fVar15,0);
                uStack_3a = (undefined2)((unkuint10)fVar15 >> 0x10);
                uStack_38 = (uint)((unkuint10)fVar15 >> 0x20);
                uStack_34 = (ushort)((unkuint10)fVar15 >> 0x40);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST5;
              }
            }
            else if (bVar1 < 0xae) {
              if (bVar1 == 0xad) {
                puStack_30 = (undefined1 *)0x50b22f;
                cVar3 = FUN_004e2f5c(local_8,local_c);
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)local_8;
                  local_2c = (char *)0x0;
                  uStack_38 = 0x50b24c;
                  iVar6 = FUN_0051dc50(local_cec,0xad,local_c);
                  if (0 < iVar6) {
                    if (iVar6 < 3000) {
                      fVar14 = ((float10)iVar6 / (float10)3000.0) * (float10)100.0;
                      uStack_38 = 0x50b272;
                      fVar15 = in_ST0;
                      fVar17 = in_ST1;
                      fVar18 = in_ST2;
                      fVar19 = in_ST3;
                      fVar20 = in_ST4;
                      in_ST6 = in_ST5;
                      iVar6 = FUN_00402d64();
                      uVar21 = 100 - iVar6;
                      in_ST0 = fVar14;
                      in_ST1 = fVar15;
                      in_ST2 = fVar17;
                      in_ST3 = fVar18;
                      in_ST4 = fVar19;
                      in_ST5 = fVar20;
                    }
                    else {
                      uVar21 = 0;
                    }
                    uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                  }
                }
                puStack_30 = (undefined1 *)0x50b295;
                cVar3 = FUN_004e2360(local_cec,local_c);
                if (cVar3 != '\0') {
                  local_2c = (char *)(uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                  uStack_34 = 0xb2bd;
                  uStack_32 = 0x50;
                  uVar7 = FUN_004e2418(local_8,local_cec,local_c);
                  if ((-1 < (int)uVar7) && ((int)uVar7 < 0x65)) {
                    uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                    uVar21 = uVar7;
                  }
                }
                puStack_30 = (undefined1 *)0x50b2e4;
                cVar3 = FUN_004dd868(local_cec,local_c);
                if (cVar3 != '\0') {
                  uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                  uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                  if (uVar21 == 99) {
                    puStack_30 = (undefined1 *)local_8;
                    local_2c = (char *)0x0;
                    uStack_38 = 0x50b320;
                    local_2c = (char *)FUN_0051dc50(local_cec,9,local_c);
                    local_28 = extraout_EDX;
                    if (extraout_EDX == (undefined1 *)0x0) {
                      if (local_2c < (char *)0x2d0) {
LAB_0050b339:
                        uVar21 = 100;
                      }
                    }
                    else if ((int)extraout_EDX < 0) goto LAB_0050b339;
                  }
                }
                puStack_30 = (undefined1 *)0x50b348;
                cVar3 = FUN_004e2254(local_8);
                if (cVar3 != '\0') {
                  if (acStack_d2e[iVar8 * 0x42 + 6] == '\0') {
                    uVar7 = (uint)((byte)acStack_d2e[iVar8 * 0x42 + 4] >> 1);
                  }
                  else {
                    uVar7 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4] -
                            (uint)(byte)acStack_d2e[iVar8 * 0x42 + 6];
                  }
                  if ((-1 < (int)uVar7) && ((int)uVar7 < 0x65)) {
                    uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                    uVar21 = uVar7;
                  }
                }
                puStack_30 = (undefined1 *)0x50b3d0;
                cVar3 = FUN_004d8ac4(local_cec,local_c,local_8);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x50b3e8;
                  cVar3 = FUN_005baac0(local_cec,0xca);
                  fVar15 = in_ST1;
                  fVar17 = in_ST2;
                  fVar18 = in_ST3;
                  fVar19 = in_ST4;
                  fVar20 = in_ST5;
                  fVar14 = in_ST6;
                  if (((cVar3 == '\0') && (acStack_d2e[iVar8 * 0x42 + 6] != '\0')) &&
                     ((byte)acStack_d2e[iVar8 * 0x42 + 4] < 0x65)) {
                    uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                    uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                  }
                }
              }
              else if (bVar1 < 0xb) {
                if (bVar1 == 10) {
                  puStack_30 = (undefined1 *)0x4001;
                  uStack_34 = 0;
                  uStack_32 = 0xc000;
                  uStack_38 = 0;
                  local_3c = 0x42;
                  uStack_3a = 0;
                  uStack_40 = 0x50b1c3;
                  FUN_005085ac(sVar4,CONCAT22(uVar9,sVar5),CONCAT22(uVar9,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  fVar14 = in_ST6;
                }
                else if (bVar1 == 5) {
                  puStack_30 = (undefined1 *)0x50afb9;
                  cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                  fVar15 = in_ST1;
                  fVar17 = in_ST2;
                  fVar18 = in_ST3;
                  fVar19 = in_ST4;
                  fVar20 = in_ST5;
                  fVar14 = in_ST6;
                  if (cVar3 != '\0') {
                    puStack_30 = (undefined1 *)local_8;
                    local_2c = local_cec;
                    uStack_38 = 0x50afea;
                    FUN_0051dafc(&uStack_4a,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                    uStack_38 = 0x50aff8;
                    FUN_0040a110(local_c,&local_cf4);
                    uStack_38 = 0x50b008;
                    iVar6 = FUN_0040588c("SAMSUNG_SSD",local_cf4);
                    if (iVar6 < 1) {
                      uStack_38 = 0x50b017;
                      cVar3 = FUN_004debac(local_8,local_c);
                      if (cVar3 == '\0') {
                        uStack_38 = 0x4001;
                        local_3c = 0;
                        uStack_3a = 0xc000;
                        uStack_40 = 0;
                        uStack_44 = 0x48;
                        uVar10 = CONCAT22(extraout_var_15,(undefined2)uStack_48);
                        uVar7 = uStack_48 >> 0x10;
                        uStack_48 = 0x50b0a9;
                        FUN_005085ac(uVar7,uVar10,CONCAT22(extraout_var,uStack_4a));
                        in_ST0 = (float10)CONCAT28(uStack_34,
                                                   CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c)))
                                 * in_ST0;
                        local_3c = SUB102(in_ST0,0);
                        uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                        uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                        uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                        local_14 = local_14 + (uint)uStack_4a;
                        in_ST0 = in_ST1;
                        fVar15 = in_ST2;
                        fVar17 = in_ST3;
                        fVar18 = in_ST4;
                        fVar19 = in_ST5;
                        fVar20 = in_ST6;
                        fVar14 = in_ST6;
                        goto switchD_0050aeed_caseD_b0;
                      }
                    }
                    uStack_38 = 0x50b029;
                    cVar3 = FUN_004dd71c(local_cec,local_c);
                    uVar9 = uStack_48._2_2_;
                    if (cVar3 == '\0') {
                      uStack_38 = 0x3ff9;
                      local_3c = 0x8f5c;
                      uStack_3a = 0xf5c2;
                      uStack_40 = 0x28f5c28f;
                      uStack_44 = 0x50;
                      uVar10 = CONCAT22(extraout_var_16,(undefined2)uStack_48);
                      uStack_48 = 0x50b07c;
                      FUN_005085ac(uVar9,uVar10,CONCAT22(extraout_var_00,uStack_4a));
                      in_ST0 = (float10)CONCAT28(uStack_34,
                                                 CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                               in_ST0;
                      local_3c = SUB102(in_ST0,0);
                      uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                      uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                      uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                      in_ST0 = in_ST1;
                      fVar15 = in_ST2;
                      fVar17 = in_ST3;
                      fVar18 = in_ST4;
                      fVar19 = in_ST5;
                      fVar20 = in_ST6;
                      fVar14 = in_ST6;
                    }
                    else {
                      uStack_38 = 0x3fff;
                      local_3c = 0;
                      uStack_3a = 0xc000;
                      uStack_40 = 0;
                      uStack_44 = 0x46;
                      uVar10 = CONCAT22(extraout_var_16,(undefined2)uStack_48);
                      uStack_48 = 0x50b04c;
                      FUN_005085ac(uVar9,uVar10,CONCAT22(extraout_var_00,uStack_4a));
                      in_ST0 = (float10)CONCAT28(uStack_34,
                                                 CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                               in_ST0;
                      local_3c = SUB102(in_ST0,0);
                      uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                      uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                      uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                      in_ST0 = in_ST1;
                      fVar15 = in_ST2;
                      fVar17 = in_ST3;
                      fVar18 = in_ST4;
                      fVar19 = in_ST5;
                      fVar20 = in_ST6;
                      fVar14 = in_ST6;
                    }
                  }
                }
                else if (bVar1 == 7) {
                  puStack_30 = (undefined1 *)0x50b0cc;
                  FUN_0040a110(local_c,&local_cf8);
                  puStack_30 = (undefined1 *)0x50b0dc;
                  iVar6 = FUN_0040588c("FUJITSU",local_cf8);
                  fVar16 = in_ST0;
                  if ((iVar6 == 0) && ((acStack_d2e[iVar8 * 0x42 + 2] & 0x10U) != 0)) {
                    puStack_30 = (undefined1 *)0x50b0ff;
                    cVar3 = FUN_005b31f8(local_8,local_c);
                    fVar16 = in_ST0;
                    if (cVar3 == '\0') {
                      puStack_30 = (undefined1 *)0x4000;
                      uStack_34 = 0;
                      uStack_32 = 0x8000;
                      uStack_38 = 0;
                      local_3c = 0x14;
                      uStack_3a = 0;
                      uStack_40 = 0x50b122;
                      fVar16 = in_ST1;
                      in_ST1 = in_ST2;
                      in_ST2 = in_ST3;
                      in_ST3 = in_ST4;
                      in_ST4 = in_ST5;
                      in_ST5 = in_ST6;
                      FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_17,(undefined2)uStack_48)
                                   ,CONCAT22(extraout_var_01,uStack_4a));
                      in_ST0 = (float10)CONCAT28(uStack_34,
                                                 CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                               in_ST0;
                      local_3c = SUB102(in_ST0,0);
                      uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                      uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                      uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                      in_ST6 = in_ST5;
                    }
                  }
                  puStack_30 = (undefined1 *)0x50b139;
                  FUN_0040a110(local_c,&local_cfc);
                  puStack_30 = (undefined1 *)0x50b149;
                  iVar6 = FUN_0040588c("TOSHIBA",local_cfc);
                  in_ST0 = fVar16;
                  fVar15 = in_ST1;
                  fVar17 = in_ST2;
                  fVar18 = in_ST3;
                  fVar19 = in_ST4;
                  fVar20 = in_ST5;
                  fVar14 = in_ST6;
                  if (0 < iVar6) {
                    puStack_30 = (undefined1 *)0x50b15f;
                    FUN_0040a110(local_c,&local_d00);
                    puStack_30 = (undefined1 *)0x50b16f;
                    iVar6 = FUN_0040588c(&DAT_0050c370,local_d00);
                    in_ST0 = fVar16;
                    fVar15 = in_ST1;
                    fVar17 = in_ST2;
                    fVar18 = in_ST3;
                    fVar19 = in_ST4;
                    fVar20 = in_ST5;
                    fVar14 = in_ST6;
                    if (0 < iVar6) {
                      puStack_30 = (undefined1 *)0x3fff;
                      uStack_34 = 0;
                      uStack_32 = 0x8000;
                      uStack_38 = 0;
                      local_3c = 0x1e;
                      uStack_3a = 0;
                      uStack_40 = 0x50b196;
                      FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_18,(undefined2)uStack_48)
                                   ,CONCAT22(extraout_var_02,uStack_4a));
                      fVar16 = (float10)CONCAT28(uStack_34,
                                                 CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                               fVar16;
                      local_3c = SUB102(fVar16,0);
                      uStack_3a = (undefined2)((unkuint10)fVar16 >> 0x10);
                      uStack_38 = (uint)((unkuint10)fVar16 >> 0x20);
                      uStack_34 = (ushort)((unkuint10)fVar16 >> 0x40);
                      in_ST0 = in_ST1;
                      fVar15 = in_ST2;
                      fVar17 = in_ST3;
                      fVar18 = in_ST4;
                      fVar19 = in_ST5;
                      fVar20 = in_ST6;
                      fVar14 = in_ST6;
                    }
                  }
                }
              }
              else if (bVar1 == 0xa8) {
                puStack_30 = (undefined1 *)0x50b1ef;
                cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3fff;
                  uStack_34 = 0;
                  uStack_32 = 0xc000;
                  uStack_38 = 0;
                  local_3c = 0x1e;
                  uStack_3a = 0;
                  uStack_40 = 0x50b216;
                  FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_19,(undefined2)uStack_48),
                               CONCAT22(extraout_var_03,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  fVar14 = in_ST6;
                }
              }
              else if (bVar1 == 0xa9) {
                puStack_30 = (undefined1 *)0x50c09d;
                cVar3 = FUN_004e1cdc(local_8,local_cec,local_c);
                if ((cVar3 != '\0') && (uStack_40._3_1_ == '\0')) {
                  puStack_30 = (undefined1 *)0x50c0b8;
                  iVar6 = FUN_004e4d24(local_8,local_cec,local_c);
                  if (iVar6 == 1) {
                    uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 7];
                    uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                  }
                }
                puStack_30 = (undefined1 *)0x50c0df;
                cVar3 = FUN_004e29f0(local_cec);
                if (cVar3 != '\0') {
                  uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 7];
                  uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                }
                puStack_30 = (undefined1 *)0x50c10d;
                cVar3 = FUN_004e1b58(local_8,local_cec,local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if ((cVar3 != '\0') && ((byte)acStack_d2e[iVar8 * 0x42 + 4] < 0x65)) {
                  uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                  uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                }
              }
            }
            else {
              switch(bVar1) {
              case 0xaf:
                puStack_30 = (undefined1 *)0x50b45c;
                cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x4000;
                  uStack_34 = 0;
                  uStack_32 = 0x8000;
                  uStack_38 = 0;
                  local_3c = 0x28;
                  uStack_3a = 0;
                  uStack_40 = 0x50b483;
                  FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_20,(undefined2)uStack_48),
                               CONCAT22(extraout_var_04,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  fVar14 = in_ST6;
                }
                break;
              case 0xb1:
                puStack_30 = (undefined1 *)0x50b49f;
                cVar3 = FUN_004dc78c(local_cec,local_c);
                if (cVar3 == '\0') {
                  puStack_30 = (undefined1 *)0x50b4b1;
                  cVar3 = FUN_004dc9cc(local_cec,local_c);
                  if (cVar3 != '\0') goto LAB_0050b4ef;
                  puStack_30 = (undefined1 *)0x50b4c3;
                  cVar3 = FUN_004dcb2c(local_cec,local_c);
                  if (cVar3 != '\0') goto LAB_0050b4ef;
                  puStack_30 = (undefined1 *)0x50b4d5;
                  cVar3 = FUN_004dcd4c(local_cec,local_c);
                  if (cVar3 != '\0') goto LAB_0050b4ef;
                  puStack_30 = (undefined1 *)0x50b4e7;
                  cVar3 = FUN_004dd240(local_cec,local_c);
                  if (cVar3 != '\0') goto LAB_0050b4ef;
                }
                else {
LAB_0050b4ef:
                  uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                  if ((0x59 < uVar21) && (uVar21 < 100)) {
                    puStack_30 = (undefined1 *)0x50b51d;
                    iVar6 = FUN_0040588c("_840_",local_c);
                    if (0 < iVar6) {
                      puStack_30 = (undefined1 *)local_8;
                      local_2c = (char *)0x0;
                      uStack_38 = 0x50b53a;
                      local_2c = (char *)FUN_0051dc50(local_cec,9,local_c);
                      local_28 = extraout_EDX_00;
                      if (extraout_EDX_00 == (undefined1 *)0x0) {
                        if (local_2c < (char *)0x2d0) {
LAB_0050b553:
                          uVar21 = 100;
                        }
                      }
                      else if ((int)extraout_EDX_00 < 0) goto LAB_0050b553;
                    }
                  }
                  if ((uVar21 == 99) && (uStack_4a < 0x14)) {
                    uVar21 = 100;
                  }
                  uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                }
                puStack_30 = (undefined1 *)0x50b580;
                cVar3 = FUN_004de058(local_cec,local_c);
                if (cVar3 != '\0') {
                  uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                  uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                }
                puStack_30 = (undefined1 *)0x50b5ae;
                cVar3 = FUN_004e41f8(local_8,local_cec,local_c);
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)local_8;
                  local_2c = (char *)0x0;
                  uStack_38 = 0x50b5cb;
                  uVar7 = FUN_0051dc50(local_cec,0xb1,local_c);
                  if ((-1 < (int)uVar7) && ((int)uVar7 < 0x65)) {
                    uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                    uVar21 = uVar7;
                  }
                }
                puStack_30 = (undefined1 *)0x50b5f5;
                cVar3 = FUN_004e0090(local_8,local_cec,local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)local_8;
                  local_2c = (char *)0x0;
                  uStack_38 = 0x50b616;
                  FUN_0051dc50(local_cec,0xe7,local_c);
                  fVar15 = in_ST1;
                  fVar17 = in_ST2;
                  fVar18 = in_ST3;
                  fVar19 = in_ST4;
                  fVar20 = in_ST5;
                  fVar14 = in_ST6;
                  if (((extraout_EDX_01 != 0) && (extraout_EDX_01 < 0)) &&
                     ((byte)acStack_d2e[iVar8 * 0x42 + 4] < 0x65)) {
                    uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                    uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                  }
                }
                break;
              case 0xb4:
                puStack_30 = (undefined1 *)0x50b673;
                cVar3 = FUN_004e49dc(local_8,local_cec,local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if ((cVar3 != '\0') && ((byte)acStack_d2e[iVar8 * 0x42 + 4] < 0x65)) {
                  uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                  uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                }
                break;
              case 0xb7:
                puStack_30 = (undefined1 *)0x50b6cf;
                cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x3fff;
                  uStack_34 = 0;
                  uStack_32 = 0x8000;
                  uStack_38 = 0;
                  local_3c = 0x50;
                  uStack_3a = 0;
                  uStack_40 = 0x50b6f6;
                  FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_21,(undefined2)uStack_48),
                               CONCAT22(extraout_var_05,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  local_14 = local_14 + (uint)(uStack_4a >> 1);
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  fVar14 = in_ST6;
                }
                break;
              case 0xb8:
                puStack_30 = (undefined1 *)0x50b72b;
                cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x4000;
                  uStack_34 = 0;
                  uStack_32 = 0x8000;
                  uStack_38 = 0;
                  local_3c = 0x32;
                  uStack_3a = 0;
                  uStack_40 = 0x50b752;
                  FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_22,(undefined2)uStack_48),
                               CONCAT22(extraout_var_06,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  fVar14 = in_ST6;
                }
              }
            }
          }
          else if (bVar1 < 0xd2) {
            if (bVar1 == 0xd1) {
              puStack_30 = (undefined1 *)0x50bbb1;
              cVar3 = FUN_005b2f34(local_c,local_8,local_cec);
              fVar15 = in_ST1;
              fVar17 = in_ST2;
              fVar18 = in_ST3;
              fVar19 = in_ST4;
              fVar20 = in_ST5;
              fVar14 = in_ST6;
              if (cVar3 != '\0') {
                puStack_30 = (undefined1 *)0x50bbca;
                cVar3 = FUN_005b3348(local_8,local_cec,local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  local_d08 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                  if ((float10)(byte)acStack_d2e[iVar8 * 0x42 + 4] <
                      (float10)CONCAT28(uStack_34,CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))))
                  {
                    local_d08 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                    fVar15 = (float10)local_d08;
                    local_3c = SUB102(fVar15,0);
                    uStack_3a = (undefined2)((unkuint10)fVar15 >> 0x10);
                    uStack_38 = (uint)((unkuint10)fVar15 >> 0x20);
                    uStack_34 = (ushort)((unkuint10)fVar15 >> 0x40);
                  }
                  break;
                }
              }
            }
            else {
              switch(bVar1) {
              case 0xc4:
                puStack_30 = (undefined1 *)0x50b828;
                cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x4001;
                  uStack_34 = 0;
                  uStack_32 = 0x8000;
                  uStack_38 = 0;
                  local_3c = 0x24;
                  uStack_3a = 0;
                  uStack_40 = 0x50b84f;
                  FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_24,(undefined2)uStack_48),
                               CONCAT22(extraout_var_08,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  fVar14 = in_ST6;
                }
                break;
              case 0xc5:
                puStack_30 = (undefined1 *)0x50b87b;
                cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x4001;
                  uStack_34 = 0;
                  uStack_32 = 0x8000;
                  uStack_38 = 0;
                  local_3c = 0x34;
                  uStack_3a = 0;
                  uStack_40 = 0x50b8a2;
                  FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_25,(undefined2)uStack_48),
                               CONCAT22(extraout_var_09,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  puStack_30 = (undefined1 *)0x50b8b8;
                  fVar14 = in_ST6;
                  iVar6 = FUN_0040588c(&DAT_0050c3a8,local_c);
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  if (0 < iVar6) {
                    puStack_30 = (undefined1 *)0x50b8d2;
                    iVar6 = FUN_005139bc(local_cec,5,0);
                    in_ST0 = in_ST1;
                    fVar15 = in_ST2;
                    fVar17 = in_ST3;
                    fVar18 = in_ST4;
                    fVar19 = in_ST5;
                    fVar20 = in_ST6;
                    if ((extraout_EDX_02 == 0) && (iVar6 == 0)) {
                      puStack_30 = (undefined1 *)0x50b8f6;
                      iVar6 = FUN_005139bc(local_cec,0xc6,0);
                      in_ST0 = in_ST1;
                      fVar15 = in_ST2;
                      fVar17 = in_ST3;
                      fVar18 = in_ST4;
                      fVar19 = in_ST5;
                      fVar20 = in_ST6;
                      if (extraout_EDX_03 == 0) {
                        if (iVar6 == 0) {
LAB_0050b90c:
                          if (99 < uStack_4a) {
                            puStack_30 = (undefined1 *)0x50b929;
                            uVar7 = FUN_005139bc(local_cec,0xc4,0);
                            in_ST0 = in_ST1;
                            fVar15 = in_ST2;
                            fVar17 = in_ST3;
                            fVar18 = in_ST4;
                            fVar19 = in_ST5;
                            fVar20 = in_ST6;
                            if (extraout_EDX_04 == 0) {
                              if (99 < uVar7) {
LAB_0050b93f:
                                uVar7 = (uint)uStack_4a;
                                puStack_30 = (undefined1 *)0x50b958;
                                iVar6 = FUN_005139bc(local_cec,0xc4,0);
                                local_14 = local_14 + uVar7 + iVar6;
                                in_ST0 = in_ST1;
                                fVar15 = in_ST2;
                                fVar17 = in_ST3;
                                fVar18 = in_ST4;
                                fVar19 = in_ST5;
                                fVar20 = in_ST6;
                              }
                            }
                            else if (-1 < extraout_EDX_04) goto LAB_0050b93f;
                          }
                        }
                      }
                      else if (extraout_EDX_03 < 1) goto LAB_0050b90c;
                    }
                  }
                }
                break;
              case 0xc6:
                puStack_30 = (undefined1 *)0x50b97e;
                cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x50b997;
                  cVar3 = FUN_005b2f34(local_c,local_8,local_cec);
                  uVar9 = extraout_var_10;
                  uVar11 = extraout_var_26;
                  if (cVar3 != '\0') {
                    puStack_30 = (undefined1 *)0x50b9a6;
                    cVar3 = FUN_00529644(local_8,local_c);
                    fVar15 = in_ST1;
                    fVar17 = in_ST2;
                    fVar18 = in_ST3;
                    fVar19 = in_ST4;
                    fVar20 = in_ST5;
                    fVar14 = in_ST6;
                    uVar9 = extraout_var_11;
                    uVar11 = extraout_var_27;
                    if (cVar3 == '\0') break;
                  }
                  puStack_30 = (undefined1 *)0x4001;
                  uStack_34 = 0;
                  uStack_32 = 0xc000;
                  uStack_38 = 0;
                  local_3c = 0x48;
                  uStack_3a = 0;
                  uStack_40 = 0x50b9cd;
                  FUN_005085ac(uStack_48 >> 0x10,CONCAT22(uVar11,(undefined2)uStack_48),
                               CONCAT22(uVar9,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  local_14 = local_14 + (uint)uStack_4a;
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  fVar14 = in_ST6;
                }
                break;
              case 0xca:
                puStack_30 = (undefined1 *)0x50b9f3;
                cVar3 = FUN_004d8ac4(local_cec,local_c,local_8);
                if ((cVar3 == '\0') || (100 < uStack_4a)) {
                  puStack_30 = (undefined1 *)0x50ba33;
                  cVar3 = FUN_0051c7b0(local_8,acStack_d2e[iVar8 * 0x42 + 1],local_c);
                  fVar15 = in_ST0;
                  if (cVar3 != '\0') {
                    puStack_30 = (undefined1 *)0x3fff;
                    uStack_34 = 0;
                    uStack_32 = 0x8000;
                    uStack_38 = 0;
                    local_3c = 0x14;
                    uStack_3a = 0;
                    uStack_40 = 0x50ba56;
                    fVar15 = in_ST1;
                    in_ST1 = in_ST2;
                    in_ST2 = in_ST3;
                    in_ST3 = in_ST4;
                    in_ST4 = in_ST5;
                    in_ST5 = in_ST6;
                    FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_28,(undefined2)uStack_48),
                                 CONCAT22(extraout_var_12,uStack_4a));
                    in_ST0 = (float10)CONCAT28(uStack_34,
                                               CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                             in_ST0;
                    local_3c = SUB102(in_ST0,0);
                    uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                    uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                    uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                    in_ST6 = in_ST5;
                  }
                }
                else {
                  uVar21 = 100 - uStack_4a;
                  fVar15 = in_ST0;
                }
                puStack_30 = (undefined1 *)0x50ba70;
                cVar3 = FUN_004e0884(local_8,local_cec,local_c);
                if (cVar3 != '\0') {
                  uVar21 = (uint)uStack_4a;
                }
                if (100 < uStack_4a) {
                  puStack_30 = (undefined1 *)0x50ba90;
                  FUN_0040a110(local_c,&local_d0c);
                  puStack_30 = (undefined1 *)0x50baa0;
                  iVar6 = FUN_0040588c("CRUCIAL",local_d0c);
                  if (0 < iVar6) {
                    puStack_30 = (undefined1 *)0x50bab2;
                    FUN_0040a110(local_c,&local_d10);
                    puStack_30 = (undefined1 *)0x50bac2;
                    iVar6 = FUN_0040588c("CT128",local_d10);
                    if (0 < iVar6) {
                      uVar21 = 0;
                    }
                  }
                }
                puStack_30 = (undefined1 *)0x50badc;
                cVar3 = FUN_004e2cec(local_8,local_cec,local_c);
                in_ST0 = fVar15;
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if ((cVar3 != '\0') && ((byte)acStack_d2e[iVar8 * 0x42 + 4] < 0x65)) {
                  uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                  uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                }
                break;
              case 0xcb:
                puStack_30 = (undefined1 *)0x50bb40;
                FUN_0040a110(local_c,&local_d14);
                puStack_30 = (undefined1 *)0x50bb50;
                iVar6 = FUN_0040588c("MAXTOR",local_d14);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if ((0 < iVar6) && ((acStack_d2e[iVar8 * 0x42 + 2] & 1U) != 0)) {
                  puStack_30 = (undefined1 *)0x3ff7;
                  uStack_34 = 0x6e97;
                  uStack_32 = 0x8312;
                  uStack_38 = 0x8d4fdf3b;
                  local_3c = 0x55;
                  uStack_3a = 0;
                  uStack_40 = 0x50bb92;
                  FUN_005085ac(CONCAT22((short)((uint)(iVar8 * 0x21) >> 0x10),uStack_48._2_2_),
                               CONCAT22(uVar9,(undefined2)uStack_48),
                               CONCAT22(extraout_var_13,uStack_4a));
                  in_ST0 = (float10)CONCAT28(uStack_34,
                                             CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
                           in_ST0;
                  local_3c = SUB102(in_ST0,0);
                  uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
                  uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
                  uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
                  in_ST0 = in_ST1;
                  fVar15 = in_ST2;
                  fVar17 = in_ST3;
                  fVar18 = in_ST4;
                  fVar19 = in_ST5;
                  fVar20 = in_ST6;
                  fVar14 = in_ST6;
                }
              }
            }
          }
          else if (bVar1 < 0xe9) {
            if (bVar1 == 0xe8) {
              puStack_30 = (undefined1 *)0x50bc77;
              cVar3 = FUN_004e2bf4(local_8,local_cec,local_c);
              if (cVar3 != '\0') {
                uVar7 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                puStack_30 = (undefined1 *)0x50bca2;
                FUN_0040a110(local_c,&local_d18);
                puStack_30 = (undefined1 *)0x50bcb2;
                iVar6 = FUN_0040588c("_PSSD",local_d18);
                if (iVar6 < 1) {
                  puStack_30 = (undefined1 *)0x50bcc4;
                  FUN_0040a110(local_c,&local_d1c);
                  puStack_30 = (undefined1 *)0x50bcd4;
                  iVar6 = FUN_0040588c(" PSSD",local_d1c);
                  if (0 < iVar6) goto LAB_0050bce4;
                  puStack_30 = (undefined1 *)0x50bce0;
                  cVar3 = FUN_0052950c(local_8);
                  if (cVar3 != '\0') goto LAB_0050bce4;
                }
                else {
LAB_0050bce4:
                  if ((uVar7 == 0) && (acStack_d2e[iVar8 * 0x42 + 6] == '\x05')) {
                    uVar7 = uVar21;
                  }
                }
                uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                uVar21 = uVar7;
              }
              puStack_30 = (undefined1 *)0x50bd1f;
              cVar3 = FUN_004d8ac4(local_cec,local_c,local_8);
              if (cVar3 == '\0') {
                puStack_30 = (undefined1 *)0x50bd2e;
                cVar3 = FUN_004e2b44(local_8,local_c);
                if (cVar3 == '\0') {
                  puStack_30 = (undefined1 *)0x50bd43;
                  cVar3 = FUN_004e33d8(local_cec,local_c,local_8);
                  if (cVar3 == '\0') {
                    puStack_30 = (undefined1 *)0x50bd58;
                    cVar3 = FUN_004e09b0(local_8,local_cec,local_c);
                    fVar15 = in_ST1;
                    fVar17 = in_ST2;
                    fVar18 = in_ST3;
                    fVar19 = in_ST4;
                    fVar20 = in_ST5;
                    fVar14 = in_ST6;
                    if (cVar3 == '\0') goto switchD_0050aeed_caseD_b0;
                  }
                }
              }
              fVar15 = in_ST1;
              fVar17 = in_ST2;
              fVar18 = in_ST3;
              fVar19 = in_ST4;
              fVar20 = in_ST5;
              fVar14 = in_ST6;
              if (uStack_40._3_1_ == '\0') {
                uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                uStack_40 = CONCAT13(1,(undefined3)uStack_40);
              }
            }
            else if (bVar1 == 0xe6) {
              puStack_30 = (undefined1 *)0x50bc36;
              cVar3 = FUN_004e190c(local_8,local_cec,local_c);
              fVar15 = in_ST1;
              fVar17 = in_ST2;
              fVar18 = in_ST3;
              fVar19 = in_ST4;
              fVar20 = in_ST5;
              fVar14 = in_ST6;
              if ((cVar3 != '\0') && (uStack_40._3_1_ == '\0')) {
                uVar21 = (uint)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                uStack_40 = CONCAT13(1,(undefined3)uStack_40);
              }
            }
            else if (bVar1 == 0xe7) {
              puStack_30 = (undefined1 *)0x50bec5;
              cVar3 = FUN_005b31f8(local_8,local_c);
              fVar15 = in_ST1;
              fVar17 = in_ST2;
              fVar18 = in_ST3;
              fVar19 = in_ST4;
              fVar20 = in_ST5;
              fVar14 = in_ST6;
              if (cVar3 != '\0') {
                puStack_30 = (undefined1 *)0x50bedd;
                cVar3 = FUN_0051c7b0(local_8,0xe7,local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 != '\0') {
                  puStack_30 = (undefined1 *)0x50bef3;
                  cVar3 = FUN_004e1810(local_cec,local_c);
                  if (cVar3 == '\0') {
                    puStack_30 = (undefined1 *)0x50bf03;
                    cVar3 = FUN_004de7e4(local_8);
                    if (cVar3 == '\0') {
                      puStack_30 = (undefined1 *)0x50bf16;
                      cVar3 = FUN_004e25f4(local_cec);
                      if (cVar3 == '\0') {
                        puStack_30 = (undefined1 *)0x50bf2c;
                        cVar3 = FUN_004e26b8(local_8,local_cec);
                        if (cVar3 == '\0') {
                          puStack_30 = (undefined1 *)0x50bf45;
                          cVar3 = FUN_004deca8(local_8,local_cec,local_c);
                          if (cVar3 == '\0') {
                            puStack_30 = (undefined1 *)0x50bf57;
                            cVar3 = FUN_004dfd30(local_cec,local_c);
                            if (cVar3 == '\0') {
                              puStack_30 = (undefined1 *)0x50bf6c;
                              cVar3 = FUN_004dfe40(local_8,local_cec,local_c);
                              if (cVar3 == '\0') {
                                puStack_30 = (undefined1 *)0x50bf81;
                                cVar3 = FUN_004df368(local_8,local_cec,local_c);
                                if (cVar3 == '\0') {
                                  puStack_30 = (undefined1 *)0x50bf96;
                                  cVar3 = FUN_004e0090(local_8,local_cec,local_c);
                                  if (cVar3 == '\0') {
                                    puStack_30 = (undefined1 *)0x50bfab;
                                    cVar3 = FUN_004e4a74(local_8,local_cec,local_c);
                                    if (cVar3 == '\0') {
                                      puStack_30 = (undefined1 *)0x50bfc0;
                                      cVar3 = FUN_004db914(local_8,local_cec,local_c);
                                      fVar15 = in_ST1;
                                      fVar17 = in_ST2;
                                      fVar18 = in_ST3;
                                      fVar19 = in_ST4;
                                      fVar20 = in_ST5;
                                      fVar14 = in_ST6;
                                      if (cVar3 == '\0') goto switchD_0050aeed_caseD_b0;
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
                  bVar1 = acStack_d2e[iVar8 * 0x42 + 4];
                  puStack_30 = (undefined1 *)(uint)(byte)acStack_d2e[iVar8 * 0x42 + 1];
                  uStack_34 = (ushort)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                  uStack_32 = 0;
                  local_2c = (char *)(uint)(byte)acStack_d2e[iVar8 * 0x42 + 7];
                  local_3c = 0xc027;
                  uStack_3a = 0x50;
                  cVar3 = FUN_00508f34(local_8,local_cec,local_c);
                  if (cVar3 != '\0') {
                    bVar1 = acStack_d2e[iVar8 * 0x42 + 7];
                  }
                  uVar21 = (uint)bVar1;
                  local_3c = 0xc051;
                  uStack_3a = 0x50;
                  cVar3 = FUN_004df368(local_8,local_cec,local_c);
                  if (cVar3 == '\0') {
                    local_3c = 0xc066;
                    uStack_3a = 0x50;
                    cVar3 = FUN_004deca8(local_8,local_cec,local_c);
                    if (cVar3 == '\0') {
                      local_3c = 0xc07b;
                      uStack_3a = 0x50;
                      cVar3 = FUN_004db914(local_8,local_cec,local_c);
                      fVar15 = in_ST1;
                      fVar17 = in_ST2;
                      fVar18 = in_ST3;
                      fVar19 = in_ST4;
                      fVar20 = in_ST5;
                      fVar14 = in_ST6;
                      if (cVar3 == '\0') goto switchD_0050aeed_caseD_b0;
                    }
                  }
                  uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                  fVar15 = in_ST1;
                  fVar17 = in_ST2;
                  fVar18 = in_ST3;
                  fVar19 = in_ST4;
                  fVar20 = in_ST5;
                  fVar14 = in_ST6;
                }
              }
            }
          }
          else if (bVar1 == 0xe9) {
            puStack_30 = (undefined1 *)0x50bd93;
            cVar3 = FUN_005b31f8(local_8,local_c);
            fVar15 = in_ST1;
            fVar17 = in_ST2;
            fVar18 = in_ST3;
            fVar19 = in_ST4;
            fVar20 = in_ST5;
            fVar14 = in_ST6;
            if (cVar3 != '\0') {
              puStack_30 = (undefined1 *)0x50bda3;
              cVar3 = FUN_004e3764(local_8);
              fVar15 = in_ST1;
              fVar17 = in_ST2;
              fVar18 = in_ST3;
              fVar19 = in_ST4;
              fVar20 = in_ST5;
              fVar14 = in_ST6;
              if (cVar3 != '\0') {
                puStack_30 = (undefined1 *)0x50bdb9;
                cVar3 = FUN_004e1810(local_cec,local_c);
                fVar15 = in_ST1;
                fVar17 = in_ST2;
                fVar18 = in_ST3;
                fVar19 = in_ST4;
                fVar20 = in_ST5;
                fVar14 = in_ST6;
                if (cVar3 == '\0') {
                  puStack_30 = (undefined1 *)0x50bdcf;
                  cVar3 = FUN_004da2e8(local_cec,local_c);
                  fVar15 = in_ST1;
                  fVar17 = in_ST2;
                  fVar18 = in_ST3;
                  fVar19 = in_ST4;
                  fVar20 = in_ST5;
                  fVar14 = in_ST6;
                  if (cVar3 == '\0') {
                    puStack_30 = (undefined1 *)0x50bde5;
                    cVar3 = FUN_004dfd30(local_cec,local_c);
                    fVar15 = in_ST1;
                    fVar17 = in_ST2;
                    fVar18 = in_ST3;
                    fVar19 = in_ST4;
                    fVar20 = in_ST5;
                    fVar14 = in_ST6;
                    if (cVar3 == '\0') {
                      puStack_30 = (undefined1 *)0x50bdfe;
                      cVar3 = FUN_004dfe40(local_8,local_cec,local_c);
                      fVar15 = in_ST1;
                      fVar17 = in_ST2;
                      fVar18 = in_ST3;
                      fVar19 = in_ST4;
                      fVar20 = in_ST5;
                      fVar14 = in_ST6;
                      if (cVar3 == '\0') {
                        puStack_30 = (undefined1 *)0x50be17;
                        cVar3 = FUN_004e09b0(local_8,local_cec,local_c);
                        fVar15 = in_ST1;
                        fVar17 = in_ST2;
                        fVar18 = in_ST3;
                        fVar19 = in_ST4;
                        fVar20 = in_ST5;
                        fVar14 = in_ST6;
                        if (cVar3 == '\0') {
                          puStack_30 = (undefined1 *)0x50be27;
                          cVar3 = FUN_004e2254(local_8);
                          fVar15 = in_ST1;
                          fVar17 = in_ST2;
                          fVar18 = in_ST3;
                          fVar19 = in_ST4;
                          fVar20 = in_ST5;
                          fVar14 = in_ST6;
                          if ((cVar3 == '\0') && (uStack_40._3_1_ == '\0')) {
                            bVar1 = acStack_d2e[iVar8 * 0x42 + 4];
                            puStack_30 = (undefined1 *)(uint)(byte)acStack_d2e[iVar8 * 0x42 + 1];
                            uStack_34 = (ushort)(byte)acStack_d2e[iVar8 * 0x42 + 4];
                            uStack_32 = 0;
                            local_2c = (char *)(uint)(byte)acStack_d2e[iVar8 * 0x42 + 7];
                            local_3c = 0xbe98;
                            uStack_3a = 0x50;
                            cVar3 = FUN_00508f34(local_8,local_cec,local_c);
                            if (cVar3 != '\0') {
                              bVar1 = acStack_d2e[iVar8 * 0x42 + 7];
                            }
                            uVar21 = (uint)bVar1;
                            uStack_40 = CONCAT13(1,(undefined3)uStack_40);
                            fVar15 = in_ST1;
                            fVar17 = in_ST2;
                            fVar18 = in_ST3;
                            fVar19 = in_ST4;
                            fVar20 = in_ST5;
                            fVar14 = in_ST6;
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
            puStack_30 = (undefined1 *)0x50c18b;
            iVar6 = FUN_00402c58(&DAT_0050c400,PTR_DAT_007e58ec + local_8 * 0x65);
            fVar15 = in_ST1;
            fVar17 = in_ST2;
            fVar18 = in_ST3;
            fVar19 = in_ST4;
            fVar20 = in_ST5;
            fVar14 = in_ST6;
            if (0 < iVar6) {
              puStack_30 = (undefined1 *)0x3fff;
              uStack_34 = 0;
              uStack_32 = 0x8000;
              uStack_38 = 0;
              local_3c = 0x5a;
              uStack_3a = 0;
              uStack_40 = 0x50c1ae;
              FUN_005085ac(uStack_48 >> 0x10,CONCAT22(extraout_var_29,(undefined2)uStack_48),
                           CONCAT22(extraout_var_14,uStack_4a));
              in_ST0 = (float10)CONCAT28(uStack_34,CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c)))
                       * in_ST0;
              local_3c = SUB102(in_ST0,0);
              uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
              uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
              uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
              in_ST0 = in_ST1;
              fVar15 = in_ST2;
              fVar17 = in_ST3;
              fVar18 = in_ST4;
              fVar19 = in_ST5;
              fVar20 = in_ST6;
              fVar14 = in_ST6;
            }
          }
        }
      }
switchD_0050aeed_caseD_b0:
      iVar8 = iVar8 + 1;
      in_ST1 = fVar15;
      in_ST2 = fVar17;
      in_ST3 = fVar18;
      in_ST4 = fVar19;
      in_ST5 = fVar20;
      in_ST6 = fVar14;
    } while (iVar8 != 0x1f);
    if (local_14 - 0xbU < 0x59) {
      puStack_30 = (undefined1 *)0x3ffe;
      uStack_34 = 0xa3d7;
      uStack_32 = 0xfd70;
      uStack_38 = 0xa3d70a4;
      local_d08 = local_14 - 10;
      fVar15 = (((float10)(int)local_d08 / (float10)90.0) * (float10)100.0) / (float10)2.0;
      uStack_44 = SUB104(fVar15,0);
      uStack_40 = (uint)((unkuint10)fVar15 >> 0x20);
      local_3c = (undefined2)((unkuint10)fVar15 >> 0x40);
      uStack_48 = 0x50c217;
      FUN_00434130();
      in_ST0 = (float10)CONCAT28(uStack_34,CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
               in_ST0;
      local_3c = SUB102(in_ST0,0);
      uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
      uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
      uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
    }
    else if (local_14 - 100U < 0xc9) {
      puStack_30 = (undefined1 *)0x3ffe;
      uStack_34 = 0xa3d7;
      uStack_32 = 0xfd70;
      uStack_38 = 0xa3d70a4;
      fVar15 = (float10)local_14 / (float10)2.0;
      uStack_44 = SUB104(fVar15,0);
      uStack_40 = (uint)((unkuint10)fVar15 >> 0x20);
      local_3c = (undefined2)((unkuint10)fVar15 >> 0x40);
      uStack_48 = 0x50c246;
      FUN_00434130(local_14 + -0x12d);
      in_ST0 = (float10)CONCAT28(uStack_34,CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) *
               in_ST0;
      local_3c = SUB102(in_ST0,0);
      uStack_3a = (undefined2)((unkuint10)in_ST0 >> 0x10);
      uStack_38 = (uint)((unkuint10)in_ST0 >> 0x20);
      uStack_34 = (ushort)((unkuint10)in_ST0 >> 0x40);
    }
    if ((300 < local_14) &&
       ((float10)9.0 < (float10)CONCAT28(uStack_34,CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c)))
       )) {
      local_3c = 0;
      uStack_3a = 0;
      uStack_38 = 0x90000000;
      uStack_34 = 0x4002;
    }
    if ((float10)CONCAT28(uStack_34,CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c))) < (float10)0.0
       ) {
      local_3c = 0;
      uStack_3a = 0;
      uStack_38 = 0;
      uStack_34 = 0;
    }
    if ((float10)100.0 <
        (float10)CONCAT28(uStack_34,CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c)))) {
      local_3c = 0;
      uStack_3a = 0;
      uStack_38 = 0xc8000000;
      uStack_34 = 0x4005;
    }
    if ((float10)(int)uVar21 <
        (float10)CONCAT28(uStack_34,CONCAT44(uStack_38,CONCAT22(uStack_3a,local_3c)))) {
      fVar15 = (float10)(int)uVar21;
      local_3c = SUB102(fVar15,0);
      uStack_3a = (undefined2)((unkuint10)fVar15 >> 0x10);
      uStack_38 = (uint)((unkuint10)fVar15 >> 0x20);
      uStack_34 = (ushort)((unkuint10)fVar15 >> 0x40);
    }
    puStack_30 = (undefined1 *)0x50c2d1;
    FUN_004fa3f8(local_8,&local_3c);
    puStack_30 = (undefined1 *)0x50c2d9;
    FUN_00402d64();
  }
LAB_0050c2dc:
  puVar2 = puStack_24;
  *in_FS_OFFSET = (uint)local_2c;
  puStack_24 = &LAB_0050c321;
  local_28 = (undefined1 *)0x50c2f9;
  FUN_0040529c(&local_d1c,5,puVar2);
  local_28 = (undefined1 *)0x50c309;
  FUN_0040529c(&local_d04,6);
  local_28 = (undefined1 *)0x50c311;
  FUN_00405278(&uStack_44);
  local_28 = (undefined1 *)0x50c319;
  FUN_00405278(&local_c);
  return;
}


