// function: FUN_0067e354 @ 0067e354
// reason: Temperature
// signature: undefined FUN_0067e354()

void FUN_0067e354(undefined4 param_1,undefined4 param_2)

{
  switch(param_1) {
  case 0:
    FUN_004052cc(param_2,"Device Statistics log directory");
    break;
  case 1:
    FUN_004052cc(param_2,"General Statistics");
    break;
  case 2:
    FUN_004052cc(param_2,"Free Fall Statistics");
    break;
  case 3:
    FUN_004052cc(param_2,"Rotating Media Statistics");
    break;
  case 4:
    FUN_004052cc(param_2,"General Errors Statistics");
    break;
  case 5:
    FUN_004052cc(param_2,"Temperature Statistics");
    break;
  case 6:
    FUN_004052cc(param_2,"Transport Statistics");
    break;
  case 7:
    FUN_004052cc(param_2,"Solid State Device Statistics");
    break;
  default:
    FUN_004052cc(param_2,"Reserved");
  }
  return;
}


