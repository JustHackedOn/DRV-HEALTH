// function: FUN_00553e04 @ 00553e04
// reason: temperature
// signature: undefined FUN_00553e04()

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00553e04(undefined4 param_1,uint param_2)

{
  undefined4 *puVar1;
  char *pcVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  undefined4 extraout_EDX;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar8;
  float10 in_ST1;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  char *local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined1 *local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined1 *local_9c;
  undefined4 *local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined1 *local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined1 *local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined1 *local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 *local_54;
  undefined *local_50;
  undefined1 *local_4c;
  undefined1 **local_48;
  char *local_44;
  undefined1 *local_40;
  undefined1 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  int iStack_30;
  undefined8 local_2c;
  int *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined1 local_c [4];
  undefined4 uStack_8;
  
  local_1c = &stack0xfffffffc;
  iVar7 = 0x1a;
  do {
    uStack_8 = 0;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  local_20 = &LAB_005545af;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  if (*(int *)PTR_DAT_007e6a50 != 2) {
    uStack_8 = 0;
    local_1c = &stack0xfffffffc;
    goto LAB_00554584;
  }
  iVar7 = CONCAT22((short)((uint)PTR_DAT_007e6a50 >> 0x10),
                   (ushort)(_DAT_007dd42c < 0.0) << 8 | (ushort)NAN(_DAT_007dd42c) << 10 |
                   (ushort)(_DAT_007dd42c == 0.0) << 0xe);
  fVar8 = in_ST0;
  puVar3 = &stack0xfffffffc;
  if (_DAT_007dd42c < 0.0 || (_DAT_007dd42c == 0.0) != 0) {
LAB_00553e89:
    local_1c = puVar3;
    local_2c = (double)CONCAT44(0x553e8e,(uint)local_2c);
    FUN_0040d438(iVar7,param_2);
    _DAT_007dd42c = (double)fVar8;
    uStack_8 = uStack_8 & 0xffffff;
    local_2c = (double)CONCAT44(&stack0xfffffffc,&LAB_0055457a);
    iStack_30 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&iStack_30;
    if (DAT_00c6acb4 == (int *)0x0) {
      local_34 = (undefined1 *)0x553ebc;
      DAT_00c6acb4 = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
    }
    else {
      local_34 = (undefined1 *)0x553ecd;
      (**(code **)(*DAT_00c6acb4 + 0x44))();
    }
    local_34 = (undefined1 *)0x553ed7;
    cVar4 = FUN_0049d6e0("/ATTOEMU");
    if (cVar4 == '\0') {
      local_34 = (undefined1 *)0x553f3e;
      FUN_00405278(local_c);
      local_34 = &stack0xfffffff0;
      local_38 = (undefined1 *)0x553f4c;
      FUN_004a2b28(CONCAT31((int3)((uint)local_34 >> 8),1),&local_3c);
      local_38 = local_3c;
      local_3c = (undefined1 *)0x553f63;
      FUN_00405594(&local_40,PTR_s_detat_dll_007dd45c," -x \"blockdevinfo all\"");
      puVar3 = local_38;
      local_38 = (undefined1 *)0x553f6f;
      FUN_0049d238(puVar3,local_40,&local_38);
      puVar3 = local_38;
      local_38 = (undefined1 *)0x553f7b;
      FUN_004ca094(puVar3,0,0);
      local_38 = (undefined1 *)0x553f88;
      (**(code **)(*DAT_00c6acb4 + 0x2c))(DAT_00c6acb4,unaff_EBX);
      local_34 = (undefined1 *)0x553f93;
      FUN_0040a110(unaff_EBX,&local_44);
      local_34 = (undefined1 *)0x553fa0;
      iVar7 = FUN_0040588c("NO CONTROLLERS F",local_44);
      if (iVar7 == 0) {
        local_34 = (undefined1 *)0x553fb4;
        local_24 = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
        local_34 = &stack0xffffffec;
        local_38 = (undefined1 *)0x553fc5;
        FUN_004a2b28(CONCAT31((int3)((uint)local_34 >> 8),1),&local_4c);
        local_38 = local_4c;
        local_3c = (undefined1 *)0x553fdc;
        FUN_00405594(&local_50,PTR_s_detat_dll_007dd45c," -x \"drivehealthstatus all\"");
        puVar3 = local_38;
        local_38 = (undefined1 *)0x553fe8;
        FUN_0049d238(puVar3,local_50,&local_48);
        local_38 = (undefined1 *)0x553ff4;
        FUN_004ca094(local_48,0,0);
        local_38 = (undefined1 *)0x553fff;
        (**(code **)(*local_24 + 0x2c))(local_24,unaff_ESI);
        local_38 = (undefined1 *)0x55400e;
        (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,"// drivehealthstatus all");
        local_38 = (undefined1 *)0x554016;
        iVar7 = (**(code **)(*local_24 + 0x14))();
        if (-1 < iVar7 + -1) {
          local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          local_1c = (undefined1 *)0x0;
          do {
            local_38 = (undefined1 *)0x554034;
            (**(code **)(*local_24 + 0xc))(local_24,local_1c,&local_54);
            local_38 = (undefined1 *)0x554041;
            (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,local_54);
            local_1c = local_1c + 1;
            iVar7 = local_2c._4_4_ + -1;
            local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          } while (iVar7 != 0);
        }
        local_38 = (undefined1 *)0x554054;
        FUN_0040a110(unaff_ESI,&local_58);
        local_38 = (undefined1 *)0x554061;
        iVar7 = FUN_0040588c("SMARTDISABLED",local_58);
        if (0 < iVar7) {
          local_38 = (undefined1 *)0x554071;
          (**(code **)(*local_24 + 0x44))();
          local_38 = &stack0xffffffec;
          local_3c = (undefined1 *)0x55407f;
          FUN_004a2b28(CONCAT31((int3)((uint)local_38 >> 8),1),&local_60);
          local_3c = local_60;
          local_40 = (undefined1 *)0x554096;
          FUN_00405594(&local_64,PTR_s_detat_dll_007dd45c," -x \"set drivehealth enabled\"");
          puVar3 = local_3c;
          local_3c = (undefined1 *)0x5540a2;
          FUN_0049d238(puVar3,local_64,&local_5c);
          local_3c = (undefined1 *)0x5540ae;
          FUN_004ca094(local_5c,0,0);
          local_3c = (undefined1 *)0x5540b9;
          (**(code **)(*local_24 + 0x2c))(local_24,unaff_ESI);
          local_3c = (undefined1 *)0x5540c8;
          (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,"// set drivehealth enabled");
          local_3c = (undefined1 *)0x5540d0;
          iVar7 = (**(code **)(*local_24 + 0x14))();
          if (-1 < iVar7 + -1) {
            local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
            local_1c = (undefined1 *)0x0;
            do {
              local_3c = (undefined1 *)0x5540ee;
              (**(code **)(*local_24 + 0xc))(local_24,local_1c,&local_6c);
              local_3c = (undefined1 *)0x5540fe;
              FUN_00405594(&local_68,&DAT_005546e0,local_6c);
              local_3c = (undefined1 *)0x55410b;
              (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,local_68);
              local_1c = local_1c + 1;
              iVar7 = local_2c._4_4_ + -1;
              local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
            } while (iVar7 != 0);
          }
          local_3c = (undefined1 *)0x55411b;
          (**(code **)(*local_24 + 0x44))();
          local_3c = &stack0xffffffec;
          local_40 = (undefined1 *)0x554129;
          FUN_004a2b28(CONCAT31((int3)((uint)local_3c >> 8),1),&local_74);
          local_40 = local_74;
          local_44 = (char *)0x554140;
          FUN_00405594(&local_78,PTR_s_detat_dll_007dd45c," -x \"drivehealthstatus all\"");
          puVar3 = local_40;
          local_40 = (undefined1 *)0x55414c;
          FUN_0049d238(puVar3,local_78,&local_70);
          local_40 = (undefined1 *)0x554158;
          FUN_004ca094(local_70,0,0);
          local_40 = (undefined1 *)0x554163;
          (**(code **)(*local_24 + 0x2c))(local_24,unaff_ESI);
          local_40 = (undefined1 *)0x554172;
          (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,"// drivehealthstatus all (2)");
          local_40 = (undefined1 *)0x55417a;
          iVar7 = (**(code **)(*local_24 + 0x14))();
          if (-1 < iVar7 + -1) {
            local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
            local_1c = (undefined1 *)0x0;
            do {
              local_38 = (undefined1 *)0x554198;
              (**(code **)(*local_24 + 0xc))(local_24,local_1c,&local_80);
              local_38 = (undefined1 *)0x5541a8;
              FUN_00405594(&local_7c,&DAT_005546e0,local_80);
              local_38 = (undefined1 *)0x5541b5;
              (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,local_7c);
              local_1c = local_1c + 1;
              iVar7 = local_2c._4_4_ + -1;
              local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
            } while (iVar7 != 0);
          }
        }
        local_38 = (undefined1 *)0x5541c5;
        (**(code **)(*local_24 + 0x44))();
        local_38 = &stack0xffffffec;
        local_3c = (undefined1 *)0x5541d6;
        FUN_004a2b28(CONCAT31((int3)((uint)local_38 >> 8),1),&local_88);
        local_3c = local_88;
        local_40 = (undefined *)0x5541f3;
        FUN_00405594(&local_8c,PTR_s_detat_dll_007dd45c," -x \"virtualdriveinfo\"");
        puVar3 = local_3c;
        local_3c = (undefined1 *)0x554202;
        FUN_0049d238(puVar3,local_8c,&local_84);
        local_3c = (undefined1 *)0x55420e;
        FUN_004ca094(local_84,0,0);
        local_3c = (undefined1 *)0x554219;
        (**(code **)(*local_24 + 0x2c))(local_24,unaff_ESI);
        local_3c = (undefined1 *)0x554228;
        (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,"// virtualdriveinfo");
        local_3c = (undefined1 *)0x554230;
        iVar7 = (**(code **)(*local_24 + 0x14))();
        if (-1 < iVar7 + -1) {
          local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          local_1c = (undefined1 *)0x0;
          do {
            local_3c = (undefined1 *)0x554251;
            (**(code **)(*local_24 + 0xc))(local_24,local_1c,&local_90);
            local_3c = (undefined1 *)0x554261;
            (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,local_90);
            local_1c = local_1c + 1;
            iVar7 = local_2c._4_4_ + -1;
            local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          } while (iVar7 != 0);
        }
        local_3c = (undefined1 *)0x554274;
        FUN_00553cb8(&local_24,&stack0xffffffe8);
        local_3c = (undefined1 *)0x55427e;
        iVar7 = FUN_0049c20c(unaff_EDI,0x2c);
        if (0 < iVar7) {
          local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          local_1c = (undefined1 *)0x1;
          do {
            local_3c = (undefined1 *)0x554298;
            (**(code **)(*local_24 + 0x44))();
            local_3c = &stack0xffffffec;
            local_40 = PTR_s_detat_dll_007dd45c;
            local_44 = " -x \"virtualdriveinfo ";
            local_48 = &local_9c;
            local_4c = (undefined1 *)0x5542bb;
            FUN_0049c288(unaff_EDI,local_1c,0x2c);
            local_4c = local_9c;
            local_50 = &DAT_00554770;
            local_54 = (undefined4 *)0x5542d6;
            FUN_00405608(&local_98,4);
            local_54 = local_98;
            local_58 = 0x5542ea;
            FUN_004a2b28(1,&local_a0);
            puVar1 = local_54;
            local_54 = (undefined4 *)0x5542fc;
            FUN_0049d238(local_a0,puVar1,&local_94);
            local_54 = (undefined4 *)0x55430b;
            FUN_004ca094(local_94,0,0);
            local_54 = (undefined4 *)0x554316;
            (**(code **)(*local_24 + 0x2c))(local_24,unaff_ESI);
            local_54 = &local_a8;
            local_58 = 0x55432a;
            FUN_0049c288(unaff_EDI,local_1c,0x2c);
            local_58 = 0x554340;
            FUN_00405594(&local_a4,"// VDINFO ",local_a8);
            local_58 = 0x554350;
            (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,local_a4);
            local_58 = 0x554358;
            iVar7 = (**(code **)(*local_24 + 0x14))();
            if (-1 < iVar7 + -1) {
              local_2c = (double)CONCAT44(local_2c._4_4_,iVar7);
              local_20 = (undefined1 *)0x0;
              do {
                local_3c = (undefined1 *)0x554379;
                (**(code **)(*local_24 + 0xc))(local_24,local_20,&local_ac);
                local_3c = (undefined1 *)0x554389;
                (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,local_ac);
                local_20 = local_20 + 1;
                iVar7 = (uint)local_2c + -1;
                local_2c = (double)CONCAT44(local_2c._4_4_,iVar7);
              } while (iVar7 != 0);
            }
            local_1c = local_1c + 1;
            iVar7 = local_2c._4_4_ + -1;
            local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          } while (iVar7 != 0);
        }
        local_3c = (undefined1 *)0x5543a5;
        (**(code **)(*local_24 + 0x44))();
        local_3c = &stack0xffffffec;
        local_40 = (undefined1 *)0x5543b6;
        FUN_004a2b28(CONCAT31((int3)((uint)local_3c >> 8),1),&local_b4);
        local_40 = local_b4;
        local_44 = (char *)0x5543d3;
        FUN_00405594(&local_b8,PTR_s_detat_dll_007dd45c," -x \"drivehealthdisplay all\"");
        puVar3 = local_40;
        local_40 = (undefined1 *)0x5543e5;
        FUN_0049d238(puVar3,local_b8,&local_b0);
        local_40 = (undefined1 *)0x5543f4;
        FUN_004ca094(local_b0,0,0);
        local_40 = (undefined1 *)0x5543ff;
        (**(code **)(*local_24 + 0x2c))(local_24,unaff_ESI);
        local_40 = (undefined1 *)0x55440e;
        (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,"// drivehealthdisplay");
        local_40 = (undefined1 *)0x554416;
        iVar7 = (**(code **)(*local_24 + 0x14))();
        if (-1 < iVar7 + -1) {
          local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          local_1c = (undefined1 *)0x0;
          do {
            local_40 = (undefined1 *)0x554437;
            (**(code **)(*local_24 + 0xc))(local_24,local_1c,&local_bc);
            local_40 = (undefined1 *)0x554447;
            (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,local_bc);
            local_1c = local_1c + 1;
            iVar7 = local_2c._4_4_ + -1;
            local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          } while (iVar7 != 0);
        }
        local_40 = (undefined1 *)0x554457;
        (**(code **)(*local_24 + 0x44))();
        local_40 = &stack0xffffffec;
        local_44 = (char *)0x554468;
        FUN_004a2b28(CONCAT31((int3)((uint)local_40 >> 8),1),&local_c4);
        local_44 = local_c4;
        local_48 = (undefined1 **)0x554485;
        FUN_00405594(&local_c8,PTR_s_detat_dll_007dd45c," -x \"get temperature\"");
        pcVar2 = local_44;
        local_44 = (char *)0x554497;
        FUN_0049d238(pcVar2,local_c8,&local_c0);
        local_44 = (char *)0x5544a6;
        FUN_004ca094(local_c0,0,0);
        local_44 = (char *)0x5544b1;
        (**(code **)(*local_24 + 0x2c))(local_24,unaff_ESI);
        local_44 = (char *)0x5544c0;
        (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,"// temperature");
        local_44 = (char *)0x5544c8;
        iVar7 = (**(code **)(*local_24 + 0x14))();
        if (-1 < iVar7 + -1) {
          local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          local_1c = (undefined1 *)0x0;
          do {
            local_34 = (undefined1 *)0x5544e9;
            (**(code **)(*local_24 + 0xc))(local_24,local_1c,&local_cc);
            local_34 = (undefined1 *)0x5544f9;
            (**(code **)(*DAT_00c6acb4 + 0x38))(DAT_00c6acb4,local_cc);
            local_1c = local_1c + 1;
            iVar7 = local_2c._4_4_ + -1;
            local_2c = (double)CONCAT44(iVar7,(uint)local_2c);
          } while (iVar7 != 0);
        }
        local_34 = (undefined1 *)0x554509;
        FUN_0041147c(&local_24);
      }
    }
    else {
      local_38 = &LAB_00553f1a;
      local_3c = (undefined1 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_3c;
      local_40 = (undefined1 *)0x553ef3;
      local_34 = &stack0xfffffffc;
      FUN_004a2b28(0,&local_34);
      local_40 = (undefined1 *)0x553f03;
      FUN_0049d238(local_34,"lattoinfo.txt",&iStack_30);
      local_40 = (undefined1 *)0x553f10;
      (**(code **)(*DAT_00c6acb4 + 0x68))(DAT_00c6acb4,iStack_30);
      *in_FS_OFFSET = (int)local_3c;
      local_34 = (undefined1 *)0x553f31;
      (**(code **)(*DAT_00c6acb4 + 0x1c))(DAT_00c6acb4,&stack0xfffffff0);
    }
    local_34 = (undefined1 *)0x554513;
    iVar7 = (**(code **)(*DAT_00c6acb4 + 0x14))();
    if (0 < iVar7) {
      local_38 = &LAB_00554562;
      local_3c = (undefined1 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_3c;
      local_40 = (undefined1 *)0x554532;
      local_34 = &stack0xfffffffc;
      FUN_004a2b28(0,&local_d4);
      local_40 = (undefined1 *)0x554548;
      FUN_0049d238(local_d4,"lattoinfo.txt",&local_d0);
      local_40 = (undefined1 *)0x554558;
      (**(code **)(*DAT_00c6acb4 + 0x74))(DAT_00c6acb4,local_d0);
      *in_FS_OFFSET = (int)local_3c;
      uStack_8 = CONCAT13(1,(undefined3)uStack_8);
    }
    *in_FS_OFFSET = iStack_30;
  }
  else {
    local_2c = (double)CONCAT44(0x553e4d,(uint)local_2c);
    fVar8 = in_ST1;
    FUN_0040d438();
    local_2c = (double)in_ST0;
    iStack_30 = DAT_007dd430;
    local_34 = DAT_007dd42c;
    local_38 = (undefined1 *)0x553e65;
    uVar5 = FUN_004a617c();
    local_2c = (double)CONCAT44(extraout_EDX,uVar5);
    iStack_30 = 0x553e6c;
    uVar6 = FUN_0053171c();
    iVar7 = local_2c._4_4_;
    param_2 = (uint)local_2c;
    puVar3 = local_1c;
    if ((int)uVar6 >> 0x1f == local_2c._4_4_) {
      if (uVar6 <= (uint)local_2c) goto LAB_00553e89;
    }
    else if ((int)uVar6 >> 0x1f <= local_2c._4_4_) goto LAB_00553e89;
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
  }
LAB_00554584:
  puVar3 = local_1c;
  *in_FS_OFFSET = (int)local_24;
  local_1c = &LAB_005545b6;
  local_20 = (undefined1 *)0x5545a1;
  FUN_0040529c(&local_d4,0x2a,puVar3);
  local_20 = (undefined1 *)0x5545ae;
  FUN_0040529c(&stack0xffffffe8,4);
  return;
}


