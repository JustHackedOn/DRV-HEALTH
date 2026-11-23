// function: FUN_00525e1c @ 00525e1c
// reason: Temperature
// signature: undefined FUN_00525e1c()

void FUN_00525e1c(int param_1,undefined4 param_2)

{
  byte bVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  int local_30;
  int local_2c;
  uint local_28;
  uint local_24;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  uint local_14;
  uint local_10;
  undefined4 local_c;
  int local_8;
  
  puStack_48 = &stack0xfffffffc;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_4c = &LAB_0052621b;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405278(param_2);
  if ((PTR_DAT_007e60b8[local_8 * 0x11] != '\0') && (PTR_DAT_007e60b8[local_8 * 0x11 + 4] == '\x16')
     ) {
    iVar3 = FUN_00405548(*(undefined4 *)(PTR_DAT_007e5f98 + local_8 * 4));
    uVar4 = iVar3 == 500;
    if (500 < iVar3) {
      FUN_004057a8(*(undefined4 *)(PTR_DAT_007e5f98 + local_8 * 4),0xc1,1,&local_38);
      FUN_00405694(local_38,&DAT_00526230);
      if ((bool)uVar4) {
        FUN_004057a8(*(undefined4 *)(PTR_DAT_007e5f98 + local_8 * 4),0xc2,1,&local_3c);
        FUN_00405694(local_3c,&DAT_0052623c);
        if ((bool)uVar4) {
          bVar1 = *(byte *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0xc5);
          local_14 = (uint)*(byte *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0xc6);
          if (*(short *)(PTR_DAT_007e60b8 + local_8 * 0x11 + 2) == 1) {
            bVar1 = bVar1 >> 4;
          }
          local_10 = (uint)bVar1;
          if ((bVar1 & 1) != 0) {
            FUN_00405310(&local_20,"Inserted");
          }
          if ((local_10 & 2) != 0) {
            FUN_00405310(&local_20,"Present, initialized");
          }
          if ((local_10 & 4) != 0) {
            FUN_00405310(&local_20,"Missing");
          }
          if ((local_10 & 8) != 0) {
            FUN_00405310(&local_20,"FAILED");
          }
          FUN_00405608(&local_1c,4);
          FUN_00405278(&local_20);
          FUN_00405278(&local_18);
          if ((local_14 & 1) != 0) {
            FUN_00405550(&local_20,"disk 1 => 0");
          }
          if ((local_14 & 2) != 0) {
            FUN_00405550(&local_20,"disk 0 => 1");
          }
          if (local_20 != 0) {
            if ((local_14 & 0x80) == 0) {
              FUN_00405594(&local_20,"Rebuilding ",local_20);
            }
            else {
              FUN_00405594(&local_20,"Scanning ",local_20);
            }
            FUN_0040a854(*(undefined1 *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 199),&local_18);
            FUN_00405608(&local_20,4);
          }
          if ((local_14 & 4) != 0) {
            FUN_00405550(&local_20,", Disk 0 has bad sector(s)");
          }
          if ((local_14 & 8) != 0) {
            FUN_00405550(&local_20,", Disk 1 has bad sector(s)");
          }
          if ((local_14 & 0x10) != 0) {
            FUN_00405550(&local_20,", System FAIL");
          }
          if ((local_14 & 0x20) != 0) {
            FUN_00405550(&local_20,", Temperature FAIL");
          }
          uVar4 = (local_14 & 0x40) == 0;
          if (!(bool)uVar4) {
            FUN_00405550(&local_20,", Fan FAIL");
          }
          FUN_004057a8(local_20,1,2,&local_40);
          FUN_00405694(local_40,&DAT_005263c4);
          if ((bool)uVar4) {
            FUN_004057e8(&local_20,1,2);
          }
          if (local_20 == 0) {
            FUN_00405310(&local_20,&DAT_005263d0);
            local_2c = 0;
            iVar3 = local_8 + -1;
            if (iVar3 <= local_8 + 1) {
              local_34 = ((local_8 + 1) - iVar3) + 1;
              local_30 = iVar3;
              do {
                if ((((-1 < local_30) && (local_30 <= *(int *)PTR_DAT_007e5e3c)) &&
                    (PTR_DAT_007e60b8[local_30 * 0x11] != '\0')) &&
                   (PTR_DAT_007e60b8[local_30 * 0x11 + 4] == '\x16')) {
                  local_2c = local_2c + 1;
                }
                local_30 = local_30 + 1;
                local_34 = local_34 + -1;
              } while (local_34 != 0);
            }
            if (local_2c == 1) {
              FUN_00405550(&local_20," (single drive mode)");
            }
          }
          FUN_00405608(&local_1c,4);
          local_28 = (uint)*(byte *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 200);
          local_24 = (uint)*(byte *)(*(int *)(PTR_DAT_007e5f98 + local_8 * 4) + 0xc9);
          FUN_0040a854(local_24 * 0x100 + local_28,&local_44);
          FUN_00405608(&local_1c,4);
          FUN_0040a360(local_1c,local_c);
        }
      }
    }
  }
  puVar2 = puStack_48;
  *in_FS_OFFSET = uStack_50;
  puStack_48 = &LAB_00526222;
  puStack_4c = (undefined1 *)0x52620d;
  FUN_0040529c(&local_44,4,puVar2);
  puStack_4c = (undefined1 *)0x52621a;
  FUN_0040529c(&local_20,3);
  return;
}


