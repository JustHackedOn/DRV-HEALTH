// function: FUN_005086d0 @ 005086d0
// reason: func_0x005086d0
// signature: undefined FUN_005086d0()

void FUN_005086d0(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar3;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 local_21;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_c;
  undefined4 local_8;
  
  local_28 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_2c = (undefined1 *)0x5086f2;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_2);
  puStack_30 = &LAB_00508778;
  puStack_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_34;
  puStack_2c = &stack0xfffffffc;
  FUN_005b55d4(local_8,local_c,&local_18);
  uVar2 = FUN_005aaa80(local_18,local_8);
  local_21 = (undefined1)uVar2;
  uVar3 = 0;
  FUN_005aa21c(local_18,&local_1c,&local_20,0,uVar2);
  FUN_0049e1a8(local_20,&local_28);
  local_14 = FUN_0040aa78(local_28);
  puVar1 = puStack_34;
  *in_FS_OFFSET = uVar3;
  puStack_34 = &LAB_0050877f;
  FUN_00405278(&local_28,uVar3,puVar1);
  FUN_0040529c(&local_20,3);
  FUN_00405278(&local_c);
  return;
}


