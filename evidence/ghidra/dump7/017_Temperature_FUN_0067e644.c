// function: FUN_0067e644 @ 0067e644
// reason: Temperature
// signature: undefined FUN_0067e644()

void FUN_0067e644(undefined4 param_1,int param_2,undefined4 param_3)

{
  FUN_00405278(param_3);
  switch(param_1) {
  case 0:
    FUN_004054ec(param_3,&DAT_007e41e0 + param_2 * 0x38);
    break;
  case 1:
    FUN_004054ec(param_3,&DAT_007e4250 + param_2 * 0x38);
    break;
  case 2:
    FUN_004054ec(param_3,&DAT_007e4410 + param_2 * 0x38);
    break;
  case 3:
    FUN_004054ec(param_3,&DAT_007e44f0 + param_2 * 0x38);
    break;
  case 4:
    FUN_004054ec(param_3,&DAT_007e46e8 + param_2 * 0x38);
    break;
  case 5:
    FUN_004054ec(param_3,&DAT_007e47c8 + param_2 * 0x38);
    break;
  case 6:
    FUN_004054ec(param_3,&DAT_007e4b10 + param_2 * 0x38);
    break;
  case 7:
    FUN_004054ec(param_3,&DAT_007e4c28 + param_2 * 0x38);
  }
  return;
}


