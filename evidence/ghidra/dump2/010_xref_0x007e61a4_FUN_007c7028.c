// function: FUN_007c7028 @ 007c7028
// reason: xref_0x007e61a4
// signature: undefined FUN_007c7028()

void FUN_007c7028(void)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  int in_stack_00000004;
  undefined *puVar4;
  undefined *puVar5;
  undefined1 *puVar6;
  undefined *puVar7;
  undefined4 uVar8;
  undefined *local_3c;
  undefined1 *local_38;
  undefined4 local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  undefined1 *local_c;
  undefined4 local_8;
  
  local_1c = &stack0xfffffffc;
  local_28 = &stack0xfffffffc;
  iVar2 = 7;
  do {
    local_8 = 0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  local_20 = &LAB_007c73b1;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_2c = &LAB_007c738c;
  local_30 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_30;
  puVar6 = &stack0xfffffffc;
  puVar1 = &stack0xfffffffc;
  if (((PTR_DAT_007e61a4[*(int *)(in_stack_00000004 + -8) * 0x110] != '\0') &&
      (puVar6 = &stack0xfffffffc, puVar1 = &stack0xfffffffc,
      (byte)PTR_DAT_007e61a4[*(int *)(in_stack_00000004 + -8) * 0x110] < 100)) &&
     ((0 < *(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 8) ||
      (puVar6 = &stack0xfffffffc, puVar1 = &stack0xfffffffc,
      0 < *(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 4))))) {
    local_34 = 0x7c70bd;
    FUN_005c90d4("Recently the following entries added to System Event Log:",&local_8);
    uVar3 = in_stack_00000004 + -0xcb0 == 0;
    local_34 = 0x7c70cd;
    FUN_00405310(in_stack_00000004 + -0xcb0,local_8);
    local_34 = 0x7c70de;
    FUN_00405694(*(undefined4 *)PTR_DAT_007e6364,&DAT_007c740c);
    if (((bool)uVar3) &&
       (*(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 8) +
        *(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 4) == 1)) {
      local_34 = 0;
      local_38 = (undefined1 *)0x7c711e;
      FUN_0049e388(in_stack_00000004 + -0xcb0,"entries","entry");
    }
    local_38 = (undefined1 *)0x7c7132;
    (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x38))
              (*(int **)(in_stack_00000004 + -4),*(undefined4 *)(in_stack_00000004 + -0xcb0));
    if ((0 < *(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 8)) &&
       (PTR_DAT_007e61a4[*(int *)(in_stack_00000004 + -8) * 0x110 + 0x85] != '\0')) {
      if (*(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 8) < 2) {
        local_38 = (undefined1 *)0x7c71e5;
        FUN_00405278(in_stack_00000004 + -0xcb0);
      }
      else {
        local_38 = (undefined1 *)0x7c7192;
        FUN_0040a854(*(undefined4 *)
                      (PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 8),&local_c);
        local_38 = local_c;
        local_3c = &DAT_007c7438;
        FUN_005c90d4("errors",&stack0xfffffff0);
        FUN_005c90d4("most recent",&stack0xffffffec);
        FUN_00405608(in_stack_00000004 + -0xcb0,6);
      }
      local_38 = (undefined1 *)0x7c7201;
      FUN_004054ec(&stack0xffffffe8,
                   PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 0x85);
      local_38 = (undefined1 *)0x7c7211;
      FUN_00405550(in_stack_00000004 + -0xcb0,unaff_EDI);
      local_38 = (undefined1 *)0x7c7228;
      (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x38))
                (*(int **)(in_stack_00000004 + -4),*(undefined4 *)(in_stack_00000004 + -0xcb0));
    }
    if ((0 < *(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 4)) &&
       (PTR_DAT_007e61a4[*(int *)(in_stack_00000004 + -8) * 0x110 + 0xc] != '\0')) {
      if (*(int *)(PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 4) < 2) {
        local_38 = (undefined1 *)0x7c72d8;
        FUN_00405278(in_stack_00000004 + -0xcb0);
      }
      else {
        local_38 = (undefined1 *)0x7c7285;
        FUN_0040a854(*(undefined4 *)
                      (PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 4),&local_1c);
        local_38 = local_1c;
        local_3c = &DAT_007c7438;
        FUN_005c90d4("warnings",&local_20);
        FUN_005c90d4("most recent",&local_24);
        FUN_00405608(in_stack_00000004 + -0xcb0,6);
      }
      local_38 = (undefined1 *)0x7c72f1;
      FUN_004054ec(&local_28,PTR_DAT_007e61a4 + *(int *)(in_stack_00000004 + -8) * 0x110 + 0xc);
      local_38 = (undefined1 *)0x7c7301;
      FUN_00405550(in_stack_00000004 + -0xcb0,local_28);
      local_38 = (undefined1 *)0x7c7318;
      (**(code **)(**(int **)(in_stack_00000004 + -4) + 0x38))
                (*(int **)(in_stack_00000004 + -4),*(undefined4 *)(in_stack_00000004 + -0xcb0));
    }
    local_38 = (undefined1 *)0x7c7325;
    FUN_005c90d4("The following function can be used to improve the situation:",&local_30);
    local_38 = local_30;
    local_3c = &DAT_007c7438;
    FUN_005c923c(0x124,&local_34);
    puVar7 = &DAT_007c74dc;
    uVar8 = local_34;
    FUN_005c923c(0x2a4,&local_38);
    puVar5 = &DAT_007c74dc;
    puVar6 = local_38;
    FUN_005c90d4("Disk repair",&local_3c);
    puVar4 = local_3c;
    FUN_00405608(&local_2c,7);
    iVar2 = **(int **)(in_stack_00000004 + -4);
    (**(code **)(iVar2 + 0x38))
              (*(int **)(in_stack_00000004 + -4),local_2c,iVar2,puVar4,puVar5,puVar6,puVar7,uVar8);
    puVar6 = local_28;
    puVar1 = local_1c;
  }
  local_1c = puVar1;
  local_28 = puVar6;
  puVar6 = local_1c;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_007c73b8;
  local_20 = (undefined1 *)0x7c73b0;
  FUN_0040529c(&local_3c,0xe,puVar6);
  return;
}


