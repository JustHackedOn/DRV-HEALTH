// function: FUN_0051be78 @ 0051be78
// reason: func_0x0051be78
// signature: undefined FUN_0051be78()

void FUN_0051be78(uint param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1a;
  char local_19;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  uint local_8;
  
  puStack_28 = &stack0xfffffffc;
  local_24 = 0;
  local_20 = 0;
  puStack_2c = &LAB_0051c161;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_c = -1;
  local_8 = param_1;
  FUN_00588a08(*(undefined4 *)(param_4 + -4),&local_24);
  FUN_00588d20(local_24,&local_20);
  local_18 = FUN_005880d4(local_20,local_8,&local_1a);
  local_14 = 1;
  do {
    if ((*(char *)(param_4 + -0xce8 + local_14 * 0x42) != '\0') &&
       (*(byte *)(param_4 + -0xce7 + local_14 * 0x42) == local_8)) {
      local_10 = (uint)CONCAT11(*(undefined1 *)(param_4 + -0xcde + local_14 * 0x42),
                                *(undefined1 *)(param_4 + -0xcdf + local_14 * 0x42)) + local_18;
      cVar2 = FUN_0051be50(local_10);
      if ((cVar2 != '\0') && (local_c < local_10)) {
        local_c = local_10;
      }
      local_10 = (uint)CONCAT11(*(undefined1 *)(param_4 + -0xcdc + local_14 * 0x42),
                                *(undefined1 *)(param_4 + -0xcdd + local_14 * 0x42)) + local_18;
      cVar2 = FUN_0051be50(local_10);
      if ((cVar2 != '\0') && (local_c < local_10)) {
        local_c = local_10;
      }
      local_10 = (uint)*(byte *)(param_4 + -0xce3 + local_14 * 0x42) + local_18;
      local_19 = '\0';
      if (local_8 == 0xbe) {
        if ((*(byte *)(param_4 + -0xce4 + local_14 * 0x42) <
             *(byte *)(param_4 + -0xce3 + local_14 * 0x42)) ||
           ((uint)CONCAT11(*(undefined1 *)(param_4 + -0xce0 + local_14 * 0x42),
                           *(undefined1 *)(param_4 + -0xce1 + local_14 * 0x42)) !=
            (100 - (uint)*(byte *)(param_4 + -0xce4 + local_14 * 0x42)) + local_18)) {
          local_19 = '\0';
        }
        else {
          local_19 = '\x01';
        }
      }
      if (local_8 == 0xc2) {
        if ((*(byte *)(param_4 + -0xce3 + local_14 * 0x42) <
             *(byte *)(param_4 + -0xce4 + local_14 * 0x42)) ||
           ((uint)CONCAT11(*(undefined1 *)(param_4 + -0xce0 + local_14 * 0x42),
                           *(undefined1 *)(param_4 + -0xce1 + local_14 * 0x42)) !=
            (uint)*(byte *)(param_4 + -0xce4 + local_14 * 0x42) + local_18)) {
          local_19 = '\0';
        }
        else {
          local_19 = '\x01';
        }
      }
      if (local_19 != '\0') {
        if (local_8 == 0xbe) {
          local_10 = 100 - local_10;
        }
        cVar2 = FUN_0051be50(local_10);
        if (cVar2 != '\0') {
          iVar3 = FUN_0040588c(&DAT_0051c178,*(undefined4 *)(param_4 + -0xcac));
          if (iVar3 == 1) {
            local_c = local_10;
          }
          else if (local_c < local_10) {
            local_c = local_10;
          }
        }
      }
    }
    puVar1 = puStack_28;
    local_14 = local_14 + 1;
  } while (local_14 != 0x1f);
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0051c168;
  puStack_2c = (undefined1 *)0x51c160;
  FUN_0040529c(&local_24,2,puVar1);
  return;
}


