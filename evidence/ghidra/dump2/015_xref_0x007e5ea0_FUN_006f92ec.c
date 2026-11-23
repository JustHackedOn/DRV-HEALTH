// function: FUN_006f92ec @ 006f92ec
// reason: xref_0x007e5ea0
// signature: undefined FUN_006f92ec()

void FUN_006f92ec(undefined4 param_1)

{
  int iVar1;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  
  local_c = 0x1e;
  local_10 = 0x28;
  local_1c = *(int *)PTR_DAT_007e5e3c;
  if (-1 < local_1c + -1) {
    local_18 = 0;
    do {
      if (*(int *)(PTR_DAT_007e5ea0 + local_18 * 0x48) == -1) {
        local_14 = FUN_00507708(local_18);
      }
      else {
        local_14 = *(int *)(PTR_DAT_007e5ea0 + local_18 * 0x48);
      }
      if (local_10 < local_14) {
        local_10 = local_14;
      }
      if (*(int *)(PTR_DAT_007e5ea0 + local_18 * 0x48 + 0x10) == -1) {
        local_14 = FUN_00507708(local_18);
      }
      else {
        local_14 = *(int *)(PTR_DAT_007e5ea0 + local_18 * 0x48 + 0x10);
      }
      if ((0 < local_14) && (local_14 < local_c)) {
        local_c = local_14;
      }
      local_18 = local_18 + 1;
      local_1c = local_1c + -1;
    } while (local_1c != 0);
  }
  iVar1 = (**(code **)(**(int **)(*(int *)PTR_DAT_007e695c + 0x3a8) + 0xcc))();
  if (0 < iVar1) {
    local_c = FUN_005d2f94(local_c);
    local_10 = FUN_005d2f94(local_10);
  }
  FUN_006f93f4(param_1,local_c,local_10);
  return;
}


