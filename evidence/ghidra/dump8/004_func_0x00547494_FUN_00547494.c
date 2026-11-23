// function: FUN_00547494 @ 00547494
// reason: func_0x00547494
// signature: undefined FUN_00547494()

void FUN_00547494(undefined4 param_1,undefined1 *param_2,undefined4 param_3,undefined1 param_4,
                 undefined1 param_5)

{
  char *pcVar1;
  byte ***pppbVar2;
  char **ppcVar3;
  undefined1 *puVar4;
  char cVar5;
  byte bVar6;
  undefined2 uVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar12;
  byte bVar13;
  float10 in_ST0;
  undefined4 local_38c;
  undefined4 local_388;
  undefined1 local_384 [108];
  undefined1 local_318;
  undefined1 local_317;
  undefined1 local_314 [104];
  undefined1 local_2ac [104];
  undefined1 *local_244;
  undefined1 *local_240;
  undefined4 local_23c;
  byte *local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 local_228;
  byte *local_224;
  undefined1 local_220 [256];
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  byte **local_114;
  undefined4 local_110;
  undefined4 local_10c;
  char **local_108;
  byte ***local_104;
  byte **local_100;
  byte **local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined1 *local_a8;
  undefined1 *local_a4;
  undefined1 *local_a0;
  undefined1 *local_9c;
  undefined1 *local_98;
  undefined1 *local_94;
  undefined1 *local_90;
  undefined1 *local_8c;
  undefined1 *local_88;
  undefined1 *local_84;
  undefined1 *local_80;
  undefined1 *local_7c;
  undefined1 *local_78;
  undefined1 *local_74;
  undefined1 *local_70;
  undefined1 *local_6c;
  undefined1 *local_68;
  undefined *local_64;
  undefined1 *local_60;
  undefined1 ***local_5c;
  undefined4 uStack_58;
  byte **local_54;
  byte ***local_50;
  char *local_4c;
  byte **local_48;
  byte ***local_44;
  byte **local_40;
  byte **local_3c;
  byte ***local_38;
  char *local_34;
  byte ***local_30;
  undefined4 local_2c;
  undefined1 *local_28;
  char **local_24;
  undefined1 *local_14;
  undefined1 *local_10;
  byte **local_c;
  undefined1 *local_8;
  
  bVar13 = 0;
  local_14 = (undefined1 *)0x70;
  do {
    local_c = (byte **)0x0;
    local_14 = local_14 + -1;
  } while (local_14 != (undefined1 *)0x0);
  LOCK();
  UNLOCK();
  local_28 = (undefined1 *)0x0;
  local_24 = (char **)0x5474bc;
  local_8 = local_14;
  FUN_00405738(param_1);
  local_24 = (char **)0x5474c4;
  FUN_00405738(param_2);
  local_28 = &LAB_0054872c;
  *in_FS_OFFSET = &local_2c;
  local_2c = 0;
  local_30 = (byte ***)0x5474df;
  local_24 = (char **)&stack0xfffffffc;
  FUN_00405278(&local_4c);
  local_30 = (byte ***)0x5474e7;
  FUN_00405278(&local_50);
  local_30 = (byte ***)0x5474ef;
  FUN_00405278(&local_54);
  local_10 = (undefined1 *)0xffffffff;
  local_30 = (byte ***)0x547500;
  iVar8 = (**(code **)(*DAT_00c6acac + 0x14))();
  puVar4 = (undefined1 *)(iVar8 + -1);
  if (-1 < iVar8 + -1) {
    do {
      local_8 = puVar4;
      local_30 = (byte ***)0x54751d;
      (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_68);
      local_30 = (byte ***)0x54752a;
      iVar8 = FUN_0040588c(": Physical Drive Status",local_68);
      if (0 < iVar8) {
        local_30 = (byte ***)0x547542;
        (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_6c);
        local_30 = (byte ***)0x54754f;
        local_30 = (byte ***)FUN_0040588c("in slot",local_6c);
        if (local_30 == (byte ***)0x0) {
          local_30 = (byte ***)0x547568;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_74);
          local_30 = (byte ***)0x547573;
          FUN_0040a110(local_74,&local_70);
          local_30 = (byte ***)0x547580;
          local_30 = (byte ***)FUN_0040588c("EMBEDDED SLOT",local_70);
        }
        if (0 < (int)local_30) {
          local_30 = &local_40;
          local_34 = (char *)0x5475a1;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_78);
          local_34 = (char *)0x5475a9;
          local_34 = (char *)FUN_00405548(local_78);
          local_38 = (byte ***)0x5475ba;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_7c);
          pcVar1 = local_34;
          local_34 = (char *)0x5475c9;
          FUN_004057a8(local_7c,local_30 + 2,pcVar1);
          local_30 = (byte ***)0x5475d6;
          iVar8 = FUN_0040588c(&DAT_00548790,local_40);
          if (0 < iVar8) {
            local_30 = (byte ***)0x5475e7;
            uVar9 = FUN_00405548(local_40);
            pppbVar2 = local_30;
            local_30 = (byte ***)0x5475f4;
            FUN_004057e8(&local_40,pppbVar2,uVar9);
          }
          local_30 = (byte ***)0x5475ff;
          FUN_0040a360(local_40,&local_80);
          local_30 = (byte ***)0x54760a;
          FUN_00405310(&local_40,local_80);
          local_30 = (byte ***)0x54761d;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_88);
          local_30 = (byte ***)0x54762b;
          FUN_0040a110(local_88,&local_84);
          local_30 = (byte ***)0x547638;
          iVar8 = FUN_0040588c("EMBEDDED SLOT",local_84);
          uVar12 = iVar8 == 0;
          if (0 < iVar8) {
            local_30 = (byte ***)0x547649;
            FUN_00405310(&local_40,&DAT_0054879c);
          }
          local_30 = (byte ***)0x547654;
          FUN_00405694(local_40,local_24);
          if ((bool)uVar12) {
            local_30 = (byte ***)0x547661;
            cVar5 = FUN_00545d60(param_2,local_8);
            if (cVar5 != '\0') {
              local_10 = local_8;
              break;
            }
            local_30 = (byte ***)0x54767a;
            iVar8 = FUN_0040588c(&DAT_005487a8,param_2);
            if (0 < iVar8) {
              local_34 = (char *)0x54768d;
              local_30 = (byte ***)&stack0xfffffffc;
              FUN_0049e1a8(param_2,&local_8c);
              local_34 = (char *)0x54769b;
              cVar5 = FUN_005472fc(local_8c,local_8);
              if (cVar5 != '\0') {
                local_10 = local_8;
                break;
              }
            }
          }
        }
      }
      local_8 = local_8 + -1;
      puVar4 = local_8;
    } while (local_8 != (undefined1 *)0xffffffff);
  }
  if (-1 < (int)local_10) {
    local_30 = (byte ***)0x5476c7;
    FUN_00405278(&local_14);
    local_30 = (byte ***)0x5476cf;
    FUN_00405278(&stack0xffffffe8);
    local_30 = (byte ***)0x5476d7;
    FUN_00405278(&stack0xffffffe4);
    local_30 = (byte ***)0x5476df;
    FUN_00405278(&local_44);
    local_34 = (char *)0x5476eb;
    local_30 = (byte ***)&stack0xfffffffc;
    FUN_00546d50(local_10,&local_44);
    local_30 = (byte ***)0x5476f4;
    FUN_00405278(&local_48);
    uStack_58 = (char *)((uint)uStack_58 & 0xffffff);
    local_30 = (byte ***)0x54770d;
    FUN_0040a968(DAT_007dd43c,8,&local_90);
    local_30 = (byte ***)0x547720;
    FUN_00405594(&local_c,"FF_0000=00_",local_90);
    local_30 = (byte ***)(local_10 + 1);
    local_34 = (char *)0x54772f;
    iVar8 = (**(code **)(*DAT_00c6acac + 0x14))();
    if ((int)local_30 <= iVar8 + -1) {
      local_64 = (undefined *)(((iVar8 + -1) - (int)local_30) + 1);
      local_8 = (undefined1 *)local_30;
      do {
        local_30 = (byte ***)0x547753;
        (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_94);
        local_30 = (byte ***)0x547763;
        iVar8 = FUN_0040588c("Drive Model",local_94);
        if (0 < iVar8) {
          local_30 = (byte ***)0x54777a;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_98);
          local_30 = (byte ***)0x54778a;
          FUN_00543db4(local_98,1,&local_14);
        }
        local_30 = (byte ***)0x54779d;
        (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_9c);
        local_30 = (byte ***)0x5477ad;
        iVar8 = FUN_0040588c("Drive Serial Number",local_9c);
        if (0 < iVar8) {
          local_30 = (byte ***)0x5477c4;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_a0);
          local_30 = (byte ***)0x5477d4;
          FUN_00543db4(local_a0,1,&stack0xffffffe8);
        }
        local_30 = (byte ***)0x5477e7;
        (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_a4);
        local_30 = (byte ***)0x5477f7;
        iVar8 = FUN_0040588c("Drive Firmware Revision",local_a4);
        if (0 < iVar8) {
          local_30 = (byte ***)0x54780e;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_a8);
          local_30 = (byte ***)0x54781e;
          FUN_00543db4(local_a8,1,&stack0xffffffe4);
        }
        local_34 = (char *)0x0;
        local_38 = (byte ***)0x547830;
        local_30 = (byte ***)&stack0xfffffffc;
        FUN_00546558(0,"Last Failure Reason",&local_44);
        local_38 = (byte ***)0x1;
        local_3c = (byte **)0x547843;
        local_34 = &stack0xfffffffc;
        FUN_00546558(0,"More Device Flags",&local_44);
        local_3c = (byte **)0x1;
        local_40 = (byte **)0x547856;
        local_38 = (byte ***)&stack0xfffffffc;
        FUN_00546558(0,&DAT_00548854,&local_44);
        local_40 = (byte **)0x1;
        local_44 = (byte ***)0x547869;
        local_3c = (byte **)&stack0xfffffffc;
        FUN_00546558(0,"Device Type",&local_44);
        local_44 = (byte ***)0x1;
        local_48 = (byte **)0x54787c;
        local_40 = (byte **)&stack0xfffffffc;
        FUN_00546558(0,&DAT_00548874,&local_44);
        local_48 = (byte **)0x1;
        local_4c = "YUj";
        local_44 = (byte ***)&stack0xfffffffc;
        FUN_00546558(0,"Block Size",&local_44);
        local_4c = (char *)0x0;
        local_50 = (byte ***)0x5478a2;
        local_48 = (byte **)&stack0xfffffffc;
        FUN_00546558(0,"Total Blocks",&local_44);
        local_50 = (byte ***)0x1;
        local_54 = (byte **)0x5478b8;
        local_4c = &stack0xfffffffc;
        FUN_00546558("FF_0001","Current Temperature",&local_44);
        local_54 = (byte **)0x1;
        uStack_58 = (char *)0x5478ce;
        local_50 = (byte ***)&stack0xfffffffc;
        FUN_00546558("FF_0002","Temperature Threshold",&local_44);
        uStack_58 = (char *)0x1;
        local_5c = (undefined1 ***)0x5478e4;
        local_54 = (byte **)&stack0xfffffffc;
        FUN_00546558("FF_0003","Maximum Temperature",&local_44);
        local_5c = (undefined1 ***)0x1;
        local_60 = (undefined1 *)0x5478fa;
        uStack_58 = &stack0xfffffffc;
        FUN_00546558("FF_0004","Power On Hours",&local_44);
        local_60 = (undefined1 *)0x1;
        local_64 = (undefined *)0x547910;
        local_5c = (undefined1 ***)&stack0xfffffffc;
        FUN_00546558("FF_0005","Percent Endurance Used",&local_44);
        local_64 = (undefined *)0x1;
        local_68 = (undefined1 *)0x547926;
        local_60 = &stack0xfffffffc;
        FUN_00546558("FF_0006","Utilization",&local_44);
        local_68 = (undefined1 *)0x1;
        local_6c = (undefined *)0x54793c;
        local_64 = &stack0xfffffffc;
        FUN_00546558("FF_0008","Remaining Days Until Wearout",&local_44);
        local_68 = (undefined1 *)0x547950;
        (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_ac);
        local_68 = (undefined1 *)0x547960;
        iVar8 = FUN_0040588c("Monitor and Performance Statistics",local_ac);
        if (0 < iVar8) {
          local_68 = (undefined1 *)0x547977;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_b4);
          local_68 = (undefined1 *)0x547988;
          FUN_0040a110(local_b4,&local_b0);
          local_68 = (undefined1 *)0x547998;
          iVar8 = FUN_0040588c("FACTORY",local_b0);
          uStack_58 = (char *)CONCAT13(0 < iVar8,(undefined3)uStack_58);
        }
        if (uStack_58._3_1_ != '\0') {
          local_6c = (undefined1 *)0x1;
          local_70 = (undefined1 *)0x5479bd;
          local_68 = &stack0xfffffffc;
          FUN_00546558("FF_0010","Reference Time",&local_48);
          local_70 = (undefined1 *)0x1;
          local_74 = (undefined1 *)0x5479d3;
          local_6c = &stack0xfffffffc;
          FUN_00546558("FF_0011","Read Errors Hard",&local_48);
          local_74 = (undefined1 *)0x1;
          local_78 = (undefined1 *)0x5479e9;
          local_70 = &stack0xfffffffc;
          FUN_00546558("FF_0012","Write Errors Hard",&local_48);
          local_78 = (undefined1 *)0x1;
          local_7c = (undefined1 *)0x5479ff;
          local_74 = &stack0xfffffffc;
          FUN_00546558("FF_0013","Seek Errors",&local_48);
          local_7c = (undefined1 *)0x1;
          local_80 = (undefined1 *)0x547a15;
          local_78 = &stack0xfffffffc;
          FUN_00546558("FF_0014","Reallocated Sectors",&local_48);
          local_80 = (undefined1 *)0x1;
          local_84 = (undefined1 *)0x547a2b;
          local_7c = &stack0xfffffffc;
          FUN_00546558("FF_0015","DRQ Time Outs",&local_48);
          local_84 = (undefined1 *)0x1;
          local_88 = (undefined1 *)0x547a41;
          local_80 = &stack0xfffffffc;
          FUN_00546558("FF_0016","Other Time Outs",&local_48);
          local_88 = (undefined1 *)0x1;
          local_8c = (undefined1 *)0x547a57;
          local_84 = &stack0xfffffffc;
          FUN_00546558("FF_0017","Spin Retries",&local_48);
          local_8c = (undefined1 *)0x1;
          local_90 = (undefined1 *)0x547a6d;
          local_88 = &stack0xfffffffc;
          FUN_00546558("FF_0018","Format Errors",&local_48);
          local_90 = (undefined1 *)0x1;
          local_94 = (undefined1 *)0x547a83;
          local_8c = &stack0xfffffffc;
          FUN_00546558("FF_0019","Self Test Failures",&local_48);
          local_94 = (undefined1 *)0x1;
          local_98 = (undefined1 *)0x547a99;
          local_90 = &stack0xfffffffc;
          FUN_00546558("FF_001A","Bus Faults",&local_48);
          local_98 = (undefined1 *)0x1;
          local_9c = (undefined1 *)0x547aaf;
          local_94 = &stack0xfffffffc;
          FUN_00546558("FF_001B","Hot Plug Count",&local_48);
          local_9c = (undefined1 *)0x1;
          local_a0 = (undefined1 *)0x547ac5;
          local_98 = &stack0xfffffffc;
          FUN_00546558("FF_001C","Media Failures",&local_48);
          local_a0 = (undefined1 *)0x1;
          local_a4 = (undefined1 *)0x547adb;
          local_9c = &stack0xfffffffc;
          FUN_00546558("FF_001D","Hardware Errors",&local_48);
          local_a4 = (undefined1 *)0x1;
          local_a8 = (undefined1 *)0x547af1;
          local_a0 = &stack0xfffffffc;
          FUN_00546558("FF_001E","Aborted Command Failures",&local_48);
          local_a8 = (undefined1 *)0x1;
          local_ac = 0x547b07;
          local_a4 = &stack0xfffffffc;
          FUN_00546558("FF_001F","Spin Up Failures",&local_48);
          local_ac = 1;
          local_b0 = 0x547b1d;
          local_a8 = &stack0xfffffffc;
          FUN_00546558("FF_0020","Predictive Failure Errors",&local_48);
          local_ac = 0x547b31;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_b8);
          local_ac = 0x547b41;
          iVar8 = FUN_0040588c("Drive Rebuild Count",local_b8);
          if (0 < iVar8) {
            local_ac = 0x547b58;
            (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_c0);
            local_ac = 0x547b6b;
            FUN_00543db4(local_c0,1,&local_bc);
            local_ac = 0x547b79;
            FUN_0040a110(local_bc,&local_54);
          }
          local_ac = 0x547b8c;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_c4);
          local_ac = 0x547b9c;
          iVar8 = FUN_0040588c("Sectors Read",local_c4);
          if (0 < iVar8) {
            local_ac = 0x547bb3;
            (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_cc);
            local_ac = 0x547bc6;
            FUN_00543db4(local_cc,1,&local_c8);
            local_ac = 0x547bd4;
            FUN_0040a110(local_c8,&local_4c);
          }
          local_ac = 0x547be7;
          (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_d0);
          local_68 = (undefined1 *)0x547bf7;
          iVar8 = FUN_0040588c("Sectors Written",local_d0);
          if (0 < iVar8) {
            local_68 = (undefined1 *)0x547c0e;
            (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_d8);
            local_68 = (undefined1 *)0x547c21;
            FUN_00543db4(local_d8,1,&local_d4);
            local_68 = (undefined1 *)0x547c2f;
            FUN_0040a110(local_d4,&local_50);
          }
        }
        local_68 = (undefined1 *)0x547c42;
        (**(code **)(*DAT_00c6acac + 0xc))(DAT_00c6acac,local_8,&local_dc);
        local_30 = (byte ***)0x547c52;
        iVar8 = FUN_0040588c(": Physical Drive Status",local_dc);
        if (0 < iVar8) break;
        local_8 = local_8 + 1;
        local_64 = local_64 + -1;
      } while (local_64 != (undefined *)0x0);
    }
    local_30 = (byte ***)0x547c6a;
    iVar8 = FUN_00405548(local_14);
    if (iVar8 != 0) {
      local_30 = (byte ***)0x547c7a;
      iVar8 = FUN_00405548(unaff_EBX);
      uVar12 = iVar8 == 0;
      if (!(bool)uVar12) {
        local_30 = (byte ***)0x547c90;
        FUN_0040a110(local_14,&local_e0);
        local_30 = (byte ***)0x547ca0;
        FUN_00405694(local_e0,"EMPTY");
        if ((bool)uVar12) {
          local_30 = (byte ***)0x547cb0;
          FUN_0040a110(unaff_EBX,&local_e4);
          local_30 = (byte ***)0x547cc0;
          FUN_00405694(local_e4,"EMPTY");
          if ((bool)uVar12) {
            local_30 = (byte ***)0x547cd0;
            FUN_0040a110(unaff_ESI,&local_e8);
            local_30 = (byte ***)0x547ce0;
            FUN_00405694(local_e8,"EMPTY");
            if ((bool)uVar12) {
              local_34 = (char *)0x547ce8;
              local_30 = (byte ***)&stack0xfffffffc;
              FUN_005468e8();
              local_30 = (byte ***)0x547cf1;
              iVar8 = FUN_00405548(local_14);
              if (iVar8 == 0) goto LAB_005486bf;
              local_30 = (byte ***)0x547d01;
              iVar8 = FUN_00405548(unaff_EBX);
              if (iVar8 == 0) goto LAB_005486bf;
            }
          }
        }
        local_30 = (byte ***)0x547d11;
        iVar8 = FUN_00405548(local_c);
        if (0 < iVar8) {
          local_30 = (byte ***)0x547d21;
          iVar8 = FUN_00405548(local_4c);
          if (iVar8 == 0x12) {
            local_30 = (byte ***)0x547d32;
            iVar8 = FUN_00405548(local_50);
            uVar12 = iVar8 == 0x12;
            if ((bool)uVar12) {
              local_30 = (byte ***)&local_ec;
              local_34 = (char *)0x547d54;
              FUN_004057a8(local_4c,1,2);
              local_30 = (byte ***)0x547d64;
              FUN_00405694(local_ec,&DAT_00548d50);
              if ((bool)uVar12) {
                local_30 = (byte ***)&local_f0;
                local_34 = (char *)0x547d83;
                FUN_004057a8(local_50,1,2);
                local_30 = (byte ***)0x547d93;
                FUN_00405694(local_f0,&DAT_00548d50);
                if ((bool)uVar12) {
                  local_30 = (byte ***)&local_f4;
                  local_34 = (char *)0x547db2;
                  FUN_004057a8(local_4c,3,0x10);
                  local_30 = (byte ***)0x547dbd;
                  cVar5 = FUN_004a00e0(local_f4);
                  if (cVar5 != '\0') {
                    local_30 = (byte ***)&local_f8;
                    local_34 = (char *)0x547dde;
                    FUN_004057a8(local_50,3,0x10);
                    local_30 = (byte ***)0x547de9;
                    cVar5 = FUN_004a00e0(local_f8);
                    if (cVar5 != '\0') {
                      local_30 = (byte ***)local_c;
                      local_34 = ",FF_0030=00_";
                      local_38 = &local_fc;
                      local_3c = (byte **)0x547e12;
                      FUN_004057a8(local_4c,0xb,8);
                      local_38 = (byte ***)local_fc;
                      local_3c = (byte **)0x547e25;
                      FUN_00405608(&local_c,3);
                      local_3c = local_c;
                      local_40 = (byte **)0x548d74;
                      local_44 = &local_100;
                      local_48 = (byte **)0x547e46;
                      FUN_004057a8(local_4c,3,8);
                      local_44 = (byte ***)local_100;
                      local_48 = (byte **)0x547e59;
                      FUN_00405608(&local_c,3);
                      local_48 = local_c;
                      local_4c = ",FF_0038=00_";
                      local_50 = (byte ***)&local_104;
                      local_54 = (byte **)0x547e7a;
                      FUN_004057a8(local_50,0xb,8);
                      local_50 = local_104;
                      local_54 = (byte **)0x547e8d;
                      FUN_00405608(&local_c,3);
                      local_54 = local_c;
                      uStack_58 = ",FF_0039=00_";
                      local_5c = &local_108;
                      local_60 = (undefined1 *)0x547eae;
                      FUN_004057a8(local_50,3,8);
                      local_5c = (undefined1 ***)local_108;
                      local_60 = (undefined1 *)0x547ec1;
                      FUN_00405608(&local_c,3);
                    }
                  }
                }
              }
            }
          }
          if ((byte ***)local_54 != (byte ***)0x0) {
            local_30 = (byte ***)0x547ed8;
            iVar8 = FUN_0040588c(&DAT_00548dbc,local_54);
            if (0 < iVar8) {
              local_30 = (byte ***)&local_110;
              local_34 = (char *)0x547ef0;
              iVar8 = FUN_0040588c(&DAT_00548dbc,local_54);
              local_34 = (char *)0x547f00;
              FUN_004057a8(local_54,1,iVar8 + -1);
              local_30 = (byte ***)0x547f11;
              FUN_0040a360(local_110,&local_10c);
              local_30 = (byte ***)0x547f1f;
              FUN_00405310(&local_54,local_10c);
            }
            local_30 = (byte ***)0x547f2a;
            local_8 = (undefined1 *)FUN_0040a9fc(local_54,0xffffffff);
            if (0xffff < (int)local_8) {
              local_8 = (undefined1 *)0xffff;
            }
            if ((-1 < (int)local_8) && ((int)local_8 < 0x10000)) {
              local_30 = (byte ***)local_c;
              local_34 = ",FF_0040=00_";
              local_38 = (byte ***)0x547f67;
              FUN_0040a968(local_8,4,&local_114);
              local_38 = (byte ***)local_114;
              local_3c = (byte **)0x547f7a;
              FUN_00405608(&local_c,3);
            }
          }
        }
        if (-1 < *(int *)PTR_DAT_007e5e3c) {
          local_64 = (undefined *)(*(int *)PTR_DAT_007e5e3c + 1);
          local_8 = (undefined1 *)0x0;
          do {
            if ((PTR_DAT_007e5b60[(int)local_8] != '\0') &&
               (uVar12 = local_8 == local_28, !(bool)uVar12)) {
              local_30 = (byte ***)0x547fb8;
              FUN_005882d8(local_8,&local_118);
              local_30 = (byte ***)0x547fc6;
              FUN_00405694(local_118,local_14);
              if ((bool)uVar12) {
                local_30 = (byte ***)0x547fd6;
                FUN_00588784(local_8,&local_11c);
                local_30 = (byte ***)0x547fe4;
                FUN_00405694(local_11c,unaff_ESI);
                if ((bool)uVar12) {
                  local_30 = (byte ***)0x547ff4;
                  FUN_00588558(local_8,&local_120);
                  local_30 = (byte ***)0x548002;
                  FUN_00405694(local_120,unaff_EBX);
                  if ((bool)uVar12) goto LAB_005486bf;
                }
              }
            }
            local_8 = local_8 + 1;
            local_64 = local_64 + -1;
          } while (local_64 != (undefined *)0x0);
        }
        local_30 = (byte ***)0x548027;
        FUN_0058933c(PTR_DAT_007e5b6c + (int)local_28 * 0x5748,0);
        PTR_DAT_007e5b60[(int)local_28] = 1;
        puVar10 = (undefined4 *)(PTR_DAT_007e61ac + (int)local_28 * 0xca2 + 0xc6d);
        *puVar10 = 0x53435304;
        *(undefined1 *)(puVar10 + (uint)bVar13 * -2 + 1) = (&DAT_00548ddc)[(uint)bVar13 * -8];
        local_30 = local_44;
        local_34 = &DAT_00548de8;
        local_38 = (byte ***)local_48;
        local_3c = (byte **)&DAT_00548df4;
        local_40 = (byte **)0x54806b;
        FUN_00405608(&local_44,4);
        local_40 = (byte **)local_44;
        local_44 = (byte ***)0x5480a1;
        FUN_004a1378(PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x5358,1000,
                     PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x5744);
        local_44 = (byte ***)0x5480b4;
        FUN_00405524(local_220,local_14,0xff);
        local_44 = (byte ***)0x5480d1;
        FUN_004032bc(PTR_DAT_007e5b6c + (int)local_28 * 0x5748,local_220,0x19);
        local_44 = (byte ***)0x5480e4;
        FUN_00405524(local_220,unaff_EBX,0xff);
        local_44 = (byte ***)0x548102;
        FUN_004032bc(PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x2f,local_220,0x14);
        local_44 = (byte ***)0x548115;
        FUN_00405524(local_220,unaff_ESI,0xff);
        local_44 = (byte ***)0x548133;
        FUN_004032bc(PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x1a,local_220,0x14);
        local_44 = (byte ***)local_c;
        local_48 = (byte **)0x548169;
        FUN_004a1378(PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x528,10000,
                     PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x2c3c);
        local_2c = 1;
        if ((*(int *)PTR_DAT_007e6a50 == 2) && (*(int *)PTR_DAT_007e5e3c <= (int)(local_28 + 1))) {
          *(undefined1 **)PTR_DAT_007e5e3c = local_28 + 1;
        }
        PTR_DAT_007e60b8[(int)local_28 * 0x11 + 4] = param_4;
        PTR_DAT_007e60b8[(int)local_28 * 0x11] = 1;
        PTR_DAT_007e60b8[(int)local_28 * 0x11 + 1] = param_5;
        local_48 = &local_224;
        local_4c = (char *)0x5481ec;
        FUN_0049c288(param_2,3,0x3a);
        local_4c = (char *)0x5481fc;
        uVar7 = FUN_0040a9fc(local_224,99);
        *(undefined2 *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 2) = uVar7;
        local_4c = (char *)0x54821e;
        uVar9 = FUN_0040a9fc(local_24,99);
        *(undefined4 *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 5) = uVar9;
        uVar12 = (int)local_28 * 0x11 == 0;
        *(undefined2 *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 0xf) = 0;
        local_4c = (char *)0x548257;
        FUN_0049e1a8(local_24,&local_228);
        local_4c = (char *)0x548265;
        FUN_00405694(local_24,local_228);
        if (!(bool)uVar12) {
          local_4c = (char *)0x548273;
          iVar8 = FUN_00405548(local_24);
          if (iVar8 == 2) {
            local_4c = (char *)&local_22c;
            local_50 = (byte ***)0x548295;
            FUN_004057a8(local_24,1,1);
            local_4c = (char *)0x5482a0;
            cVar5 = FUN_004a005c(local_22c);
            if (cVar5 != '\0') {
              local_4c = (char *)0x5482af;
              bVar6 = FUN_00402cc4(*(char *)((int)local_24 + 1));
              if (0x40 < bVar6) {
                local_4c = (char *)0x5482be;
                bVar6 = FUN_00402cc4(*(char *)((int)local_24 + 1));
                if (bVar6 < 0x47) {
                  local_4c = (char *)&local_230;
                  local_50 = (byte ***)0x5482db;
                  FUN_004057a8(local_24,1,1);
                  local_4c = (char *)0x5482eb;
                  uVar9 = FUN_0040a9fc(local_230,99);
                  *(undefined4 *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 5) = uVar9;
                  *(ushort *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 0xf) =
                       (ushort)*(byte *)((int)local_24 + 1);
                }
              }
            }
          }
        }
        local_4c = (char *)&local_234;
        local_50 = (byte ***)0x548331;
        FUN_0049c288(param_2,1,0x3a);
        local_50 = (byte ***)0x54833f;
        FUN_0049e1a8(local_234,&local_38);
        local_50 = (byte ***)0x54834c;
        uVar7 = FUN_0040a9fc(local_38,99);
        *(undefined2 *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 9) = uVar7;
        local_50 = &local_3c;
        local_54 = (byte **)0x548374;
        FUN_0049c288(param_2,1,0x3a);
        local_54 = (byte **)0x54837c;
        uVar9 = FUN_00405548(local_38);
        local_54 = (byte **)0x54838b;
        FUN_004057e8(&local_3c,1,uVar9);
        local_54 = (byte **)0x548393;
        iVar8 = FUN_00405548(local_3c);
        if (0 < iVar8) {
          *(ushort *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 0xb) = (ushort)*(byte *)local_3c;
        }
        local_54 = &local_238;
        uStack_58 = (char *)0x5483c8;
        FUN_0049c288(param_2,2,0x3a);
        uStack_58 = (char *)0x5483d8;
        uVar7 = FUN_0040a9fc(local_238,99);
        *(undefined2 *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 0xd) = uVar7;
        uStack_58 = (char *)0x5483f2;
        FUN_0040d438();
        *(double *)(PTR_DAT_007e59f4 + (int)local_28 * 8) = (double)in_ST0;
        uStack_58 = (char *)0x54841b;
        FUN_00568238(PTR_DAT_007e60b8[(int)local_28 * 0x11 + 4],&local_34);
        uStack_58 = local_34;
        local_5c = (undefined1 ***)0x548e00;
        local_60 = (undefined1 *)0x548443;
        FUN_0040a854(PTR_DAT_007e60b8[(int)local_28 * 0x11 + 1],&local_240);
        local_60 = local_240;
        local_64 = &DAT_00548e10;
        local_68 = (undefined1 *)0x54846d;
        FUN_0040a854(*(undefined4 *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 5),&local_244);
        local_68 = local_244;
        local_6c = &DAT_00548e1c;
        local_74 = &DAT_00548e28;
        local_78 = (undefined1 *)0x548490;
        local_70 = param_2;
        FUN_00405608(&local_23c,8);
        FUN_00405524(local_220,local_23c,0xff);
        FUN_004032bc(PTR_DAT_007e58ec + (int)local_28 * 0x65,local_220,100);
        if (0x20 < *(ushort *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 0xf)) {
          FUN_004032b0(local_2ac,PTR_DAT_007e58ec + (int)local_28 * 0x65);
          FUN_00403280(local_2ac,&DAT_00548e2c,0x66);
          FUN_004032b0(local_314,local_2ac);
          local_317 = (undefined1)*(undefined2 *)(PTR_DAT_007e60b8 + (int)local_28 * 0x11 + 0xf);
          local_318 = 1;
          FUN_00403280(local_314,&local_318,0x67);
          FUN_004032b0(local_384,local_314);
          FUN_00403280(local_384,&DAT_00548e30,0x68);
          FUN_004032bc(PTR_DAT_007e58ec + (int)local_28 * 0x65,local_384,100);
        }
        puVar10 = (undefined4 *)&DAT_00548e34;
        puVar11 = (undefined4 *)(PTR_DAT_007e630c + (int)local_28 * 0x83);
        for (iVar8 = 5; iVar8 != 0; iVar8 = iVar8 + -1) {
          *puVar11 = *puVar10;
          puVar10 = puVar10 + (uint)bVar13 * -2 + 1;
          puVar11 = puVar11 + (uint)bVar13 * -2 + 1;
        }
        *(undefined1 *)puVar11 = *(undefined1 *)puVar10;
        FUN_00588a08(local_28,&local_388);
        FUN_0050fb88(local_388,&local_5c);
        FUN_00588a08(local_28,&local_38c);
        FUN_00588d20(local_38c,&local_60);
        puVar4 = local_28;
        local_24 = (char **)local_5c;
        local_28 = (undefined1 *)0x5485f6;
        uVar9 = FUN_00546140(puVar4,"Current Temperature","FF_0001");
        *(undefined4 *)(PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x130) = uVar9;
        if (*(int *)(PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x130) < 2) {
          *(undefined4 *)(PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x130) = 0xffffffff;
        }
        if (0xfe < *(int *)(PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x130)) {
          *(undefined4 *)(PTR_DAT_007e5b6c + (int)local_28 * 0x5748 + 0x130) = 0xffffffff;
        }
        local_28 = (undefined1 *)0x0;
        local_2c = 0;
        local_30 = (byte ***)0x54867e;
        local_8 = (undefined1 *)FUN_00546140(0,"More Device Flags",0);
        if (((uint)local_8 & 1) != 0) {
          PTR_DAT_007e5b6c[(int)local_28 * 0x5748 + 0xe2] = 1;
        }
        if (((uint)local_8 & 4) != 0) {
          PTR_DAT_007e5b6c[(int)local_28 * 0x5748 + 0xe3] = 1;
        }
        local_30 = (byte ***)0x5486bf;
        FUN_005bcfd4(local_28);
      }
    }
  }
LAB_005486bf:
  ppcVar3 = local_24;
  *in_FS_OFFSET = local_2c;
  local_24 = (char **)&LAB_00548733;
  local_28 = (undefined1 *)0x5486dc;
  FUN_0040529c(&local_38c,2,ppcVar3);
  local_28 = (undefined1 *)0x5486ec;
  FUN_0040529c(&local_244,9);
  local_28 = (undefined1 *)0x5486fc;
  FUN_0040529c(&local_120,0x2f);
  local_28 = (undefined1 *)0x548709;
  FUN_0040529c(&local_60,2);
  local_28 = (undefined1 *)0x548716;
  FUN_0040529c(&local_54,9);
  local_28 = (undefined1 *)0x548723;
  FUN_0040529c(&local_24,5);
  local_28 = (undefined1 *)0x54872b;
  FUN_00405278(&local_c);
  return;
}


