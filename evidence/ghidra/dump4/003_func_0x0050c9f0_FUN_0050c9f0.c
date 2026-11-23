// function: FUN_0050c9f0 @ 0050c9f0
// reason: func_0x0050c9f0
// signature: undefined FUN_0050c9f0()

void FUN_0050c9f0(undefined4 param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_cc8;
  undefined1 *puStack_cc4;
  undefined1 *puStack_cc0;
  undefined4 local_cb2 [808];
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar4 = local_cb2;
  for (iVar3 = 0x328; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *param_2;
    param_2 = param_2 + 1;
    puVar4 = puVar4 + 1;
  }
  *(undefined2 *)puVar4 = *(undefined2 *)param_2;
  puStack_cc0 = (undefined1 *)0x50ca1c;
  local_c = param_3;
  local_8 = param_1;
  FUN_00405738(param_3);
  uVar2 = local_c;
  puStack_cc4 = &LAB_0050ca57;
  uStack_cc8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_cc8;
  puStack_cc0 = &stack0xfffffffc;
  local_10 = FUN_0050c4d4(local_8,local_cb2,1);
  puVar1 = puStack_cc4;
  *in_FS_OFFSET = uVar2;
  puStack_cc4 = &LAB_0050ca5e;
  uStack_cc8 = 0x50ca56;
  FUN_00405278(&local_c,uVar2,puVar1);
  return;
}


