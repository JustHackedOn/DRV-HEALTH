// function: FUN_00533644 @ 00533644
// reason: detw.dll
// signature: undefined FUN_00533644()

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00533644(void)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  undefined4 extraout_EDX;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  int *in_FS_OFFSET;
  undefined1 uVar6;
  float10 in_ST0;
  float10 fVar7;
  float10 in_ST1;
  int iStack_44;
  undefined1 *local_40;
  int *local_3c;
  int *local_38;
  int iStack_34;
  undefined8 local_30;
  int local_28;
  int *local_24;
  undefined1 *local_20;
  int local_10;
  int local_c;
  undefined4 uStack_8;
  
  local_20 = &stack0xfffffffc;
  local_10 = 7;
  do {
    uStack_8 = 0;
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_24 = (int *)&LAB_00533913;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  if (*(int *)PTR_DAT_007e6a50 != 2) {
    uStack_8 = 0;
    local_20 = &stack0xfffffffc;
    goto LAB_005338f0;
  }
  local_30 = (double)CONCAT44(0x53367d,(uint)local_30);
  cVar2 = FUN_004a695c();
  if (cVar2 != '\0') {
    local_30 = (double)CONCAT44(0x533690,(uint)local_30);
    FUN_004052cc(&PTR_s_detw_dll_007dd444,"detw64.dll");
  }
  fVar7 = in_ST0;
  if (_DAT_007dd3ec <= 0.0) {
LAB_005336e2:
    local_30 = (double)CONCAT44(0x5336e7,(uint)local_30);
    FUN_0040d438();
    _DAT_007dd3ec = (double)fVar7;
    uStack_8 = uStack_8 & 0xffffff;
    local_30 = (double)CONCAT44(&stack0xfffffffc,&LAB_005338e6);
    iStack_34 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&iStack_34;
    if (DAT_00c6aca0 == (int *)0x0) {
      local_38 = (int *)0x533715;
      DAT_00c6aca0 = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
    }
    else {
      local_38 = (int *)0x533726;
      (**(code **)(*DAT_00c6aca0 + 0x44))();
    }
    if (DAT_00c6acc8 == (int *)0x0) {
      local_38 = (int *)0x53373b;
      DAT_00c6acc8 = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
    }
    else {
      local_38 = (int *)0x53374c;
      (**(code **)(*DAT_00c6acc8 + 0x44))();
    }
    local_38 = (int *)0x533756;
    cVar2 = FUN_0049d6e0("/3WEMU");
    if (cVar2 == '\0') {
      local_38 = &local_10;
      local_3c = (int *)0x5337c0;
      FUN_004a2b28(CONCAT31((int3)((uint)local_38 >> 8),1),&local_24);
      local_3c = local_24;
      local_40 = (undefined1 *)0x5337d7;
      FUN_00405594(&local_28,PTR_s_detw_dll_007dd444," -detect");
      piVar1 = local_3c;
      local_3c = (int *)0x5337e3;
      FUN_0049d238(piVar1,local_28,&local_20);
      local_3c = (int *)0x5337ef;
      FUN_004ca094(local_20,0,0);
    }
    else {
      local_3c = (int *)&LAB_00533799;
      local_40 = (undefined1 *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&local_40;
      iStack_44 = 0x533772;
      local_38 = (int *)&stack0xfffffffc;
      FUN_004a2b28(0,&stack0xffffffe4);
      iStack_44 = 0x533782;
      FUN_0049d238(unaff_EDI,"l3winfo.txt",&stack0xffffffe8);
      iStack_44 = 0x53378f;
      (**(code **)(*DAT_00c6aca0 + 0x68))(DAT_00c6aca0,unaff_ESI);
      *in_FS_OFFSET = (int)local_40;
      local_38 = (int *)0x5337b0;
      (**(code **)(*DAT_00c6aca0 + 0x1c))(DAT_00c6aca0,&local_10);
    }
    local_3c = (int *)0x5337f7;
    iVar5 = FUN_00405548(local_10);
    if (0x32 < iVar5) {
      local_3c = (int *)0x53380d;
      (**(code **)(*DAT_00c6aca0 + 0x2c))(DAT_00c6aca0,local_10);
      local_40 = &LAB_0053384c;
      iStack_44 = *in_FS_OFFSET;
      *in_FS_OFFSET = (int)&iStack_44;
      local_3c = (int *)&stack0xfffffffc;
      FUN_004a2b28(0,&local_30);
      FUN_0049d238((uint)local_30,"l3winfo.txt",(int)&local_30 + 4);
      (**(code **)(*DAT_00c6aca0 + 0x74))(DAT_00c6aca0,local_30._4_4_);
      piVar1 = local_3c;
      *in_FS_OFFSET = iStack_44;
      local_3c = (int *)0x533860;
      iVar5 = (**(code **)(*DAT_00c6aca0 + 0x14))(DAT_00c6aca0,*DAT_00c6aca0,piVar1);
      if (-1 < iVar5 + -1) {
        uVar6 = iVar5 == 0;
        local_c = 0;
        do {
          local_3c = &iStack_34;
          local_40 = (undefined1 *)0x533884;
          (**(code **)(*DAT_00c6aca0 + 0xc))(DAT_00c6aca0,local_c,&local_38);
          local_40 = (undefined1 *)0x533896;
          FUN_004057a8(local_38,1,2);
          local_3c = (int *)0x5338a3;
          FUN_00405694(iStack_34,&DAT_0053397c);
          if ((bool)uVar6) {
            local_3c = (int *)0x5338b5;
            (**(code **)(*DAT_00c6aca0 + 0xc))(DAT_00c6aca0,local_c,&local_40);
            local_3c = (int *)0x5338c0;
            FUN_0040a110(local_40,&local_3c);
            piVar1 = local_3c;
            local_3c = (int *)0x5338d0;
            (**(code **)(*DAT_00c6acc8 + 0x3c))(DAT_00c6acc8,piVar1,local_c);
          }
          local_c = local_c + 1;
          iVar5 = iVar5 + -1;
          uVar6 = iVar5 == 0;
        } while (!(bool)uVar6);
      }
      uStack_8 = CONCAT13(1,(undefined3)uStack_8);
    }
    *in_FS_OFFSET = (int)local_38;
  }
  else {
    local_30 = (double)CONCAT44(0x5336a6,(uint)local_30);
    fVar7 = in_ST1;
    FUN_0040d438();
    local_30 = (double)in_ST0;
    iStack_34 = DAT_007dd3f0;
    local_38 = DAT_007dd3ec;
    local_3c = (int *)0x5336be;
    uVar3 = FUN_004a617c();
    local_30 = (double)CONCAT44(extraout_EDX,uVar3);
    iStack_34 = 0x5336c5;
    uVar4 = FUN_0053171c();
    if ((int)uVar4 >> 0x1f == local_30._4_4_) {
      if (uVar4 <= (uint)local_30) goto LAB_005336e2;
    }
    else if ((int)uVar4 >> 0x1f <= local_30._4_4_) goto LAB_005336e2;
    uStack_8 = CONCAT13(1,(undefined3)uStack_8);
  }
LAB_005338f0:
  piVar1 = local_24;
  *in_FS_OFFSET = local_30._4_4_;
  local_24 = (int *)&LAB_0053391a;
  local_28 = 0x53390a;
  FUN_0040529c(&local_40,0xb,piVar1);
  local_28 = 0x533912;
  FUN_00405278(&local_10);
  return;
}


