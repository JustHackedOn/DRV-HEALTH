// function: FUN_0051c17c @ 0051c17c
// reason: Temperature
// signature: undefined FUN_0051c17c()

void FUN_0051c17c(undefined4 *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_fffff304;
  undefined1 *puVar4;
  undefined1 *puStack_cf4;
  undefined1 *puStack_cf0;
  undefined1 *puStack_cec;
  undefined4 local_ce0;
  undefined4 local_cdc;
  undefined4 local_cd8;
  undefined4 local_cd4;
  int local_cd0;
  uint local_ccc;
  int local_cc8;
  int local_cc4;
  uint local_cc0;
  int local_cbc;
  int local_cb8;
  int local_cb4;
  undefined4 local_cb0;
  undefined4 local_caa [808];
  int local_8;
  
  puStack_cec = &stack0xfffffffc;
  puVar4 = &stack0xfffffffc;
  local_ce0 = 0;
  local_cdc = 0;
  local_cb0 = 0;
  local_cd4 = 0;
  local_cd8 = 0;
  puVar3 = local_caa;
  for (iVar2 = 0x328; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *param_1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = *(undefined2 *)param_1;
  puStack_cf0 = &LAB_0051c537;
  puStack_cf4 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_cf4;
  local_8 = param_2;
  local_cb4 = FUN_00505070(local_caa,param_2,1);
  if (PTR_DAT_007e5b60[local_8] == '\0') {
    if (local_cb4 != -1) {
      FUN_005882d8(local_8,&local_cb0);
      local_cb8 = FUN_0051be78(0xc2);
      if (local_cb4 < local_cb8) {
        local_cb4 = local_cb8;
      }
      in_stack_fffff304 = 0x51c2e1;
      local_cbc = FUN_0051be78(0xbe);
      if (local_cb4 < local_cbc) {
        local_cb4 = local_cbc;
      }
      if ((local_cb8 == -1) && (local_cbc == -1)) {
        local_cd0 = FUN_005ac52c(local_caa,0xc2,puVar4);
        if (-1 < local_cd0) {
          local_cc0 = (uint)(byte)(&stack0xfffff318)[local_cd0 * 0x42];
          local_ccc = (uint)CONCAT11((&stack0xfffff31c)[local_cd0 * 0x42],
                                     (&stack0xfffff31b)[local_cd0 * 0x42]);
          iVar2 = FUN_0040588c("SAMSUNG",local_cb0);
          if (0 < iVar2) {
            if (local_ccc * -3 + 0xee == local_cc0) {
              local_cc4 = (int)(0xee - (uint)(byte)(&stack0xfffff319)[local_cd0 * 0x42]) / 3;
              cVar1 = FUN_0051be50(local_cc4,
                                   (int)(0xee - (uint)(byte)(&stack0xfffff319)[local_cd0 * 0x42]) %
                                   3);
              if ((cVar1 != '\0') && (local_cb4 < local_cc4)) {
                local_cb4 = local_cc4;
              }
            }
            else if (local_ccc * -3 + 0xfd == local_cc0) {
              local_cc4 = (int)(0xfd - (uint)(byte)(&stack0xfffff319)[local_cd0 * 0x42]) / 3;
              cVar1 = FUN_0051be50(local_cc4,
                                   (int)(0xfd - (uint)(byte)(&stack0xfffff319)[local_cd0 * 0x42]) %
                                   3);
              if ((cVar1 != '\0') && (local_cb4 < local_cc4)) {
                local_cb4 = local_cc4;
              }
            }
          }
          iVar2 = FUN_0040588c(&LAB_0051c590,local_cb0);
          if (((0 < iVar2) && (local_cc8 = local_cc0 + local_ccc, 0x8b < local_cc8)) &&
             (local_cc8 < 0xa1)) {
            local_cc4 = local_cc8 - (uint)(byte)(&stack0xfffff319)[local_cd0 * 0x42];
            cVar1 = FUN_0051be50(local_cc4);
            if ((cVar1 != '\0') && (local_cb4 < local_cc4)) {
              local_cb4 = local_cc4;
            }
          }
        }
      }
    }
  }
  else if ((PTR_DAT_007e60b8[local_8 * 0x11] != '\0') &&
          (PTR_DAT_007e60b8[local_8 * 0x11 + 4] == '\x17')) {
    FUN_00588a08(local_8,&local_cdc);
    FUN_0050fb88(local_cdc,&local_cd4);
    FUN_00588a08(local_8,&local_ce0);
    FUN_00588d20(local_ce0,&local_cd8);
    in_stack_fffff304 = local_cd4;
    local_cb4 = FUN_00546140(local_8,"Maximum Temperature","FF_0003",local_cd4,local_cd8);
  }
  puVar4 = puStack_cf4;
  *in_FS_OFFSET = in_stack_fffff304;
  puStack_cf4 = &LAB_0051c53e;
  FUN_0040529c(&local_ce0,4,puVar4);
  FUN_00405278(&local_cb0);
  return;
}


