// function: FUN_00504918 @ 00504918
// reason: func_0x00504918
// signature: undefined FUN_00504918()

void FUN_00504918(void)

{
  byte *pbVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined1 uVar5;
  int in_stack_00000004;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  uint local_8;
  
  puStack_28 = &stack0xfffffffc;
  local_c = 0;
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  puStack_2c = &LAB_00504b93;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = 0xffffffff;
  if (PTR_DAT_007e60b8[*(int *)(in_stack_00000004 + -4) * 0x11] != '\0') {
    puStack_28 = &stack0xfffffffc;
    if (PTR_DAT_007e60b8[*(int *)(in_stack_00000004 + -4) * 0x11 + 4] == '\x12') {
      local_c = 0x28;
      puStack_28 = &stack0xfffffffc;
      do {
        pbVar1 = (byte *)(in_stack_00000004 + -0xcdb + local_c * 0x42);
        bVar4 = *pbVar1 == 0xffffffff;
        FUN_0040335c(pbVar1,&DAT_00504ba4);
        if (bVar4) {
          local_8 = (uint)*(byte *)(in_stack_00000004 + -0xce1 + local_c * 0x42);
          break;
        }
        local_c = local_c + 1;
      } while (local_c != 0x31);
    }
    if (PTR_DAT_007e60b8[*(int *)(in_stack_00000004 + -4) * 0x11 + 4] == '\x16') {
      iVar3 = FUN_00405548(*(undefined4 *)(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -4) * 4))
      ;
      uVar5 = iVar3 == 500;
      if (500 < iVar3) {
        FUN_004057a8(*(undefined4 *)(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -4) * 4),0xc1,1
                     ,&local_10);
        FUN_00405694(local_10,&DAT_00504bb4);
        if ((bool)uVar5) {
          FUN_004057a8(*(undefined4 *)(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -4) * 4),0xc2
                       ,1,&local_14);
          FUN_00405694(local_14,&DAT_00504bc0);
          if ((bool)uVar5) {
            local_8 = (uint)*(byte *)(*(int *)(PTR_DAT_007e5f98 +
                                              *(int *)(in_stack_00000004 + -4) * 4) + 0xca);
          }
        }
      }
    }
  }
  if (local_8 == 0xffffffff) {
    FUN_005882d8(*(undefined4 *)(in_stack_00000004 + -4),&local_1c);
    FUN_0040a110(local_1c,&local_18);
    iVar3 = FUN_0040588c("MR2020-",local_18);
    if (((0 < iVar3) && (*(int *)(in_stack_00000004 + -4) < *(int *)PTR_DAT_007e5e3c)) &&
       (PTR_DAT_007e60b8[*(int *)(in_stack_00000004 + -4) * 0x11 + 0x15] == '\x16')) {
      iVar3 = FUN_00405548(*(undefined4 *)
                            (PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -4) * 4 + 4));
      uVar5 = iVar3 == 500;
      if (500 < iVar3) {
        FUN_004057a8(*(undefined4 *)(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -4) * 4 + 4),
                     0xc1,1,&local_20);
        FUN_00405694(local_20,&DAT_00504bb4);
        if ((bool)uVar5) {
          FUN_004057a8(*(undefined4 *)(PTR_DAT_007e5f98 + *(int *)(in_stack_00000004 + -4) * 4 + 4),
                       0xc2,1,&local_24);
          FUN_00405694(local_24,&DAT_00504bc0);
          if ((bool)uVar5) {
            local_8 = (uint)*(byte *)(*(int *)(PTR_DAT_007e5f98 +
                                              *(int *)(in_stack_00000004 + -4) * 4 + 4) + 0xca);
          }
        }
      }
    }
  }
  puVar2 = puStack_28;
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00504b9a;
  puStack_2c = (undefined1 *)0x504b92;
  FUN_0040529c(&local_24,6,puVar2);
  return;
}


