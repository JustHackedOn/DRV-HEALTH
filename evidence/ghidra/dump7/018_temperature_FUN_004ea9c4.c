// function: FUN_004ea9c4 @ 004ea9c4
// reason: temperature
// signature: undefined FUN_004ea9c4()

void FUN_004ea9c4(undefined4 param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = 0;
  local_14 = 0;
  puStack_18 = (undefined1 *)0x4ea9e0;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_1);
  uVar2 = 1;
  puStack_1c = &LAB_004ece8f;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = &stack0xfffffffc;
  FUN_00405278(local_c);
  FUN_004057a8(local_8,1,2,&local_14);
  FUN_0040a110(local_14,&local_10);
  FUN_00405694(local_10,&DAT_004ecea4);
  if ((bool)uVar2) {
    FUN_004057e8(&local_8,1,2);
  }
  FUN_00405694(local_8,"02_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Total write KB processed");
  }
  FUN_00405694(local_8,"03_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Total read KB processed");
  }
  FUN_00405694(local_8,"0C_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Total channel write bytes");
  }
  FUN_00405694(local_8,"0C_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Total device write bytes");
  }
  FUN_00405694(local_8,"0C_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Total device read bytes");
  }
  FUN_00405694(local_8,"0C_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Total channel read bytes");
  }
  FUN_00405694(local_8,"0C_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Approximate native capacity from BOP to EOD (MB)");
  }
  FUN_00405694(local_8,"0C_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,
                 "Approximate native capacity between BOP and EW of the current partition (MB)");
  }
  FUN_00405694(local_8,"0C_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Minimum native capacity between EW and LEOP of the current partition (MB)"
                );
  }
  FUN_00405694(local_8,"0C_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,
                 "Approximate native capacity from BOP to the current position of the medium (MB)");
  }
  FUN_00405694(local_8,"0C_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,
                 "Maximum native capacity that is currently allowed to be in the device object buffer (MB)"
                );
  }
  FUN_00405694(local_8,"0C_0100");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Cleaning requested (if non-zero)");
  }
  FUN_00405694(local_8,"0C_8000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Total MB processed since cleaning");
  }
  FUN_00405694(local_8,"0C_8001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime load cycles");
  }
  FUN_00405694(local_8,"0C_8002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime cleaning cycles");
  }
  FUN_00405694(local_8,"0C_8003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Remaining capacity");
  }
  FUN_00405694(local_8,"11_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Very high frequency data");
  }
  FUN_00405694(local_8,"11_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Very high frequency polling delay");
  }
  FUN_00405694(local_8,"11_0101");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"DT device primary port 1 status");
  }
  FUN_00405694(local_8,"11_0102");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"DT device primary port 2 status");
  }
  FUN_00405694(local_8,"11_0200");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Potential conflict list entries");
  }
  FUN_00405694(local_8,"11_0201");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Potential conflict list data");
  }
  FUN_00405694(local_8,"11_8000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Medium VolSer");
  }
  FUN_00405694(local_8,"11_8001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Medium status data");
  }
  FUN_00405694(local_8,"11_8100");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive status data");
  }
  FUN_00405694(local_8,"11_9101");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Primary port features");
  }
  FUN_00405694(local_8,"11_9102");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Primary port features");
  }
  FUN_00405694(local_8,"11_E000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Encryption control descriptor");
  }
  FUN_00405694(local_8,"14_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime volume loads");
  }
  FUN_00405694(local_8,"14_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime cleaning operations");
  }
  FUN_00405694(local_8,"14_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime power on hours");
  }
  FUN_00405694(local_8,"14_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime medium motion hours");
  }
  FUN_00405694(local_8,"14_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime meters of tape processed");
  }
  FUN_00405694(local_8,"14_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime medium motion hours when incompatible media loaded");
  }
  FUN_00405694(local_8,"14_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime power on hours when the last temperature condition occurred");
  }
  FUN_00405694(local_8,"14_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,
                 "Lifetime power on hours when the last power consumption condition occurred");
  }
  FUN_00405694(local_8,"14_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Medium motion hours since last successful cleaning");
  }
  FUN_00405694(local_8,"14_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Medium motion hours since second last successful cleaning");
  }
  FUN_00405694(local_8,"14_000A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Medium motion hours since third last successful cleaning");
  }
  FUN_00405694(local_8,"14_000B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,
                 "Lifetime power on hours when last operator initiated reset and/or emergency eject"
                );
  }
  FUN_00405694(local_8,"14_000C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime power cycles");
  }
  FUN_00405694(local_8,"14_000D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume loads since last parameter reset");
  }
  FUN_00405694(local_8,"14_000E");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Hard write errors");
  }
  FUN_00405694(local_8,"14_000F");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Hard read errors");
  }
  FUN_00405694(local_8,"14_0010");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Duty cycle sample time");
  }
  FUN_00405694(local_8,"14_0011");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Percent read duty cycle");
  }
  FUN_00405694(local_8,"14_0012");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Percent write duty cycle");
  }
  FUN_00405694(local_8,"14_0013");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Percent activity duty cycle");
  }
  FUN_00405694(local_8,"14_0014");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Percent volume not present duty cycle");
  }
  FUN_00405694(local_8,"14_0015");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Percent ready duty cycle");
  }
  FUN_00405694(local_8,"14_0040");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive manufacturer serial number");
  }
  FUN_00405694(local_8,"14_0041");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive serial number");
  }
  FUN_00405694(local_8,"14_0080");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Medium removal prevented");
  }
  FUN_00405694(local_8,"14_0081");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Maximum recommended mechanism temperature exceeded");
  }
  FUN_00405694(local_8,"14_1000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Medium motion hours for each medium type");
  }
  FUN_00405694(local_8,"15_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Background scan results");
  }
  FUN_00405694(local_8,"17_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume statistics present and valid");
  }
  FUN_00405694(local_8,"17_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume mounts");
  }
  FUN_00405694(local_8,"17_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume datasets written");
  }
  FUN_00405694(local_8,"17_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume recovered write data errors");
  }
  FUN_00405694(local_8,"17_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume unrecovered write data errors");
  }
  FUN_00405694(local_8,"17_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume write servo errors");
  }
  FUN_00405694(local_8,"17_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume unrecovered write servo errors");
  }
  FUN_00405694(local_8,"17_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume datasets read");
  }
  FUN_00405694(local_8,"17_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume recovered read errors");
  }
  FUN_00405694(local_8,"17_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume unrecovered read errors");
  }
  FUN_00405694(local_8,"17_000C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Last mount unrecovered write errors");
  }
  FUN_00405694(local_8,"17_000D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Last mount unrecovered read errors");
  }
  FUN_00405694(local_8,"17_000E");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Last mount MB written");
  }
  FUN_00405694(local_8,"17_000F");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Last mount MB read");
  }
  FUN_00405694(local_8,"17_0010");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime MB written");
  }
  FUN_00405694(local_8,"17_0011");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime MB read");
  }
  FUN_00405694(local_8,"17_0012");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Last load write compression ratio");
  }
  FUN_00405694(local_8,"17_0013");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Last load read compression ratio");
  }
  FUN_00405694(local_8,"17_0014");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Medium mount time (ms)");
  }
  FUN_00405694(local_8,"17_0015");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Medium ready time (ms)");
  }
  FUN_00405694(local_8,"17_0016");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Total native capacity (MB)");
  }
  FUN_00405694(local_8,"17_0017");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Total used native capacity (MB)");
  }
  FUN_00405694(local_8,"17_0040");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume serial number");
  }
  FUN_00405694(local_8,"17_0041");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Tape lot identifier");
  }
  FUN_00405694(local_8,"17_0042");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume barcode");
  }
  FUN_00405694(local_8,"17_0043");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume manufacturer");
  }
  FUN_00405694(local_8,"17_0044");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume license code");
  }
  FUN_00405694(local_8,"17_0045");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume personality");
  }
  FUN_00405694(local_8,"17_0046");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume manufacture date");
  }
  FUN_00405694(local_8,"17_0080");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write protect");
  }
  FUN_00405694(local_8,"17_0081");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"WORM volume");
  }
  FUN_00405694(local_8,"17_0082");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Maximum recommended tape path temperature exceeded");
  }
  FUN_00405694(local_8,"17_0100");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume write mounts");
  }
  FUN_00405694(local_8,"17_0101");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Beginning of medium passes");
  }
  FUN_00405694(local_8,"17_0102");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Middle of tape passes");
  }
  FUN_00405694(local_8,"17_0200");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"First encrypted logical object identifier(s)");
  }
  FUN_00405694(local_8,"17_0201");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"First unencrypted logical object on the EOP side");
  }
  FUN_00405694(local_8,"17_0202");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Approximate native capacity of partition(s) (MB)");
  }
  FUN_00405694(local_8,"17_0203");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Approximate used native capacity of partition(s) (MB)");
  }
  FUN_00405694(local_8,"17_0204");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,
                 "Approximate remaining native capacity to early warning of partition(s) (MB)");
  }
  FUN_00405694(local_8,"17_0300");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Mount history");
  }
  FUN_00405694(local_8,"1A_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Accumulated power transitions to active");
  }
  FUN_00405694(local_8,"1A_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Accumulated transitions to idle");
  }
  FUN_00405694(local_8,"1B_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read compression ratio");
  }
  FUN_00405694(local_8,"1B_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write compression ratio x 100");
  }
  FUN_00405694(local_8,"1B_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB transferred to application client");
  }
  FUN_00405694(local_8,"1B_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Bytes transferred to application client");
  }
  FUN_00405694(local_8,"1B_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB read from medium");
  }
  FUN_00405694(local_8,"1B_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Bytes read from medium");
  }
  FUN_00405694(local_8,"1B_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB transferred from application client");
  }
  FUN_00405694(local_8,"1B_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Bytes transferred from application client");
  }
  FUN_00405694(local_8,"1B_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB written to medium");
  }
  FUN_00405694(local_8,"1B_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Bytes written to medium");
  }
  FUN_00405694(local_8,"1B_0100");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Data compression enabled");
  }
  FUN_00405694(local_8,"2E_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read warning");
  }
  FUN_00405694(local_8,"2E_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write warning");
  }
  FUN_00405694(local_8,"2E_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Hard error");
  }
  FUN_00405694(local_8,"2E_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Media error");
  }
  FUN_00405694(local_8,"2E_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read failure");
  }
  FUN_00405694(local_8,"2E_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write failure");
  }
  FUN_00405694(local_8,"2E_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Media life warning");
  }
  FUN_00405694(local_8,"2E_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Not data grade warning");
  }
  FUN_00405694(local_8,"2E_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write protect");
  }
  FUN_00405694(local_8,"2E_000A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"No removal");
  }
  FUN_00405694(local_8,"2E_000B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Cleaning media loaded");
  }
  FUN_00405694(local_8,"2E_000C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Unsupported format");
  }
  FUN_00405694(local_8,"2E_000D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Recoverable mechanical cartridge failure");
  }
  FUN_00405694(local_8,"2E_000E");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Unrecoverable snapped tape");
  }
  FUN_00405694(local_8,"2E_000F");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Memory chip in cartridge failure");
  }
  FUN_00405694(local_8,"2E_0010");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Forced eject");
  }
  FUN_00405694(local_8,"2E_0011");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read-only format");
  }
  FUN_00405694(local_8,"2E_0012");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Tape directory corrupted");
  }
  FUN_00405694(local_8,"2E_0013");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Nearing media life");
  }
  FUN_00405694(local_8,"2E_0014");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Cleaning required");
  }
  FUN_00405694(local_8,"2E_0015");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Cleaning requested");
  }
  FUN_00405694(local_8,"2E_0016");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Expired cleaning media");
  }
  FUN_00405694(local_8,"2E_0017");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Invalid cleaning tape");
  }
  FUN_00405694(local_8,"2E_0018");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Retension requested");
  }
  FUN_00405694(local_8,"2E_0019");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Host channel failure");
  }
  FUN_00405694(local_8,"2E_001A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Cooling fan failure");
  }
  FUN_00405694(local_8,"2E_001B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Power supply failure");
  }
  FUN_00405694(local_8,"2E_001C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Power consumption");
  }
  FUN_00405694(local_8,"2E_001D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive maintenance");
  }
  FUN_00405694(local_8,"2E_001E");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Hardware A failure");
  }
  FUN_00405694(local_8,"2E_001F");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Hardware B failure");
  }
  FUN_00405694(local_8,"2E_0020");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Interface failure");
  }
  FUN_00405694(local_8,"2E_0021");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Eject media error");
  }
  FUN_00405694(local_8,"2E_0022");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Microcode download fault");
  }
  FUN_00405694(local_8,"2E_0023");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive humidity warning");
  }
  FUN_00405694(local_8,"2E_0024");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive temperature warning");
  }
  FUN_00405694(local_8,"2E_0025");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive voltage error");
  }
  FUN_00405694(local_8,"2E_0026");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Predictive failure");
  }
  FUN_00405694(local_8,"2E_0027");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Diagnostics required");
  }
  FUN_00405694(local_8,"2E_0029");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Loader stray tape");
  }
  FUN_00405694(local_8,"2E_002A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Loader hardware warning");
  }
  FUN_00405694(local_8,"2E_002D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Loader magazine error");
  }
  FUN_00405694(local_8,"2E_0031");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Diminished native capacity");
  }
  FUN_00405694(local_8,"2E_0032");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lost statistics warning");
  }
  FUN_00405694(local_8,"2E_0033");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Tape directory invalid at unload");
  }
  FUN_00405694(local_8,"2E_0034");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Tape system area write failure");
  }
  FUN_00405694(local_8,"2E_0035");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Tape system area read failure");
  }
  FUN_00405694(local_8,"2E_0036");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"No start of data error");
  }
  FUN_00405694(local_8,"2E_0037");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Loading failure");
  }
  FUN_00405694(local_8,"2E_0038");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Unrecoverable unload failure");
  }
  FUN_00405694(local_8,"2E_0039");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Automation interface failure");
  }
  FUN_00405694(local_8,"2E_003A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Firmware failure");
  }
  FUN_00405694(local_8,"2E_003B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"WORM medium - integrity check failed");
  }
  FUN_00405694(local_8,"2E_003C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"WORM medium - overwrite attempted");
  }
  FUN_00405694(local_8,"30_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume mounts");
  }
  FUN_00405694(local_8,"30_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume datasets written");
  }
  FUN_00405694(local_8,"30_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume write retries");
  }
  FUN_00405694(local_8,"30_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume write perms");
  }
  FUN_00405694(local_8,"30_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume suspended writes");
  }
  FUN_00405694(local_8,"30_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume fatal suspended writes");
  }
  FUN_00405694(local_8,"30_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume datasets read");
  }
  FUN_00405694(local_8,"30_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume read retries");
  }
  FUN_00405694(local_8,"30_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume read perms");
  }
  FUN_00405694(local_8,"30_000A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume suspended reads");
  }
  FUN_00405694(local_8,"30_000B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume fatal suspended reads");
  }
  FUN_00405694(local_8,"30_0100");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume write mounts");
  }
  FUN_00405694(local_8,"30_0101");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Head pass BOT count");
  }
  FUN_00405694(local_8,"30_0102");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Head pass MOT count");
  }
  FUN_00405694(local_8,"31_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Partition 0 remaining capacity (MB)");
  }
  FUN_00405694(local_8,"31_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Partition 1 remaining capacity (MB)");
  }
  FUN_00405694(local_8,"31_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Partition 0 maximum capacity (MB)");
  }
  FUN_00405694(local_8,"31_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Partition 1 maximum capacity (MB)");
  }
  FUN_00405694(local_8,"32_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read compression ratio x 100");
  }
  FUN_00405694(local_8,"32_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write compression ratio x 100");
  }
  FUN_00405694(local_8,"32_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB transferred to server");
  }
  FUN_00405694(local_8,"32_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Bytes transferred to server");
  }
  FUN_00405694(local_8,"32_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB read from tape");
  }
  FUN_00405694(local_8,"32_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Bytes read from tape");
  }
  FUN_00405694(local_8,"32_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB transferred from server");
  }
  FUN_00405694(local_8,"32_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Bytes transferred from server");
  }
  FUN_00405694(local_8,"32_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB written to tape");
  }
  FUN_00405694(local_8,"32_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Bytes written to tape");
  }
  FUN_00405694(local_8,"33_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors datasets corrected");
  }
  FUN_00405694(local_8,"33_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors servo transients");
  }
  FUN_00405694(local_8,"33_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors data transients");
  }
  FUN_00405694(local_8,"33_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors velocity events");
  }
  FUN_00405694(local_8,"33_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors servo acquisition temps");
  }
  FUN_00405694(local_8,"33_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors data acquisition temps");
  }
  FUN_00405694(local_8,"33_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors servo temps");
  }
  FUN_00405694(local_8,"33_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors data temps");
  }
  FUN_00405694(local_8,"33_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors total retries");
  }
  FUN_00405694(local_8,"33_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"33_000A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors match filter ERP");
  }
  FUN_00405694(local_8,"33_000B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors servo skip events");
  }
  FUN_00405694(local_8,"33_000C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors housekeeping events");
  }
  FUN_00405694(local_8,"33_000D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors FID events");
  }
  FUN_00405694(local_8,"33_000E");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved (Blocks Lifted)");
  }
  FUN_00405694(local_8,"33_000F");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors dataset underrun");
  }
  FUN_00405694(local_8,"33_0010");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"33_0011");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write errors servo position events");
  }
  FUN_00405694(local_8,"34_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs datasets corrected");
  }
  FUN_00405694(local_8,"34_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs servo transients");
  }
  FUN_00405694(local_8,"34_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs data transients");
  }
  FUN_00405694(local_8,"34_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs velocity events");
  }
  FUN_00405694(local_8,"34_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs servo acquisition temps");
  }
  FUN_00405694(local_8,"34_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs data acquisition temps");
  }
  FUN_00405694(local_8,"34_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs servo temps");
  }
  FUN_00405694(local_8,"34_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs data temps");
  }
  FUN_00405694(local_8,"34_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs sequence errors");
  }
  FUN_00405694(local_8,"34_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_000A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_000B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_000C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs ERP servo adjust Hi");
  }
  FUN_00405694(local_8,"34_000D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs ERP servo adjust Lo");
  }
  FUN_00405694(local_8,"34_000E");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_000F");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_0010");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs servo AGA gain");
  }
  FUN_00405694(local_8,"34_0011");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_0012");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs servo opposite gap ERP");
  }
  FUN_00405694(local_8,"34_0013");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_0014");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_0015");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs total retries");
  }
  FUN_00405694(local_8,"34_0016");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs match filter ERP");
  }
  FUN_00405694(local_8,"34_0017");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs housekeeping events");
  }
  FUN_00405694(local_8,"34_0018");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_0019");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs dataset overrun");
  }
  FUN_00405694(local_8,"34_001A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_001B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs servo skip events");
  }
  FUN_00405694(local_8,"34_001C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"34_001D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs FID events");
  }
  FUN_00405694(local_8,"34_001E");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read errrs servo position events");
  }
  FUN_00405694(local_8,"37_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive efficiency (1-best, 255-worst)");
  }
  FUN_00405694(local_8,"37_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Media efficiency");
  }
  FUN_00405694(local_8,"37_0010");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Primary interface efficiency");
  }
  FUN_00405694(local_8,"37_0011");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Primary interface port 0 efficiency");
  }
  FUN_00405694(local_8,"37_0012");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Primary interface port 1 efficiency");
  }
  FUN_00405694(local_8,"37_001A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface efficiency");
  }
  FUN_00405694(local_8,"38_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Host write blocks processed");
  }
  FUN_00405694(local_8,"38_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Host write KB processed");
  }
  FUN_00405694(local_8,"38_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Host read blocks processed");
  }
  FUN_00405694(local_8,"38_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Host read KB processed");
  }
  FUN_00405694(local_8,"38_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Device write datasets processed");
  }
  FUN_00405694(local_8,"38_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Device write KB processed");
  }
  FUN_00405694(local_8,"38_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Device read datasets processed");
  }
  FUN_00405694(local_8,"38_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Device read KB processed");
  }
  FUN_00405694(local_8,"38_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Device write datasets transferred");
  }
  FUN_00405694(local_8,"38_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Device write KB transferred");
  }
  FUN_00405694(local_8,"38_000A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Device read datasets transferred");
  }
  FUN_00405694(local_8,"38_000B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Device read KB transferred");
  }
  FUN_00405694(local_8,"38_000C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Nominal capacity of partition");
  }
  FUN_00405694(local_8,"38_000D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Fraction of partition traversed");
  }
  FUN_00405694(local_8,"38_000E");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Nominal capacity of volume");
  }
  FUN_00405694(local_8,"38_000F");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Fraction of volume traversed");
  }
  FUN_00405694(local_8,"38_0010");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Remaining capacity of volume");
  }
  FUN_00405694(local_8,"38_0011");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Remaining capacity of partition");
  }
  FUN_00405694(local_8,"39_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 0 host protocol errors");
  }
  FUN_00405694(local_8,"39_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 0 host aborts");
  }
  FUN_00405694(local_8,"39_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 0 host resets");
  }
  FUN_00405694(local_8,"39_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 0 vendor reserved");
  }
  FUN_00405694(local_8,"39_000A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 0 vendor reserved");
  }
  FUN_00405694(local_8,"39_0010");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 0 host recoveries");
  }
  FUN_00405694(local_8,"39_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 0 host protocol errors");
  }
  FUN_00405694(local_8,"3B_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 1 host protocol errors");
  }
  FUN_00405694(local_8,"3B_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 1 host aborts");
  }
  FUN_00405694(local_8,"3B_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 1 host resets");
  }
  FUN_00405694(local_8,"3B_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 1 vendor reserved");
  }
  FUN_00405694(local_8,"3B_000A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 1 vendor reserved");
  }
  FUN_00405694(local_8,"3B_0010");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 1 host recoveries");
  }
  FUN_00405694(local_8,"3B_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Port 1 host protocol errors");
  }
  FUN_00405694(local_8,"3C_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Write media blocks counter");
  }
  FUN_00405694(local_8,"3C_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Rewrite media blocks counter");
  }
  FUN_00405694(local_8,"3C_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Read media blocks counter");
  }
  FUN_00405694(local_8,"3C_0004");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"ECC corrections counter");
  }
  FUN_00405694(local_8,"3C_0005");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Reread media blocks counter");
  }
  FUN_00405694(local_8,"3C_0006");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Cumulative cartridge loads counter");
  }
  FUN_00405694(local_8,"3C_0007");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Minutes since last cleaning");
  }
  FUN_00405694(local_8,"3C_0008");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Power on minutes counter");
  }
  FUN_00405694(local_8,"3C_0009");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Minutes tape is loaded and tensioned");
  }
  FUN_00405694(local_8,"3C_000A");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Cumulative cleaning counter");
  }
  FUN_00405694(local_8,"3C_000B");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Worn media flag");
  }
  FUN_00405694(local_8,"3C_000C");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Dead media flag");
  }
  FUN_00405694(local_8,"3C_000D");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Dead drive flag");
  }
  FUN_00405694(local_8,"3C_0011");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Clean requested flag");
  }
  FUN_00405694(local_8,"3C_0012");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"3C_0013");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"3C_0014");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Vendor reserved");
  }
  FUN_00405694(local_8,"3C_0015");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Cartridge serial number");
  }
  FUN_00405694(local_8,"3D_0020");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume lifetime mounts");
  }
  FUN_00405694(local_8,"3D_0021");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume lifetime MB written");
  }
  FUN_00405694(local_8,"3D_0022");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Volume lifetime MB read");
  }
  FUN_00405694(local_8,"3D_0040");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime mounts");
  }
  FUN_00405694(local_8,"3D_0041");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime MB written");
  }
  FUN_00405694(local_8,"3D_0042");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime MB read");
  }
  FUN_00405694(local_8,"3D_0060");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Clean lifetime mounts");
  }
  FUN_00405694(local_8,"3D_0061");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB written since clean");
  }
  FUN_00405694(local_8,"3D_0062");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"MB read since clean");
  }
  FUN_00405694(local_8,"3D_0063");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Mounts since clean");
  }
  FUN_00405694(local_8,"3D_0080");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface messages received");
  }
  FUN_00405694(local_8,"3D_0081");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface messages transmitted");
  }
  FUN_00405694(local_8,"3D_0082");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface resets");
  }
  FUN_00405694(local_8,"3D_0083");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface buffer errors");
  }
  FUN_00405694(local_8,"3D_0084");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface sync errors");
  }
  FUN_00405694(local_8,"3D_0085");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface framing errors");
  }
  FUN_00405694(local_8,"3D_0086");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface protocol errors");
  }
  FUN_00405694(local_8,"3D_0087");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface logical errors");
  }
  FUN_00405694(local_8,"3D_0088");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Library interface loader failures");
  }
  FUN_00405694(local_8,"3D_0090");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime write perms");
  }
  FUN_00405694(local_8,"3D_0091");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime read perms");
  }
  FUN_00405694(local_8,"3D_0092");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime load perms");
  }
  FUN_00405694(local_8,"3D_0093");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime unload perms");
  }
  FUN_00405694(local_8,"3D_00A0");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime write temps");
  }
  FUN_00405694(local_8,"3D_00A1");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime read terms");
  }
  FUN_00405694(local_8,"3D_00A2");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime load terms");
  }
  FUN_00405694(local_8,"3D_00A3");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Drive lifetime unload terms");
  }
  FUN_00405694(local_8,"3D_0100");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Lifetime power on seconds");
  }
  FUN_00405694(local_8,"3D_0101");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Power on seconds");
  }
  FUN_00405694(local_8,"3D_0102");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Reset seconds");
  }
  FUN_00405694(local_8,"FE_0000");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Thermal reading (Celsius)");
  }
  FUN_00405694(local_8,"FE_0001");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Fan start / alert temperature");
  }
  FUN_00405694(local_8,"FE_0002");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Fencing threshold temperature");
  }
  FUN_00405694(local_8,"FE_0003");
  if ((bool)uVar2) {
    FUN_004052cc(local_c,"Fencing removal temperature");
  }
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_004ece96;
  puStack_1c = (undefined1 *)0x4ece86;
  FUN_0040529c(&local_14,2,puVar1);
  puStack_1c = (undefined1 *)0x4ece8e;
  FUN_00405278(&local_8);
  return;
}


