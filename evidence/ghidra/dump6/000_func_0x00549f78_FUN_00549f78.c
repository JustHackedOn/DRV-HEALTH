// function: FUN_00549f78 @ 00549f78
// reason: func_0x00549f78
// signature: undefined FUN_00549f78()

void FUN_00549f78(int param_1,undefined4 *param_2)

{
  uint uVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined4 *in_FS_OFFSET;
  bool bVar2;
  undefined1 uVar3;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  undefined4 in_stack_ffffff6c;
  undefined4 *in_stack_ffffff74;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_34 [16];
  uint local_24;
  int iStack_20;
  uint local_1c;
  int local_18;
  int local_10;
  undefined4 *local_c;
  int local_8;
  
  puStack_50 = &stack0xfffffffc;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_38 = 0;
  local_3c = 0;
  puStack_54 = &LAB_0054a2f9;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405278(param_2);
  local_10 = -1;
  if ((PTR_DAT_007e60b8[local_8 * 0x11] == '\0') || (PTR_DAT_007e60b8[local_8 * 0x11 + 4] != '\x17')
     ) goto LAB_0054a2de;
  FUN_00588a08(local_8,&local_40);
  FUN_0050fb88(local_40,&local_38);
  FUN_00588a08(local_8,&local_44);
  FUN_00588d20(local_44,&local_3c);
  local_24 = 0;
  iStack_20 = 0;
  local_34._8_2_ = 0x4005;
  local_34._0_8_ = 0xc800000000000000;
  local_1c = FUN_00549e64(local_8,"DRQ Time Outs","FF_0015",0,0,local_c,local_38,local_3c);
  local_18 = (int)local_1c >> 0x1f;
  if ((int)local_1c < 0) {
    if (0 < local_18) goto LAB_0054a06f;
  }
  else if (local_1c != 0) {
LAB_0054a06f:
    bVar2 = CARRY4(local_24,local_1c);
    local_24 = local_24 + local_1c;
    iStack_20 = iStack_20 + local_18 + (uint)bVar2;
    if ((int)local_1c < 0) {
      if (0 < local_18) goto LAB_0054a08e;
    }
    else if (200 < local_1c) {
LAB_0054a08e:
      local_1c = 200;
      local_18 = 0;
    }
    FUN_00549d68(0,0,CONCAT22(extraout_var,(undefined2)local_1c),0x1e,0,0x80000000,0x3fff);
    local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
    in_ST0 = in_ST1;
    in_ST1 = in_ST2;
    in_ST2 = in_ST3;
  }
  local_1c = FUN_00549e64(local_8,"Other Time Outs","FF_0016",0,0,local_c,local_38,local_3c);
  local_18 = (int)local_1c >> 0x1f;
  if ((int)local_1c < 0) {
    if (0 < local_18) goto LAB_0054a0f9;
  }
  else if (local_1c != 0) {
LAB_0054a0f9:
    bVar2 = CARRY4(local_24,local_1c);
    local_24 = local_24 + local_1c;
    iStack_20 = iStack_20 + local_18 + (uint)bVar2;
    if ((int)local_1c < 0) {
      if (0 < local_18) goto LAB_0054a118;
    }
    else if (200 < local_1c) {
LAB_0054a118:
      local_1c = 200;
      local_18 = 0;
    }
    FUN_00549d68(0,0,CONCAT22(extraout_var_00,(undefined2)local_1c),0x1e,0,0x80000000,0x3fff);
    local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
    in_ST0 = in_ST1;
    in_ST1 = in_ST2;
  }
  in_stack_ffffff6c = 100;
  in_stack_ffffff74 = local_c;
  uVar1 = FUN_00549e64(local_8,"Bus Faults","FF_001A",100,0,local_c,local_38,local_3c);
  if ((int)uVar1 < 0) {
    if (0 < (int)uVar1 >> 0x1f) goto LAB_0054a183;
LAB_0054a18d:
    local_1c = 0;
    local_18 = 0;
  }
  else {
    if (uVar1 < 0x65) goto LAB_0054a18d;
LAB_0054a183:
    local_1c = uVar1 - 100;
    local_18 = ((int)uVar1 >> 0x1f) - (uint)(uVar1 < 100);
  }
  if (local_18 == 0) {
    if (local_1c != 0) {
LAB_0054a1ab:
      bVar2 = CARRY4(local_24,local_1c);
      local_24 = local_24 + local_1c;
      iStack_20 = iStack_20 + local_18 + (uint)bVar2;
      if (local_18 == 0) {
        if (200 < local_1c) {
LAB_0054a1ca:
          local_1c = 200;
          local_18 = 0;
        }
      }
      else if (0 < local_18) goto LAB_0054a1ca;
      FUN_00549d68(0,0,CONCAT22(extraout_var_01,(undefined2)local_1c),0x1e,0,0x80000000,0x3fff);
      local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
      in_ST0 = in_ST1;
    }
  }
  else if (0 < local_18) goto LAB_0054a1ab;
  if (iStack_20 == 0) {
    if (100 < local_24) {
LAB_0054a20c:
      FUN_00434130();
      local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
      if ((float10)local_34._0_10_ < (float10)7.0) {
        local_34._8_2_ = 0x4001;
        local_34._0_8_ = 0xe000000000000000;
      }
    }
  }
  else if (0 < iStack_20) goto LAB_0054a20c;
  local_10 = FUN_00402d64();
  if (local_10 < 0) {
    local_10 = 0;
  }
  uVar3 = local_10 == 100;
  if (100 < local_10) {
    local_10 = 100;
  }
  FUN_0040a360(*local_c,&local_48);
  FUN_004052cc(local_c,local_48);
  local_1c = FUN_00405548(*local_c);
  local_18 = (int)local_1c >> 0x1f;
  FUN_004057a8(*local_c,local_1c,1,&local_4c);
  FUN_00405694(local_4c,&DAT_0054a38c);
  if ((bool)uVar3) {
    FUN_004057e8(local_c,local_1c,1);
  }
LAB_0054a2de:
  *in_FS_OFFSET = in_stack_ffffff6c;
  FUN_0040529c(&local_4c,6,in_stack_ffffff74,&LAB_0054a300);
  return;
}


