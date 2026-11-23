// function: FUN_005d5ca4 @ 005d5ca4
// reason: func_0x005d5ca4
// signature: undefined FUN_005d5ca4()

void FUN_005d5ca4(int param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int *piVar3;
  int iVar4;
  int unaff_EBX;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar5;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  float10 in_ST7;
  undefined1 *local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 *local_50;
  undefined1 **local_4c;
  undefined4 *local_48;
  undefined1 **local_44;
  int local_40;
  undefined4 *local_3c;
  undefined *puStack_38;
  undefined2 uStack_34;
  undefined2 uStack_32;
  undefined *puStack_30;
  undefined1 **local_2c;
  undefined *local_28;
  undefined4 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined1 *local_18;
  
  local_18 = &stack0xfffffffc;
  iVar4 = 0xc;
  do {
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  local_1c = &LAB_005d5f47;
  local_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_20;
  puVar2 = &stack0xfffffffc;
  if (((-1 < param_1) && (puVar2 = &stack0xfffffffc, param_1 < *(int *)PTR_DAT_007e5e3c)) &&
     (puVar2 = &stack0xfffffffc, *(int *)(&DAT_012200dc + param_1 * 4) < 0)) {
    local_24 = (undefined4 *)0x5d5d0c;
    FUN_004a2c8c(&local_44);
    local_24 = (undefined4 *)0x5d5d19;
    FUN_00405550(&local_44,&DAT_005d5f60);
    local_24 = (undefined4 *)0x5d5d28;
    piVar3 = (int *)FUN_0044580c(&PTR_LAB_00444838,1,local_44);
    local_24 = (undefined4 *)0x5d5d36;
    FUN_005882d8(param_1,&local_48);
    local_24 = local_48;
    local_28 = &DAT_005d5f70;
    local_2c = (undefined1 **)0x5d5d51;
    FUN_0040a854(*(undefined4 *)(PTR_DAT_007e67b8 + param_1 * 4),&local_4c);
    local_2c = local_4c;
    puStack_30 = &DAT_005d5f7c;
    uStack_34 = 0x5d66;
    uStack_32 = 0x5d;
    FUN_00405608(&stack0xffffffec,4);
    uStack_34 = (undefined2)unaff_EBX;
    uStack_32 = (undefined2)((uint)unaff_EBX >> 0x10);
    puStack_38 = &DAT_005d5f8c;
    local_3c = (undefined4 *)0x5d5d79;
    FUN_00588558(param_1,&local_50);
    local_3c = local_50;
    local_40 = 0x5d5d89;
    FUN_00405608(&stack0xffffffec,3);
    if (unaff_EBX == 0) {
      local_40 = 0x5d5d9a;
      FUN_0040a854(param_1,&local_54);
      local_40 = 0x5d5daa;
      FUN_00405594(&stack0xffffffec,&DAT_005d5f98,local_54);
    }
    local_40 = 0;
    local_44 = &local_1c;
    local_48 = (undefined4 *)0x5d5dc0;
    FUN_00405594(&local_58,&DAT_005d5fa8,unaff_EBX);
    local_48 = (undefined4 *)0x5d5dcf;
    (**(code **)*piVar3)(piVar3,local_58,"Dates");
    local_2c = (undefined1 **)0x0;
    local_48 = (undefined4 *)0x5d5dde;
    iVar4 = FUN_0049c20c(local_1c,0x2c);
    if (0 < iVar4) {
      local_24 = (undefined4 *)0x1;
      local_40 = iVar4;
      do {
        local_48 = (undefined4 *)0x0;
        local_4c = &local_18;
        local_50 = &local_5c;
        local_54 = 0x5d5e07;
        FUN_0049c288(local_1c,local_24,0x2c);
        local_54 = local_5c;
        local_58 = 0x5d5e1b;
        FUN_00405594(&local_60,&DAT_005d5fa8,unaff_EBX);
        uVar1 = local_54;
        local_54 = 0x5d5e26;
        (**(code **)*piVar3)(piVar3,local_60,uVar1);
        local_48 = (undefined4 *)0x5d5e30;
        iVar4 = FUN_0049c20c(local_18,0x2c);
        fVar5 = in_ST0;
        if (iVar4 == 3) {
          local_48 = &local_64;
          local_4c = (undefined1 **)0x5d5e4c;
          FUN_0049c288(local_18,1,0x2c);
          local_4c = (undefined1 **)0x5d5e57;
          local_20 = FUN_004038a0(local_64,&local_28);
          local_44 = &local_68;
          local_50 = (undefined4 *)0x5d5e6d;
          FUN_0049c288(local_18,2,0x2c);
          local_50 = (undefined4 *)0x5d5e78;
          fVar5 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          in_ST6 = in_ST7;
          FUN_00403e90(local_68,&local_28);
          local_3c = SUB104(in_ST0,0);
          puStack_38 = (undefined *)((unkuint10)in_ST0 >> 0x20);
          uStack_34 = (undefined2)((unkuint10)in_ST0 >> 0x40);
          if (in_ST0 < (float10)56.0) {
            if (in_ST0 < (float10)52.0) {
              if (in_ST0 < (float10)48.0) {
                if ((float10)44.0 <= in_ST0) {
                  local_2c = (undefined1 **)((int)local_2c + 1);
                }
              }
              else {
                local_2c = (undefined1 **)((int)local_2c + 5);
              }
            }
            else {
              local_2c = (undefined1 **)((int)local_2c + 0xf);
            }
          }
          else {
            local_2c = (undefined1 **)((int)local_2c + 0x1e);
          }
          in_ST7 = in_ST6;
          if (local_20 < 0x46) {
            if (local_20 < 0x41) {
              if (local_20 < 0x3c) {
                if (0x36 < local_20) {
                  local_2c = (undefined1 **)((int)local_2c + 1);
                }
              }
              else {
                local_2c = (undefined1 **)((int)local_2c + 3);
              }
            }
            else {
              local_2c = (undefined1 **)((int)local_2c + 0xf);
            }
          }
          else {
            local_2c = (undefined1 **)((int)local_2c + 0x1e);
          }
        }
        local_24 = (undefined4 *)((int)local_24 + 1);
        local_40 = local_40 + -1;
        in_ST0 = fVar5;
      } while (local_40 != 0);
    }
    local_48 = (undefined4 *)0x5d5f0c;
    (**(code **)(*piVar3 + -4))(piVar3,1);
    *(undefined1 ***)(&DAT_012200dc + param_1 * 4) = local_2c;
    puVar2 = local_18;
  }
  local_18 = puVar2;
  puVar2 = local_18;
  *in_FS_OFFSET = local_20;
  local_18 = &LAB_005d5f4e;
  local_1c = (undefined1 *)0x5d5f39;
  FUN_0040529c(&local_68,10,puVar2);
  local_1c = (undefined1 *)0x5d5f46;
  FUN_0040529c(&local_1c,3);
  return;
}


