// function: FUN_00508608 @ 00508608
// reason: func_0x00508608
// signature: undefined FUN_00508608()

void FUN_00508608(undefined4 param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_ccc;
  undefined1 *puStack_cc8;
  undefined1 *puStack_cc4;
  undefined4 local_cb6 [808];
  int local_14;
  int local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar3 = local_cb6;
  for (iVar2 = 0x328; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *param_2;
    param_2 = param_2 + 1;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = *(undefined2 *)param_2;
  puStack_cc4 = (undefined1 *)0x508634;
  local_c = param_3;
  local_8 = param_1;
  FUN_00405738(param_3);
  puStack_cc8 = &LAB_005086c0;
  uStack_ccc = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_ccc;
  puStack_cc4 = &stack0xfffffffc;
  local_14 = FUN_00507798(local_8);
  local_10 = local_14;
  if (local_14 < 0) {
    if (DAT_007dc6b8 == 0) {
      local_10 = FUN_0050aad4(local_8,local_cb6,local_c);
    }
    else if (DAT_007dc6b8 == 2) {
      local_10 = FUN_0050c9f0(local_8,local_cb6,local_c);
    }
    else {
      local_10 = FUN_005091a0(local_8,local_cb6,local_c);
    }
  }
  puVar1 = puStack_cc4;
  *in_FS_OFFSET = uStack_ccc;
  puStack_cc4 = &LAB_005086c7;
  puStack_cc8 = (undefined1 *)0x5086bf;
  FUN_00405278(&local_c,uStack_ccc,puVar1);
  return;
}


