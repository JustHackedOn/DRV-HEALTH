// function: FUN_007c5308 @ 007c5308
// reason: func_0x007c5308
// signature: undefined FUN_007c5308()

void FUN_007c5308(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int *in_FS_OFFSET;
  undefined4 *puStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_20 [4];
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_30 = 0;
  local_24 = 0;
  local_28 = 0;
  local_2c = 0;
  local_18 = 0;
  puStack_38 = (undefined1 *)0x7c5331;
  local_10 = param_3;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_1);
  puStack_38 = (undefined1 *)0x7c5339;
  FUN_00405738(local_c);
  puStack_38 = (undefined1 *)0x7c5341;
  FUN_00405738(local_10);
  puStack_3c = &LAB_007c5435;
  puStack_40 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_40;
  local_14 = 0;
  puStack_38 = &stack0xfffffffc;
  if (local_8 != 0) {
    puStack_38 = &stack0xfffffffc;
    FUN_0040a360(local_8,&local_24);
    FUN_0040a360(local_c,&local_28);
    FUN_0040a360(local_10,&local_2c);
    FUN_00405608(&local_18,5);
    puStack_40 = &local_30;
    FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,local_18,1);
    FUN_00405310(&local_18,local_30);
    iVar2 = FUN_0040588c(&DAT_007c5458,local_18);
    if (0 < iVar2) {
      uVar3 = FUN_0040588c(&DAT_007c5458,local_18);
      uVar4 = FUN_00405548(local_18);
      FUN_004057e8(&local_18,uVar3,uVar4);
    }
    local_1c = FUN_004038a0(local_18,local_20);
    local_14 = local_1c;
  }
  puVar1 = puStack_38;
  *in_FS_OFFSET = (int)puStack_40;
  puStack_38 = &LAB_007c543c;
  puStack_3c = (undefined1 *)0x7c541f;
  FUN_0040529c(&local_30,4,puVar1);
  puStack_3c = (undefined1 *)0x7c5427;
  FUN_00405278(&local_18);
  puStack_3c = (undefined1 *)0x7c5434;
  FUN_0040529c(&local_10,3);
  return;
}


