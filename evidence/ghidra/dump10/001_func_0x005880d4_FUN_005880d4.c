// function: FUN_005880d4 @ 005880d4
// reason: func_0x005880d4
// signature: undefined FUN_005880d4()

void FUN_005880d4(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 extraout_EDX;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 *puStack_54;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined4 local_44;
  undefined4 local_40;
  int local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 local_28 [4];
  int local_24;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_40 = 0;
  local_44 = 0;
  local_38 = 0;
  puStack_4c = (undefined1 *)0x5880f7;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_1);
  puStack_50 = &LAB_00588201;
  puStack_54 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_54;
  *local_10 = 0;
  local_1c = 0;
  local_18 = 0;
  uVar6 = 0x588123;
  puStack_4c = &stack0xfffffffc;
  iVar2 = FUN_0049c20c(local_8,0x2c);
  if (0 < iVar2) {
    local_24 = 1;
    local_3c = iVar2;
    do {
      puStack_54 = &local_38;
      FUN_0049c288(local_8,local_24,0x2c,uVar6);
      local_20 = FUN_0040588c(&DAT_0058821c,local_38);
      if (local_20 != 0) {
        uVar3 = local_20 + -1 == 0;
        FUN_004057a8(local_38,1,local_20 + -1,&local_40);
        uVar4 = local_40;
        FUN_0040a854(local_c,&local_44);
        FUN_00405694(uVar4,local_44);
        if ((bool)uVar3) {
          puVar5 = &local_38;
          uVar6 = FUN_00405548(local_38);
          FUN_004057a8(local_38,local_20 + 1,uVar6,puVar5);
          local_34 = FUN_00406624(local_38,local_28);
          *local_10 = 1;
          local_1c = local_34;
          local_18 = extraout_EDX;
          break;
        }
      }
      local_24 = local_24 + 1;
      local_3c = local_3c + -1;
    } while (local_3c != 0);
  }
  puVar1 = puStack_4c;
  *in_FS_OFFSET = (int)puStack_54;
  puStack_4c = &LAB_00588208;
  puStack_50 = (undefined1 *)0x5881f0;
  FUN_0040529c(&local_44,2,puVar1);
  puStack_50 = (undefined1 *)0x5881f8;
  FUN_00405278(&local_38);
  puStack_50 = (undefined1 *)0x588200;
  FUN_00405278(&local_8);
  return;
}


