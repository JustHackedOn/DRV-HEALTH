// function: FUN_007d5a3c @ 007d5a3c
// reason: func_0x007d5a3c
// signature: undefined FUN_007d5a3c()

void FUN_007d5a3c(int param_1,undefined4 *param_2,undefined4 param_3,int param_4,int *param_5)

{
  longlong lVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int extraout_EDX;
  undefined *extraout_EDX_00;
  undefined *extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined *extraout_EDX_04;
  undefined *extraout_EDX_05;
  undefined *extraout_EDX_06;
  undefined *puVar7;
  int *in_FS_OFFSET;
  bool bVar8;
  float10 fVar9;
  undefined4 local_d98;
  undefined4 local_d94;
  undefined4 local_d90;
  undefined4 local_d8c;
  undefined4 local_d88;
  undefined4 local_d84;
  int local_d80;
  undefined4 local_d7c;
  undefined1 local_d78 [4];
  undefined4 local_d74;
  undefined4 local_d70;
  undefined4 local_d6c;
  uint local_d68;
  int local_d64;
  undefined1 local_d60 [4];
  undefined4 local_d5c;
  undefined4 local_d58;
  undefined4 local_d54;
  uint local_d50;
  undefined4 local_d4c;
  undefined4 local_d48;
  undefined4 local_d44;
  undefined4 local_d40;
  undefined4 local_d3c;
  undefined4 local_d38;
  undefined4 local_d34;
  undefined4 local_d30;
  undefined4 local_d2c;
  undefined4 local_d28;
  undefined4 local_d24;
  undefined4 local_d20;
  undefined4 local_d1c;
  undefined4 local_d18;
  undefined4 local_d14;
  int local_d10;
  undefined1 local_d0a [3222];
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined *local_68;
  uint local_64;
  undefined *local_60;
  uint local_5c;
  undefined *local_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  uint local_4c;
  undefined *puStack_48;
  int local_44;
  undefined *puStack_40;
  short sStack_3c;
  short sStack_3a;
  undefined8 local_38;
  undefined8 local_30;
  int *local_28;
  int *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined1 *local_18;
  
  local_18 = &stack0xfffffffc;
  iVar6 = 0x1b2;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  LOCK();
  UNLOCK();
  local_1c = &LAB_007d6375;
  local_20 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_20;
  *param_5 = 0;
  local_24 = (int *)0x7d5a76;
  FUN_00405278(param_2);
  local_24 = (int *)0x7d5a7e;
  FUN_00405278(0);
  local_24 = (int *)0x0;
  local_28 = &local_d10;
  local_30 = (double)CONCAT44(0x7d5a9e,(undefined4)local_30);
  FUN_004fb578(param_1,local_d0a,0);
  uStack_50._0_3_ = CONCAT12(local_d10 == 0,(undefined2)uStack_50);
  if (local_d10 != 0) goto LAB_007d633f;
  local_30 = (double)CONCAT44(0x7d5ac1,(undefined4)local_30);
  FUN_005882d8(param_1,&local_d14);
  local_30 = (double)CONCAT44(0x7d5ad5,(undefined4)local_30);
  iVar6 = FUN_0050e6a8(local_d0a,param_1,local_d14);
  local_38 = (double)CONCAT44(iVar6,(int)local_38);
  if (iVar6 < 1) {
    local_30 = (double)CONCAT44(0x7d5aed,(undefined4)local_30);
    iVar6 = FUN_00520984(param_1);
    if (extraout_EDX == 0) {
      if (iVar6 == 0) {
LAB_007d5afb:
        if (param_4 == 2) {
          local_30 = (double)CONCAT44(0x7d5b12,(undefined4)local_30);
          FUN_004052cc(param_2,&DAT_007d6390);
        }
        goto LAB_007d633f;
      }
    }
    else if (extraout_EDX < 1) goto LAB_007d5afb;
  }
  local_30 = (double)CONCAT44(0x7d5b25,(undefined4)local_30);
  FUN_00588a08(param_1,&local_d18);
  local_30 = (double)CONCAT44(0x7d5b39,(undefined4)local_30);
  iVar6 = FUN_00508608(param_1,local_d0a,local_d18);
  local_38._0_4_ = iVar6;
  if (iVar6 == -1) {
    local_38._0_4_ = 100;
  }
  if (*(int *)(&DAT_012ed56c + param_1 * 0x18) == 0) {
    local_30 = (double)CONCAT44(0x7d5b67,(undefined4)local_30);
    FUN_00588558(param_1,&local_d1c);
    local_30._4_4_ = (undefined **)local_d1c;
    local_30._0_4_ = 0x7d5b7c;
    FUN_00588784(param_1,&local_d20);
    local_30._0_4_ = local_d20;
    local_38 = (double)CONCAT44(0x7d5b91,(int)local_38);
    FUN_005882d8(param_1,&local_d24);
    uVar4 = local_30._4_4_;
    local_30 = (double)CONCAT44(0x7d5b9e,(undefined4)local_30);
    uVar4 = FUN_007c5308(local_d24,(undefined4)local_30,uVar4);
    *(undefined4 *)(&DAT_012ed56c + param_1 * 0x18) = uVar4;
  }
  local_30._4_4_ = *(undefined ***)(&DAT_012ed56c + param_1 * 0x18);
  if (PTR_DAT_007e5b60[param_1] != '\0') {
    local_30._4_4_ = &local_68;
    local_30._0_4_ = 0x7d5bf1;
    FUN_004054f8(&local_d28,PTR_DAT_007e5b6c + param_1 * 0x5748 + 0x528,0x2711);
    local_30._0_4_ = 0x7d5c03;
    FUN_004a0cc4("14_0002",local_d28,0);
    if ((local_68 != (undefined *)0x0) && (local_30._4_4_ == (undefined **)0xe10)) {
      local_30._4_4_ = (undefined **)0x3c;
    }
  }
  if ((PTR_DAT_007e60b8[param_1 * 0x11] != '\0') && (PTR_DAT_007e60b8[param_1 * 0x11 + 4] == '\x17')
     ) {
    local_30._4_4_ = (undefined **)0x1;
  }
  if ((0xe0f < (int)local_30._4_4_) && (-1 < (longlong)local_38)) {
    local_30 = (double)CONCAT44(0x7d5c6a,(undefined4)local_30);
    FUN_005882d8(param_1,&local_d30);
    local_30 = (double)CONCAT44(0x7d5c7b,(undefined4)local_30);
    FUN_0040a110(local_d30,&local_d2c);
    local_30 = (double)CONCAT44(0x7d5c8b,(undefined4)local_30);
    iVar6 = FUN_0040588c("MAXTOR",local_d2c);
    if (0 < iVar6) {
      local_38 = (double)((ulonglong)((uint)local_38._4_4_ & 0xffff) << 0x20);
    }
    local_38 = (double)((ulonglong)((uint)local_38._4_4_ & 0x1ffff) << 0x20);
  }
  lVar1 = (longlong)local_38;
  local_30 = (double)(longlong)(int)local_38._4_4_;
  local_38 = (double)CONCAT44((int)&uStack_50 + 2,(int)&uStack_50 + 3);
  sStack_3c = (short)(lVar1 >> 0x3f);
  puStack_40 = (undefined *)0x7d5cbd;
  sStack_3a = sStack_3c;
  FUN_00588784(param_1,&local_d34);
  puStack_40 = (undefined *)local_d34;
  local_44 = 0x7d5cd2;
  FUN_005882d8(param_1,&local_d38);
  puVar7 = puStack_40;
  puStack_40 = (undefined *)0x7d5ce1;
  local_4c = FUN_005281d0(param_1,local_d38,puVar7);
  puStack_48 = extraout_EDX_00;
  if (uStack_50._3_1_ == '\0') {
    puStack_40 = (undefined *)0x7d5cfb;
    FUN_00588a08(param_1,&local_d3c);
    puStack_40 = (undefined *)0x7d5d09;
    cVar3 = FUN_005b31f8(param_1,local_d3c);
    if (cVar3 != '\0') {
      local_30 = (double)CONCAT44(0xe10,(undefined4)local_30);
      puStack_40 = (undefined *)((int)local_38._4_4_ >> 0x1f);
      local_44 = (int)local_38._4_4_;
      puStack_48 = (undefined *)((int)&uStack_50 + 2);
      local_4c = (int)&uStack_50 + 3;
      uStack_50 = (undefined *)0xe10;
      uStack_54 = 0x7d5d34;
      FUN_00588784(param_1,&local_d40);
      uStack_54 = local_d40;
      local_58 = (undefined *)0x7d5d49;
      FUN_005882d8(param_1,&local_d44);
      uVar4 = uStack_54;
      uStack_54 = 0x7d5d58;
      local_4c = FUN_005281d0(param_1,local_d44,uVar4);
      uStack_50 = (undefined *)CONCAT13(1,(undefined3)uStack_50);
      puStack_48 = extraout_EDX_01;
    }
  }
  uStack_54 = 0;
  local_58 = (undefined *)0x15180;
  local_5c = 0x7d5d91;
  local_58 = (undefined *)FUN_00406410(local_4c,puStack_48);
  local_5c = 0x7d5d9e;
  FUN_0040a940(&local_d48);
  uStack_54 = local_d48;
  local_58 = &DAT_007d63bc;
  local_5c = 0x7d5db9;
  FUN_005c923c(0x13f,&local_d4c);
  local_5c = local_d4c;
  local_60 = &DAT_007d63c8;
  local_64 = 0;
  local_68 = (undefined *)0xe10;
  uStack_6c = 0;
  uStack_70 = 0x15180;
  uStack_74 = 0x7d5ddd;
  FUN_0040648c(local_4c,puStack_48);
  uStack_6c = 0x7d5de2;
  local_68 = (undefined *)FUN_00406410();
  uStack_6c = 0x7d5def;
  FUN_0040a940(&local_d50);
  local_64 = local_d50;
  local_68 = &DAT_007d63bc;
  uStack_6c = 0x7d5e0a;
  FUN_005c923c(0x140,&local_d54);
  uStack_6c = local_d54;
  uStack_70 = 0x7d5e1d;
  FUN_00405608(param_2,7);
  if (param_4 == 1) {
    if (puStack_48 == (undefined *)0x0) {
      if (0x1e1337f < local_4c) {
LAB_007d5e42:
        local_30 = 1.55808542072496e-316;
        local_38 = (double)CONCAT44(0x7d5e54,(int)local_38);
        local_18 = (undefined1 *)FUN_00406410(local_4c,puStack_48);
        local_30 = 4.26872718006837e-319;
        local_38 = 1.55808542072496e-316;
        sStack_3c = 0x5e70;
        sStack_3a = 0x7d;
        FUN_0040648c(local_4c,puStack_48);
        local_38 = (double)CONCAT44(0x7d5e75,(int)local_38);
        local_1c = (undefined1 *)FUN_00406410();
        local_30 = (double)CONCAT44(0x7d5e86,(undefined4)local_30);
        FUN_0040a854(local_18,&local_d58);
        local_30 = (double)CONCAT44(local_d58,&DAT_007d63bc);
        local_38 = (double)CONCAT44(0x7d5ea1,(int)local_38);
        FUN_005c923c(0x35e,&local_d5c);
        local_38 = (double)CONCAT44(local_d5c,&DAT_007d63c8);
        sStack_3c = 0x5eba;
        sStack_3a = 0x7d;
        FUN_0040a854(local_1c,local_d60);
        sStack_3c = local_d60._0_2_;
        sStack_3a = local_d60._2_2_;
        puStack_40 = &DAT_007d63bc;
        local_44 = 0x7d5ed5;
        FUN_005c923c(0x13f,&local_d64);
        local_44 = local_d64;
        puStack_48 = &DAT_007d63c8;
        local_4c = 0;
        uStack_50 = (undefined *)0xe10;
        uStack_54 = 0;
        local_58 = (undefined *)0x15180;
        local_5c = 0x7d5ef9;
        FUN_0040648c(0,&DAT_007d63c8);
        uStack_54 = 0x7d5efe;
        uStack_50 = (undefined *)FUN_00406410();
        uStack_54 = 0x7d5f0b;
        FUN_0040a940(&local_d68);
        local_4c = local_d68;
        uStack_50 = &DAT_007d63bc;
        uStack_54 = 0x7d5f26;
        FUN_005c923c(0x140,&local_d6c);
        uStack_54 = local_d6c;
        local_58 = (undefined *)0x7d5f39;
        FUN_00405608(param_2,0xb);
      }
    }
    else if (-1 < (int)puStack_48) goto LAB_007d5e42;
  }
  if (param_4 == 2) {
    local_30 = 1.77863632502849e-320;
    local_38 = (double)CONCAT44(0x7d5f51,(int)local_38);
    uVar4 = FUN_00406410(local_4c,puStack_48);
    local_30 = (double)CONCAT44(extraout_EDX_02,uVar4);
    local_38 = (double)CONCAT44(0x7d5f5e,(int)local_38);
    FUN_0040a940(&local_d70);
    local_30 = (double)CONCAT44(0x7d5f6c,(undefined4)local_30);
    FUN_004052cc(param_2,local_d70);
    goto LAB_007d633f;
  }
  if (uStack_50._2_1_ == '\0') {
    local_30 = (double)CONCAT44(*param_2,&DAT_007d63c8);
    local_38 = 2.96439387504748e-322;
    sStack_3c = 0;
    sStack_3a = 0;
    puStack_40 = (undefined *)0xe10;
    local_44 = 0x7d5f97;
    FUN_0040648c(local_4c,puStack_48);
    sStack_3c = 0x5f9c;
    sStack_3a = 0x7d;
    uVar4 = FUN_00406410();
    local_38 = (double)CONCAT44(extraout_EDX_03,uVar4);
    sStack_3c = 0x5fa9;
    sStack_3a = 0x7d;
    FUN_0040a940(&local_d74);
    local_38 = (double)CONCAT44(local_d74,&DAT_007d63bc);
    sStack_3c = 0x5fc4;
    sStack_3a = 0x7d;
    FUN_005c923c(0x141,local_d78);
    sStack_3c = local_d78._0_2_;
    sStack_3a = local_d78._2_2_;
    puStack_40 = (undefined *)0x7d5fd7;
    FUN_00405608(param_2,5);
  }
  if ((local_30._4_4_ == (undefined **)0x0) && (uStack_50._3_1_ == '\0')) {
    local_30 = (double)CONCAT44(*param_2,&DAT_007d63bc);
    local_38 = (double)CONCAT44(0x7d5ffd,(int)local_38);
    FUN_005c923c(0x234,&local_d7c);
    local_38 = (double)CONCAT44(local_d7c,0x7d6010);
    FUN_00405608(param_2,3);
  }
  local_5c = 0x9660180;
  local_58 = (undefined *)0x0;
  if (0 < *(int *)PTR_DAT_007e6878) {
    local_5c = *(int *)PTR_DAT_007e6878 * 0x15180;
    local_58 = (undefined *)((int)local_5c >> 0x1f);
  }
  if (PTR_DAT_007e5b60[param_1] == '\0') {
    local_30 = (double)CONCAT44(0x7d6066,(undefined4)local_30);
    uVar5 = FUN_0050ee48(local_d0a,9,0);
    local_30 = (double)(ulonglong)uVar5;
    if ((-1 < (int)uVar5) && ((int)uVar5 < 100)) {
      if (puStack_48 == (undefined *)0x0) {
        if (0xe807f < local_4c) {
LAB_007d6090:
          local_d80 = 100 - uVar5;
          fVar9 = (float10)CONCAT44(puStack_48,local_4c) / ((float10)local_d80 / (float10)100.0);
          local_44 = SUB104(fVar9,0);
          puStack_40 = (undefined *)((unkuint10)fVar9 >> 0x20);
          sStack_3c = (short)((unkuint10)fVar9 >> 0x40);
          local_30 = (double)CONCAT44(0x7d60c2,uVar5);
          local_64 = FUN_00402d64();
          local_60 = extraout_EDX_04;
          if (extraout_EDX_04 == local_58) {
            if (local_64 < local_5c) {
LAB_007d60dc:
              local_30 = (double)CONCAT44(0x7d60ea,(undefined4)local_30);
              FUN_00588a08(param_1,&local_d84);
              local_30 = (double)CONCAT44(0x7d60f8,(undefined4)local_30);
              cVar3 = FUN_005b31f8(param_1,local_d84);
              if (cVar3 == '\0') {
                local_5c = local_64;
                local_58 = local_60;
              }
            }
          }
          else if ((int)extraout_EDX_04 < (int)local_58) goto LAB_007d60dc;
        }
      }
      else if (-1 < (int)puStack_48) goto LAB_007d6090;
    }
  }
  local_30 = (double)CONCAT44(0x7d6110,(undefined4)local_30);
  iVar6 = FUN_005d5ca4(param_1);
  *param_5 = iVar6;
  uVar5 = *param_5 * 0x15180;
  bVar8 = local_5c < uVar5;
  local_5c = local_5c + *param_5 * -0x15180;
  local_58 = local_58 + (-(uint)bVar8 - ((int)uVar5 >> 0x1f));
  bVar8 = local_5c < local_4c;
  local_4c = local_5c - local_4c;
  puStack_48 = local_58 + (-(uint)bVar8 - (int)puStack_48);
  fVar9 = ((float10)(int)local_38 / (float10)100.0) *
          ((float10)(int)local_38 / (float10)100.0) * (float10)CONCAT44(puStack_48,local_4c);
  local_30 = (double)CONCAT44(0x7d616c,local_5c);
  local_4c = FUN_00402d64();
  puStack_48 = extraout_EDX_05;
  if ((PTR_DAT_007e5b60[param_1] == '\0') && (*(int *)PTR_DAT_007e6730 == 2)) {
    local_30 = (double)CONCAT44(0x7d619d,(undefined4)local_30);
    FUN_00588a08(param_1,&local_68);
    local_28 = (int *)0x186a0;
    local_20 = (undefined1 *)0x1;
    do {
      if ((*(ushort *)((int)&local_d4c + (int)local_20 * 0x42 + 2) & 1) == 1) {
        local_30 = (double)CONCAT44(0x7d61e3,(undefined4)local_30);
        local_24 = (int *)FUN_005d5a68(param_1,local_68,
                                       *(undefined1 *)((int)&local_d4c + (int)local_20 * 0x42 + 1));
        if ((-1 < (int)local_24) && ((int)local_24 < (int)local_28)) {
          local_28 = local_24;
        }
      }
      local_20 = local_20 + 1;
    } while (local_20 != (undefined1 *)0x1f);
    if (puStack_48 == (undefined *)0x0) {
      if (local_4c != 0) {
LAB_007d6213:
        local_30 = (double)CONCAT44(0x7d6218,(undefined4)local_30);
        FUN_0040d438();
        local_30 = (double)fVar9;
        local_38 = (double)(int)local_28;
        sStack_3c = 0x622e;
        sStack_3a = 0x7d;
        local_4c = FUN_004a617c();
        puStack_48 = extraout_EDX_06;
      }
    }
    else if (0 < (int)puStack_48) goto LAB_007d6213;
  }
  if (puStack_48 == (undefined *)0x0) {
    if (local_4c < 0x5265c01) {
LAB_007d628a:
      if ((int)local_38 < 0x5f) {
        local_30 = (double)CONCAT44(0x7d62bd,(undefined4)local_30);
        FUN_00405278(0);
      }
      else {
        local_30 = (double)CONCAT44(0x7d62a0,(undefined4)local_30);
        FUN_005c923c(0x143,&local_d90);
        local_30 = (double)CONCAT44(0x7d62b3,(undefined4)local_30);
        FUN_00405594(0,local_d90,&DAT_007d63bc);
      }
      puVar7 = (undefined *)((int)local_38 * 0x15180 >> 0x1f);
      if (puVar7 == puStack_48) {
        if (local_4c < (uint)((int)local_38 * 0x15180)) {
LAB_007d62d9:
          local_4c = (int)local_38 * 0x15180;
          puStack_48 = (undefined *)((int)local_4c >> 0x1f);
        }
      }
      else if ((int)puStack_48 < (int)puVar7) goto LAB_007d62d9;
      local_30 = (double)((ulonglong)uRam00000000 << 0x20);
      local_38 = 1.83340440399309e-309;
      uVar4 = FUN_00406410(local_4c,puStack_48);
      local_38 = (double)CONCAT44(uVar4,0x7d6311);
      FUN_0040a940(&local_d94);
      local_30 = (double)CONCAT44(local_30._4_4_,local_d94);
      local_38._4_4_ = &DAT_007d63bc;
      local_38._0_4_ = 0x7d632c;
      FUN_005c923c(0x13f,&local_d98);
      local_38 = (double)CONCAT44(local_38._4_4_,local_d98);
      sStack_3c = 0x633f;
      sStack_3a = 0x7d;
      FUN_00405608(0,4);
      goto LAB_007d633f;
    }
  }
  else if ((int)puStack_48 < 1) goto LAB_007d628a;
  local_30 = (double)CONCAT44(0x7d6257,(undefined4)local_30);
  FUN_005c923c(0x143,&local_d88);
  local_30 = (double)CONCAT44(local_d88," 1000 ");
  local_38 = (double)CONCAT44(0x7d6272,(int)local_38);
  FUN_005c923c(0x13f,&local_d8c);
  local_38 = (double)CONCAT44(local_d8c,0x7d6285);
  FUN_00405608(0,3);
LAB_007d633f:
  puVar2 = local_20;
  *in_FS_OFFSET = (int)local_28;
  local_20 = &LAB_007d637c;
  local_24 = (int *)0x7d635c;
  FUN_0040529c(&local_d98,6,puVar2);
  local_24 = (int *)0x7d636c;
  FUN_0040529c(&local_d7c,0x1c);
  local_24 = (int *)0x7d6374;
  FUN_00405278(&local_68);
  return;
}


