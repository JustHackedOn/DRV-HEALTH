// function: FUN_00548e4c @ 00548e4c
// reason: func_0x00548e4c
// signature: undefined FUN_00548e4c()

void FUN_00548e4c(undefined4 param_1,undefined4 param_2)

{
  undefined4 **ppuVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  undefined4 unaff_EBX;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 **local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int local_14;
  undefined4 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_14 = 0x11;
  do {
    local_14 = local_14 + -1;
  } while (local_14 != 0);
  LOCK();
  UNLOCK();
  local_10 = (undefined4 *)0x0;
  local_1c = (undefined1 *)0x548e72;
  local_c = param_2;
  local_8 = param_1;
  FUN_00405738(param_2);
  uVar5 = 1;
  local_20 = &LAB_00549553;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  local_28 = (undefined4 **)0x548e8b;
  local_1c = &stack0xfffffffc;
  FUN_004052cc(local_10,local_c);
  local_28 = (undefined4 **)&stack0xffffffe8;
  local_2c = (undefined4 *)0x548ea1;
  FUN_004057a8(local_c,1,2);
  local_28 = (undefined4 **)0x548eae;
  FUN_00405694(unaff_EBX,&DAT_00549568);
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x548ec2;
    FUN_004057e8(&local_c,1,2);
  }
  local_28 = (undefined4 **)&local_1c;
  local_2c = (undefined4 *)0x548ed8;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x548ee5;
  FUN_00405694(local_1c,"FF_0000");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x548ef4;
    FUN_004052cc(local_10,"Monitoring Interval (minutes)");
  }
  local_28 = (undefined4 **)&local_20;
  local_2c = (undefined4 *)0x548f0a;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x548f17;
  FUN_00405694(local_20,"FF_0001");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x548f26;
    FUN_004052cc(local_10,"Current Temperature");
  }
  local_28 = (undefined4 **)&local_24;
  local_2c = (undefined4 *)0x548f3c;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x548f49;
  FUN_00405694(local_24,"FF_0002");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x548f58;
    FUN_004052cc(local_10,"Temperature Threshold");
  }
  local_28 = &local_28;
  local_2c = (undefined4 *)0x548f6e;
  FUN_004057a8(local_c,1,7);
  ppuVar1 = local_28;
  local_28 = (undefined4 **)0x548f7b;
  FUN_00405694(ppuVar1,"FF_0003");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x548f8a;
    FUN_004052cc(local_10,"Maximum Temperature");
  }
  local_28 = (undefined4 **)&local_2c;
  local_2c = (undefined4 *)0x548fa0;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x548fad;
  FUN_00405694(local_2c,"FF_0004");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x548fbc;
    FUN_004052cc(local_10,"Power On Hours");
  }
  local_28 = (undefined4 **)&local_30;
  local_2c = (undefined4 *)0x548fd2;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x548fdf;
  FUN_00405694(local_30,"FF_0005");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x548fee;
    FUN_004052cc(local_10,"Percent Endurance Used");
  }
  local_28 = (undefined4 **)&local_34;
  local_2c = (undefined4 *)0x549004;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549011;
  FUN_00405694(local_34,"FF_0006");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549020;
    FUN_004052cc(local_10,"SmartSSD Wear Gauge Utilization (x100)");
  }
  local_28 = (undefined4 **)&local_38;
  local_2c = (undefined4 *)0x549036;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549043;
  FUN_00405694(local_38,"FF_0008");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549052;
    FUN_004052cc(local_10,"Remaining Days Until Wearout");
  }
  local_28 = (undefined4 **)&local_3c;
  local_2c = (undefined4 *)0x549068;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549075;
  FUN_00405694(local_3c,"FF_0010");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549084;
    FUN_004052cc(local_10,"Reference Time");
  }
  local_28 = (undefined4 **)&local_40;
  local_2c = (undefined4 *)0x54909a;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x5490a7;
  FUN_00405694(local_40,"FF_0011");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5490b6;
    FUN_004052cc(local_10,"Read Errors Hard");
  }
  local_28 = (undefined4 **)&local_44;
  local_2c = (undefined4 *)0x5490cc;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x5490d9;
  FUN_00405694(local_44,"FF_0012");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5490e8;
    FUN_004052cc(local_10,"Write Errors Hard");
  }
  local_28 = (undefined4 **)&local_48;
  local_2c = (undefined4 *)0x5490fe;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x54910b;
  FUN_00405694(local_48,"FF_0013");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x54911a;
    FUN_004052cc(local_10,"Seek Errors");
  }
  local_28 = (undefined4 **)&local_4c;
  local_2c = (undefined4 *)0x549130;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x54913d;
  FUN_00405694(local_4c,"FF_0014");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x54914c;
    FUN_004052cc(local_10,"Reallocated Sectors");
  }
  local_28 = (undefined4 **)&local_50;
  local_2c = (undefined4 *)0x549162;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x54916f;
  FUN_00405694(local_50,"FF_0015");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x54917e;
    FUN_004052cc(local_10,"DRQ Time Outs");
  }
  local_28 = (undefined4 **)&local_54;
  local_2c = (undefined4 *)0x549194;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x5491a1;
  FUN_00405694(local_54,"FF_0016");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5491b0;
    FUN_004052cc(local_10,"Other Time Outs");
  }
  local_28 = (undefined4 **)&local_58;
  local_2c = (undefined4 *)0x5491c6;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x5491d3;
  FUN_00405694(local_58,"FF_0017");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5491e2;
    FUN_004052cc(local_10,"Spin Retries");
  }
  local_28 = (undefined4 **)&local_5c;
  local_2c = (undefined4 *)0x5491f8;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549205;
  FUN_00405694(local_5c,"FF_0018");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549214;
    FUN_004052cc(local_10,"Format Errors");
  }
  local_28 = (undefined4 **)&local_60;
  local_2c = (undefined4 *)0x54922a;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549237;
  FUN_00405694(local_60,"FF_0019");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549246;
    FUN_004052cc(local_10,"Self Test Failures");
  }
  local_28 = (undefined4 **)&local_64;
  local_2c = (undefined4 *)0x54925c;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549269;
  FUN_00405694(local_64,"FF_001A");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549278;
    FUN_004052cc(local_10,"Bus Faults");
  }
  local_28 = (undefined4 **)&local_68;
  local_2c = (undefined4 *)0x54928e;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x54929b;
  FUN_00405694(local_68,"FF_001B");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5492aa;
    FUN_004052cc(local_10,"Hot Plug Count");
  }
  local_28 = (undefined4 **)&local_6c;
  local_2c = (undefined4 *)0x5492c0;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x5492cd;
  FUN_00405694(local_6c,"FF_001C");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5492dc;
    FUN_004052cc(local_10,"Media Failures");
  }
  local_28 = (undefined4 **)&local_70;
  local_2c = (undefined4 *)0x5492f2;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x5492ff;
  FUN_00405694(local_70,"FF_001D");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x54930e;
    FUN_004052cc(local_10,"Hardware Errors");
  }
  local_28 = (undefined4 **)&local_74;
  local_2c = (undefined4 *)0x549324;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549331;
  FUN_00405694(local_74,"FF_001E");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549340;
    FUN_004052cc(local_10,"Aborted Command Failures");
  }
  local_28 = (undefined4 **)&local_78;
  local_2c = (undefined4 *)0x549356;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549363;
  FUN_00405694(local_78,"FF_001F");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549372;
    FUN_004052cc(local_10,"Spin Up Failures");
  }
  local_28 = (undefined4 **)&local_7c;
  local_2c = (undefined4 *)0x549388;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549395;
  FUN_00405694(local_7c,"FF_0020");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5493a4;
    FUN_004052cc(local_10,"Predictive Failure Errors");
  }
  local_28 = (undefined4 **)&local_80;
  local_2c = (undefined4 *)0x5493ba;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x5493c7;
  FUN_00405694(local_80,"FF_0030");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5493d6;
    FUN_004052cc(local_10,"Sectors Read (low 32 bits)");
  }
  local_28 = (undefined4 **)&local_84;
  local_2c = (undefined4 *)0x5493ec;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x5493f9;
  FUN_00405694(local_84,"FF_0031");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549408;
    FUN_004052cc(local_10,"Sectors Read (high 32 bits)");
  }
  local_28 = (undefined4 **)&local_88;
  local_2c = (undefined4 *)0x549421;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549431;
  FUN_00405694(local_88,"FF_0038");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549440;
    FUN_004052cc(local_10,"Sectors Written (low 32 bits)");
  }
  local_28 = (undefined4 **)&local_8c;
  local_2c = (undefined4 *)0x549459;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x549469;
  FUN_00405694(local_8c,"FF_0039");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x549478;
    FUN_004052cc(local_10,"Sectors Written (high 32 bits)");
  }
  local_28 = (undefined4 **)&local_90;
  local_2c = (undefined4 *)0x549491;
  FUN_004057a8(local_c,1,7);
  local_28 = (undefined4 **)0x5494a1;
  FUN_00405694(local_90,"FF_0040");
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5494b0;
    FUN_004052cc(local_10,"Drive Rebuild Count");
  }
  local_28 = (undefined4 **)&local_94;
  local_2c = (undefined4 *)0x5494c9;
  FUN_004057a8(local_c,1,3);
  local_28 = (undefined4 **)0x5494d9;
  FUN_00405694(local_94,&DAT_00549ad4);
  if ((bool)uVar5) {
    local_28 = (undefined4 **)0x5494e3;
    cVar3 = FUN_005789e8(local_8);
    if (cVar3 != '\0') {
      local_28 = (undefined4 **)0x5494f2;
      FUN_00579020(local_c,local_10);
    }
  }
  local_28 = (undefined4 **)0x5494fa;
  iVar4 = FUN_005c2228(local_8);
  if (-1 < iVar4) {
    local_28 = (undefined4 **)0x54950d;
    iVar4 = FUN_0040588c(&DAT_00549ad4,*local_10);
    if (0 < iVar4) {
      local_28 = (undefined4 **)0x54951c;
      FUN_005c2348(local_c,&local_14);
      if (local_14 != 0) {
        local_28 = (undefined4 **)0x54952d;
        FUN_004052cc(local_10,local_14);
      }
    }
  }
  puVar2 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_0054955a;
  local_20 = (undefined1 *)0x54954a;
  FUN_0040529c(&local_94,0x21,puVar2);
  local_20 = (undefined1 *)0x549552;
  FUN_00405278(&local_c);
  return;
}


