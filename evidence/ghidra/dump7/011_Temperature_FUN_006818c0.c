// function: FUN_006818c0 @ 006818c0
// reason: Temperature
// signature: undefined FUN_006818c0()

void FUN_006818c0(undefined4 param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined2 uVar2;
  int iVar3;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10054;
  undefined4 uStack_10050;
  undefined4 uStack_1004c;
  undefined4 uStack_10048;
  undefined4 uStack_10044;
  undefined4 uStack_10040;
  undefined4 uStack_1003c;
  undefined4 uStack_10038;
  undefined4 uStack_10034;
  undefined4 uStack_10030;
  undefined1 auStack_1002c [4];
  ushort auStack_10028 [256];
  uint local_fe28;
  undefined4 local_fe24;
  int local_fe20;
  undefined2 local_fe1a;
  undefined4 local_fe18;
  int local_fe14;
  int local_fe10;
  undefined4 local_fe0c;
  int *local_fe08;
  byte local_fe04 [64936];
  undefined4 uStack_5c;
  undefined4 uStack_58;
  char *pcStack_54;
  undefined4 uStack_50;
  char *pcStack_4c;
  undefined4 uStack_48;
  char *pcStack_44;
  undefined4 uStack_40;
  char *pcStack_3c;
  undefined4 uStack_38;
  char *pcStack_34;
  undefined4 uStack_30;
  int *piStack_2c;
  int *piStack_28;
  byte *pbStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 uStack_8;
  
  puStack_10 = &stack0xfffffffc;
  iVar3 = 0x200a;
  do {
    uStack_8 = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  puStack_14 = &LAB_00681ca4;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_1c = (undefined1 *)0x6818fa;
  local_fe0c = param_1;
  local_fe08 = param_2;
  FUN_0067dc24(param_1,auStack_1002c);
  uStack_20 = 0x681904;
  puStack_1c = &stack0xfffffffc;
  FUN_00681600(0,0);
  puStack_1c = (undefined1 *)0x681917;
  FUN_00403450(auStack_10028,0x200,0);
  local_fe10 = 1;
  do {
    auStack_10028[local_fe10] =
         (ushort)local_fe04[local_fe10 * 2] + (ushort)local_fe04[local_fe10 * 2 + 1] * 0x100;
    if (10 < auStack_10028[local_fe10]) {
      auStack_10028[local_fe10] = 10;
    }
    local_fe10 = local_fe10 + 1;
  } while (local_fe10 != 0x100);
  local_fe10 = 1;
  do {
    if (-1 < (int)(auStack_10028[local_fe10] - 1)) {
      local_fe14 = 0;
      local_fe28 = (uint)auStack_10028[local_fe10];
      do {
        uStack_20 = 0x6819c8;
        puStack_1c = &stack0xfffffffc;
        FUN_00681600(local_fe10,local_fe14);
        local_fe14 = local_fe14 + 1;
        local_fe28 = local_fe28 - 1;
      } while (local_fe28 != 0);
    }
    local_fe10 = local_fe10 + 1;
  } while (local_fe10 != 0x30);
  local_fe14 = 0;
  local_fe10 = 0;
  do {
    local_fe14 = local_fe14 + (uint)auStack_10028[local_fe10];
    local_fe10 = local_fe10 + 1;
  } while (local_fe10 != 0x20);
  if (1 < local_fe14) {
    puStack_1c = (undefined1 *)0x681a33;
    (**(code **)(*local_fe08 + 0x38))(local_fe08,0);
    puStack_1c = (undefined1 *)0x681a43;
    (**(code **)(*local_fe08 + 0x38))(local_fe08,"Temperature statistics");
    puStack_1c = (undefined1 *)0x1;
    uStack_20 = 0;
    pbStack_24 = local_fe04;
    piStack_28 = &local_fe20;
    piStack_2c = (int *)0x681a67;
    FUN_00526430(local_fe0c,0xe0,0);
    if (local_fe20 == 0) {
      piStack_2c = (int *)0x681ab2;
      FUN_006805d8(local_fe04,0xfdff,local_fe08);
      piStack_2c = (int *)0x681abf;
      (**(code **)(*local_fe08 + 0x38))(local_fe08,0);
      piStack_2c = &local_fe20;
      uStack_30 = 0x681adb;
      FUN_005207a4(local_fe0c,CONCAT22(extraout_var,2),local_fe04);
      if (local_fe20 == 0) {
        piStack_2c = (int *)0x681b26;
        FUN_00680b84(local_fe04,0xfdff,local_fe08);
        piStack_2c = (int *)0x681b31;
        uVar2 = FUN_00520874(local_fe0c);
        piStack_2c = (int *)0x681b3f;
        FUN_0040a854(uVar2,&uStack_1003c);
        piStack_2c = (int *)0x681b55;
        FUN_00405594(&uStack_10038,"SCT Supported: ",uStack_1003c);
        piStack_2c = (int *)0x681b66;
        (**(code **)(*local_fe08 + 0x38))(local_fe08,uStack_10038);
        piStack_2c = &local_fe18;
        uStack_30 = 3;
        pcStack_34 = (char *)&local_fe24;
        uStack_38 = 0x681b89;
        FUN_00520518(local_fe0c,1,&local_fe1a);
        piStack_2c = (int *)0x681d30;
        uStack_30 = local_fe24;
        pcStack_34 = "  RETR: ";
        uStack_38 = 0x681baa;
        FUN_0040a854(local_fe18,&uStack_10044);
        uStack_38 = uStack_10044;
        pcStack_3c = "  VALUE: ";
        uStack_40 = 0x681bc7;
        FUN_0040a854(local_fe1a,&uStack_10048);
        uStack_40 = uStack_10048;
        pcStack_44 = (char *)0x681bdd;
        FUN_00405608(&uStack_10040,6);
        pcStack_44 = (char *)0x681bee;
        (**(code **)(*local_fe08 + 0x38))(local_fe08,uStack_10040);
        pcStack_44 = (char *)&local_fe18;
        uStack_48 = 3;
        pcStack_4c = (char *)&local_fe24;
        uStack_50 = 0x681c11;
        FUN_00520518(local_fe0c,2,&local_fe1a);
        pcStack_44 = "WRITE TLER res: ";
        uStack_48 = local_fe24;
        pcStack_4c = "  RETR: ";
        uStack_50 = 0x681c32;
        FUN_0040a854(local_fe18,&uStack_10050);
        uStack_50 = uStack_10050;
        pcStack_54 = "  VALUE: ";
        uStack_58 = 0x681c4f;
        FUN_0040a854(local_fe1a,&uStack_10054);
        uStack_58 = uStack_10054;
        uStack_5c = 0x681c65;
        FUN_00405608(&uStack_1004c,6);
        uStack_5c = 0x681c76;
        (**(code **)(*local_fe08 + 0x38))(local_fe08,uStack_1004c);
      }
      else {
        piStack_2c = (int *)0x681afa;
        FUN_00405594(&uStack_10034,"SCT Temperature Statistics: ",local_fe20);
        piStack_2c = (int *)0x681b0b;
        (**(code **)(*local_fe08 + 0x38))(local_fe08,uStack_10034);
      }
    }
    else {
      piStack_2c = (int *)0x681a86;
      FUN_00405594(&uStack_10030,"SCT Status: ",local_fe20);
      piStack_2c = (int *)0x681a97;
      (**(code **)(*local_fe08 + 0x38))(local_fe08,uStack_10030);
    }
  }
  puVar1 = puStack_10;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00681cab;
  puStack_14 = (undefined1 *)0x681c93;
  FUN_0040529c(&uStack_10054,0xb,puVar1);
  puStack_14 = (undefined1 *)0x681ca3;
  FUN_0040529c(&local_fe24,2);
  return;
}


