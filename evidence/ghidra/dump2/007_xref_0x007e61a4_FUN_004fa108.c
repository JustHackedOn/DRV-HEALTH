// function: FUN_004fa108 @ 004fa108
// reason: xref_0x007e61a4
// signature: undefined FUN_004fa108()

void FUN_004fa108(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_70;
  undefined1 *puStack_6c;
  undefined1 *puStack_68;
  undefined4 uStack_64;
  undefined1 *puStack_60;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  int local_2c;
  undefined4 local_28;
  int *local_24;
  undefined4 local_20;
  undefined1 local_19;
  int local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined2 uStack_c;
  undefined4 local_8;
  
  puStack_50 = &stack0xfffffffc;
  local_3c = 0;
  local_34 = 0;
  local_38 = 0;
  local_20 = 0;
  local_28 = 0;
  puStack_54 = &LAB_004fa3ab;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  local_19 = 0;
  PTR_DAT_007e61a4[param_1 * 0x110] = 0;
  *(undefined4 *)(PTR_DAT_007e61a4 + param_1 * 0x110 + 4) = 0;
  *(undefined4 *)(PTR_DAT_007e61a4 + param_1 * 0x110 + 8) = 0;
  PTR_DAT_007e61a4[param_1 * 0x110 + 0xc] = 0;
  puVar1 = PTR_DAT_007e61a4;
  *(undefined4 *)(PTR_DAT_007e61a4 + param_1 * 0x110 + 0x100) = 0xffffffff;
  *(undefined4 *)(puVar1 + param_1 * 0x110 + 0x104) = 0xffffffff;
  PTR_DAT_007e61a4[param_1 * 0x110 + 0x85] = 0;
  puVar1 = PTR_DAT_007e61a4;
  *(undefined4 *)(PTR_DAT_007e61a4 + param_1 * 0x110 + 0x108) = 0xffffffff;
  *(undefined4 *)(puVar1 + param_1 * 0x110 + 0x10c) = 0xffffffff;
  puVar2 = &stack0xfffffffc;
  local_18 = param_1;
  if ((DAT_007dc5d0 != '\0') && (puVar2 = &stack0xfffffffc, -1 < param_1)) {
    puStack_5c = (undefined1 *)0x4fa1e8;
    FUN_00588a08(param_1,&local_34);
    puStack_5c = (undefined1 *)0x4fa1f5;
    FUN_00405550(&local_34,&DAT_004fa3c4);
    puStack_5c = (undefined1 *)local_34;
    puStack_60 = (undefined1 *)0x4fa203;
    FUN_004a2b28(0,&local_38);
    puVar2 = puStack_5c;
    puStack_5c = (undefined1 *)0x4fa20f;
    FUN_0049d238(local_38,puVar2,&local_20);
    puStack_5c = (undefined1 *)0x4fa217;
    cVar3 = FUN_0040ae04(local_20);
    puVar2 = puStack_50;
    if (cVar3 != '\0') {
      puStack_5c = (undefined1 *)0x4fa227;
      iVar4 = FUN_005bbc68(local_18);
      puVar2 = puStack_50;
      if (iVar4 < 0x201) {
        puStack_60 = &LAB_004fa376;
        uStack_64 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_64;
        local_14 = 0;
        uStack_10 = 0;
        uStack_c = 0;
        puStack_68 = (undefined1 *)0x4fa258;
        puStack_5c = &stack0xfffffffc;
        local_8 = FUN_00404418(&PTR_FUN_0041c4bc,1);
        puStack_6c = &LAB_004fa2ef;
        uStack_70 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_70;
        puStack_68 = &stack0xfffffffc;
        local_24 = (int *)FUN_0044580c(&PTR_LAB_00444838,1,local_20);
        FUN_0040d438();
        local_30 = FUN_00402d70();
        local_2c = 0;
        do {
          FUN_0040e108("yyyymmdd",&local_3c);
          FUN_00405594(&local_28,&DAT_004fa3e8,local_3c);
          (**(code **)(*local_24 + 0x48))(local_24,local_28,local_8);
          FUN_004f9d88();
          local_2c = local_2c + 1;
        } while (local_2c != 0xe);
        (**(code **)(*local_24 + -4))(local_24,1);
        puVar2 = puStack_68;
        *in_FS_OFFSET = uStack_70;
        puStack_68 = (undefined1 *)0x4fa301;
        FUN_00404448(local_8,uStack_70,puVar2);
        if (((float10)0.0 < (float10)CONCAT28(uStack_c,CONCAT44(uStack_10,local_14))) &&
           ((float10)CONCAT28(uStack_c,CONCAT44(uStack_10,local_14)) < (float10)1.0)) {
          local_14 = 0;
          uStack_10 = 0x80000000;
          uStack_c = 0x3fff;
        }
        if ((float10)35.0 < (float10)CONCAT28(uStack_c,CONCAT44(uStack_10,local_14))) {
          local_14 = 0;
          uStack_10 = 0x8c000000;
          uStack_c = 0x4004;
        }
        puStack_68 = (undefined1 *)0x4fa357;
        cVar3 = FUN_00402d70();
        PTR_DAT_007e61a4[local_18 * 0x110] = 'd' - cVar3;
        local_19 = 1;
        *in_FS_OFFSET = uStack_64;
        puVar2 = puStack_50;
      }
    }
  }
  puStack_50 = puVar2;
  puVar2 = puStack_50;
  *in_FS_OFFSET = uStack_58;
  puStack_50 = &LAB_004fa3b2;
  puStack_54 = (undefined1 *)0x4fa39a;
  FUN_0040529c(&local_3c,3,puVar2);
  puStack_54 = (undefined1 *)0x4fa3a2;
  FUN_00405278(&local_28);
  puStack_54 = (undefined1 *)0x4fa3aa;
  FUN_00405278(&local_20);
  return;
}


