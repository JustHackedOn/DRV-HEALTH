// function: FUN_00505070 @ 00505070
// reason: func_0x00505070
// signature: undefined FUN_00505070()

undefined4 FUN_00505070(undefined4 *param_1,undefined4 param_2,undefined1 param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 local_cb4 [808];
  undefined1 local_11 [8];
  undefined1 local_9;
  undefined4 local_8;
  
  puVar3 = local_cb4;
  for (iVar2 = 0x328; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *param_1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  }
  *(undefined2 *)puVar3 = *(undefined2 *)param_1;
  local_9 = param_3;
  local_8 = param_2;
  uVar1 = FUN_00504bd4(local_cb4,param_2,local_11,param_3);
  return uVar1;
}


