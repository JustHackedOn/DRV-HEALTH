// function: FUN_007178d8 @ 007178d8
// reason: xref_0x007e5ea0
// signature: undefined FUN_007178d8()

void FUN_007178d8(int param_1,int param_2)

{
  double dVar1;
  bool bVar2;
  undefined1 auVar3 [8];
  float10 fVar4;
  char cVar5;
  undefined1 *puVar6;
  undefined4 *puVar7;
  uint uVar8;
  undefined4 uVar9;
  int iVar10;
  int extraout_EDX;
  undefined4 extraout_EDX_00;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar11;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 fVar12;
  float10 in_ST4;
  float10 in_ST5;
  float10 fVar13;
  float10 in_ST6;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  uint local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  int local_70;
  undefined4 local_6c;
  int local_68;
  int *local_64;
  int local_60;
  undefined4 local_5c;
  undefined4 uStack_58;
  undefined2 uStack_54;
  undefined1 local_4c [8];
  undefined2 uStack_44;
  undefined4 uStack_40;
  undefined8 local_3c;
  undefined2 uStack_34;
  undefined2 uStack_32;
  undefined1 auStack_30 [8];
  undefined1 *local_28;
  undefined4 *local_24;
  undefined1 *local_20;
  undefined1 *local_1c;
  int local_14;
  int local_10;
  
  local_1c = &stack0xfffffffc;
  iVar10 = 0x14;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  LOCK();
  UNLOCK();
  local_10 = 0;
  local_20 = &LAB_0071800b;
  local_24 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  if (param_2 == 1) {
    local_60 = *(int *)(param_1 + 0x430);
  }
  else if (param_2 == 2) {
    local_60 = *(int *)(param_1 + 0x440);
  }
  else if (param_2 == 3) {
    local_60 = *(int *)(param_1 + 0x474);
  }
  else {
    puVar6 = &stack0xfffffffc;
    if (param_2 != 4) goto LAB_00717fd0;
    local_60 = *(int *)(param_1 + 0x614);
  }
  local_28 = (undefined1 *)0x717972;
  FUN_004a2c8c(&local_74);
  local_28 = (undefined1 *)0x71797f;
  FUN_00405550(&local_74,&DAT_00718020);
  local_28 = (undefined1 *)0x71798e;
  auStack_30._4_4_ = FUN_0044580c(&PTR_LAB_00444838,1,local_74);
  puVar6 = (undefined1 *)(*(int *)(*(int *)(local_60 + 0x2e8) + 8) + -1);
  if (-1 < (int)puVar6) {
    do {
      local_1c = puVar6;
      local_28 = (undefined1 *)0x7179b7;
      FUN_00695258(*(undefined4 *)(local_60 + 0x2e8),local_1c);
      local_28 = (undefined1 *)0x7179bc;
      FUN_00404448();
      local_1c = local_1c + -1;
      puVar6 = local_1c;
    } while (local_1c != (undefined1 *)0xffffffff);
  }
  local_28 = (undefined1 *)0x7179d3;
  (**(code **)(**(int **)(local_60 + 0x2e8) + 8))();
  local_1c = *(undefined1 **)(param_1 + 0x6a8);
  local_28 = (undefined1 *)0x7179e7;
  local_20 = (undefined1 *)FUN_0077cfa8(local_1c);
  auVar3 = (undefined1  [8])CONCAT44(auStack_30._4_4_,auStack_30._0_4_);
  if (-1 < (int)local_20) {
    local_28 = (undefined1 *)0x717a0f;
    iVar10 = FUN_00459b00(*(undefined4 *)(*(int *)(*(int *)PTR_DAT_007e695c + 0x304) + 0x22c),
                          local_20);
    local_28 = (undefined1 *)0x717a1c;
    (**(code **)(**(int **)(iVar10 + 8) + 0xc))(*(int **)(iVar10 + 8),0,&local_78);
    local_28 = (undefined1 *)local_78;
    auStack_30._4_4_ = &DAT_00718030;
    auStack_30._0_4_ = 0x717a2f;
    FUN_00588558(local_1c,&local_7c);
    auStack_30._0_4_ = local_7c;
    uStack_34 = 0x7a3f;
    uStack_32 = 0x71;
    FUN_00405608(&local_68,3);
    if (local_68 == 0) {
      local_28 = (undefined1 *)0x717a50;
      FUN_0040a854(local_1c,&local_80);
      local_28 = (undefined1 *)0x717a60;
      FUN_00405594(&local_68,&DAT_0071803c,local_80);
    }
    local_28 = (undefined1 *)0x717a6e;
    local_64 = (int *)FUN_006a1478(&PTR_FUN_0069d7c4,1,0);
    local_28 = (undefined1 *)0x717a7c;
    FUN_007242e8(param_1,&local_60);
    local_28 = *(undefined1 **)(PTR_DAT_007e5974 + (int)local_1c * 4);
    auStack_30._4_4_ = 0x717a96;
    FUN_00724398(param_1,&local_64,&local_60);
    local_5c = 0;
    uStack_58 = 0x80000000;
    uStack_54 = 0x3fff;
    auStack_30 = (undefined1  [8])CONCAT44(auStack_30._4_4_,auStack_30._0_4_);
    if (local_28 == (undefined1 *)0x4) {
      local_5c = 0;
      uStack_58 = 0;
      uStack_54 = 0;
      auStack_30 = (undefined1  [8])CONCAT44(auStack_30._4_4_,auStack_30._0_4_);
    }
    while( true ) {
      local_14 = 0;
      puVar7 = (undefined4 *)(*(int *)PTR_DAT_007e5940 + local_10);
      iVar10 = *(int *)PTR_DAT_007e5940 + local_10 + 0xe;
      if ((int)puVar7 <= iVar10) {
        local_70 = (iVar10 - (int)puVar7) + 1;
        fVar11 = in_ST0;
        local_24 = puVar7;
        do {
          in_ST0 = fVar11;
          if (-1 < (int)local_24) {
            local_28 = (undefined1 *)0x717afb;
            FUN_0040a854(local_24,&local_84);
            local_28 = (undefined1 *)local_84;
            auStack_30._4_4_ = 0x717b12;
            FUN_00405594(&local_88,&DAT_0071804c,local_68);
            puVar6 = local_28;
            local_28 = (undefined1 *)0x717b21;
            cVar5 = FUN_00444fd8(auStack_30._4_4_,local_88,puVar6);
            in_ST0 = fVar11;
            if (cVar5 != '\0') {
              local_28 = (undefined1 *)0x0;
              auStack_30._4_4_ = &local_6c;
              auStack_30._0_4_ = 0x717b3d;
              FUN_0040a854(local_24,&local_8c);
              auStack_30._0_4_ = local_8c;
              uStack_34 = 0x7b57;
              uStack_32 = 0x71;
              FUN_00405594(&local_90,&DAT_0071804c,local_68);
              uVar9 = auStack_30._0_4_;
              auStack_30._0_4_ = 0x717b65;
              (*(code *)**(undefined4 **)auStack_30._4_4_)(auStack_30._4_4_,local_90,uVar9);
              puVar6 = local_28;
              local_24 = &local_94;
              local_28 = (undefined1 *)0x717b79;
              FUN_0049c288(local_6c,puVar6,0x2c);
              local_28 = (undefined1 *)0x717b87;
              in_ST0 = in_ST1;
              in_ST1 = in_ST2;
              in_ST2 = in_ST3;
              in_ST3 = in_ST4;
              in_ST4 = in_ST5;
              in_ST5 = in_ST6;
              FUN_00403e90(local_94,&stack0xffffffe8);
              in_ST6 = in_ST5;
              _local_4c = fVar11;
              if ((float10)CONCAT28(uStack_54,CONCAT44(uStack_58,local_5c)) <= fVar11) {
                if (local_28 == (undefined1 *)0x1) {
                  local_28 = (undefined1 *)0x717bb1;
                  fVar12 = in_ST2;
                  fVar13 = in_ST4;
                  FUN_00402d64();
                  local_28 = (undefined1 *)0x717bb6;
                  in_ST2 = in_ST1;
                  in_ST4 = in_ST3;
                  in_ST6 = in_ST5;
                  local_98 = FUN_005d2f94();
                  _local_4c = (float10)(int)local_98;
                  fVar4 = fVar11;
                  in_ST1 = in_ST0;
                  in_ST3 = fVar12;
                  in_ST5 = fVar13;
                }
                else {
                  fVar4 = in_ST0;
                  if ((int)local_28 + -4 != 0) {
                    uStack_44 = (undefined2)((unkuint10)fVar11 >> 0x40);
                    local_28 = (undefined1 *)
                               CONCAT22((short)((uint)((int)local_28 + -4) >> 0x10),uStack_44);
                    local_4c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
                    auStack_30._4_4_ = local_4c._4_4_;
                    local_4c._0_4_ = SUB104(fVar11,0);
                    auStack_30._0_4_ = local_4c._0_4_;
                    uStack_34 = 0x7bd8;
                    uStack_32 = 0x71;
                    fVar11 = in_ST5;
                    FUN_005d2ffc();
                    fVar4 = in_ST1;
                    in_ST1 = in_ST2;
                    in_ST2 = in_ST3;
                    in_ST3 = in_ST4;
                    in_ST4 = in_ST5;
                    in_ST5 = fVar11;
                    _local_4c = in_ST0;
                  }
                }
                in_ST0 = fVar4;
                local_28 = (undefined1 *)0x717be1;
                FUN_0040d438();
                local_28 = (undefined1 *)0x717be6;
                auStack_30._4_4_ = FUN_00402d70();
                if ((int)local_24 >> 0x1f == extraout_EDX &&
                    local_24 == (undefined4 *)auStack_30._4_4_) {
                  if (param_2 == 2) {
                    local_28 = (undefined1 *)0x717c0d;
                    local_20 = (undefined1 *)
                               FUN_00507708(*(undefined4 *)(param_1 + 0x6a8),auStack_30._4_4_);
                    in_ST6 = in_ST5;
                    if (_local_4c < (float10)(int)local_20) {
                      _local_4c = (float10)(int)local_20;
                    }
                  }
                  if (param_2 == 4) {
                    local_28 = (undefined1 *)0x717c38;
                    local_20 = (undefined1 *)FUN_00507708(*(undefined4 *)(param_1 + 0x6a8));
                    if ((0 < (int)local_20) && (in_ST6 = in_ST5, (float10)(int)local_20 < _local_4c)
                       ) {
                      _local_4c = (float10)(int)local_20;
                    }
                  }
                }
                local_98 = (int)local_24 - *(int *)PTR_DAT_007e5940;
                unique0x10000264 = (double)(int)local_98;
                dVar1 = (double)_local_4c;
                uStack_34 = SUB82(dVar1,0);
                uStack_32 = (undefined2)((ulonglong)dVar1 >> 0x10);
                auStack_30._0_4_ = (undefined4)((ulonglong)dVar1 >> 0x20);
                local_3c = (double)(int)local_24;
                uStack_40 = 0x717c91;
                FUN_00717804(&local_9c);
                local_3c._4_4_ = 0x717ca7;
                (**(code **)(*local_64 + 0x90))(local_64,local_9c,0xff0000);
                auStack_30 = (undefined1  [8])(double)_local_4c;
                uStack_34 = 0x7cba;
                uStack_32 = 0x71;
                local_28 = &stack0xfffffffc;
                FUN_00717834(local_60);
                local_14 = local_14 + 1;
              }
            }
          }
          local_24 = (undefined4 *)((int)local_24 + 1);
          local_70 = local_70 + -1;
          fVar11 = in_ST0;
        } while (local_70 != 0);
      }
      if ((local_14 != 0) || (local_10 < 2)) break;
      local_10 = local_10 + -1;
    }
    auVar3 = auStack_30;
    if (local_14 == 0) {
      local_28 = (undefined1 *)0x717cf6;
      cVar5 = FUN_005201cc(*(undefined4 *)(param_1 + 0x6a8));
      auVar3 = auStack_30;
      if (cVar5 == '\0') {
        if (param_2 == 1) {
          fVar11 = (float10)*(double *)(PTR_DAT_007e5ea0 + *(int *)(param_1 + 0x6a8) * 0x48 + 0x38);
          local_3c._0_4_ = SUB104(fVar11,0);
          local_3c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
          uStack_34 = (undefined2)((unkuint10)fVar11 >> 0x40);
          if ((float10)*(int *)(PTR_DAT_007e5ea0 + *(int *)(param_1 + 0x6a8) * 0x48 + 0x24) < fVar11
             ) {
            fVar11 = (float10)*(int *)(PTR_DAT_007e5ea0 + *(int *)(param_1 + 0x6a8) * 0x48 + 0x24);
            local_3c._0_4_ = SUB104(fVar11,0);
            local_3c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
            uStack_34 = (undefined2)((unkuint10)fVar11 >> 0x40);
          }
          bVar2 = (float10)CONCAT28(uStack_34,CONCAT44(local_3c._4_4_,(undefined4)local_3c)) <
                  (float10)*(int *)(PTR_DAT_007e5ea0 + *(int *)(param_1 + 0x6a8) * 0x48 + 0x28);
          uVar8 = (uint)CONCAT21((short)((uint)(*(int *)(param_1 + 0x6a8) * 9) >> 0x10),bVar2) << 8;
          if (bVar2) {
            uVar8 = *(int *)(param_1 + 0x6a8) * 9;
            fVar11 = (float10)*(int *)(PTR_DAT_007e5ea0 + *(int *)(param_1 + 0x6a8) * 0x48 + 0x28);
            local_3c._0_4_ = SUB104(fVar11,0);
            local_3c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
            uStack_34 = (undefined2)((unkuint10)fVar11 >> 0x40);
          }
        }
        else if (param_2 == 2) {
          fVar11 = (float10)*(int *)(PTR_DAT_007e5ea0 + *(int *)(param_1 + 0x6a8) * 0x48 + 0x24);
          local_3c._0_4_ = SUB104(fVar11,0);
          local_3c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
          uStack_34 = (undefined2)((unkuint10)fVar11 >> 0x40);
          local_28 = (undefined1 *)0x717dd8;
          local_20 = (undefined1 *)FUN_00507708(*(undefined4 *)(param_1 + 0x6a8));
          bVar2 = (float10)CONCAT28(uStack_34,CONCAT44(local_3c._4_4_,(undefined4)local_3c)) <
                  (float10)(int)local_20;
          uVar8 = (uint)CONCAT21((short)((uint)local_20 >> 0x10),bVar2) << 8;
          if (bVar2) {
            fVar11 = (float10)(int)local_20;
            local_3c._0_4_ = SUB104(fVar11,0);
            local_3c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
            uStack_34 = (undefined2)((unkuint10)fVar11 >> 0x40);
          }
        }
        else if (param_2 == 4) {
          fVar11 = (float10)*(int *)(PTR_DAT_007e5ea0 + *(int *)(param_1 + 0x6a8) * 0x48 + 0x28);
          local_3c._0_4_ = SUB104(fVar11,0);
          local_3c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
          uStack_34 = (undefined2)((unkuint10)fVar11 >> 0x40);
          local_28 = (undefined1 *)0x717e20;
          local_20 = (undefined1 *)FUN_00507708(*(undefined4 *)(param_1 + 0x6a8));
          uVar8 = (uint)local_20 & 0xffff0000;
          if ((float10)(int)local_20 <
              (float10)CONCAT28(uStack_34,CONCAT44(local_3c._4_4_,(undefined4)local_3c))) {
            fVar11 = (float10)(int)local_20;
            local_3c._0_4_ = SUB104(fVar11,0);
            local_3c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
            uStack_34 = (undefined2)((unkuint10)fVar11 >> 0x40);
          }
        }
        else {
          fVar11 = (float10)*(int *)(PTR_DAT_007e5ea0 + *(int *)(param_1 + 0x6a8) * 0x48 + 0x40);
          local_3c._0_4_ = SUB104(fVar11,0);
          local_3c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
          uStack_34 = (undefined2)((unkuint10)fVar11 >> 0x40);
          uVar8 = *(int *)(param_1 + 0x6a8) * 9 & 0xffff0000;
          if (fVar11 == (float10)-1.0) {
            local_28 = (undefined1 *)0x717e75;
            FUN_00588a08(*(undefined4 *)(param_1 + 0x6a8),&local_a0);
            local_28 = (undefined1 *)0x717e9f;
            uVar8 = FUN_00508608(*(undefined4 *)(param_1 + 0x6a8),
                                 PTR_DAT_007e61ac + *(int *)(param_1 + 0x6a8) * 0xca2,local_a0);
            fVar11 = (float10)(int)uVar8;
            local_3c._0_4_ = SUB104(fVar11,0);
            local_3c._4_4_ = (undefined4)((unkuint10)fVar11 >> 0x20);
            uStack_34 = (undefined2)((unkuint10)fVar11 >> 0x40);
            local_98 = uVar8;
          }
        }
        if ((float10)0.0 <=
            (float10)CONCAT28(uStack_34,CONCAT44(local_3c._4_4_,(undefined4)local_3c))) {
          if ((param_2 == 1) || (param_2 == 2)) {
            local_28 = (undefined1 *)CONCAT22((short)(uVar8 >> 0x10),uStack_34);
            auStack_30._4_4_ = local_3c._4_4_;
            auStack_30._0_4_ = (undefined4)local_3c;
            uStack_34 = 0x7f04;
            uStack_32 = 0x71;
            FUN_005d2ffc();
            local_3c._0_4_ = SUB104(in_ST0,0);
            local_3c._4_4_ = (undefined4)((unkuint10)in_ST0 >> 0x20);
            uStack_34 = (undefined2)((unkuint10)in_ST0 >> 0x40);
          }
          local_28 = (undefined1 *)0x717f15;
          FUN_00691490(local_64[0x19],1);
          local_28 = (undefined1 *)0x717f25;
          FUN_0069f674(local_64[0x49],1);
        }
        else {
          local_3c._0_4_ = 0;
          local_3c._4_4_ = 0;
          uStack_34 = 0;
          local_28 = (undefined1 *)0x717ed6;
          FUN_00691490(local_64[0x19],0);
          local_28 = (undefined1 *)0x717ee6;
          FUN_0069f674(local_64[0x49],0);
        }
        local_28 = (undefined1 *)0x0;
        auStack_30._4_4_ = 0;
        dVar1 = (double)(float10)CONCAT28(uStack_34,CONCAT44(local_3c._4_4_,(undefined4)local_3c));
        uStack_34 = SUB82(dVar1,0);
        uStack_32 = (undefined2)((ulonglong)dVar1 >> 0x10);
        auStack_30._0_4_ = (undefined4)((ulonglong)dVar1 >> 0x20);
        local_3c._4_4_ = 0x717f38;
        FUN_0040d438();
        local_3c._4_4_ = 0x717f3d;
        uVar9 = FUN_00402d70();
        local_3c = (double)CONCAT44(extraout_EDX_00,uVar9);
        uStack_40 = 0x717f61;
        FUN_00717804(&local_a4);
        local_3c._4_4_ = 0x717f77;
        (**(code **)(*local_64 + 0x90))(local_64,local_a4,0xff0000);
        auStack_30 = (undefined1  [8])
                     (double)(float10)CONCAT28(uStack_34,
                                               CONCAT44(local_3c._4_4_,(undefined4)local_3c));
        uStack_34 = 0x7f8a;
        uStack_32 = 0x71;
        local_28 = &stack0xfffffffc;
        FUN_00717834(local_60);
        auVar3 = auStack_30;
      }
    }
  }
  auStack_30._4_4_ = (undefined4)((ulonglong)auVar3 >> 0x20);
  local_28 = (undefined1 *)0x717f95;
  (**(code **)(*(int *)auStack_30._4_4_ + -4))(auStack_30._4_4_,1);
  auStack_30 = auVar3;
  if (*(int *)(PTR_DAT_007e5ea0 + *(int *)(param_1 + 0x6a8) * 0x48 + 0x28) < 1) {
    local_28 = (undefined1 *)0x717fbe;
    FUN_00453c60(*(undefined4 *)(param_1 + 0x60c),0);
    puVar6 = local_1c;
  }
  else {
    local_28 = (undefined1 *)0x717fd0;
    FUN_00453c60(*(undefined4 *)(param_1 + 0x60c),1);
    puVar6 = local_1c;
  }
LAB_00717fd0:
  local_1c = puVar6;
  puVar6 = local_1c;
  *in_FS_OFFSET = (int)local_24;
  local_1c = &LAB_00718012;
  local_20 = (undefined1 *)0x717fed;
  FUN_0040529c(&local_a4,3,puVar6);
  local_20 = (undefined1 *)0x717ffd;
  FUN_0040529c(&local_94,9);
  local_20 = (undefined1 *)0x71800a;
  FUN_0040529c(&local_6c,2);
  return;
}


