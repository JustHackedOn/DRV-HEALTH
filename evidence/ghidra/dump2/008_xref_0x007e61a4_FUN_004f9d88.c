// function: FUN_004f9d88 @ 004f9d88
// reason: xref_0x007e61a4
// signature: undefined FUN_004f9d88()

void FUN_004f9d88(void)

{
  undefined1 *puVar1;
  undefined4 ***pppuVar2;
  undefined *puVar3;
  undefined1 **ppuVar4;
  int iVar5;
  undefined1 *extraout_EDX;
  int *in_FS_OFFSET;
  bool bVar6;
  undefined1 uVar7;
  float10 in_ST0;
  float10 fVar8;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float10 in_ST6;
  undefined1 *in_stack_00000004;
  undefined4 local_148;
  undefined4 *local_144;
  undefined1 *local_140;
  undefined4 local_13c;
  undefined1 local_138 [248];
  undefined4 uStack_40;
  undefined1 **ppuStack_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined4 ***local_30;
  undefined1 *local_2c;
  int local_28;
  undefined4 **local_24;
  undefined1 **local_20;
  undefined1 **ppuStack_1c;
  undefined1 *local_18;
  undefined1 *local_14;
  undefined4 **local_10;
  int local_c;
  undefined4 local_8;
  
  local_14 = &stack0xfffffffc;
  local_10 = (undefined4 ***)0x28;
  do {
    local_8 = 0;
    local_10 = (undefined4 **)((int)local_10 + -1);
  } while ((undefined4 ***)local_10 != (undefined4 ***)0x0);
  local_18 = &LAB_004fa0e4;
  ppuStack_1c = (undefined1 **)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&ppuStack_1c;
  local_20 = (undefined1 **)0x4f9db1;
  iVar5 = (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x14))();
  if (-1 < iVar5 + -1) {
    local_c = 0;
    local_28 = iVar5;
    do {
      local_20 = (undefined1 **)0x4f9dd6;
      FUN_0042029c(*(undefined4 *)(in_stack_00000004 + -4),local_c,&local_14);
      local_20 = (undefined1 **)0x4f9de7;
      FUN_00420ec0(*(undefined4 *)(in_stack_00000004 + -4),local_c,&local_8);
      local_20 = &local_18;
      local_24 = (undefined4 **)0x4f9dfa;
      FUN_0049c288(local_14,3,0x2b);
      local_24 = (undefined4 **)&local_2c;
      local_28 = 0x4f9e0d;
      FUN_0049c288(local_8,1,0x2b);
      local_28 = 0x4f9e18;
      local_10 = (undefined4 **)FUN_0040a9fc(local_2c,0xffffffff);
      local_28 = -1;
      local_2c = (undefined1 *)0xffffffff;
      local_30 = &local_30;
      local_34 = (undefined1 *)0x4f9e32;
      FUN_0049c288(local_8,6,0x2c);
      local_34 = (undefined1 *)0x4f9e3a;
      local_24 = (undefined4 **)FUN_0040aa78(local_30);
      bVar6 = (undefined4 ***)local_10 == (undefined4 ***)0x0;
      local_20 = (undefined1 **)extraout_EDX;
      if (0 < (int)local_10) {
        local_2c = (undefined1 *)0x4f9e57;
        FUN_00405694(local_18,&DAT_004fa0f8);
        uVar7 = 0;
        fVar8 = in_ST0;
        if (bVar6) {
          local_2c = in_stack_00000004;
          local_30 = &local_10;
          ppuStack_1c = &local_34;
          local_38 = (undefined1 *)0x4f9e78;
          FUN_0049c288(local_14,2,0x2b);
          local_38 = local_34;
          ppuStack_3c = &local_38;
          uStack_40 = 0x4f9e8f;
          FUN_0049c288(local_14,1,0x2b);
          ppuVar4 = ppuStack_3c;
          ppuStack_3c = (undefined1 **)0x4f9e9d;
          fVar8 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          FUN_004f9968(local_38,ppuVar4,2);
          *(float10 *)(in_stack_00000004 + -0x10) = *(float10 *)(in_stack_00000004 + -0x10) + in_ST0
          ;
          *(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -0x14) * 0x110 + 4) =
               *(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -0x14) * 0x110 + 4) +
               (int)local_10;
          uVar7 = (undefined4 ***)local_10 == (undefined4 ***)0x0;
          in_ST6 = in_ST5;
          if (0 < (int)local_10) {
            uVar7 = true;
            if (PTR_DAT_007e61a4[*(int *)(in_stack_00000004 + -0x14) * 0x110 + 0xc] == '\0') {
LAB_004f9f06:
              ppuStack_3c = (undefined1 **)0x4f9f12;
              local_38 = &stack0xfffffffc;
              FUN_004f9c94(&local_13c);
              local_38 = (undefined1 *)0x4f9f29;
              FUN_00405524(local_138,local_13c,0xff);
              local_38 = (undefined1 *)0x4f9f47;
              FUN_004032bc(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -0x14) * 0x110 + 0xc,
                           local_138,0x78);
              puVar3 = PTR_DAT_007e61a4;
              iVar5 = *(int *)(in_stack_00000004 + -0x14);
              *(undefined4 ***)(PTR_DAT_007e61a4 + iVar5 * 0x110 + 0x100) = local_24;
              *(undefined1 ***)(puVar3 + iVar5 * 0x110 + 0x104) = local_20;
            }
            else {
              puVar1 = *(undefined1 **)
                        ((int)(PTR_DAT_007e61a4 +
                              *(int *)(in_stack_00000004 + -0x14) * 0x110 + 0x100) + 4);
              pppuVar2 = *(undefined4 ****)
                          (PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -0x14) * 0x110 + 0x100);
              uVar7 = (undefined1 **)puVar1 == local_20;
              if ((bool)uVar7) {
                uVar7 = pppuVar2 == (undefined4 ***)local_24;
                if (pppuVar2 < local_24) goto LAB_004f9f06;
              }
              else if ((int)puVar1 < (int)local_20) goto LAB_004f9f06;
            }
          }
        }
        local_20 = (undefined1 **)0x4f9f75;
        FUN_00405694(local_18,&DAT_004fa104);
        in_ST0 = fVar8;
        if ((bool)uVar7) {
          local_20 = (undefined1 **)in_stack_00000004;
          local_24 = &local_10;
          ppuStack_1c = &local_140;
          local_2c = (undefined1 *)0x4f9f99;
          FUN_0049c288(local_14,2,0x2b);
          local_2c = local_140;
          local_30 = (undefined4 ***)&local_144;
          local_34 = (undefined1 *)0x4f9fb6;
          FUN_0049c288(local_14,1,0x2b);
          pppuVar2 = local_30;
          local_30 = (undefined4 ****)0x4f9fc7;
          in_ST0 = in_ST1;
          in_ST1 = in_ST2;
          in_ST2 = in_ST3;
          in_ST3 = in_ST4;
          in_ST4 = in_ST5;
          in_ST5 = in_ST6;
          FUN_004f9968(local_144,pppuVar2,1);
          *(float10 *)(in_stack_00000004 + -0x10) = *(float10 *)(in_stack_00000004 + -0x10) + fVar8;
          *(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -0x14) * 0x110 + 8) =
               *(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -0x14) * 0x110 + 8) +
               (int)local_10;
          in_ST6 = in_ST5;
          if (0 < (int)local_10) {
            if (PTR_DAT_007e61a4[*(int *)(in_stack_00000004 + -0x14) * 0x110 + 0x85] == '\0') {
LAB_004fa033:
              local_30 = (undefined4 ****)0x4fa03f;
              local_2c = &stack0xfffffffc;
              FUN_004f9c94(&local_148);
              local_2c = (undefined1 *)0x4fa056;
              FUN_00405524(local_138,local_148,0xff);
              local_2c = (undefined1 *)0x4fa077;
              FUN_004032bc(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -0x14) * 0x110 + 0x85,
                           local_138,0x78);
              puVar3 = PTR_DAT_007e61a4;
              iVar5 = *(int *)(in_stack_00000004 + -0x14);
              *(undefined4 ***)(PTR_DAT_007e61a4 + iVar5 * 0x110 + 0x108) = local_24;
              *(undefined1 ***)(puVar3 + iVar5 * 0x110 + 0x10c) = local_20;
            }
            else {
              puVar1 = *(undefined1 **)
                        ((int)(PTR_DAT_007e61a4 +
                              *(int *)(in_stack_00000004 + -0x14) * 0x110 + 0x108) + 4);
              if ((undefined1 **)puVar1 == local_20) {
                if (*(undefined4 ****)
                     (PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -0x14) * 0x110 + 0x108) <
                    local_24) goto LAB_004fa033;
              }
              else if ((int)puVar1 < (int)local_20) goto LAB_004fa033;
            }
          }
        }
      }
      local_c = local_c + 1;
      local_28 = local_28 + -1;
    } while (local_28 != 0);
  }
  puVar1 = local_14;
  *in_FS_OFFSET = (int)ppuStack_1c;
  local_14 = &LAB_004fa0eb;
  local_18 = (undefined1 *)0x4fa0c1;
  FUN_0040529c(&local_148,4,puVar1);
  local_18 = (undefined1 *)0x4fa0ce;
  FUN_0040529c(&local_38,4);
  local_18 = (undefined1 *)0x4fa0db;
  FUN_0040529c(&local_18,2);
  local_18 = (undefined1 *)0x4fa0e3;
  FUN_00405278(&local_8);
  return;
}


