// function: FUN_0050ee48 @ 0050ee48
// reason: func_0x0050ee48
// signature: undefined FUN_0050ee48()

undefined4 FUN_0050ee48(undefined4 *param_1,uint param_2,char param_3)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  bool bVar5;
  byte abStack_d04 [52];
  undefined4 uStack_cd0;
  char local_cc2 [3181];
  byte local_55 [53];
  byte *local_20;
  uint local_1c;
  uint local_18;
  int local_14;
  undefined4 local_10;
  char local_9;
  uint local_8;
  
  pcVar4 = local_cc2;
  for (iVar3 = 0x328; iVar3 != 0; iVar3 = iVar3 + -1) {
    *(undefined4 *)pcVar4 = *param_1;
    param_1 = param_1 + 1;
    pcVar4 = pcVar4 + 4;
  }
  *(undefined2 *)pcVar4 = *(undefined2 *)param_1;
  local_10 = 0xffffffff;
  bVar5 = local_55[0] == 0xffffffff;
  uStack_cd0 = 0x50ee85;
  local_9 = param_3;
  local_8 = param_2;
  FUN_0040335c(local_55,&DAT_0050ef0c);
  if ((!bVar5) && (local_cc2[0] != '\0')) {
    local_14 = 1;
    do {
      iVar3 = local_14 * 0x42;
      local_20 = abStack_d04 + iVar3;
      if (abStack_d04[iVar3 + 1] == local_8) {
        local_18 = (uint)abStack_d04[iVar3 + 6];
        if (local_9 == '\0') {
          bVar1 = abStack_d04[iVar3 + 4];
        }
        else {
          bVar1 = abStack_d04[iVar3 + 5];
        }
        local_1c = (uint)bVar1;
        uStack_cd0 = 0x50eee8;
        FUN_0050c414(local_18,CONCAT31((int3)((uint)local_14 >> 8),bVar1));
        uStack_cd0 = 0x50eef3;
        uVar2 = FUN_00402d64();
        return uVar2;
      }
      local_14 = local_14 + 1;
    } while (local_14 != 0x1f);
  }
  return local_10;
}


