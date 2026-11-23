// function: FUN_005329d8 @ 005329d8
// reason: -scan 0 63 -detect
// signature: undefined FUN_005329d8()

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005329d8(void)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  int *piVar4;
  undefined1 *puVar5;
  int iVar6;
  undefined4 extraout_EDX;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar7;
  float10 in_ST0;
  float10 fVar8;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 uStack_48;
  undefined4 local_44;
  undefined1 *local_40;
  undefined8 local_3c;
  undefined *local_34;
  undefined1 *puStack_30;
  undefined8 uStack_2c;
  undefined8 local_24;
  undefined1 *puStack_1c;
  undefined4 local_8;
  
  puStack_1c = &stack0xfffffffc;
  iVar6 = 0x13;
  do {
    local_8 = 0;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_24 = (double)CONCAT44(&LAB_005331ac,*in_FS_OFFSET);
  *in_FS_OFFSET = &local_24;
  puVar5 = &stack0xfffffffc;
  if (*(int *)PTR_DAT_007e6a50 != 2) goto LAB_0053317e;
  fVar8 = in_ST0;
  puVar5 = &stack0xfffffffc;
  if (0.0 < _DAT_007dd3e4) {
    uStack_2c = (double)CONCAT44(0x532a21,(char *)uStack_2c);
    fVar8 = in_ST1;
    in_ST1 = in_ST2;
    in_ST2 = in_ST3;
    in_ST3 = in_ST4;
    in_ST4 = in_ST5;
    FUN_0040d438();
    uStack_2c = (double)in_ST0;
    puStack_30 = (undefined1 *)DAT_007dd3e8;
    local_34 = DAT_007dd3e4;
    local_3c = (double)CONCAT44(0x532a39,(undefined4 *)local_3c);
    uVar2 = FUN_004a617c();
    uStack_2c = (double)CONCAT44(extraout_EDX,uVar2);
    puStack_30 = (undefined1 *)0x532a40;
    uVar3 = FUN_0053171c();
    puVar5 = puStack_1c;
    if ((undefined4 *)((int)uVar3 >> 0x1f) == uStack_2c._4_4_) {
      if ((char *)uStack_2c < uVar3) goto LAB_0053317e;
    }
    else if ((int)uStack_2c._4_4_ < (int)uVar3 >> 0x1f) goto LAB_0053317e;
  }
  puStack_1c = puVar5;
  uStack_2c = (double)CONCAT44(0x532a67,(char *)uStack_2c);
  cVar1 = FUN_00531c4c(&local_8,0);
  if (cVar1 != '\0') {
    uStack_2c = (double)CONCAT44(0x532a7b,(char *)uStack_2c);
    FUN_00405594(&local_34,"**LMSR** stop ",local_8);
    uStack_2c = (double)CONCAT44(0x532a83,(char *)uStack_2c);
    FUN_004c6aec(local_34);
    puVar5 = puStack_1c;
    goto LAB_0053317e;
  }
  uStack_2c = (double)CONCAT44(0x532a91,(char *)uStack_2c);
  FUN_0040d438();
  _DAT_007dd3e4 = (double)fVar8;
  uStack_2c._4_4_ = &local_8;
  uStack_2c._0_4_ = (char *)0x532ab3;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"LSIDetect",1);
  uStack_2c._0_4_ = (char *)0x532abe;
  uVar3 = FUN_0040a9fc(local_8,0xffffffff);
  if (uVar3 == 0xffffffff) {
    uStack_2c._0_4_ = (char *)0x532acc;
    cVar1 = FUN_0052bf04();
    if (cVar1 != '\0') {
      DAT_007dd300 = '\x01';
    }
  }
  if ((-1 < (int)uVar3) || (DAT_007dd300 != '\0')) {
    uStack_2c._0_4_ = "LSIDetect ";
    puStack_30 = (undefined1 *)local_8;
    local_34 = &DAT_0053320c;
    local_3c = (double)CONCAT44(0x532b02,(undefined4 *)local_3c);
    FUN_0040ac34(DAT_007dd300,0,&local_3c);
    local_3c = (double)CONCAT44(SUB84(local_3c,0),0x532b12);
    FUN_00405608((int)&local_3c + 4,4);
    uStack_2c._0_4_ = (char *)0x532b1a;
    FUN_004c6aec(local_3c._4_4_);
    if (((uVar3 & 2) != 0) || (DAT_007dd300 != '\0')) {
      uStack_2c._0_4_ = (char *)0x532b2e;
      cVar1 = FUN_00535da8();
      if (cVar1 != '\0') {
        uStack_2c._0_4_ = (char *)0x532b41;
        FUN_004052cc(&PTR_s_storectrl_dll_007dd440,"lsi2\\storectrl.dll");
        uStack_2c._0_4_ = (char *)0x532b54;
        FUN_00405594(&local_40,"LSIModule ",PTR_s_storectrl_dll_007dd440);
        uStack_2c._0_4_ = (char *)0x532b5c;
        FUN_004c6aec(local_40);
      }
    }
  }
  uStack_2c = (double)CONCAT44(uStack_2c._4_4_,&stack0xfffffffc);
  puStack_30 = &LAB_00533174;
  local_34 = (undefined *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_34;
  if (DAT_00c6ac9c == (int *)0x0) {
    local_3c = (double)CONCAT44(0x532b7f,(undefined4 *)local_3c);
    DAT_00c6ac9c = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
  }
  if (DAT_00c6acc4 == (int *)0x0) {
    local_3c = (double)CONCAT44(0x532b99,(undefined4 *)local_3c);
    DAT_00c6acc4 = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
  }
  if (DAT_007dd2f4 == '\0') {
LAB_00532d1d:
    local_3c = (double)CONCAT44(0x532d27,(undefined4 *)local_3c);
    cVar1 = FUN_0049d6e0("/LSIEMU2");
    if (cVar1 == '\0') goto LAB_00532d9d;
    local_3c = (double)CONCAT44(0x532d35,(undefined4 *)local_3c);
    iVar6 = (**(code **)(*DAT_00c6ac9c + 0x14))();
    if (iVar6 != 0) goto LAB_00532d9d;
    local_3c = (double)CONCAT44(&stack0xfffffffc,&LAB_00532d84);
    local_40 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = &local_40;
    local_44 = 0x532d51;
    FUN_004a2b28(0,&local_5c);
    local_44 = 0x532d61;
    FUN_0049d238(local_5c,"lsiinfo.txt",(int)&uStack_2c + 4);
    local_44 = 0x532d69;
    cVar1 = FUN_0040ae04(uStack_2c._4_4_);
    if (cVar1 != '\0') {
      local_44 = 0x532d7a;
      (**(code **)(*DAT_00c6ac9c + 0x68))(DAT_00c6ac9c,uStack_2c._4_4_);
    }
    *in_FS_OFFSET = local_40;
    local_3c = (double)CONCAT44(0x532d9b,(undefined4 *)local_3c);
    (**(code **)(*DAT_00c6ac9c + 0x1c))(DAT_00c6ac9c,&local_8);
    while( true ) {
      local_3c._0_4_ = (undefined4 *)0x532de5;
      FUN_0040a110(local_8,&local_6c);
      local_3c._0_4_ = (undefined4 *)0x532df2;
      iVar6 = FUN_0040588c("NO CONTROLLERS FOUND",local_6c);
      if (iVar6 < 1) break;
      local_3c._0_4_ = (undefined4 *)0x532e0a;
      iVar6 = FUN_0040588c(&DAT_0053330c,PTR_s_storectrl_dll_007dd440);
      if (iVar6 != 0) break;
      local_3c._0_4_ = (undefined4 *)0x532e1c;
      FUN_004c6aec("--NoCtrl--");
      local_3c._0_4_ = (undefined4 *)0x532e21;
      cVar1 = FUN_0052bf04();
      if (cVar1 == '\0') break;
      local_3c._0_4_ = (undefined4 *)0x532e33;
      FUN_004c6aec("--LSIFury1--");
      local_3c._0_4_ = (undefined4 *)0x532e38;
      cVar1 = FUN_00535da8();
      if (cVar1 == '\0') break;
      local_3c._0_4_ = (undefined4 *)0x532e4a;
      FUN_004c6aec("--LSIFury2--");
      local_3c._0_4_ = (undefined4 *)0x532e59;
      FUN_004052cc(&PTR_s_storectrl_dll_007dd440,"lsi2\\storectrl.dll");
      local_3c = (double)CONCAT44(local_3c._4_4_,&stack0xfffffffc);
      local_40 = &LAB_00532ebb;
      local_44 = *in_FS_OFFSET;
      *in_FS_OFFSET = &local_44;
      uStack_48 = 0x532e73;
      piVar4 = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
      uStack_48 = 0x532e81;
      (**(code **)(*piVar4 + 0x2c))(piVar4,local_8);
      uStack_48 = 0x532e8b;
      FUN_004a2b28(0,&local_74);
      uStack_48 = 0x532e9b;
      FUN_0049d238(local_74,"lsiinfoA.txt",&local_70);
      uStack_48 = 0x532ea6;
      (**(code **)(*piVar4 + 0x74))(piVar4,local_70);
      local_44 = 0x532eae;
      FUN_0041147c(&stack0xfffffff0);
      *in_FS_OFFSET = local_40;
LAB_00532d9d:
      local_3c._4_4_ = &local_8;
      local_3c._0_4_ = (undefined4 *)0x532dab;
      FUN_004a2b28(CONCAT31((int3)((uint)local_3c._4_4_ >> 8),1),&local_64);
      local_3c._0_4_ = (undefined4 *)local_64;
      local_40 = (undefined1 *)0x532dc2;
      FUN_00405594(&local_68,PTR_s_storectrl_dll_007dd440," -scan 0 63 -detect");
      uVar2 = (undefined4 *)local_3c;
      local_3c._0_4_ = (undefined4 *)0x532dce;
      FUN_0049d238(uVar2,local_68,&local_60);
      local_3c = (double)CONCAT44(local_3c._4_4_,0x532dda);
      FUN_004ca094(local_60,0,0);
    }
    local_3c._0_4_ = (undefined4 *)0x532ed4;
    cVar1 = FUN_0049d6e0("/LSIEMU");
    if ((cVar1 != '\0') && (DAT_007dd2fc != '\0')) {
      local_3c._0_4_ = (undefined4 *)0x532eed;
      piVar4 = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
      local_3c._0_4_ = (undefined4 *)0x532efa;
      FUN_004a2b28(0,&local_7c);
      local_3c._0_4_ = (undefined4 *)0x532f0a;
      FUN_0049d238(local_7c,"lsiinfo.txt",&local_78);
      local_3c._0_4_ = (undefined4 *)0x532f15;
      (**(code **)(*piVar4 + 0x68))(piVar4,local_78);
      local_3c._0_4_ = (undefined4 *)0x532f20;
      (**(code **)(*piVar4 + 0x1c))(piVar4,&local_8);
      local_3c._0_4_ = (undefined4 *)0x532f28;
      FUN_0041147c(&stack0xfffffff0);
    }
  }
  else {
    local_3c = (double)CONCAT44(0x532bb0,(undefined4 *)local_3c);
    FUN_0040d438();
    local_24 = (double)in_ST1;
    local_3c = (double)CONCAT44(&stack0xfffffffc,&LAB_00532c25);
    local_40 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = &local_40;
    local_44 = 0x532bc7;
    FUN_0040d438();
    local_24 = (double)(in_ST2 - (float10)10.0);
    local_44 = 0x532bdb;
    FUN_004a2b28(0,&local_44);
    uVar2 = local_44;
    local_44 = 0x532beb;
    FUN_0049d238(uVar2,"lsiinfo.txt",(int)&uStack_2c + 4);
    local_44 = 0x532bf3;
    cVar1 = FUN_0040ae04(uStack_2c._4_4_);
    fVar8 = in_ST3;
    if (cVar1 != '\0') {
      local_44 = 0x532bff;
      uVar2 = FUN_0040ad9c(uStack_2c._4_4_);
      local_44 = 0x532c0a;
      fVar8 = in_ST4;
      FUN_0040b42c(uVar2);
      local_24 = (double)in_ST3;
      local_44 = 0x532c1b;
      (**(code **)(*DAT_00c6ac9c + 0x68))(DAT_00c6ac9c,uStack_2c._4_4_);
    }
    uVar2 = local_3c._4_4_;
    *in_FS_OFFSET = local_40;
    local_3c = (double)CONCAT44(0x532c6d,(undefined4 *)local_3c);
    uVar2 = (**(code **)(*DAT_00c6ac9c + 0x14))(DAT_00c6ac9c,*DAT_00c6ac9c,uVar2);
    local_3c = (double)CONCAT44(0x532c75,(undefined4 *)local_3c);
    FUN_0040a854(uVar2,&local_50);
    local_3c = (double)CONCAT44(0x532c85,(undefined4 *)local_3c);
    FUN_00405594(&local_4c,"LSI-loaded ",local_50);
    local_3c = (double)CONCAT44(0x532c8d,(undefined4 *)local_3c);
    FUN_004c6aec(local_4c);
    local_3c = local_24;
    local_40 = (undefined1 *)0x532ca0;
    FUN_0040e108("yyyymmdd-hhnnsszzz",&local_58);
    local_3c = (double)CONCAT44(0x532cb0,(undefined4 *)local_3c);
    FUN_00405594(&local_54,"LSI-fdate  ",local_58);
    local_3c = (double)CONCAT44(0x532cb8,(undefined4 *)local_3c);
    FUN_004c6aec(local_54);
    local_3c = (double)CONCAT44(0x532cc2,(undefined4 *)local_3c);
    iVar6 = (**(code **)(*DAT_00c6ac9c + 0x14))();
    if (iVar6 < 0x1f) {
LAB_00532d0b:
      local_3c = (double)CONCAT44(0x532d13,(undefined4 *)local_3c);
      FUN_00405278(&local_8);
      local_3c = (double)CONCAT44(0x532d1d,(undefined4 *)local_3c);
      (**(code **)(*DAT_00c6ac9c + 0x44))();
      goto LAB_00532d1d;
    }
    local_3c = (double)CONCAT44(0x532ccc,(undefined4 *)local_3c);
    FUN_0040d438();
    local_3c = (double)fVar8;
    local_40 = local_24._4_4_;
    local_44 = (undefined4)local_24;
    uStack_48 = 0x532cde;
    uVar3 = FUN_004a617c();
    if (extraout_EDX_00 != 0) {
      if (extraout_EDX_00 < 1) goto LAB_00532cee;
      goto LAB_00532d0b;
    }
    if (0x168 < uVar3) goto LAB_00532d0b;
LAB_00532cee:
    local_3c = (double)CONCAT44(0x532cf5,(undefined4 *)local_3c);
    cVar1 = FUN_005333e4(1);
    if (cVar1 == '\0') goto LAB_00532d0b;
    local_3c._4_4_ = (undefined4 *)0x532d06;
    (**(code **)(*DAT_00c6ac9c + 0x1c))(DAT_00c6ac9c,&local_8);
  }
  local_3c = (double)CONCAT44(local_3c._4_4_,0x532f30);
  iVar6 = FUN_00405548(local_8);
  if (0x32 < iVar6) {
    local_40 = (undefined1 *)0x532f3f;
    local_3c._0_4_ = (undefined4 *)&stack0xfffffffc;
    cVar1 = FUN_0053287c();
    if (cVar1 == '\0') {
      DAT_007dd2f8 = '\x01';
    }
    else {
      DAT_007dd2f8 = '\0';
      local_3c._0_4_ = (undefined4 *)0x532f58;
      (**(code **)(*DAT_00c6ac9c + 0x2c))(DAT_00c6ac9c,local_8);
    }
    local_3c = (double)CONCAT44(local_3c._4_4_,0x532f6b);
    FUN_00531a6c(&DAT_00c6ac9c);
    if (DAT_007dd2f0 == '\0') {
      local_3c = (double)CONCAT44(local_3c._4_4_,0x532f7e);
      cVar1 = FUN_0049d6e0(&DAT_00533384);
      if (cVar1 != '\0') goto LAB_00532f82;
    }
    else {
LAB_00532f82:
      local_3c = (double)CONCAT44(local_3c._4_4_,&stack0xfffffffc);
      local_40 = &LAB_00532fc1;
      local_44 = *in_FS_OFFSET;
      *in_FS_OFFSET = &local_44;
      uStack_48 = 0x532f9a;
      FUN_004a2b28(0,&local_84);
      uStack_48 = 0x532faa;
      FUN_0049d238(local_84,"lsiinfo.txt",&local_80);
      uStack_48 = 0x532fb7;
      (**(code **)(*DAT_00c6ac9c + 0x74))(DAT_00c6ac9c,local_80);
      *in_FS_OFFSET = local_44;
    }
    if (DAT_007dd2f8 == '\0') {
      local_3c._0_4_ = (undefined4 *)0x532fe2;
      (**(code **)(*DAT_00c6acc4 + 0x44))();
      local_3c = (double)CONCAT44(local_3c._4_4_,&stack0xfffffffc);
      local_40 = &LAB_00533049;
      local_44 = *in_FS_OFFSET;
      *in_FS_OFFSET = &local_44;
      uStack_48 = 0x533000;
      (**(code **)(*DAT_00c6ac9c + 0x1c))(DAT_00c6ac9c,&local_88);
      uStack_48 = 0x533010;
      iVar6 = FUN_0040588c(&DAT_00533394,local_88);
      if (iVar6 < 1) {
        uStack_48 = 0x533024;
        (**(code **)(*DAT_00c6ac9c + 0x1c))(DAT_00c6ac9c,&local_8c);
        uStack_48 = 0x533034;
        iVar6 = FUN_0040588c(&DAT_005333a4,local_8c);
        if (0 < iVar6) goto LAB_00533038;
      }
      else {
LAB_00533038:
        DAT_007dd3d8 = 1;
      }
      uVar7 = 1;
      uVar2 = (undefined4 *)local_3c;
      *in_FS_OFFSET = local_44;
      local_3c._0_4_ = (undefined4 *)0x53305d;
      FUN_005327ec(&DAT_00c6ac9c,local_44,uVar2);
      local_3c = (double)CONCAT44(local_3c._4_4_,&local_8);
      local_40 = (undefined1 *)0x533074;
      FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"LSITarget",1);
      local_40 = (undefined1 *)0x533081;
      FUN_00405694(local_8,&DAT_005333c8);
      if ((bool)uVar7) {
        DAT_007dd3d8 = 1;
      }
      local_40 = (undefined1 *)0x533097;
      FUN_00405694(local_8,&DAT_005333d4);
      if ((bool)uVar7) {
        DAT_007dd3d8 = 0;
      }
      local_40 = (undefined1 *)0x5330aa;
      FUN_0052ff34(&DAT_00c6ac9c);
      local_40 = (undefined1 *)0x5330b4;
      FUN_005307c8(&DAT_00c6ac9c);
      local_40 = (undefined1 *)0x5330be;
      FUN_00530e48(&DAT_00c6ac9c);
      local_40 = (undefined1 *)0x5330c8;
      FUN_0053226c(&DAT_00c6ac9c);
      local_40 = (undefined1 *)0x5330d2;
      puVar5 = (undefined1 *)(**(code **)(*DAT_00c6ac9c + 0x14))();
      if (-1 < (int)(puVar5 + -1)) {
        uVar7 = puVar5 == (undefined1 *)0x0;
        iVar6 = 0;
        puStack_30 = puVar5;
        do {
          local_40 = (undefined1 *)0x533100;
          local_3c._0_4_ = &local_90;
          (**(code **)(*DAT_00c6ac9c + 0xc))(DAT_00c6ac9c,iVar6,&local_94);
          local_40 = (undefined1 *)0x533115;
          FUN_004057a8(local_94,1,2);
          local_3c = (double)CONCAT44(local_3c._4_4_,0x533125);
          FUN_00405694(local_90,&DAT_005333e0);
          if ((bool)uVar7) {
            local_3c._0_4_ = (undefined4 *)0x53313a;
            (**(code **)(*DAT_00c6ac9c + 0xc))(DAT_00c6ac9c,iVar6,&local_9c);
            local_3c._0_4_ = (undefined4 *)0x53314b;
            FUN_0040a110(local_9c,&local_98);
            local_3c = (double)CONCAT44(local_3c._4_4_,0x53315e);
            (**(code **)(*DAT_00c6acc4 + 0x3c))(DAT_00c6acc4,local_98,iVar6);
          }
          iVar6 = iVar6 + 1;
          puStack_30 = puStack_30 + -1;
          uVar7 = puStack_30 == (undefined1 *)0x0;
        } while (!(bool)uVar7);
      }
    }
  }
  *in_FS_OFFSET = local_3c._4_4_;
  puVar5 = puStack_1c;
LAB_0053317e:
  puStack_1c = puVar5;
  uVar2 = (undefined4)local_24;
  *in_FS_OFFSET = (char *)uStack_2c;
  local_24 = (double)CONCAT44(local_24._4_4_,&LAB_005331b3);
  uStack_2c = (double)CONCAT44(0x53319b,(char *)uStack_2c);
  FUN_0040529c(&local_9c,0x1b,uVar2);
  uStack_2c = (double)CONCAT44(0x5331a3,(char *)uStack_2c);
  FUN_00405278((int)&uStack_2c + 4);
  uStack_2c = (double)CONCAT44(0x5331ab,(char *)uStack_2c);
  FUN_00405278(&local_8);
  return;
}


