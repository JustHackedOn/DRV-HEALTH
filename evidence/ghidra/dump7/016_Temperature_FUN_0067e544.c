// function: FUN_0067e544 @ 0067e544
// reason: Temperature
// signature: undefined FUN_0067e544()

undefined4 FUN_0067e544(undefined4 param_1,int param_2)

{
  undefined4 local_10;
  
  local_10 = 0;
  switch(param_1) {
  case 0:
    local_10 = *(undefined4 *)(&DAT_007e41dc + param_2 * 0x38);
    break;
  case 1:
    local_10 = *(undefined4 *)(&DAT_007e424c + param_2 * 0x38);
    break;
  case 2:
    local_10 = *(undefined4 *)(&DAT_007e440c + param_2 * 0x38);
    break;
  case 3:
    local_10 = *(undefined4 *)(&DAT_007e44ec + param_2 * 0x38);
    break;
  case 4:
    local_10 = *(undefined4 *)(&DAT_007e46e4 + param_2 * 0x38);
    break;
  case 5:
    local_10 = *(undefined4 *)(&DAT_007e47c4 + param_2 * 0x38);
    break;
  case 6:
    local_10 = *(undefined4 *)(&DAT_007e4b0c + param_2 * 0x38);
    break;
  case 7:
    local_10 = *(undefined4 *)(&DAT_007e4c24 + param_2 * 0x38);
  }
  return local_10;
}


