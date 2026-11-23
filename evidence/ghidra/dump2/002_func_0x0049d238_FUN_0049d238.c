// function: FUN_0049d238 @ 0049d238
// reason: func_0x0049d238
// signature: undefined FUN_0049d238()

void FUN_0049d238(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_14 = 0;
  puStack_1c = (undefined1 *)0x49d255;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_1);
  puStack_1c = (undefined1 *)0x49d25d;
  FUN_00405738(local_c);
  puStack_20 = &LAB_0049d31a;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = &stack0xfffffffc;
  FUN_00405278(local_10);
  uVar3 = local_8 == 0;
  if ((bool)uVar3) {
    FUN_004052cc(local_10,local_c);
  }
  else {
    FUN_004057a8(local_c,1,1,&local_14);
    FUN_00405694(local_14,&DAT_0049d330);
    if ((bool)uVar3) {
      FUN_004057e8(&local_c,1,1);
    }
    iVar2 = FUN_00405548(local_8);
    if (*(char *)(local_8 + -1 + iVar2) == '\\') {
      FUN_00405594(local_10,local_8,local_c);
    }
    else {
      FUN_00405608(local_10,3);
    }
  }
  puVar1 = puStack_1c;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0049d321;
  puStack_20 = (undefined1 *)0x49d30c;
  FUN_00405278(&local_14,uStack_24,puVar1);
  puStack_20 = (undefined1 *)0x49d319;
  FUN_0040529c(&local_c,2);
  return;
}


