// function: FUN_004f4c84 @ 004f4c84
// reason: smartmontools.
// signature: undefined FUN_004f4c84()

void FUN_004f4c84(void)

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
  int iVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  int *in_FS_OFFSET;
  undefined1 uVar13;
  byte bVar14;
  float10 in_ST0;
  float10 fVar15;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  char *in_stack_00000004;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  char *local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined1 local_154 [244];
  undefined4 uStack_60;
  undefined4 uStack_5c;
  char *pcStack_58;
  char *local_54;
  char *local_50;
  char *local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  undefined4 uStack_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  char *local_2c;
  char *local_28;
  char *local_24;
  undefined1 *local_20;
  int local_c;
  int local_8;
  
  bVar14 = 0;
  local_20 = &stack0xfffffffc;
  iVar10 = 0x34;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  local_24 = &LAB_004f59a1;
  local_28 = (char *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  iVar10 = -1;
  local_2c = (char *)0x4f4cba;
  (**(code **)(**(int **)(in_stack_00000004 + -8) + 0x1c))
            (*(int **)(in_stack_00000004 + -8),&local_40);
  local_2c = (char *)0x4f4cc7;
  iVar8 = FUN_0040588c("smartctl",local_40);
  if ((iVar8 < 1) || (99 < iVar8)) {
    cVar7 = '\0';
  }
  else {
    cVar7 = '\x01';
  }
  in_stack_00000004[-1] = cVar7;
  local_8 = 0;
  uStack_3c = (char *)((uint)uStack_3c & 0xffffff);
LAB_004f5955:
  do {
    local_2c = (char *)0x4f5960;
    iVar8 = (**(code **)(**(int **)(in_stack_00000004 + -8) + 0x14))();
    puVar1 = local_20;
    if (iVar8 <= local_8) {
      *in_FS_OFFSET = (int)local_28;
      local_20 = &LAB_004f59a8;
      local_24 = (char *)0x4f5986;
      FUN_0040529c(&local_1a8,0x15,puVar1);
      local_24 = (char *)0x4f5993;
      FUN_0040529c(&local_54,6);
      local_24 = (char *)0x4f59a0;
      FUN_0040529c(&local_38,6);
      return;
    }
    if (in_stack_00000004[-1] == '\0') {
      local_2c = (char *)0x4f4d5d;
      (**(code **)(**(int **)(in_stack_00000004 + -8) + 0xc))
                (*(int **)(in_stack_00000004 + -8),local_8,&local_4c);
      local_2c = (char *)0x4f4d6a;
      iVar8 = FUN_0040588c("<!-- D",local_4c);
      if (0 < iVar8) {
        iVar10 = local_8;
      }
      local_2c = (char *)0x4f4d85;
      (**(code **)(**(int **)(in_stack_00000004 + -8) + 0xc))
                (*(int **)(in_stack_00000004 + -8),local_8,&local_50);
      local_2c = (char *)0x4f4d92;
      iVar8 = FUN_0040588c("//-->",local_50);
      if (0 < iVar8) {
        iVar10 = -1;
      }
    }
    else {
      local_2c = (char *)0x4f4d0a;
      (**(code **)(**(int **)(in_stack_00000004 + -8) + 0xc))
                (*(int **)(in_stack_00000004 + -8),local_8,&local_44);
      local_2c = (char *)0x4f4d17;
      iVar8 = FUN_0040588c("smartmontools.",local_44);
      if (0 < iVar8) {
        iVar10 = local_8;
      }
      local_2c = (char *)0x4f4d32;
      (**(code **)(**(int **)(in_stack_00000004 + -8) + 0xc))
                (*(int **)(in_stack_00000004 + -8),local_8,&local_48);
      local_2c = (char *)0x4f4d3f;
      iVar8 = FUN_0040588c("SMART READ ATTRIBUTE THRESHOLDS] DATA END",local_48);
      if (0 < iVar8) {
        iVar10 = -1;
      }
    }
    if (0 < iVar10) {
      uStack_3c._0_3_ = (uint3)(ushort)uStack_3c;
      if (in_stack_00000004[-1] == '\0') {
        local_2c = (char *)0x4f4dc5;
        (**(code **)(**(int **)(in_stack_00000004 + -8) + 0xc))
                  (*(int **)(in_stack_00000004 + -8),local_8,&local_54);
        local_2c = (char *)0x4f4dd2;
        iVar8 = FUN_0040588c("// Type=SCSI",local_54);
        if ((0 < iVar8) && (local_8 - iVar10 < 0x32)) {
          uStack_3c._0_3_ = CONCAT12(1,(ushort)uStack_3c);
        }
      }
      if (uStack_3c._2_1_ != '\0') {
        local_2c = (char *)0x4f4df7;
        FUN_00405278(&local_24);
        local_2c = (char *)0x4f4dff;
        FUN_00405278(&local_28);
        local_2c = (char *)0x4f4e07;
        FUN_00405278(&local_2c);
        if (*(int *)(in_stack_00000004 + 0x14) == 2) {
          local_2c = (char *)0x4f4e1e;
          FUN_005882d8(*(undefined4 *)(in_stack_00000004 + -0xc),&local_24);
          local_2c = (char *)0x4f4e2c;
          FUN_00588558(*(undefined4 *)(in_stack_00000004 + -0xc),&local_28);
          local_2c = (char *)0x4f4e3a;
          FUN_00588784(*(undefined4 *)(in_stack_00000004 + -0xc),&local_2c);
        }
        local_2c = in_stack_00000004;
        local_30 = in_stack_00000004;
        local_34 = (char *)0x4f4e50;
        cVar7 = FUN_004f48a0(local_8,local_24,local_28);
        if (cVar7 != '\0') {
          fVar15 = in_ST0;
          if (*(int *)(in_stack_00000004 + 0x14) == 1) {
            puVar11 = (undefined4 *)&DAT_004f5a48;
            puVar12 = (undefined4 *)(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83);
            for (iVar8 = 5; iVar8 != 0; iVar8 = iVar8 + -1) {
              *puVar12 = *puVar11;
              puVar11 = puVar11 + (uint)bVar14 * -2 + 1;
              puVar12 = puVar12 + (uint)bVar14 * -2 + 1;
            }
            *(undefined2 *)puVar12 = *(undefined2 *)puVar11;
            *(undefined *)((int)puVar12 + (uint)bVar14 * -4 + 2) =
                 *(undefined *)((int)puVar11 + (uint)bVar14 * -4 + 2);
            fVar15 = in_ST1;
            fVar2 = in_ST2;
            fVar3 = in_ST3;
            fVar4 = in_ST4;
            fVar5 = in_ST5;
            fVar6 = in_ST6;
            if (1 < *(int *)(PTR_DAT_007e5b6c + *(int *)(in_stack_00000004 + -0xc) * 0x5748 + 0x2c3c
                            )) {
              local_30 = (char *)0x4f4ec1;
              FUN_00403280(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83,
                           &DAT_004f5a60,0x82);
              fVar15 = in_ST1;
              fVar2 = in_ST2;
              fVar3 = in_ST3;
              fVar4 = in_ST4;
              fVar5 = in_ST5;
              fVar6 = in_ST6;
            }
            in_ST6 = in_ST7;
            in_ST5 = fVar6;
            in_ST4 = fVar5;
            in_ST3 = fVar4;
            in_ST2 = fVar3;
            in_ST1 = fVar2;
            *(undefined4 *)(&DAT_00c05284 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = 2;
            *(undefined4 *)(&DAT_00c05288 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = 0;
            local_30 = (char *)0x4f4f00;
            FUN_00405524(local_154,*(undefined4 *)(in_stack_00000004 + -0x610),0xff);
            local_30 = (char *)0x4f4f1c;
            FUN_004032bc(&DAT_00c0528c + *(int *)(in_stack_00000004 + -0xc) * 0xd9,local_154,200);
            local_30 = (char *)0x4f4f21;
            FUN_0040d438();
            *(double *)(&DAT_00c05355 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = (double)in_ST0;
            local_30 = (char *)0x4f4f50;
            in_ST7 = in_ST6;
            FUN_004054ec(&local_158,PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83);
            local_30 = (char *)&local_158;
            local_34 = (char *)&local_15c;
            local_38 = (char *)0x4f4f75;
            FUN_004f2504(*(undefined4 *)(in_stack_00000004 + -0xc),
                         *(undefined4 *)(in_stack_00000004 + 0x10),
                         *(undefined4 *)(in_stack_00000004 + 0xc));
            pcVar9 = local_34;
            local_34 = (char *)0x4f4f81;
            FUN_00405550(pcVar9,local_15c);
            local_34 = (char *)0x4f4f97;
            FUN_00405524(local_154,local_158,0xff);
            local_34 = (char *)0x4f4fb7;
            FUN_004032bc(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83,local_154,0x82
                        );
            *(int *)(in_stack_00000004 + -0x614) = *(int *)(in_stack_00000004 + -0x614) + 1;
            *(int *)(in_stack_00000004 + -0xc) = *(int *)(in_stack_00000004 + -0xc) + 1;
            *(int *)PTR_DAT_007e5e3c = *(int *)PTR_DAT_007e5e3c + 1;
          }
          in_ST0 = fVar15;
          if (*(int *)(in_stack_00000004 + 0x14) == 2) {
            puVar11 = (undefined4 *)&DAT_004f5a70;
            puVar12 = (undefined4 *)(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83);
            for (iVar8 = 5; iVar8 != 0; iVar8 = iVar8 + -1) {
              *puVar12 = *puVar11;
              puVar11 = puVar11 + (uint)bVar14 * -2 + 1;
              puVar12 = puVar12 + (uint)bVar14 * -2 + 1;
            }
            *(undefined2 *)puVar12 = *(undefined2 *)puVar11;
            *(undefined *)((int)puVar12 + (uint)bVar14 * -4 + 2) =
                 *(undefined *)((int)puVar11 + (uint)bVar14 * -4 + 2);
            in_ST0 = in_ST1;
            fVar2 = in_ST2;
            fVar3 = in_ST3;
            fVar4 = in_ST4;
            fVar5 = in_ST5;
            fVar6 = in_ST6;
            if (1 < *(int *)(PTR_DAT_007e5b6c + *(int *)(in_stack_00000004 + -0xc) * 0x5748 + 0x2c3c
                            )) {
              local_2c = (char *)0x4f5035;
              FUN_00403280(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83,
                           &DAT_004f5a60,0x82);
              in_ST0 = in_ST1;
              fVar2 = in_ST2;
              fVar3 = in_ST3;
              fVar4 = in_ST4;
              fVar5 = in_ST5;
              fVar6 = in_ST6;
            }
            in_ST6 = in_ST7;
            in_ST5 = fVar6;
            in_ST4 = fVar5;
            in_ST3 = fVar4;
            in_ST2 = fVar3;
            in_ST1 = fVar2;
            *(undefined4 *)(&DAT_00c05284 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = 2;
            *(undefined4 *)(&DAT_00c05288 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = 0;
            local_2c = (char *)0x4f5074;
            FUN_00405524(local_154,*(undefined4 *)(in_stack_00000004 + -0x610),0xff);
            local_2c = (char *)0x4f5090;
            FUN_004032bc(&DAT_00c0528c + *(int *)(in_stack_00000004 + -0xc) * 0xd9,local_154,200);
            local_2c = (char *)0x4f5095;
            FUN_0040d438();
            *(double *)(&DAT_00c05355 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = (double)fVar15;
            local_2c = (char *)0x4f50c4;
            in_ST7 = in_ST6;
            FUN_004054ec(&local_160,PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83);
            local_2c = (char *)&local_160;
            local_30 = (char *)&local_164;
            local_34 = (char *)0x4f50e9;
            FUN_004f2504(*(undefined4 *)(in_stack_00000004 + -0xc),
                         *(undefined4 *)(in_stack_00000004 + 0x10),
                         *(undefined4 *)(in_stack_00000004 + 0xc));
            pcVar9 = local_30;
            local_30 = (char *)0x4f50f5;
            FUN_00405550(pcVar9,local_164);
            local_30 = (char *)0x4f510b;
            FUN_00405524(local_154,local_160,0xff);
            local_30 = (char *)0x4f512b;
            FUN_004032bc(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83,local_154,0x82
                        );
            *(int *)(in_stack_00000004 + -0x614) = *(int *)(in_stack_00000004 + -0x614) + 1;
          }
          if (*(int *)(in_stack_00000004 + 0x14) == 3) {
            *(int *)(in_stack_00000004 + -0x614) = *(int *)(in_stack_00000004 + -0x614) + 1;
          }
          if (*(int *)(in_stack_00000004 + 0x14) == 4) {
            *(int *)(in_stack_00000004 + -0x614) = *(int *)(in_stack_00000004 + -0x614) + 1;
          }
        }
      }
      uStack_3c = (char *)((uint)uStack_3c & 0xffffff);
      if (in_stack_00000004[-1] == '\0') {
        local_2c = (char *)0x4f51b2;
        (**(code **)(**(int **)(in_stack_00000004 + -8) + 0xc))
                  (*(int **)(in_stack_00000004 + -8),local_8,&local_170);
        local_2c = (char *)0x4f51c3;
        FUN_0040a110(local_170,&local_16c);
        local_2c = (char *)0x4f51d3;
        iVar8 = FUN_0040588c(" // IDENTIFY",local_16c);
        if ((0 < iVar8) && (local_8 - iVar10 < 0x32)) {
          uStack_3c = (char *)CONCAT13(1,(uint3)uStack_3c);
        }
      }
      else {
        local_2c = (char *)0x4f5179;
        (**(code **)(**(int **)(in_stack_00000004 + -8) + 0xc))
                  (*(int **)(in_stack_00000004 + -8),local_8,&local_168);
        local_2c = (char *)0x4f5189;
        iVar8 = FUN_0040588c("[IDENTIFY DEVICE] DATA START",local_168);
        if ((0 < iVar8) && (local_8 - iVar10 < 0x32)) {
          uStack_3c = (char *)CONCAT13(1,(uint3)uStack_3c);
        }
      }
    }
    if (uStack_3c._3_1_ != '\0') {
      local_2c = (char *)0x1ff;
      local_28 = (char *)0x200;
      local_34 = (char *)0x4f5212;
      iVar8 = FUN_004f33d4(in_stack_00000004 + -8,local_8 + 1,in_stack_00000004 + -0x20c);
      if (iVar8 == 0x200) {
        local_34 = in_stack_00000004;
        local_38 = (char *)0x200;
        uStack_3c = (char *)0x4f5244;
        iVar8 = FUN_004f3894(local_8 + 0x20,in_stack_00000004 + -0x40c,0x1ff);
        local_38 = in_stack_00000004;
        uStack_3c = (char *)0x200;
        local_40 = (char *)0x4f526a;
        local_20 = (undefined1 *)FUN_004f3a14(local_8 + 0x40,in_stack_00000004 + -0x60c,0x1ff);
        if (in_stack_00000004[-1] == '\0') {
          in_stack_00000004[-0x20a] = '\0';
          in_stack_00000004[-0x209] = '\x01';
        }
        uStack_3c = (char *)0x4f52a0;
        FUN_005b84b4(in_stack_00000004 + -0x20c,0x1ff,&local_24);
        uStack_3c = (char *)0x4f52b5;
        FUN_005b82c4(in_stack_00000004 + -0x20c,0x1ff,&local_28);
        uStack_3c = (char *)0x4f52ca;
        FUN_005b86c4(in_stack_00000004 + -0x20c,0x1ff,&local_2c);
        uStack_3c = in_stack_00000004;
        local_40 = (char *)0x4f52dc;
        cVar7 = FUN_004f4bf4(local_24,local_28,local_2c);
        pcVar9 = uStack_3c;
        if (cVar7 != '\0') {
          uStack_3c = (char *)0x4f52ee;
          FUN_004a2b28(0,&local_178,pcVar9);
          uStack_3c = (char *)0x4f5304;
          FUN_0049d238(local_178,"lognas.txt",&local_174);
          uStack_3c = local_174;
          local_40 = "InvalidNasDrive Model: ";
          local_44 = local_24;
          local_48 = "  SN: ";
          local_4c = local_28;
          local_50 = "  FW: ";
          local_54 = local_2c;
          pcStack_58 = "  ";
          uStack_5c = *(undefined4 *)(in_stack_00000004 + -0x610);
          uStack_60 = 0x4f5341;
          FUN_00405608(&local_17c,8);
          pcVar9 = local_2c;
          local_2c = (char *)0x4f5352;
          FUN_004c67f8(local_17c,pcVar9,1000);
          local_8 = local_8 + 1;
          goto LAB_004f5955;
        }
        local_28 = *(char **)PTR_DAT_007e5e3c;
        local_40 = (char *)0x4f5370;
        pcVar9 = (char *)FUN_004f35d8(local_24,local_28,local_2c);
        if (*(int *)(in_stack_00000004 + 0x14) == 4) {
          local_40 = in_stack_00000004;
          local_44 = (char *)0x1;
          local_4c = (char *)0x4f5394;
          local_48 = pcVar9;
          FUN_004f36c4(local_24,local_28,local_2c);
          *(int *)(in_stack_00000004 + -0x614) = *(int *)(in_stack_00000004 + -0x614) + 1;
        }
        if (pcVar9 == (char *)0xffffffff) {
          if (*(int *)(in_stack_00000004 + 0x14) == 1) {
            local_2c = (char *)0x4f53c9;
            FUN_00405278(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -0xc) * 4);
            local_c = 0;
            fVar15 = in_ST0;
            in_ST0 = in_ST1;
            in_ST1 = in_ST2;
            in_ST2 = in_ST3;
            in_ST3 = in_ST4;
            in_ST4 = in_ST5;
            in_ST5 = in_ST6;
            in_ST6 = in_ST7;
            do {
              local_2c = (char *)0x4f53e6;
              FUN_00405460(&local_180,in_stack_00000004[local_c + -0x20c]);
              local_2c = (char *)0x4f5400;
              FUN_00405550(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -0xc) * 4,local_180);
              local_c = local_c + 1;
            } while (local_c != 0x200);
            local_2c = (char *)0x4f542a;
            FUN_005affe0(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -0xc) * 4,0);
            local_2c = (char *)0x4f544a;
            FUN_0057e7c4(in_stack_00000004[-0xc],
                         PTR_DAT_007e6504 + *(int *)(in_stack_00000004 + -0xc) * 0x60);
            puVar11 = (undefined4 *)(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83);
            puVar12 = puVar11 + (uint)bVar14 * -2 + 1;
            *puVar11 = 0x4e4f4e11;
            puVar11 = puVar12 + (uint)bVar14 * -2 + 1;
            pcVar9 = "NONE - NAS Detect" + (uint)bVar14 * -8 + (uint)bVar14 * -8 + 7;
            *puVar12 = *(undefined4 *)("NONE - NAS Detect" + (uint)bVar14 * -8 + 3);
            *puVar11 = *(undefined4 *)pcVar9;
            puVar11[(uint)bVar14 * -2 + 1] = *(undefined4 *)(pcVar9 + ((uint)bVar14 * -2 + 1) * 4);
            *(undefined2 *)(puVar11 + (uint)bVar14 * -2 + 1 + (uint)bVar14 * -2 + 1) =
                 *(undefined2 *)(pcVar9 + ((uint)bVar14 * -2 + 1) * 4 + ((uint)bVar14 * -2 + 1) * 4)
            ;
            if ((iVar8 == 0x200) && (local_20 == (undefined1 *)0x200)) {
              local_2c = (char *)0x1ff;
              local_30 = *(char **)(in_stack_00000004 + -0xc);
              local_34 = (char *)0x4f54a1;
              FUN_00537d38(in_stack_00000004 + -0x40c,0x1ff,in_stack_00000004 + -0x60c);
            }
            if (PTR_DAT_007e61ac[*(int *)(in_stack_00000004 + -0xc) * 0xca2] != '\0') {
              local_2c = (char *)0x4f54d6;
              FUN_00403280(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83,
                           &DAT_004f5a60,0x82);
            }
            *(undefined4 *)(&DAT_00c05284 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = 1;
            *(undefined4 *)(&DAT_00c05288 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = 0;
            local_2c = (char *)0x4f5515;
            FUN_00405524(local_154,*(undefined4 *)(in_stack_00000004 + -0x610),0xff);
            local_2c = (char *)0x4f5531;
            FUN_004032bc(&DAT_00c0528c + *(int *)(in_stack_00000004 + -0xc) * 0xd9,local_154,200);
            local_2c = (char *)0x4f5536;
            FUN_0040d438();
            *(double *)(&DAT_00c05355 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = (double)fVar15;
            local_2c = (char *)0x4f5565;
            in_ST7 = in_ST6;
            FUN_004054ec(&local_184,PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83);
            local_2c = (char *)&local_184;
            local_30 = (char *)&local_188;
            local_34 = (char *)0x4f558a;
            FUN_004f2504(*(undefined4 *)(in_stack_00000004 + -0xc),
                         *(undefined4 *)(in_stack_00000004 + 0x10),
                         *(undefined4 *)(in_stack_00000004 + 0xc));
            pcVar9 = local_30;
            local_30 = (char *)0x4f5596;
            FUN_00405550(pcVar9,local_188);
            local_30 = (char *)0x4f55ac;
            FUN_00405524(local_154,local_184,0xff);
            local_30 = (char *)0x4f55cc;
            FUN_004032bc(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83,local_154,0x82
                        );
            *(int *)(in_stack_00000004 + -0x614) = *(int *)(in_stack_00000004 + -0x614) + 1;
            *(int *)(in_stack_00000004 + -0xc) = *(int *)(in_stack_00000004 + -0xc) + 1;
            *(int *)PTR_DAT_007e5e3c = *(int *)PTR_DAT_007e5e3c + 1;
          }
          if (*(int *)(in_stack_00000004 + 0x14) == 3) {
            *(int *)(in_stack_00000004 + -0x614) = *(int *)(in_stack_00000004 + -0x614) + 1;
          }
        }
        else if (((*(int *)(in_stack_00000004 + 0x14) == 2) ||
                 (*(int *)(in_stack_00000004 + 0x14) == 3)) &&
                (uVar13 = *(char **)(in_stack_00000004 + -0xc) == pcVar9, (bool)uVar13)) {
          local_2c = (char *)0x4f5630;
          FUN_005882d8(*(undefined4 *)(in_stack_00000004 + -0xc),&local_30);
          local_2c = (char *)0x4f563e;
          FUN_00588558(*(undefined4 *)(in_stack_00000004 + -0xc),&local_34);
          local_2c = (char *)0x4f564c;
          FUN_00588784(*(undefined4 *)(in_stack_00000004 + -0xc),&local_38);
          local_2c = (char *)0x4f565d;
          FUN_0040a854(*(undefined4 *)(in_stack_00000004 + -0xc),&local_190);
          local_2c = (char *)0x4f5673;
          FUN_00405594(&local_18c,"Update ",local_190);
          local_2c = "hT[O";
          FUN_004c6aec(local_18c);
          local_2c = "Chk: ";
          local_34 = " - ";
          local_38 = local_24;
          uStack_3c = (char *)0x4f569e;
          FUN_00405608(&local_194,4);
          uStack_3c = "hT[O";
          FUN_004c6aec(local_194);
          uStack_3c = "Chk: ";
          local_40 = local_34;
          local_44 = " - ";
          local_48 = local_28;
          local_4c = (char *)0x4f56c9;
          FUN_00405608(&local_198,4);
          local_4c = "hT[O";
          FUN_004c6aec(local_198);
          local_4c = "Chk: ";
          local_50 = local_38;
          local_54 = " - ";
          pcStack_58 = local_2c;
          uStack_5c = 0x4f56f4;
          FUN_00405608(&local_19c,4);
          local_2c = (char *)0x4f56ff;
          FUN_004c6aec(local_19c);
          local_2c = (char *)0x4f570a;
          FUN_00405694(local_24,local_30);
          if ((bool)uVar13) {
            local_2c = (char *)0x4f571b;
            FUN_00405694(local_28,local_34);
            pcVar9 = local_2c;
            if ((bool)uVar13) {
              local_2c = (char *)0x4f572c;
              FUN_00405694(pcVar9,local_38);
              if ((bool)uVar13) {
                local_2c = (char *)0x4f5746;
                FUN_00405278(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -0xc) * 4);
                local_c = 0;
                fVar15 = in_ST0;
                in_ST0 = in_ST1;
                in_ST1 = in_ST2;
                in_ST2 = in_ST3;
                in_ST3 = in_ST4;
                in_ST4 = in_ST5;
                in_ST5 = in_ST6;
                in_ST6 = in_ST7;
                do {
                  local_2c = (char *)0x4f5763;
                  FUN_00405460(&local_1a0,in_stack_00000004[local_c + -0x20c]);
                  local_2c = (char *)0x4f577d;
                  FUN_00405550(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -0xc) * 4,local_1a0);
                  local_c = local_c + 1;
                } while (local_c != 0x200);
                local_2c = (char *)0x4f57a7;
                FUN_005affe0(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -0xc) * 4,0);
                local_2c = (char *)0x4f57c7;
                FUN_0057e7c4(in_stack_00000004[-0xc],
                             PTR_DAT_007e6504 + *(int *)(in_stack_00000004 + -0xc) * 0x60);
                puVar11 = (undefined4 *)
                          (PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83);
                puVar12 = puVar11 + (uint)bVar14 * -2 + 1;
                *puVar11 = 0x4e4f4e11;
                puVar11 = puVar12 + (uint)bVar14 * -2 + 1;
                pcVar9 = "NONE - NAS Update" + (uint)bVar14 * -8 + (uint)bVar14 * -8 + 7;
                *puVar12 = *(undefined4 *)("NONE - NAS Update" + (uint)bVar14 * -8 + 3);
                *puVar11 = *(undefined4 *)pcVar9;
                puVar11[(uint)bVar14 * -2 + 1] =
                     *(undefined4 *)(pcVar9 + ((uint)bVar14 * -2 + 1) * 4);
                *(undefined2 *)(puVar11 + (uint)bVar14 * -2 + 1 + (uint)bVar14 * -2 + 1) =
                     *(undefined2 *)
                      (pcVar9 + ((uint)bVar14 * -2 + 1) * 4 + ((uint)bVar14 * -2 + 1) * 4);
                if ((iVar8 == 0x200) && (local_20 == (undefined1 *)0x200)) {
                  local_2c = (char *)0x1ff;
                  local_24 = *(char **)(in_stack_00000004 + -0xc);
                  local_34 = (char *)0x4f581e;
                  FUN_00537d38(in_stack_00000004 + -0x40c,0x1ff,in_stack_00000004 + -0x60c);
                }
                if (PTR_DAT_007e61ac[*(int *)(in_stack_00000004 + -0xc) * 0xca2] != '\0') {
                  local_28 = (char *)0x4f5853;
                  FUN_00403280(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83,
                               &DAT_004f5a60,0x82);
                }
                *(undefined4 *)(&DAT_00c05284 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = 1;
                *(undefined4 *)(&DAT_00c05288 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) = 0;
                local_28 = (char *)0x4f5892;
                FUN_00405524(local_154,*(undefined4 *)(in_stack_00000004 + -0x610),0xff);
                local_28 = (char *)0x4f58ae;
                FUN_004032bc(&DAT_00c0528c + *(int *)(in_stack_00000004 + -0xc) * 0xd9,local_154,200
                            );
                local_28 = (char *)0x4f58b3;
                FUN_0040d438();
                *(double *)(&DAT_00c05355 + *(int *)(in_stack_00000004 + -0xc) * 0xd9) =
                     (double)fVar15;
                local_28 = (char *)0x4f58e2;
                in_ST7 = in_ST6;
                FUN_004054ec(&local_1a4,PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83
                            );
                local_28 = (char *)&local_1a4;
                local_2c = (char *)&local_1a8;
                local_30 = (char *)0x4f5907;
                FUN_004f2504(*(undefined4 *)(in_stack_00000004 + -0xc),
                             *(undefined4 *)(in_stack_00000004 + 0x10),
                             *(undefined4 *)(in_stack_00000004 + 0xc));
                pcVar9 = local_2c;
                local_2c = (char *)0x4f5913;
                FUN_00405550(pcVar9,local_1a8);
                local_2c = (char *)0x4f5929;
                FUN_00405524(local_154,local_1a4,0xff);
                local_2c = (char *)0x4f5949;
                FUN_004032bc(PTR_DAT_007e630c + *(int *)(in_stack_00000004 + -0xc) * 0x83,local_154,
                             0x82);
                *(int *)(in_stack_00000004 + -0x614) = *(int *)(in_stack_00000004 + -0x614) + 1;
              }
            }
          }
        }
      }
    }
    local_8 = local_8 + 1;
  } while( true );
}


