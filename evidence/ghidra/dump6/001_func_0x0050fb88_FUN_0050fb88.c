// function: FUN_0050fb88 @ 0050fb88
// reason: func_0x0050fb88
// signature: undefined FUN_0050fb88()

void FUN_0050fb88(undefined4 param_1,undefined4 param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uVar1;
  char *pcVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = 0;
  puStack_14 = (undefined1 *)0x50fba1;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_1);
  puStack_18 = &LAB_0050fbfc;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  uVar3 = *(undefined4 *)PTR_PTR_007e5b20;
  pcVar2 = "\\SMART\\";
  uVar1 = local_8;
  uVar4 = local_c;
  puStack_14 = &stack0xfffffffc;
  FUN_00405608(&local_10,3);
  FUN_0049ef9c(local_10,"Enable",1,uVar1,pcVar2,uVar3,uVar4);
  *in_FS_OFFSET = uVar1;
  FUN_00405278(&local_10,uVar1,uVar3,&LAB_0050fc03);
  FUN_00405278(&local_8);
  return;
}


