// function: FUN_00546140 @ 00546140
// reason: func_0x00546140
// signature: undefined FUN_00546140()

void FUN_00546140(int param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puStack_5c;
  int iStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_3c;
  undefined1 local_35;
  int local_34;
  int local_30;
  int local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c;
  int local_18;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_48 = 0;
  local_40 = 0;
  local_44 = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_50 = (undefined1 *)0x546169;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_2);
  puStack_50 = (undefined1 *)0x546171;
  FUN_00405738(local_10);
  puStack_50 = (undefined1 *)0x546179;
  FUN_00405738(param_5);
  puStack_50 = (undefined1 *)0x546181;
  FUN_00405738(param_4);
  puStack_54 = &LAB_0054634e;
  iStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_58;
  local_1c = -1;
  local_18 = -1;
  puStack_50 = &stack0xfffffffc;
  if ((PTR_DAT_007e60b8[local_8 * 0x11] != '\0') &&
     (puStack_50 = &stack0xfffffffc, PTR_DAT_007e60b8[local_8 * 0x11 + 4] == '\x17')) {
    if ((param_5 == 0) && (param_4 == 0)) {
      puStack_50 = &stack0xfffffffc;
      FUN_004054f8(&local_20,PTR_DAT_007e5b6c + local_8 * 0x5748 + 0x5358,0x3e9);
      puStack_5c = (undefined4 *)0x1;
      FUN_0049e388(&local_20,&DAT_00546378,&DAT_0054636c);
      uVar6 = 0x54627c;
      iVar3 = FUN_0049c20c(local_20,0x2c);
      uVar4 = iVar3 == 0;
      if (0 < iVar3) {
        local_28 = 1;
        local_3c = iVar3;
        do {
          puStack_5c = &local_44;
          FUN_0049c288(local_20,local_28,0x2c,uVar6);
          FUN_004a29b4(local_44,&local_40);
          uVar5 = 0x5462b5;
          FUN_00405694(local_40,local_c);
          if ((bool)uVar4) {
            puStack_5c = &local_48;
            FUN_0049c288(local_20,local_28,0x2c,uVar5);
            FUN_004a2a74(local_48,&local_24);
            local_1c = FUN_0040a9fc(local_24,0xffffffff);
            local_18 = local_1c >> 0x1f;
            if ((-1 < local_1c) && (local_1c == 0xffff)) {
              local_1c = -1;
              local_18 = -1;
            }
            break;
          }
          local_28 = local_28 + 1;
          local_3c = local_3c + -1;
          uVar4 = local_3c == 0;
        } while (!(bool)uVar4);
      }
    }
    else {
      puStack_50 = &stack0xfffffffc;
      local_34 = FUN_005086d0(local_8,local_10);
      puStack_5c = (undefined4 *)0x5461fd;
      local_30 = extraout_EDX;
      cVar2 = FUN_005bce90(param_4,local_10,&local_35);
      if (cVar2 == '\0') {
        local_34 = -1;
        local_30 = -1;
      }
      if ((local_30 == 0) && (local_34 == 0xffff)) {
        local_34 = -1;
        local_30 = -1;
      }
      local_1c = local_34;
      local_18 = local_30;
    }
  }
  puVar1 = puStack_54;
  *in_FS_OFFSET = (int)puStack_5c;
  puStack_54 = &LAB_00546355;
  iStack_58 = 0x546326;
  FUN_0040529c(&local_48,3,puVar1);
  iStack_58 = 0x546333;
  FUN_0040529c(&local_24,2);
  iStack_58 = 0x546340;
  FUN_0040529c(&local_10,2);
  iStack_58 = 0x54634d;
  FUN_0040529c(&param_4,2);
  return;
}


