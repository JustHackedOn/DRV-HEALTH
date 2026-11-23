// function: FUN_0050878c @ 0050878c
// reason: func_0x0050878c
// signature: undefined FUN_0050878c()

/* WARNING: Removing unreachable block (ram,0x00508a92) */

void FUN_0050878c(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  int extraout_EDX;
  int extraout_EDX_00;
  int extraout_EDX_01;
  int extraout_EDX_02;
  int extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  int extraout_EDX_07;
  int extraout_EDX_08;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined4 local_40;
  undefined1 local_39;
  undefined4 local_38;
  undefined1 local_34 [12];
  uint local_28;
  uint local_24;
  int iStack_20;
  uint local_1c;
  int local_18;
  uint local_14;
  int local_10;
  uint local_c;
  int local_8;
  
  puStack_44 = &stack0xfffffffc;
  local_40 = 0;
  local_38 = 0;
  puStack_48 = &LAB_00508e68;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  local_c = 100;
  puVar1 = &stack0xfffffffc;
  local_8 = param_1;
  if (PTR_DAT_007e5b60[param_1] == '\0') goto LAB_00508e4a;
  FUN_00588a08(param_1,&local_40);
  FUN_0050fb88(local_40,&local_38);
  iVar3 = FUN_005c2228(local_8);
  if (iVar3 < 0) {
    cVar2 = FUN_005789e8(local_8);
    if (cVar2 == '\0') {
      local_24 = 0;
      iStack_20 = 0;
      local_34._8_2_ = 0x4005;
      local_34._0_8_ = 0xc800000000000000;
      local_14 = FUN_005086d0(local_8,"03_0006");
      local_10 = extraout_EDX_06;
      cVar2 = FUN_005bce90(local_38,"03_0006",&local_39);
      if (cVar2 == '\0') {
        local_14 = 0;
        local_10 = 0;
      }
      if (local_10 == 0) {
        if (local_14 != 0) {
LAB_00508b5a:
          bVar4 = CARRY4(local_24,local_14);
          local_24 = local_24 + local_14;
          iStack_20 = iStack_20 + local_10 + (uint)bVar4;
          if (local_10 == 0) {
            if (200 < local_14) {
LAB_00508b79:
              local_14 = 200;
              local_10 = 0;
            }
          }
          else if (0 < local_10) goto LAB_00508b79;
          FUN_005085ac(0,0,CONCAT22(extraout_var_00,(undefined2)local_14),0x1e,0,0x80000000,0x3fff);
          local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
        }
      }
      else if (0 < local_10) goto LAB_00508b5a;
      local_14 = FUN_005086d0(local_8,"02_0006");
      local_10 = extraout_EDX_07;
      cVar2 = FUN_005bce90(local_38,"02_0006",&local_39);
      if (cVar2 == '\0') {
        local_14 = 0;
        local_10 = 0;
      }
      if (local_10 == 0) {
        if (local_14 != 0) {
LAB_00508bf0:
          bVar4 = CARRY4(local_24,local_14);
          local_24 = local_24 + local_14;
          iStack_20 = iStack_20 + local_10 + (uint)bVar4;
          if (local_10 == 0) {
            if (200 < local_14) {
LAB_00508c0f:
              local_14 = 200;
              local_10 = 0;
            }
          }
          else if (0 < local_10) goto LAB_00508c0f;
          FUN_005085ac(0,0,CONCAT22(extraout_var_01,(undefined2)local_14),0x1e,0,0x80000000,0x3fff);
          local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
        }
      }
      else if (0 < local_10) goto LAB_00508bf0;
      local_14 = FUN_005086d0(local_8,"05_0006");
      local_10 = extraout_EDX_08;
      cVar2 = FUN_005bce90(local_38,"05_0006",&local_39);
      if (cVar2 == '\0') {
        local_14 = 0;
        local_10 = 0;
      }
      if (local_10 == 0) {
        if (local_14 != 0) {
LAB_00508c86:
          bVar4 = CARRY4(local_24,local_14);
          local_24 = local_24 + local_14;
          iStack_20 = iStack_20 + local_10 + (uint)bVar4;
          if (local_10 == 0) {
            if (200 < local_14) {
LAB_00508ca5:
              local_14 = 200;
              local_10 = 0;
            }
          }
          else if (0 < local_10) goto LAB_00508ca5;
          FUN_005085ac(0,0,CONCAT22(extraout_var_02,(undefined2)local_14),0x1e,0,0x80000000,0x3fff);
          local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
          in_ST0 = in_ST1;
        }
      }
      else if (0 < local_10) goto LAB_00508c86;
      if (iStack_20 == 0) {
        if (100 < local_24) {
LAB_00508ce7:
          FUN_00434130();
          local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
          if ((float10)local_34._0_10_ < (float10)7.0) {
            local_34._8_2_ = 0x4001;
            local_34._0_8_ = 0xe000000000000000;
          }
        }
      }
      else if (0 < iStack_20) goto LAB_00508ce7;
      FUN_004fa3f8(local_8,local_34);
      local_c = FUN_00402d64();
      if ((int)local_c < 0) {
        local_c = 0;
      }
      if (100 < (int)local_c) {
        local_c = 100;
      }
      cVar2 = FUN_004ea8ec(local_8);
      if (cVar2 == '\0') {
        local_28 = FUN_005086d0(local_8,"11_0001");
        cVar2 = FUN_005bce90(local_38,"11_0001",&local_39);
        if (cVar2 == '\0') {
          local_28 = 0;
        }
        if ((99 < (int)local_28) && ((int)local_28 < 0x100)) {
          local_28 = 100;
        }
        puVar1 = puStack_44;
        if (((0 < (int)local_28) && ((int)local_28 < 0x65)) &&
           (local_28 = 100 - local_28, (int)local_28 < (int)local_c)) {
          local_c = local_28;
        }
      }
      else {
        local_14 = FUN_004f13c8(local_8,4);
        local_10 = (int)local_14 >> 0x1f;
        puVar1 = puStack_44;
        if ((-1 < (int)local_14) || (-1 < local_10)) {
          if (((local_14 & 4) != 0) && (0x2d < (int)local_c)) {
            local_c = 0x2d;
          }
          if (((local_14 & 2) != 0) && (5 < (int)local_c)) {
            local_c = 5;
          }
        }
      }
      goto LAB_00508e4a;
    }
    local_14 = FUN_005086d0(local_8,"FF_1204");
    local_10 = extraout_EDX_02;
    local_1c = FUN_005086d0(local_8,"FF_1203");
    if (extraout_EDX_03 == local_10) {
      if (local_14 <= local_1c) {
LAB_00508a14:
        local_18 = extraout_EDX_03;
        cVar2 = FUN_005bce90(local_38,"FF_1203",&local_39);
        if (cVar2 != '\0') {
          if (local_18 == 0) {
            if (local_1c < 0x65) {
LAB_00508a38:
              local_c = local_1c;
            }
          }
          else if (local_18 < 1) goto LAB_00508a38;
        }
        local_1c = FUN_005086d0(local_8,"FF_1205");
        local_18 = extraout_EDX_04;
        cVar2 = FUN_005bce90(local_38,"FF_1205",&local_39);
        if (cVar2 == '\0') {
          local_1c = 0;
          local_18 = 0;
        }
        bVar4 = 100 < local_1c;
        local_1c = 100 - local_1c;
        local_18 = -(uint)bVar4 - local_18;
        if ((local_18 != 0) && (local_18 < 0)) {
          local_1c = 0;
          local_18 = 0;
        }
        if ((int)local_c >> 0x1f == local_18) {
          if (local_1c < local_c) {
LAB_00508ab6:
            local_c = local_1c;
          }
        }
        else if (local_18 < (int)local_c >> 0x1f) goto LAB_00508ab6;
        local_1c = FUN_005086d0(local_8,"FF_1200");
        puVar1 = puStack_44;
        if ((extraout_EDX_05 != 0 || local_1c != 0) && (0x32 < (int)local_c)) {
          local_c = 0x32;
        }
        goto LAB_00508e4a;
      }
    }
    else if (local_10 <= extraout_EDX_03) goto LAB_00508a14;
    local_c = 0;
    puVar1 = puStack_44;
    goto LAB_00508e4a;
  }
  local_14 = FUN_005086d0(local_8,"FF_220A");
  local_10 = extraout_EDX;
  cVar2 = FUN_005bce90(local_38,"FF_220A",&local_39);
  if ((cVar2 != '\0') && ((local_10 == 0 || (-1 < local_10)))) {
    if (local_10 == 0) {
      if (local_14 < 0x65) {
LAB_00508831:
        if ((int)local_c >> 0x1f == local_10) {
          if (local_14 < local_c) {
LAB_00508843:
            local_c = local_14;
          }
        }
        else if (local_10 < (int)local_c >> 0x1f) goto LAB_00508843;
      }
    }
    else if (local_10 < 1) goto LAB_00508831;
  }
  local_14 = FUN_005086d0(local_8,"FF_220B");
  local_10 = extraout_EDX_00;
  cVar2 = FUN_005bce90(local_38,"FF_220B",&local_39);
  if ((cVar2 != '\0') && ((local_10 == 0 || (-1 < local_10)))) {
    if (local_10 == 0) {
      if (local_14 < 0x65) {
LAB_00508890:
        if ((int)local_c >> 0x1f == local_10) {
          if (local_14 < local_c) {
LAB_005088a2:
            local_c = local_14;
          }
        }
        else if (local_10 < (int)local_c >> 0x1f) goto LAB_005088a2;
      }
    }
    else if (local_10 < 1) goto LAB_00508890;
  }
  local_14 = FUN_005086d0(local_8,"FF_220C");
  local_10 = extraout_EDX_01;
  cVar2 = FUN_005bce90(local_38,"FF_220C",&local_39);
  if (cVar2 == '\0') {
    local_14 = 0;
    local_10 = 0;
  }
  local_34._0_10_ = (unkbyte10)(int)local_c;
  local_24 = 0;
  iStack_20 = 0;
  if (local_10 == 0) {
    if (local_14 != 0) {
LAB_00508902:
      local_24 = local_14;
      iStack_20 = local_10;
      if (local_10 == 0) {
        if (200 < local_14) {
LAB_00508921:
          local_14 = 200;
          local_10 = 0;
        }
      }
      else if (0 < local_10) goto LAB_00508921;
      FUN_005085ac(0,0,CONCAT22(extraout_var,(undefined2)local_14),0x1e,0,0x80000000,0x3fff);
      local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
      in_ST0 = in_ST1;
    }
  }
  else if (0 < local_10) goto LAB_00508902;
  if (iStack_20 == 0) {
    if (100 < local_24) {
LAB_00508963:
      FUN_00434130();
      local_34._0_10_ = (float10)local_34._0_10_ * in_ST0;
      if ((float10)local_34._0_10_ < (float10)11.0) {
        local_34._8_2_ = 0x4002;
        local_34._0_8_ = 0xb000000000000000;
      }
    }
  }
  else if (0 < iStack_20) goto LAB_00508963;
  local_c = FUN_00402d64();
  puVar1 = puStack_44;
LAB_00508e4a:
  puStack_44 = puVar1;
  puVar1 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  puStack_44 = &LAB_00508e6f;
  puStack_48 = (undefined1 *)0x508e5f;
  FUN_00405278(&local_40,uStack_4c,puVar1);
  puStack_48 = (undefined1 *)0x508e67;
  FUN_00405278(&local_38);
  return;
}


