// function: FUN_0053fdc0 @ 0053fdc0
// reason: detjmx.dll -detect
// signature: undefined FUN_0053fdc0()

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0053fdc0(uint param_1)

{
  bool bVar1;
  char *pcVar2;
  char cVar3;
  uint uVar4;
  undefined1 *puVar5;
  int iVar6;
  int extraout_EDX;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int *in_FS_OFFSET;
  undefined1 uVar7;
  float10 in_ST0;
  float10 fVar8;
  float10 in_ST1;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  char *local_40;
  undefined1 *local_3c;
  char *local_38;
  undefined1 *puStack_34;
  undefined8 local_30;
  int local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int local_10;
  
  local_20 = &stack0xfffffffc;
  iVar6 = 0xb;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_24 = &LAB_00540247;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  puVar5 = &stack0xfffffffc;
  if (*(int *)PTR_DAT_007e6a50 != 2) goto LAB_0054021f;
  fVar8 = in_ST0;
  puVar5 = &stack0xfffffffc;
  if (0.0 < _DAT_007dd414) {
    local_30 = (double)CONCAT44(0x53fe0d,(undefined4)local_30);
    fVar8 = in_ST1;
    FUN_0040d438();
    local_30 = (double)in_ST0;
    puStack_34 = DAT_007dd418;
    local_38 = DAT_007dd414;
    local_3c = (undefined1 *)0x53fe25;
    uVar4 = FUN_004a617c();
    puVar5 = local_20;
    if (extraout_EDX == 0) {
      if (uVar4 < 600) {
LAB_0053fe35:
        local_30 = (double)CONCAT44(&stack0xfffffffc,0x53fe3b);
        cVar3 = FUN_0053fd18();
        puVar5 = local_20;
        if (cVar3 != '\0') {
          local_30 = (double)CONCAT44(0x53fe4e,(undefined4)local_30);
          cVar3 = FUN_0049d6e0("/MINRAIDCACHE");
          puVar5 = local_20;
          if (cVar3 == '\0') goto LAB_0054021f;
        }
      }
    }
    else if (extraout_EDX < 0) goto LAB_0053fe35;
  }
  local_20 = puVar5;
  local_30 = (double)CONCAT44(&stack0xfffffffc,&LAB_00540215);
  puStack_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_34;
  if (DAT_00c6aca4 == (int *)0x0) {
    local_38 = (char *)0x53fe85;
    DAT_00c6aca4 = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
  }
  if (DAT_00c6accc == (int *)0x0) {
    local_38 = (char *)0x53fe9f;
    DAT_00c6accc = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
  }
  if ((int)param_1 < 0) {
    local_38 = (char *)0x53feb6;
    FUN_0053fb70(&stack0xffffffec);
    bVar1 = false;
    puVar5 = (undefined1 *)((param_1 ^ (int)param_1 >> 0x1f) - ((int)param_1 >> 0x1f));
    if (-1 < (int)(puVar5 + -1)) {
      local_10 = 0;
      local_20 = puVar5;
      do {
        if ((((-1 < local_10) && (local_10 < 199)) && (PTR_DAT_007e60b8[local_10 * 0x11] != '\0'))
           && (PTR_DAT_007e60b8[local_10 * 0x11 + 4] == '\x0e')) {
          bVar1 = true;
          break;
        }
        local_10 = local_10 + 1;
        local_20 = local_20 + -1;
      } while (local_20 != (undefined1 *)0x0);
    }
    if (!bVar1) {
      _DAT_007dd414 = -1.0;
    }
  }
  if (_DAT_007dd414 == -1.0) {
    local_38 = (char *)0x53ff4f;
    (**(code **)(*DAT_00c6aca4 + 0x44))();
    local_38 = (char *)0x53ff59;
    (**(code **)(*DAT_00c6accc + 0x44))();
  }
  local_38 = (char *)0x53ff63;
  cVar3 = FUN_0049d6e0("/JMBEMUX");
  if (cVar3 == '\0') {
    if ((int)param_1 < 0) {
      if (_DAT_007dd414 <= 0.0) {
        local_38 = (char *)0x540000;
        iVar6 = FUN_0049c20c(unaff_EBX,0x2c);
        if (0 < iVar6) {
          bVar1 = true;
          local_38 = (char *)0x540011;
          puVar5 = (undefined1 *)FUN_0049c20c(unaff_EBX,0x2c);
          if (0 < (int)puVar5) {
            local_10 = 1;
            local_20 = puVar5;
            do {
              if (bVar1) {
                puStack_34 = (undefined1 *)((int)&local_30 + 4);
                local_3c = (undefined1 *)0x540036;
                FUN_0049c288(unaff_EBX,local_10,0x2c);
                local_3c = (undefined1 *)0x540043;
                FUN_0040a9fc(local_30._4_4_,999);
                local_3c = (undefined1 *)0x540048;
                cVar3 = FUN_0053fdc0();
                if (cVar3 == '\0') goto LAB_0054004c;
                bVar1 = true;
              }
              else {
LAB_0054004c:
                bVar1 = false;
              }
              local_10 = local_10 + 1;
              local_20 = local_20 + -1;
            } while (local_20 != (undefined1 *)0x0);
          }
        }
        *in_FS_OFFSET = (int)puStack_34;
        puVar5 = local_20;
      }
      else {
        *in_FS_OFFSET = (int)puStack_34;
        puVar5 = local_20;
      }
      goto LAB_0054021f;
    }
    local_38 = "-- CONTROLLER ";
    local_3c = (undefined1 *)0x540080;
    FUN_0040a854(param_1,&puStack_34);
    local_3c = puStack_34;
    local_40 = " START --";
    local_44 = 0x540095;
    FUN_00405608(&local_30,3);
    local_44 = 0x5400a2;
    iVar6 = (**(code **)(*DAT_00c6aca4 + 0x54))(DAT_00c6aca4,(undefined4)local_30);
    bVar1 = false;
    if (iVar6 < 0) {
      puStack_34 = &stack0xffffffe8;
      local_3c = (undefined1 *)0x5400be;
      FUN_0040a854(param_1,&local_40);
      local_3c = (undefined1 *)0x5400ce;
      FUN_00405594(&local_3c,"detjmx.dll -detect ",local_40);
      local_40 = (char *)0x5400dc;
      FUN_004a2b28(1,&local_44);
      puVar5 = local_3c;
      local_3c = (undefined1 *)0x5400e8;
      FUN_0049d238(local_44,puVar5,&local_38);
      local_3c = (undefined1 *)0x5400f4;
      FUN_004ca094(local_38,0,0);
      local_3c = (undefined1 *)0x5400f9;
      FUN_0040d438();
      _DAT_007dd414 = (double)fVar8;
    }
  }
  else {
    local_3c = &LAB_0053ffaa;
    local_40 = (char *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_40;
    local_44 = 0x53ff7f;
    local_38 = &stack0xfffffffc;
    FUN_004a2b28(0,&local_28);
    local_44 = 0x53ff8f;
    FUN_0049d238(local_28,"jmbinfox.txt",&local_24);
    local_44 = 0x53ff9c;
    (**(code **)(*DAT_00c6aca4 + 0x68))(DAT_00c6aca4,local_24);
    bVar1 = true;
    *in_FS_OFFSET = (int)local_40;
    local_38 = (char *)0x53ffc1;
    (**(code **)(*DAT_00c6aca4 + 0x1c))(DAT_00c6aca4,&stack0xffffffe8);
  }
  local_38 = (char *)0x540108;
  iVar6 = FUN_00405548(unaff_ESI);
  if (0x32 < iVar6) {
    local_38 = (char *)0x54011e;
    (**(code **)(*DAT_00c6aca4 + 0x1c))(DAT_00c6aca4,&local_48);
    local_38 = (char *)0x540129;
    FUN_00405550(&local_48,unaff_ESI);
    local_38 = (char *)0x540136;
    (**(code **)(*DAT_00c6aca4 + 0x2c))(DAT_00c6aca4,local_48);
    local_3c = &LAB_0054017b;
    local_40 = (char *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_40;
    local_38 = &stack0xfffffffc;
    if (!bVar1) {
      local_44 = 0x540154;
      local_38 = &stack0xfffffffc;
      FUN_004a2b28(0,&local_50);
      local_44 = 0x540164;
      FUN_0049d238(local_50,"jmbinfox.txt",&local_4c);
      local_44 = 0x540171;
      (**(code **)(*DAT_00c6aca4 + 0x74))(DAT_00c6aca4,local_4c);
    }
    pcVar2 = local_38;
    *in_FS_OFFSET = (int)local_40;
    local_38 = (char *)0x54018f;
    puVar5 = (undefined1 *)(**(code **)(*DAT_00c6aca4 + 0x14))(DAT_00c6aca4,*DAT_00c6aca4,pcVar2);
    if (-1 < (int)(puVar5 + -1)) {
      uVar7 = puVar5 == (undefined1 *)0x0;
      local_10 = 0;
      local_20 = puVar5;
      do {
        local_38 = (char *)&local_54;
        local_3c = (undefined1 *)0x5401b3;
        (**(code **)(*DAT_00c6aca4 + 0xc))(DAT_00c6aca4,local_10,&local_58);
        local_3c = (undefined1 *)0x5401c5;
        FUN_004057a8(local_58,1,2);
        local_38 = (char *)0x5401d2;
        FUN_00405694(local_54,&DAT_005402f4);
        if ((bool)uVar7) {
          local_38 = (char *)0x5401e4;
          (**(code **)(*DAT_00c6aca4 + 0xc))(DAT_00c6aca4,local_10,&local_60);
          local_38 = (char *)0x5401ef;
          FUN_0040a110(local_60,&local_5c);
          local_38 = (char *)0x5401ff;
          (**(code **)(*DAT_00c6accc + 0x3c))(DAT_00c6accc,local_5c,local_10);
        }
        local_10 = local_10 + 1;
        local_20 = local_20 + -1;
        uVar7 = local_20 == (undefined1 *)0x0;
      } while (!(bool)uVar7);
    }
  }
  *in_FS_OFFSET = (int)puStack_34;
  puVar5 = local_20;
LAB_0054021f:
  local_20 = puVar5;
  puVar5 = local_20;
  *in_FS_OFFSET = local_28;
  local_20 = &LAB_0054024e;
  local_24 = (undefined1 *)0x540239;
  FUN_0040529c(&local_60,0x10,puVar5);
  local_24 = (undefined1 *)0x540246;
  FUN_0040529c(&stack0xffffffe8,2);
  return;
}


