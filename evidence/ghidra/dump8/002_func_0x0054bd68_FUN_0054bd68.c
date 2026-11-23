// function: FUN_0054bd68 @ 0054bd68
// reason: func_0x0054bd68
// signature: undefined FUN_0054bd68()

void FUN_0054bd68(int param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  int *in_FS_OFFSET;
  undefined1 uVar7;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  char *local_50;
  undefined4 local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  char *local_34;
  int local_30;
  char *local_2c;
  undefined1 *local_28;
  int local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  
  local_1c = &stack0xfffffffc;
  local_28 = &stack0xfffffffc;
  iVar6 = 0x15;
  do {
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  local_20 = &LAB_0054c329;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_2c = &LAB_0054c2f4;
  local_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_30;
  puVar2 = &stack0xfffffffc;
  puVar3 = &stack0xfffffffc;
  if (PTR_DAT_007e60b8[param_1 * 0x11] != '\0') {
    puVar2 = &stack0xfffffffc;
    puVar3 = &stack0xfffffffc;
    if ((PTR_DAT_007e60b8[param_1 * 0x11 + 4] == '\x11') &&
       (puVar2 = &stack0xfffffffc, puVar3 = &stack0xfffffffc, DAT_00c6ac98 != (int *)0x0)) {
      local_34 = "-- Controller ";
      local_38 = (char *)0x54be03;
      FUN_0040a854(*(undefined4 *)(PTR_DAT_007e60b8 + param_1 * 0x11 + 5),&local_2c);
      local_38 = local_2c;
      local_3c = " START --";
      local_40 = (char *)0x54be18;
      FUN_00405608(&local_28,3);
      local_40 = (char *)0x54be25;
      iVar6 = (**(code **)(*DAT_00c6ac98 + 0x54))(DAT_00c6ac98,local_28);
      local_40 = "-- Controller ";
      local_44 = (char *)0x54be49;
      FUN_0040a854(*(undefined4 *)(PTR_DAT_007e60b8 + param_1 * 0x11 + 5),&local_34);
      local_44 = local_34;
      local_48 = " END --";
      local_4c = 0x54be5e;
      FUN_00405608(&local_30,3);
      local_4c = 0x54be6b;
      iVar4 = (**(code **)(*DAT_00c6ac98 + 0x54))(DAT_00c6ac98,local_30);
      puVar2 = local_28;
      puVar3 = local_1c;
      if ((-1 < iVar6) && (-1 < iVar4)) {
        if (iVar6 <= iVar4) {
          local_24 = (iVar4 - iVar6) + 1;
          do {
            local_34 = (char *)0x54be9b;
            (**(code **)(*DAT_00c6ac98 + 0xc))(DAT_00c6ac98,iVar6,&local_38);
            local_34 = (char *)0x54bea8;
            iVar4 = FUN_0040588c("Controller Temperature",local_38);
            if (0 < iVar4) {
              local_34 = (char *)0x54bebc;
              (**(code **)(*DAT_00c6ac98 + 0xc))(DAT_00c6ac98,iVar6,&local_40);
              local_34 = (char *)0x54bec7;
              FUN_0049e1a8(local_40,&local_3c);
              local_34 = (char *)0x54bed2;
              FUN_0040a9fc(local_3c,0xffffffff);
              puVar2 = local_28;
              puVar3 = local_1c;
              break;
            }
            iVar6 = iVar6 + 1;
            local_24 = local_24 + -1;
            puVar2 = local_28;
            puVar3 = local_1c;
          } while (local_24 != 0);
        }
      }
    }
    local_1c = puVar3;
    local_28 = puVar2;
    if ((PTR_DAT_007e60b8[param_1 * 0x11 + 4] == '\b') && (DAT_00c6ac9c != (int *)0x0)) {
      local_34 = "-- Controller ";
      local_38 = (char *)0x54bf28;
      FUN_0040a854(*(undefined4 *)(PTR_DAT_007e60b8 + param_1 * 0x11 + 5),&local_48);
      local_38 = local_48;
      local_3c = " START --";
      local_40 = (char *)0x54bf3d;
      FUN_00405608(&local_44,3);
      local_40 = (char *)0x54bf4a;
      iVar6 = (**(code **)(*DAT_00c6ac9c + 0x54))(DAT_00c6ac9c,local_44);
      local_40 = "-- Controller ";
      local_44 = (char *)0x54bf6e;
      FUN_0040a854(*(undefined4 *)(PTR_DAT_007e60b8 + param_1 * 0x11 + 5),&local_50);
      local_44 = local_50;
      local_48 = " END --";
      local_4c = 0x54bf83;
      FUN_00405608(&local_4c,3);
      uVar1 = local_4c;
      local_4c = 0x54bf90;
      iVar4 = (**(code **)(*DAT_00c6ac9c + 0x54))(DAT_00c6ac9c,uVar1);
      if ((-1 < iVar6) && (-1 < iVar4)) {
        if (iVar6 <= iVar4) {
          local_24 = (iVar4 - iVar6) + 1;
          do {
            local_34 = (char *)0x54bfcc;
            (**(code **)(*DAT_00c6ac9c + 0xc))(DAT_00c6ac9c,iVar6,&local_54);
            local_34 = (char *)0x54bfd9;
            iVar4 = FUN_0040588c(&DAT_0054c3a0,local_54);
            if (0 < iVar4) {
              local_34 = (char *)0x54bfed;
              (**(code **)(*DAT_00c6ac9c + 0xc))(DAT_00c6ac9c,iVar6,&local_5c);
              local_34 = (char *)0x54bff8;
              FUN_0040a110(local_5c,&local_58);
              local_34 = (char *)0x54c005;
              iVar4 = FUN_0040588c("TEMPERATURE",local_58);
              if (0 < iVar4) {
                local_34 = (char *)0x54c019;
                (**(code **)(*DAT_00c6ac9c + 0xc))(DAT_00c6ac9c,iVar6,&local_64);
                local_34 = (char *)0x54c024;
                FUN_0049e1a8(local_64,&local_60);
                local_34 = (char *)0x54c02f;
                FUN_0040a9fc(local_60,0xffffffff);
                break;
              }
            }
            iVar6 = iVar6 + 1;
            local_24 = local_24 + -1;
          } while (local_24 != 0);
        }
      }
    }
    puVar2 = local_28;
    puVar3 = local_1c;
    if ((PTR_DAT_007e60b8[param_1 * 0x11 + 4] == '\x1a') && (DAT_00c6acb4 != (int *)0x0)) {
      local_34 = (char *)0x54c073;
      pcVar5 = (char *)(**(code **)(*DAT_00c6acb4 + 0x54))(DAT_00c6acb4,"// temperature");
      local_34 = (char *)0x54c07e;
      FUN_00405278(&local_1c);
      puVar2 = local_28;
      puVar3 = local_1c;
      if (-1 < (int)pcVar5) {
        local_38 = (char *)0x54c096;
        local_34 = pcVar5;
        iVar6 = (**(code **)(*DAT_00c6acb4 + 0x14))();
        puVar2 = local_28;
        puVar3 = local_1c;
        if ((int)local_34 <= iVar6 + -1) {
          local_24 = ((iVar6 + -1) - (int)local_34) + 1;
          uVar7 = local_24 == 0;
          pcVar5 = local_34;
          do {
            local_34 = (char *)&local_68;
            local_38 = (char *)0x54c0bb;
            (**(code **)(*DAT_00c6acb4 + 0xc))(DAT_00c6acb4,pcVar5,&local_6c);
            local_38 = (char *)0x54c0cd;
            FUN_004057a8(local_6c,1,7);
            local_34 = (char *)0x54c0da;
            FUN_00405694(local_68,"Channel");
            if ((bool)uVar7) {
              local_34 = (char *)0x54c0f0;
              (**(code **)(*DAT_00c6acb4 + 0xc))(DAT_00c6acb4,pcVar5,&local_70);
              local_34 = (char *)0x54c0fb;
              FUN_0054bcb8(local_70,&local_20);
              local_34 = (char *)0x54c103;
              iVar6 = FUN_00405548(local_20);
              if (0 < iVar6) {
                local_34 = (char *)0x54c112;
                FUN_00405310(&local_1c,local_20);
              }
              local_34 = (char *)0x54c11c;
              iVar6 = (**(code **)(*DAT_00c6acb4 + 0x14))();
              if ((int)pcVar5 < iVar6 + -2) {
                local_34 = (char *)0x54c139;
                (**(code **)(*DAT_00c6acb4 + 0xc))(DAT_00c6acb4,pcVar5 + 1,&local_78);
                local_34 = (char *)0x54c144;
                FUN_0040a360(local_78,&local_74);
                local_34 = (char *)0x54c14c;
                iVar6 = FUN_00405548(local_74);
                if (iVar6 < 1) {
                  local_34 = (char *)0x54c166;
                  (**(code **)(*DAT_00c6acb4 + 0xc))(DAT_00c6acb4,pcVar5 + 2,&local_7c);
                  local_34 = (char *)0x54c173;
                  iVar6 = FUN_0040588c(&DAT_0054c3ec,local_7c);
                  if (0 < iVar6) {
                    local_34 = (char *)0x54c18e;
                    (**(code **)(*DAT_00c6acb4 + 0xc))(DAT_00c6acb4,pcVar5 + 2,&local_80);
                    local_34 = (char *)0x54c19b;
                    iVar6 = FUN_0040588c(&DAT_0054c3f8,local_80);
                    if (iVar6 == 0) {
                      uVar7 = param_1 * 0x11 == 0;
                      local_34 = (char *)0x54c1bf;
                      FUN_0040a854(*(undefined4 *)(PTR_DAT_007e60b8 + param_1 * 0x11 + 5),&local_84)
                      ;
                      local_34 = (char *)0x54c1ca;
                      FUN_00405694(local_1c,local_84);
                      if ((bool)uVar7) {
                        local_34 = (char *)0x54c1e2;
                        (**(code **)(*DAT_00c6acb4 + 0xc))(DAT_00c6acb4,pcVar5 + 2,&local_94);
                        local_34 = (char *)0x54c1f3;
                        FUN_004a2a74(local_94,&local_90);
                        local_34 = (char *)0x54c204;
                        FUN_0040a360(local_90,&local_8c);
                        local_34 = (char *)0x54c215;
                        FUN_0049e1a8(local_8c,&local_88);
                        local_34 = (char *)0x54c223;
                        FUN_0040a9fc(local_88,0xffffffff);
                        puVar2 = local_28;
                        puVar3 = local_1c;
                        break;
                      }
                    }
                  }
                }
              }
            }
            local_34 = (char *)0x54c23e;
            (**(code **)(*DAT_00c6acb4 + 0xc))(DAT_00c6acb4,pcVar5,&local_98);
            local_34 = (char *)0x54c24e;
            iVar6 = FUN_0040588c("Temperature =",local_98);
            if (0 < iVar6) {
              uVar7 = param_1 * 0x11 == 0;
              local_34 = (char *)0x54c275;
              FUN_0040a854(*(undefined4 *)(PTR_DAT_007e60b8 + param_1 * 0x11 + 5),&local_9c);
              local_34 = (char *)0x54c283;
              FUN_00405694(local_1c,local_9c);
              if ((bool)uVar7) {
                local_34 = (char *)0x54c298;
                (**(code **)(*DAT_00c6acb4 + 0xc))(DAT_00c6acb4,pcVar5,&local_ac);
                local_34 = (char *)0x54c2a9;
                FUN_004a2a74(local_ac,&local_a8);
                local_34 = (char *)0x54c2ba;
                FUN_0040a360(local_a8,&local_a4);
                local_34 = (char *)0x54c2cb;
                FUN_0049e1a8(local_a4,&local_a0);
                local_34 = (char *)0x54c2d9;
                FUN_0040a9fc(local_a0,0xffffffff);
                puVar2 = local_28;
                puVar3 = local_1c;
                break;
              }
            }
            pcVar5 = pcVar5 + 1;
            local_24 = local_24 + -1;
            uVar7 = local_24 == 0;
            puVar2 = local_28;
            puVar3 = local_1c;
          } while (!(bool)uVar7);
        }
      }
    }
  }
  local_1c = puVar3;
  local_28 = puVar2;
  puVar2 = local_1c;
  *in_FS_OFFSET = local_30;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_0054c330;
  local_20 = (undefined1 *)0x54c31b;
  FUN_0040529c(&local_ac,0x22,puVar2);
  local_20 = (undefined1 *)0x54c328;
  FUN_0040529c(&local_20,2);
  return;
}


