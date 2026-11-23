// function: FUN_0050fc28 @ 0050fc28
// reason: func_0x0050fc28
// signature: undefined FUN_0050fc28()

void FUN_0050fc28(int param_1,undefined4 param_2,undefined1 *param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int extraout_EDX;
  int *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 *puStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  int local_2c;
  undefined1 local_20 [4];
  int local_1c;
  int local_18;
  undefined1 local_11;
  undefined1 *local_10;
  undefined4 local_c;
  int local_8;
  
  local_38 = 0;
  local_3c = 0;
  local_30 = 0;
  puStack_44 = (undefined1 *)0x50fc4b;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_1);
  puStack_48 = &LAB_0050fd59;
  puStack_4c = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_4c;
  *local_10 = 0;
  local_11 = 1;
  puStack_44 = &stack0xfffffffc;
  if (local_8 != 0) {
    uVar6 = 0x50fc77;
    puStack_44 = &stack0xfffffffc;
    iVar2 = FUN_0049c20c(local_8,0x2c);
    if (0 < iVar2) {
      local_1c = 1;
      local_34 = iVar2;
      do {
        puStack_4c = &local_30;
        FUN_0049c288(local_8,local_1c,0x2c,uVar6);
        local_18 = FUN_0040588c(&DAT_0050fd70,local_30);
        if (local_18 != 0) {
          uVar3 = local_18 + -1 == 0;
          FUN_004057a8(local_30,1,local_18 + -1,&local_38);
          uVar4 = local_38;
          FUN_0040a854(local_c,&local_3c);
          FUN_00405694(uVar4,local_3c);
          if ((bool)uVar3) {
            puVar5 = &local_30;
            uVar6 = FUN_00405548(local_30);
            FUN_004057a8(local_30,local_18 + 1,uVar6,puVar5);
            local_2c = FUN_00406624(local_30,local_20);
            local_11 = extraout_EDX == 0 && local_2c == 1;
            *local_10 = 1;
            break;
          }
        }
        local_1c = local_1c + 1;
        local_34 = local_34 + -1;
      } while (local_34 != 0);
    }
  }
  puVar1 = puStack_44;
  *in_FS_OFFSET = (int)puStack_4c;
  puStack_44 = &LAB_0050fd60;
  puStack_48 = (undefined1 *)0x50fd48;
  FUN_0040529c(&local_3c,2,puVar1);
  puStack_48 = (undefined1 *)0x50fd50;
  FUN_00405278(&local_30);
  puStack_48 = (undefined1 *)0x50fd58;
  FUN_00405278(&local_8);
  return;
}


