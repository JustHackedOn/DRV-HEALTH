// function: FUN_00549e14 @ 00549e14
// reason: func_0x00549e14
// signature: undefined FUN_00549e14()

void FUN_00549e14(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_10 = 0;
  puStack_18 = &LAB_00549e54;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  local_8 = param_1;
  local_c = FUN_0054a390(param_1,&local_10);
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00549e5b;
  puStack_18 = (undefined1 *)0x549e53;
  FUN_00405278(&local_10,uStack_1c,puVar1);
  return;
}


