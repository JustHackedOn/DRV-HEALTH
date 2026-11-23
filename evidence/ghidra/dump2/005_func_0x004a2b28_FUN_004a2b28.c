// function: FUN_004a2b28 @ 004a2b28
// reason: func_0x004a2b28
// signature: undefined FUN_004a2b28()

void FUN_004a2b28(char param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_10;
  undefined4 local_c;
  char local_5;
  
  puStack_14 = &stack0xfffffffc;
  local_10 = 0;
  puStack_18 = &LAB_004a2baa;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  local_c = param_2;
  local_5 = param_1;
  if ((param_1 == '\0') && (DAT_007db4c0 != 0)) {
    puStack_14 = &stack0xfffffffc;
    FUN_004052cc(param_2,DAT_007db4c0);
  }
  else if (DAT_007db4c4 == 0) {
    FUN_00402bf8(0,&local_10);
    FUN_0040b230(local_10,local_c);
  }
  else {
    puStack_14 = &stack0xfffffffc;
    FUN_004052cc(param_2,DAT_007db4c4);
  }
  puVar1 = puStack_14;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_004a2bb1;
  puStack_18 = (undefined1 *)0x4a2ba9;
  FUN_00405278(&local_10,uStack_1c,puVar1);
  return;
}


