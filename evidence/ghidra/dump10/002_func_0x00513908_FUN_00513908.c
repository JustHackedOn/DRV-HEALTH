// function: FUN_00513908 @ 00513908
// reason: func_0x00513908
// signature: undefined FUN_00513908()

int FUN_00513908(uint *param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined1 local_6;
  undefined1 local_5;
  
  uVar1 = *param_1;
  uVar2 = param_1[1];
  iVar3 = FUN_004063ec(uVar1 >> 0x18,0,param_3,0x1000000,0);
  iVar3 = (uVar1 & 0xff) + (uVar1 >> 8 & 0xff) * 0x100 + (uVar1 >> 0x10 & 0xff) * 0x10000 + iVar3;
  local_6 = (undefined1)(short)uVar2;
  FUN_004063ec(local_6,0,extraout_ECX,0x1000000,0);
  iVar4 = FUN_004063ec();
  iVar4 = iVar4 + iVar3;
  local_5 = (undefined1)((ushort)(short)uVar2 >> 8);
  FUN_004063ec(local_5,0,extraout_ECX_00,0x1000000,0);
  iVar3 = FUN_004063ec();
  return iVar3 + iVar4;
}


