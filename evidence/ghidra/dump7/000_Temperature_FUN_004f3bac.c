// function: FUN_004f3bac @ 004f3bac
// reason: Temperature
// signature: undefined FUN_004f3bac()

/* WARNING: Removing unreachable block (ram,0x004f3bdf) */

void FUN_004f3bac(int param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined *puVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined4 **ppuVar4;
  int iVar5;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int *in_FS_OFFSET;
  undefined4 local_400;
  undefined4 local_3fc;
  undefined4 *local_3f8;
  undefined4 local_3f4;
  undefined4 local_3f0;
  undefined4 local_3ec;
  undefined4 local_3e8;
  undefined4 local_3e4;
  undefined4 *local_3e0;
  undefined4 local_3dc;
  undefined4 local_3d8;
  undefined4 local_3d4;
  undefined4 local_3d0;
  undefined4 local_3cc;
  undefined4 local_3c8;
  undefined4 local_3c4;
  undefined4 local_3c0;
  undefined4 local_3bc;
  undefined4 local_3b8;
  undefined4 local_3b4;
  undefined4 local_3b0;
  undefined4 local_3ac;
  undefined4 local_3a8;
  undefined4 local_3a4;
  undefined4 local_3a0;
  undefined4 local_39c;
  undefined4 local_398;
  undefined4 local_394;
  undefined4 local_390;
  undefined4 local_38c;
  undefined4 local_388;
  undefined4 local_384;
  undefined4 local_380;
  undefined4 local_37c;
  undefined4 local_378;
  undefined4 local_374;
  undefined4 local_370;
  undefined4 local_36c;
  undefined4 local_368;
  undefined4 local_364;
  undefined4 local_360;
  undefined4 local_35c;
  undefined4 local_358;
  undefined4 local_354;
  undefined4 local_350;
  undefined4 local_34c;
  undefined4 local_348;
  undefined4 local_344;
  undefined4 local_340;
  undefined4 local_33c;
  undefined4 local_338;
  undefined4 local_334;
  undefined4 local_330;
  undefined1 local_32c [256];
  undefined4 local_22c;
  undefined1 local_228 [500];
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 *puStack_2c;
  undefined4 **local_28;
  undefined1 *local_24;
  undefined4 *local_20;
  undefined4 *puVar6;
  
  local_20 = (undefined4 *)&stack0xfffffffc;
  iVar5 = 0x7f;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  LOCK();
  UNLOCK();
  local_28 = (undefined4 **)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  local_24 = &LAB_004f46e9;
  PTR_DAT_007e5b60[param_2] = 1;
  puVar6 = (undefined4 *)(PTR_DAT_007e61ac + param_2 * 0xca2 + 0xc6d);
  *puVar6 = 0x53435304;
  *(undefined1 *)(puVar6 + 1) = 0x49;
  uStack_30 = 0x4f3c2c;
  puStack_2c = (undefined4 *)param_1;
  iVar5 = (**(code **)(**(int **)(param_4 + -8) + 0x14))();
  if ((int)puStack_2c <= iVar5 + -1) {
    local_24 = (undefined1 *)(((iVar5 + -1) - (int)puStack_2c) + 1);
    puVar6 = puStack_2c;
    do {
      puStack_2c = (undefined4 *)0x4f3c51;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_22c);
      puStack_2c = (undefined4 *)0x4f3c61;
      iVar5 = FUN_0040588c("// Model",local_22c);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f3c79;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_334);
        puStack_2c = (undefined4 *)0x4f3c8a;
        FUN_004a2a74(local_334,&local_330);
        puStack_2c = (undefined4 *)0x4f3ca0;
        FUN_00405524(local_32c,local_330,0xff);
        puStack_2c = (undefined4 *)0x4f3cbd;
        FUN_004032bc(PTR_DAT_007e5b6c + param_2 * 0x5748,local_32c,0x19);
      }
      puStack_2c = (undefined4 *)0x4f3cd1;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_338);
      puStack_2c = (undefined4 *)0x4f3ce1;
      iVar5 = FUN_0040588c("// Serial",local_338);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f3cf9;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_340);
        puStack_2c = (undefined4 *)0x4f3d0a;
        FUN_004a2a74(local_340,&local_33c);
        puStack_2c = (undefined4 *)0x4f3d20;
        FUN_00405524(local_32c,local_33c,0xff);
        puStack_2c = (undefined4 *)0x4f3d3e;
        FUN_004032bc(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x2f,local_32c,0x14);
      }
      puStack_2c = (undefined4 *)0x4f3d52;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_344);
      puStack_2c = (undefined4 *)0x4f3d62;
      iVar5 = FUN_0040588c("// Firmware",local_344);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f3d7a;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_34c);
        puStack_2c = (undefined4 *)0x4f3d8b;
        FUN_004a2a74(local_34c,&local_348);
        puStack_2c = (undefined4 *)0x4f3da1;
        FUN_00405524(local_32c,local_348,0xff);
        puStack_2c = (undefined4 *)0x4f3dbf;
        FUN_004032bc(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x1a,local_32c,0x14);
      }
      puStack_2c = (undefined4 *)0x4f3dd3;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_350);
      puStack_2c = (undefined4 *)0x4f3de3;
      iVar5 = FUN_0040588c("// Vendor",local_350);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f3dfb;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_358);
        puStack_2c = (undefined4 *)0x4f3e0c;
        FUN_004a2a74(local_358,&local_354);
        puStack_2c = (undefined4 *)0x4f3e22;
        FUN_00405524(local_32c,local_354,0xff);
        puStack_2c = (undefined4 *)0x4f3e40;
        FUN_004032bc(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x44,local_32c,0x32);
      }
      puStack_2c = (undefined4 *)0x4f3e54;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_35c);
      puStack_2c = (undefined4 *)0x4f3e64;
      iVar5 = FUN_0040588c("// SMARTStatus",local_35c);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f3e7c;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_364);
        puStack_2c = (undefined4 *)0x4f3e8d;
        FUN_004a2a74(local_364,&local_360);
        puStack_2c = (undefined4 *)0x4f3ea3;
        FUN_00405524(local_32c,local_360,0xff);
        puStack_2c = (undefined4 *)0x4f3ec4;
        FUN_004032bc(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0xe4,local_32c,0x40);
      }
      puStack_2c = (undefined4 *)0x4f3ed8;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_368);
      puStack_2c = (undefined4 *)0x4f3ee8;
      iVar5 = FUN_0040588c("// Version",local_368);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f3f00;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_370);
        puStack_2c = (undefined4 *)0x4f3f11;
        FUN_004a2a74(local_370,&local_36c);
        puStack_2c = (undefined4 *)0x4f3f1e;
        uVar2 = FUN_0040a9fc(local_36c,0);
        PTR_DAT_007e5b6c[param_2 * 0x5748 + 0xe0] = uVar2;
      }
      puStack_2c = (undefined4 *)0x4f3f46;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_374);
      puStack_2c = (undefined4 *)0x4f3f56;
      iVar5 = FUN_0040588c("// Temperature",local_374);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f3f6e;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_37c);
        puStack_2c = (undefined4 *)0x4f3f7f;
        FUN_004a2a74(local_37c,&local_378);
        puStack_2c = (undefined4 *)0x4f3f8d;
        uVar3 = FUN_0040a9fc(local_378,0xffffffff);
        *(undefined4 *)(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x130) = uVar3;
      }
      puStack_2c = (undefined4 *)0x4f3fb5;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_380);
      puStack_2c = (undefined4 *)0x4f3fc5;
      iVar5 = FUN_0040588c("// DeviceType",local_380);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f3fdd;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_388);
        puStack_2c = (undefined4 *)0x4f3fee;
        FUN_004a2a74(local_388,&local_384);
        puStack_2c = (undefined4 *)0x4f3ffb;
        uVar2 = FUN_0040a9fc(local_384,0);
        PTR_DAT_007e5b6c[param_2 * 0x5748 + 0xdf] = uVar2;
      }
      puStack_2c = (undefined4 *)0x4f4023;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_38c);
      puStack_2c = (undefined4 *)0x4f4033;
      iVar5 = FUN_0040588c("// CID",local_38c);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f404b;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_390);
        puStack_2c = (undefined4 *)0x4f406a;
        FUN_005c391c(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x38f,local_390);
      }
      puStack_2c = (undefined4 *)0x4f407e;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_394);
      puStack_2c = (undefined4 *)0x4f408e;
      iVar5 = FUN_0040588c("// CSD",local_394);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f40a6;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_398);
        puStack_2c = (undefined4 *)0x4f40c5;
        FUN_005c391c(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x39f,local_398);
      }
      puStack_2c = (undefined4 *)0x4f40d9;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_39c);
      puStack_2c = (undefined4 *)0x4f40e9;
      iVar5 = FUN_0040588c("// ASC=",local_39c);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f4101;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3a4);
        puStack_2c = (undefined4 *)0x4f4112;
        FUN_004a2a74(local_3a4,&local_3a0);
        puStack_2c = (undefined4 *)0x4f4120;
        uVar3 = FUN_0040a9fc(local_3a0,0xffffffff);
        *(undefined4 *)(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x128) = uVar3;
      }
      puStack_2c = (undefined4 *)0x4f4148;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3a8);
      puStack_2c = (undefined4 *)0x4f4158;
      iVar5 = FUN_0040588c("// ASCQ",local_3a8);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f4170;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3b0);
        puStack_2c = (undefined4 *)0x4f4181;
        FUN_004a2a74(local_3b0,&local_3ac);
        puStack_2c = (undefined4 *)0x4f418f;
        uVar3 = FUN_0040a9fc(local_3ac,0xffffffff);
        *(undefined4 *)(PTR_DAT_007e5b6c + param_2 * 0x5748 + 300) = uVar3;
      }
      puStack_2c = (undefined4 *)0x4f41b7;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3b4);
      puStack_2c = (undefined4 *)0x4f41c7;
      iVar5 = FUN_0040588c("// DetectMethod",local_3b4);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f41df;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3bc);
        puStack_2c = (undefined4 *)0x4f41f0;
        FUN_004a2a74(local_3bc,&local_3b8);
        puStack_2c = (undefined4 *)0x4f4206;
        FUN_00405524(local_32c,local_3b8,0xff);
        puStack_2c = (undefined4 *)0x4f4227;
        FUN_004032bc(PTR_DAT_007e5b6c + param_2 * 0x5748 + 699,local_32c,10);
      }
      puStack_2c = (undefined4 *)0x4f423b;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3c0);
      puStack_2c = (undefined4 *)0x4f424b;
      iVar5 = FUN_0040588c("// Sectors=",local_3c0);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0xffffffff;
        uStack_30 = 0xffffffff;
        uStack_34 = 0x4f4267;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3c8);
        uStack_34 = 0x4f4278;
        FUN_004a2a74(local_3c8,&local_3c4);
        uStack_34 = 0x4f4283;
        uVar3 = FUN_0040aa78(local_3c4);
        puVar1 = PTR_DAT_007e5b6c;
        *(undefined4 *)(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x3b0) = uVar3;
        *(undefined4 *)(puVar1 + param_2 * 0x5748 + 0x3b4) = extraout_EDX;
      }
      puStack_2c = (undefined4 *)0x4f42b2;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3cc);
      puStack_2c = (undefined4 *)0x4f42c2;
      iVar5 = FUN_0040588c("// SectorSize",local_3cc);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0xffffffff;
        uStack_30 = 0xffffffff;
        uStack_34 = 0x4f42de;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3d4);
        uStack_34 = 0x4f42ef;
        FUN_004a2a74(local_3d4,&local_3d0);
        uStack_34 = 0x4f42fa;
        uVar3 = FUN_0040aa78(local_3d0);
        puVar1 = PTR_DAT_007e5b6c;
        *(undefined4 *)(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x3b8) = uVar3;
        *(undefined4 *)(puVar1 + param_2 * 0x5748 + 0x3bc) = extraout_EDX_00;
      }
      puStack_2c = (undefined4 *)0x4f4329;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3d8);
      puStack_2c = (undefined4 *)0x4f4339;
      iVar5 = FUN_0040588c("// SCSISMART=",local_3d8);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f4355;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3dc);
        local_28 = (undefined4 **)0x4f4363;
        FUN_004a2a74(local_3dc,&local_20);
        if (10 < *(int *)(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x2c3c)) {
          local_28 = (undefined4 **)0x4f4386;
          iVar5 = FUN_00405548(local_20);
          uVar2 = iVar5 == 10;
          if (10 < iVar5) {
            local_28 = &local_3e0;
            puStack_2c = (undefined4 *)0x4f43ba;
            FUN_004054f8(&local_3e4,PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x528,0x2711);
            puStack_2c = (undefined4 *)0x4f43cf;
            FUN_004057a8(local_3e4,1,7);
            local_28 = (undefined4 **)local_3e0;
            puStack_2c = &local_3e8;
            uStack_30 = 0x4f43ef;
            FUN_004057a8(local_20,1,7);
            ppuVar4 = local_28;
            local_28 = (undefined4 **)0x4f43fb;
            FUN_00405694(ppuVar4,local_3e8);
            if ((bool)uVar2) {
              *(undefined4 *)(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x2c3c) = 0;
              local_28 = (undefined4 **)0x4f4433;
              FUN_00403450(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x528,0x2711,0);
            }
          }
        }
        local_28 = (undefined4 **)local_20;
        puStack_2c = (undefined4 *)0x4f4469;
        FUN_004a1378(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x528,10000,
                     PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x2c3c);
        if (1 < *(int *)(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x2c3c)) {
          PTR_DAT_007e5b6c[param_2 * 0x5748 + 0xe2] = 1;
          PTR_DAT_007e5b6c[param_2 * 0x5748 + 0xe3] = 1;
        }
      }
      puStack_2c = (undefined4 *)0x4f44be;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3ec);
      puStack_2c = (undefined4 *)0x4f44ce;
      iVar5 = FUN_0040588c("// SCSISMARTThresholds",local_3ec);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x4f44e6;
        (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3f0);
        local_28 = (undefined4 **)0x4f44f4;
        FUN_004a2a74(local_3f0,&local_20);
        local_28 = (undefined4 **)local_20;
        puStack_2c = (undefined4 *)0x4f452a;
        FUN_004a1378(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x2c40,10000,
                     PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x5354);
      }
      puStack_2c = (undefined4 *)0x4f453e;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3f4);
      puStack_2c = (undefined4 *)0x4f454e;
      iVar5 = FUN_0040588c("// RawInfo",local_3f4);
      if (0 < iVar5) {
        puStack_2c = (undefined4 *)0x1ff;
        uStack_30 = 0x200;
        uStack_34 = 0x4f4575;
        ppuVar4 = (undefined4 **)FUN_004f33d4(param_4 + -8,(int)puVar6 + 1,local_228);
        if (-1 < (int)ppuVar4 + -1) {
          local_28 = ppuVar4;
          iVar5 = 0;
          do {
            local_28 = (undefined4 **)0x4f45a0;
            FUN_00405460(&local_3f8,CONCAT31((int3)((uint)iVar5 >> 8),local_228[iVar5]));
            local_28 = (undefined4 **)local_3f8;
            puStack_2c = (undefined4 *)0x4f45d9;
            FUN_004a1378(PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x5358,1000,
                         PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x5744);
            iVar5 = iVar5 + 1;
            local_28 = (undefined4 **)((int)local_28 + -1);
          } while (local_28 != (undefined4 **)0x0);
        }
      }
      puStack_2c = (undefined4 *)0x4f45f5;
      (**(code **)(**(int **)(param_4 + -8) + 0xc))(*(int **)(param_4 + -8),puVar6,&local_3fc);
      puStack_2c = (undefined4 *)0x4f4605;
      iVar5 = FUN_0040588c("//-->",local_3fc);
      if (0 < iVar5) break;
      puVar6 = (undefined4 *)((int)puVar6 + 1);
      local_24 = local_24 + -1;
    } while (local_24 != (undefined1 *)0x0);
  }
  if (PTR_DAT_007e5b6c[param_2 * 0x5748] != '\0') {
    puStack_2c = (undefined4 *)0x4f4658;
    FUN_004054f8(&local_400,PTR_DAT_007e5b6c + param_2 * 0x5748 + 0x528,0x2711);
    puStack_2c = (undefined4 *)0x4f4668;
    iVar5 = FUN_0040588c("FF_2002",local_400);
    if ((0 < iVar5) && (PTR_DAT_007e5b6c[param_2 * 0x5748 + 699] == '\0')) {
      *(undefined4 *)(PTR_DAT_007e5b6c + param_2 * 0x5748 + 699) = 0x38484703;
    }
    PTR_DAT_007e5b6c[param_2 * 0x5748 + 0x3cd] = 0;
    puStack_2c = (undefined4 *)0x4f46b8;
    FUN_005bcfd4(param_2);
  }
  puVar6 = local_20;
  *in_FS_OFFSET = (int)local_28;
  local_20 = (undefined4 *)&LAB_004f46f0;
  local_24 = (undefined1 *)0x4f46d5;
  FUN_0040529c(&local_400,0x35,puVar6);
  local_24 = (undefined1 *)0x4f46e0;
  FUN_00405278(&local_22c);
  local_24 = (undefined1 *)0x4f46e8;
  FUN_00405278(&local_20);
  return;
}


