// function: FUN_00504bd4 @ 00504bd4
// reason: func_0x00504bd4
// signature: undefined FUN_00504bd4()

void FUN_00504bd4(undefined4 *param_1,int param_2,undefined1 *param_3,char param_4)

{
  undefined1 *puVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  int extraout_EDX;
  char *pcVar5;
  undefined4 *in_FS_OFFSET;
  bool bVar6;
  undefined4 uStack_cf8;
  undefined1 *puStack_cf4;
  undefined1 *puStack_cf0;
  undefined4 local_ce0;
  char *local_cdc;
  char *local_cd8;
  undefined4 local_cd4;
  char local_cce;
  undefined1 local_ccd;
  uint local_ccc;
  uint local_cc8;
  int local_cc4;
  uint local_cc0;
  int local_cbc;
  int local_cb8;
  uint local_cb4;
  undefined1 *local_cb0;
  char local_caa [3181];
  byte local_3d [53];
  int local_8;
  
  puStack_cf0 = &stack0xfffffffc;
  local_ce0 = 0;
  local_cd4 = 0;
  pcVar5 = local_caa;
  for (iVar4 = 0x328; iVar4 != 0; iVar4 = iVar4 + -1) {
    *(undefined4 *)pcVar5 = *param_1;
    param_1 = param_1 + 1;
    pcVar5 = pcVar5 + 4;
  }
  *(undefined2 *)pcVar5 = *(undefined2 *)param_1;
  puStack_cf4 = &LAB_00505028;
  uStack_cf8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_cf8;
  *param_3 = 0;
  bVar6 = local_3d[0] == 0xffffffff;
  local_cb0 = param_3;
  local_8 = param_2;
  FUN_0040335c(local_3d,&DAT_00505040);
  if (bVar6) {
    local_cb4 = *(uint *)(PTR_DAT_007e5b6c + local_8 * 0x5748 + 0x130);
  }
  else {
    local_cb4 = 0xffffffff;
    if ((local_caa[0] != '\0') || (iVar4 = FUN_00504918(), 0 < iVar4)) {
      local_cc8 = 0;
      local_cc4 = 1;
      do {
        if ((&stack0xfffff314)[local_cc4 * 0x42] != '\0') {
          local_cc8 = local_cc8 + 1;
        }
        local_cc4 = local_cc4 + 1;
      } while (local_cc4 != 0x1f);
      local_cce = (int)local_cc8 < 10;
      local_cc8 = 0xffffffff;
      local_cc4 = 1;
      do {
        iVar4 = local_cc4 * 0x42;
        local_cd8 = &stack0xfffff314 + iVar4;
        if (*local_cd8 != '\0') {
          if ((&stack0xfffff315)[iVar4] == -0x3e) {
            local_cc8 = (uint)*(ushort *)(&stack0xfffff31b + iVar4);
            if ((((local_cce != '\0') && ((&stack0xfffff31a)[iVar4] == '\0')) &&
                (0x13 < (byte)(&stack0xfffff318)[iVar4])) &&
               ((byte)(&stack0xfffff318)[iVar4] < 0x3d)) {
              FUN_00588a08(local_8,&local_ce0);
              FUN_00588d20(local_ce0,&local_cd4);
              local_cc0 = FUN_005880d4(local_cd4,local_cd8[1],&local_ccd);
              uVar3 = FUN_00513908(local_cd8 + 7);
              local_cbc = uVar3 - local_cc0;
              local_cb8 = (extraout_EDX - ((int)local_cc0 >> 0x1f)) - (uint)(uVar3 < local_cc0);
              if ((local_cb8 == 0) && (local_cbc == 0)) {
                local_cc8 = (uint)(byte)local_cd8[4];
                *local_cb0 = 1;
              }
            }
            if (((0x400 < (int)local_cc8) && ((byte)local_cd8[8] <= (byte)local_cd8[7])) &&
               (uVar3 = (int)((uint)(byte)local_cd8[9] - (uint)(byte)local_cd8[7]) >> 0x1f,
               (int)(((uint)(byte)local_cd8[9] - (uint)(byte)local_cd8[7] ^ uVar3) - uVar3) < 0x32))
            {
              local_cc8 = (uint)(byte)local_cd8[7];
            }
          }
          else if ((&stack0xfffff315)[iVar4] == -0x19) {
            local_ccc = (uint)*(ushort *)(&stack0xfffff31b + iVar4);
            cVar2 = FUN_0051be50(local_cc8);
            if ((cVar2 == '\0') && (cVar2 = FUN_0051be50(local_ccc), cVar2 != '\0')) {
              local_cc8 = local_ccc;
            }
          }
        }
        local_cc4 = local_cc4 + 1;
      } while (local_cc4 != 0x1f);
      if (local_cc8 == 0x3a) {
        FUN_00588a08(local_8,&local_cd4);
        iVar4 = FUN_0040588c("VERTEX2",local_cd4);
        if (0 < iVar4) {
          local_cc8 = 0xffffffff;
        }
      }
      if (local_cc8 == 0xffffffff) {
        local_cc4 = 1;
        do {
          iVar4 = local_cc4 * 0x42;
          local_cdc = &stack0xfffff314 + iVar4;
          if ((*local_cdc != '\0') && ((&stack0xfffff315)[iVar4] == -0x42)) {
            local_cc8 = (uint)*(ushort *)(&stack0xfffff31b + iVar4);
          }
          local_cc4 = local_cc4 + 1;
        } while (local_cc4 != 0x1f);
      }
      if (local_cc8 == 0xffffffff) {
        local_cc8 = FUN_00504918();
      }
      if (((param_4 != '\0') && (0x62 < (int)local_cc8)) && ((int)local_cc8 < 0x96)) {
        FUN_00588a08(local_8,&local_cd4);
        iVar4 = FUN_0040588c("SMS200S3120G",local_cd4);
        if (0 < iVar4) {
          param_4 = '\0';
        }
      }
      if ((param_4 != '\0') && (((int)local_cc8 < 2 || (0x62 < (int)local_cc8)))) {
        local_cc8 = 0xffffffff;
      }
      local_cb4 = local_cc8;
    }
  }
  puVar1 = puStack_cf0;
  *in_FS_OFFSET = uStack_cf8;
  puStack_cf0 = &LAB_0050502f;
  puStack_cf4 = (undefined1 *)0x50501c;
  FUN_00405278(&local_ce0,uStack_cf8,puVar1);
  puStack_cf4 = (undefined1 *)0x505027;
  FUN_00405278(&local_cd4);
  return;
}


