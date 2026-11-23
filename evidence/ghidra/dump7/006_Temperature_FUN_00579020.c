// function: FUN_00579020 @ 00579020
// reason: Temperature
// signature: undefined FUN_00579020()

void FUN_00579020(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  puStack_20 = (undefined1 *)0x579039;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_1);
  uVar2 = 1;
  puStack_24 = &LAB_0057941f;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = &stack0xfffffffc;
  FUN_004052cc(local_c,local_8);
  FUN_00405694(local_8,"FF_1200");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Critical Warning");
  }
  FUN_00405694(local_8,"FF_1201");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Composite Temperature (Kelvin)");
  }
  FUN_00405694(local_8,"FF_1203");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Available Spare (Percent)");
  }
  FUN_00405694(local_8,"FF_1204");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Available Spare Threshold");
  }
  FUN_00405694(local_8,"FF_1205");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Percentage Used");
  }
  FUN_00405694(local_8,"FF_1220");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Data Units Read (512000 b)");
  }
  FUN_00405694(local_8,"FF_1230");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Data Units Written (512000 b)");
  }
  FUN_00405694(local_8,"FF_1240");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Host Read Commands");
  }
  FUN_00405694(local_8,"FF_1250");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Host Write Commands");
  }
  FUN_00405694(local_8,"FF_1260");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Controller Busy Time (minutes)");
  }
  FUN_00405694(local_8,"FF_1270");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Power Cycles");
  }
  FUN_00405694(local_8,"FF_1280");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Power On Hours");
  }
  FUN_00405694(local_8,"FF_1290");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Unsafe Shutdowns");
  }
  FUN_00405694(local_8,"FF_12A0");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Media and Data Integrity Errors");
  }
  FUN_00405694(local_8,"FF_12B0");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Number of Error Information Log Entries");
  }
  FUN_00405694(local_8,"FF_12C0");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Warning Composite Temperature Time (minutes)");
  }
  FUN_00405694(local_8,"FF_12C4");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Critical Composite Temperature Time (minutes)");
  }
  FUN_00405694(local_8,"FF_12C8");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Temperature Sensor 1");
  }
  FUN_00405694(local_8,"FF_12CA");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Temperature Sensor 2");
  }
  FUN_00405694(local_8,"FF_12CC");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Temperature Sensor 3");
  }
  FUN_00405694(local_8,"FF_12CE");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Temperature Sensor 4");
  }
  FUN_00405694(local_8,"FF_12D0");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Temperature Sensor 5");
  }
  FUN_00405694(local_8,"FF_12D2");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Temperature Sensor 6");
  }
  FUN_00405694(local_8,"FF_12D4");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Temperature Sensor 7");
  }
  FUN_00405694(local_8,"FF_12D6");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Temperature Sensor 8");
  }
  FUN_00405694(local_8,"FF_1700");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Current Temperature");
  }
  FUN_00405694(local_8,"FF_1718");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Highest Temperature");
  }
  FUN_00405694(local_8,"FF_1720");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lowest Temperature");
  }
  FUN_00405694(local_8,"FF_1750");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Maximum Operating Temperature");
  }
  FUN_004057a8(local_8,1,5,&local_10);
  FUN_00405694(local_10,"FF_1E");
  if ((bool)uVar2) {
    FUN_00578acc(&local_14);
    FUN_00405594(local_c,local_14," (Normalized)");
  }
  FUN_004057a8(local_8,1,5,&local_18);
  FUN_00405694(local_18,"FF_1F");
  if ((bool)uVar2) {
    FUN_00578acc(&local_1c);
    FUN_00405594(local_c,local_1c," (Raw)");
  }
  puVar1 = puStack_20;
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00579426;
  puStack_24 = (undefined1 *)0x579416;
  FUN_0040529c(&local_1c,4,puVar1);
  puStack_24 = (undefined1 *)0x57941e;
  FUN_00405278(&local_8);
  return;
}


