// function: FUN_00507798 @ 00507798
// reason: func_0x00507798
// signature: undefined FUN_00507798()

void FUN_00507798(int param_1)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  byte local_e;
  byte local_d;
  int local_c;
  int local_8;
  
  puStack_38 = &stack0xfffffffc;
  puStack_44 = &stack0xfffffffc;
  local_24 = 0;
  local_28 = 0;
  puStack_3c = &LAB_00507a90;
  local_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_40;
  local_c = -1;
  puStack_48 = &LAB_00507a6b;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puVar1 = &stack0xfffffffc;
  puVar2 = &stack0xfffffffc;
  local_8 = param_1;
  if ((-1 < param_1) &&
     (puVar1 = &stack0xfffffffc, puVar2 = &stack0xfffffffc, param_1 <= *(int *)PTR_DAT_007e5e3c)) {
    puVar1 = &stack0xfffffffc;
    puVar2 = &stack0xfffffffc;
    if ((PTR_DAT_007e60b8[param_1 * 0x11] != '\0') &&
       ((puVar1 = &stack0xfffffffc, puVar2 = &stack0xfffffffc,
        PTR_DAT_007e60b8[param_1 * 0x11 + 4] == '\x12' &&
        (puVar1 = &stack0xfffffffc, puVar2 = &stack0xfffffffc,
        *(int *)(PTR_DAT_007e6504 + param_1 * 0x60 + 8) == 0x100)))) {
      iVar3 = FUN_00405548(*(undefined4 *)(PTR_DAT_007e5f98 + param_1 * 4));
      puVar1 = puStack_44;
      puVar2 = puStack_38;
      if ((0x1fe < iVar3) && (*(char *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0x1fc) == 'P')) {
        if (*(char *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0x1fd) == 'e') {
          local_c = 0x4b;
        }
        if (*(char *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0x1fd) == 'f') {
          local_c = 0;
        }
      }
    }
    puStack_38 = puVar2;
    puStack_44 = puVar1;
    if ((PTR_DAT_007e60b8[local_8 * 0x11] != '\0') &&
       (PTR_DAT_007e60b8[local_8 * 0x11 + 4] == '\x16')) {
      iVar3 = FUN_00405548(*(undefined4 *)(PTR_DAT_007e5f98 + local_8 * 4));
      if ((0x1fe < iVar3) &&
         ((*(char *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0xc0) == '3' &&
          (*(char *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0xc1) == 'X')))) {
        local_e = *(byte *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0xc5);
        local_d = *(byte *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0xc6) >> 2;
        if (*(short *)(PTR_DAT_007e60b8 + local_8 * 0x11 + 2) == 1) {
          local_e = local_e >> 4;
          local_d = *(byte *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0xc6) >> 3;
        }
        local_c = 0x4b;
        if ((local_d & 1) != 0) {
          local_c = 0x14;
        }
        if ((local_e & 4) != 0) {
          local_c = 10;
        }
        if ((local_e & 8) != 0) {
          local_c = 0;
        }
      }
    }
    puVar1 = puStack_44;
    puVar2 = puStack_38;
    if (local_c == -1) {
      FUN_005882d8(local_8,&local_28);
      FUN_0040a110(local_28,&local_24);
      iVar3 = FUN_0040588c("MR2020-",local_24);
      puVar1 = puStack_44;
      puVar2 = puStack_38;
      if (0 < iVar3) {
        local_14 = 0x65;
        iVar3 = local_8 + 1;
        if (iVar3 <= local_8 + 2) {
          local_20 = ((local_8 + 2) - iVar3) + 1;
          local_1c = iVar3;
          do {
            if (((local_1c < *(int *)PTR_DAT_007e5e3c) &&
                (PTR_DAT_007e60b8[local_1c * 0x11] != '\0')) &&
               (PTR_DAT_007e60b8[local_1c * 0x11 + 4] == '\x16')) {
              local_18 = FUN_00507798(local_1c);
              if ((-1 < local_18) && (local_18 < local_14)) {
                local_14 = local_18;
              }
            }
            local_1c = local_1c + 1;
            local_20 = local_20 + -1;
          } while (local_20 != 0);
        }
        puVar1 = puStack_44;
        puVar2 = puStack_38;
        if ((-1 < local_14) && (local_14 < 0x65)) {
          local_c = local_14;
        }
      }
    }
  }
  puStack_38 = puVar2;
  puStack_44 = puVar1;
  puVar1 = puStack_38;
  *in_FS_OFFSET = uStack_4c;
  *in_FS_OFFSET = local_40;
  puStack_38 = &LAB_00507a97;
  puStack_3c = (undefined1 *)0x507a8f;
  FUN_0040529c(&local_28,2,puVar1);
  return;
}


