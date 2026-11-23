// function: FUN_006fafd4 @ 006fafd4
// reason: xref_0x007e5ea0
// signature: undefined FUN_006fafd4()

void FUN_006fafd4(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char **ppcVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  int extraout_EDX;
  uint extraout_EDX_00;
  int *in_FS_OFFSET;
  float10 in_ST0;
  float10 fVar9;
  float10 in_ST1;
  undefined4 local_e1c;
  undefined4 local_e18;
  undefined4 local_e14;
  undefined4 local_e10;
  undefined4 local_e0c;
  undefined4 local_e08;
  undefined4 local_e04;
  undefined *local_e00;
  char *local_dfc;
  undefined4 local_df8;
  undefined4 local_df4;
  undefined4 local_df0;
  undefined4 local_dec;
  undefined4 local_de8;
  undefined4 local_de4;
  undefined4 local_de0;
  undefined4 local_ddc;
  undefined4 local_dd8;
  undefined4 local_dd4;
  undefined4 local_dd0;
  undefined4 local_dcc;
  undefined4 local_dc8;
  undefined4 local_dc4;
  int *local_dc0;
  int local_dbc;
  undefined1 local_db8 [4];
  undefined4 local_db4;
  undefined4 local_db0;
  int *local_dac;
  int local_da8;
  undefined1 local_da4 [4];
  undefined4 local_da0;
  int local_d9c;
  undefined4 local_d98;
  undefined4 local_d94;
  undefined4 local_d90;
  int local_d8c;
  float10 *local_d88;
  undefined1 local_d84;
  char *local_d80;
  undefined4 local_d7c;
  undefined4 local_d78;
  float10 local_d74;
  undefined4 local_d68;
  undefined4 local_d64;
  undefined4 local_d60;
  undefined4 local_d5c;
  char *local_d58;
  undefined4 local_d54;
  undefined4 local_d50;
  int local_d4c;
  undefined4 local_d48;
  undefined4 local_d44;
  char *local_d40;
  undefined4 local_d3c;
  undefined *local_d38;
  char *local_d34;
  undefined4 local_d30;
  undefined *local_d2c;
  char *local_d28;
  undefined4 local_d24;
  undefined4 local_d20;
  undefined4 local_d1c;
  int local_d18 [4];
  undefined *local_d08;
  char *local_d04;
  undefined4 local_d00;
  undefined4 local_cfc;
  undefined4 local_cf8;
  int *local_cf4;
  undefined4 local_cf0;
  undefined1 local_cea [3202];
  undefined4 uStack_68;
  undefined *puStack_64;
  undefined *puStack_60;
  undefined4 uStack_5c;
  undefined *puStack_58;
  undefined4 uStack_54;
  undefined *puStack_50;
  undefined *puStack_4c;
  int *local_48;
  int *local_44;
  undefined *local_40;
  int local_3c;
  int *piStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  int *local_2c;
  char **local_28;
  int *local_24;
  undefined4 uStack_20;
  undefined1 *local_1c;
  undefined *local_c;
  
  local_1c = &stack0xfffffffc;
  iVar8 = 0x1c3;
  do {
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  uStack_20 = &LAB_006fccf8;
  local_24 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  uStack_30._0_3_ = (uint3)(ushort)uStack_30;
  local_28 = (char **)0x6fb000;
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    local_28 = (char **)0x6fcd10;
    local_2c = (int *)0x6fb027;
    FUN_0040a854(*(undefined4 *)(param_1 + 0x6a8),&local_cf4);
    local_2c = local_cf4;
    uStack_30 = (int *)&DAT_006fcd44;
    uStack_34._0_2_ = 0xb042;
    uStack_34._2_2_ = 0x6f;
    FUN_00405608(&local_cf0,3);
    local_28 = (char **)0x6fb058;
    FUN_004c67f8(local_cf0,*(undefined4 *)PTR_DAT_007e5e04,0xffffffff);
  }
  local_1c = *(undefined1 **)(param_1 + 0x6a8);
  if (local_1c == (undefined1 *)0xffffffff) goto LAB_006fcc85;
  local_28 = (char **)0x6fb073;
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    local_28 = (char **)0x6fb096;
    FUN_004c67f8("HardDiskSentinelService: -- Overview1 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  if (*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c) < 1) {
    local_28 = (char **)0x6fb0dc;
    FUN_00676978(*(undefined4 *)(param_1 + 0x344),0);
  }
  else {
    local_28 = (char **)0x6fb0ca;
    FUN_00676978(*(undefined4 *)(param_1 + 0x344),
                 *(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c) + 5);
  }
  local_28 = (char **)0x6fb0e1;
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    local_28 = (char **)0x6fb104;
    FUN_004c67f8("HardDiskSentinelService: -- Overview2 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  if (*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c) < 1) {
    local_24 = (int *)0x0;
  }
  else {
    local_24 = (int *)0x5;
  }
  local_28 = (char **)0x6fb137;
  local_28 = (char **)FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x6a4));
  local_2c = (int *)0x6fb143;
  FUN_005d2f40(&local_cf8);
  ppcVar3 = local_28;
  local_28 = (char **)0x6fb152;
  iVar8 = FUN_007cfcf4(ppcVar3,local_1c,local_cf8);
  local_28 = (char **)0x6fb169;
  iVar5 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c));
  if (iVar5 < iVar8) {
    local_28 = (char **)0x6fb188;
    local_28 = (char **)FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x650));
    local_2c = (int *)0x6fb194;
    FUN_005d2f40(&local_cfc);
    ppcVar3 = local_28;
    local_28 = (char **)0x6fb1a3;
    iVar8 = FUN_007cfd50(ppcVar3,local_1c,local_cfc);
    local_28 = (char **)0x6fb1ba;
    iVar5 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c));
    if (iVar8 <= iVar5) {
      local_24 = (int *)0xb;
    }
  }
  else {
    local_24 = (int *)0x23;
  }
  if (*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c) < 1) {
    local_28 = (char **)0x6fb24d;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x344),&DAT_006fcdc4);
    local_24 = (int *)0xe;
  }
  else {
    local_28 = (char **)0x6fb1ed;
    uVar6 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c));
    local_28 = (char **)0x6fb1f8;
    FUN_0040a854(uVar6,&local_d04);
    local_28 = (char **)local_d04;
    local_2c = (int *)&DAT_006fcdb8;
    uStack_30 = (int *)0x6fb20e;
    FUN_005d2f40(&local_d08);
    uStack_30 = (int *)local_d08;
    uStack_34._0_2_ = 0xb224;
    uStack_34._2_2_ = 0x6f;
    FUN_00405608(&local_d00,3);
    local_28 = (char **)0x6fb238;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x344),local_d00);
  }
  local_28 = (char **)0x6fb259;
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    local_28 = (char **)0x6fb27c;
    FUN_004c67f8("HardDiskSentinelService: -- Overview3 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  if (*(int **)(param_1 + 0x6b4) != local_24) {
    local_28 = *(char ***)(*(int *)(param_1 + 0x350) + 0x4c);
    local_2c = local_d18;
    uStack_30 = (int *)0x6fb2b3;
    FUN_0041d2dc(0,0,*(undefined4 *)(*(int *)(param_1 + 0x350) + 0x48));
    local_28 = (char **)local_d18;
    local_2c = (int *)0x6fb2c8;
    uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x350));
    ppcVar3 = local_28;
    local_28 = (char **)0x6fb2ce;
    FUN_0042c92c(uVar6,ppcVar3);
    local_28 = (char **)0x0;
    local_2c = local_24;
    uStack_30 = (int *)0x1;
    uStack_34._0_2_ = 0xb2e4;
    uStack_34._2_2_ = 0x6f;
    uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x350));
    uStack_34._0_2_ = 0xb2fa;
    uStack_34._2_2_ = 0x6f;
    FUN_00485ebc(*(undefined4 *)(*(int *)PTR_DAT_007e6890 + 0x368),uVar6,0);
    *(int **)(param_1 + 0x6b4) = local_24;
  }
  if (*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24) < 1) {
    local_28 = (char **)0x6fb34c;
    FUN_00676978(*(undefined4 *)(param_1 + 0x34c),0);
  }
  else {
    local_28 = (char **)0x6fb33a;
    FUN_00676978(*(undefined4 *)(param_1 + 0x34c),
                 *(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24) + 5);
  }
  if (*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24) < 1) {
    local_24 = (int *)0x0;
  }
  else {
    local_24 = (int *)0x5;
  }
  local_28 = (char **)0x6fb37f;
  local_28 = (char **)FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x6a4));
  local_2c = (int *)0x6fb38b;
  FUN_005d2f40(&local_d1c);
  ppcVar3 = local_28;
  local_28 = (char **)0x6fb39a;
  iVar8 = FUN_007cfcf4(ppcVar3,local_1c,local_d1c);
  local_28 = (char **)0x6fb3b1;
  iVar5 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24));
  if (iVar5 < iVar8) {
    local_28 = (char **)0x6fb3d0;
    local_28 = (char **)FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x650));
    local_2c = (int *)0x6fb3dc;
    FUN_005d2f40(&local_d20);
    ppcVar3 = local_28;
    local_28 = (char **)0x6fb3eb;
    iVar8 = FUN_007cfd50(ppcVar3,local_1c,local_d20);
    local_28 = (char **)0x6fb402;
    iVar5 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24));
    if (iVar8 <= iVar5) {
      local_24 = (int *)0xb;
    }
  }
  else {
    local_24 = (int *)0x23;
  }
  if (*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24) < 1) {
    local_28 = (char **)0x6fb495;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x34c),&DAT_006fcdc4);
    local_24 = (int *)0xe;
  }
  else {
    local_28 = (char **)0x6fb435;
    uVar6 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24));
    local_28 = (char **)0x6fb440;
    FUN_0040a854(uVar6,&local_d28);
    local_28 = (char **)local_d28;
    local_2c = (int *)&DAT_006fcdb8;
    uStack_30 = (int *)0x6fb456;
    FUN_005d2f40(&local_d2c);
    uStack_30 = (int *)local_d2c;
    uStack_34._0_2_ = 0xb46c;
    uStack_34._2_2_ = 0x6f;
    FUN_00405608(&local_d24,3);
    local_28 = (char **)0x6fb480;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x34c),local_d24);
  }
  if (*(int **)(param_1 + 0x6b8) != local_24) {
    local_28 = *(char ***)(*(int *)(param_1 + 0x354) + 0x4c);
    local_2c = local_d18;
    uStack_30 = (int *)0x6fb4d3;
    FUN_0041d2dc(0,0,*(undefined4 *)(*(int *)(param_1 + 0x354) + 0x48));
    local_28 = (char **)local_d18;
    local_2c = (int *)0x6fb4e8;
    uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x354));
    ppcVar3 = local_28;
    local_28 = (char **)0x6fb4ee;
    FUN_0042c92c(uVar6,ppcVar3);
    local_28 = (char **)0x0;
    local_2c = local_24;
    uStack_30 = (int *)0x1;
    uStack_34._0_2_ = 0xb504;
    uStack_34._2_2_ = 0x6f;
    uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x354));
    uStack_34._0_2_ = 0xb51a;
    uStack_34._2_2_ = 0x6f;
    FUN_00485ebc(*(undefined4 *)(*(int *)PTR_DAT_007e6890 + 0x368),uVar6,0);
    *(int **)(param_1 + 0x6b8) = local_24;
  }
  if (*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x20) < 1) {
    local_28 = (char **)0x6fb5d0;
    FUN_00676978(*(undefined4 *)(param_1 + 0x5c8),0);
    local_28 = (char **)0x6fb5e3;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x5c8),&DAT_006fcdc4);
  }
  else {
    local_28 = (char **)0x6fb55e;
    FUN_00676978(*(undefined4 *)(param_1 + 0x5c8),
                 *(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x20) + 5);
    local_28 = (char **)0x6fb573;
    uVar6 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x20));
    local_28 = (char **)0x6fb57e;
    FUN_0040a854(uVar6,&local_d34);
    local_28 = (char **)local_d34;
    local_2c = (int *)&DAT_006fcdb8;
    uStack_30 = (int *)0x6fb594;
    FUN_005d2f40(&local_d38);
    uStack_30 = (int *)local_d38;
    uStack_34._0_2_ = 0xb5aa;
    uStack_34._2_2_ = 0x6f;
    FUN_00405608(&local_d30,3);
    local_28 = (char **)0x6fb5be;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x5c8),local_d30);
  }
  local_28 = (char **)0x6fb5f3;
  FUN_00676978(*(undefined4 *)(param_1 + 0x568),0);
  local_28 = (char **)0x6fb606;
  FUN_00676ce8(*(undefined4 *)(param_1 + 0x568),&DAT_006fcdc4);
  local_28 = (char **)0x6fb616;
  FUN_004781f8(*(undefined4 *)(param_1 + 0x574),0);
  if ((*PTR_DAT_007e5fe0 == '\0') || (*PTR_DAT_007e5aac == '\0')) {
    local_28 = (char **)0x6fb772;
    FUN_004780e8(*(undefined4 *)(param_1 + 0x568),0);
    local_28 = (char **)0x6fb78c;
    FUN_00477910(*(undefined4 *)(param_1 + 0x574),*(undefined4 *)(*(int *)(param_1 + 0x568) + 0x40))
    ;
    local_28 = (char **)0x6fb79c;
    FUN_005c923c(0x69,&local_d50);
    local_28 = (char **)0x6fb7b0;
    FUN_004781f8(*(undefined4 *)(param_1 + 0x574),local_d50);
  }
  else if (0 < *(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48)) {
    local_28 = (char **)0x6fb668;
    FUN_00676978(*(undefined4 *)(param_1 + 0x568),
                 *(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48) + 5);
    local_28 = (char **)0x6fb67c;
    uVar6 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48));
    local_28 = (char **)0x6fb687;
    FUN_0040a854(uVar6,&local_d40);
    local_28 = (char **)local_d40;
    local_2c = (int *)&DAT_006fcdb8;
    uStack_30 = (int *)0x6fb69d;
    FUN_005d2f40(&local_d44);
    uStack_30 = (int *)local_d44;
    uStack_34._0_2_ = 0xb6b3;
    uStack_34._2_2_ = 0x6f;
    FUN_00405608(&local_d3c,3);
    local_28 = (char **)0x6fb6c7;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x568),local_d3c);
    local_28 = (char **)0x6fb6d7;
    FUN_004780e8(*(undefined4 *)(param_1 + 0x568),1);
    local_28 = *(char ***)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0xc);
    local_2c = *(int **)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 8);
    uStack_30 = (int *)0x6fb6fb;
    FUN_0040e108(&DAT_006fce04,&local_d48);
    local_28 = (char **)0x6fb70f;
    FUN_004781f8(*(undefined4 *)(param_1 + 0x574),local_d48);
    local_d4c = *(int *)(*(int *)PTR_DAT_007e6a04 + 0x40) * 0x14;
    fVar9 = (float10)local_d4c / (float10)96.0;
    local_28 = (char **)0x6fb736;
    iVar8 = FUN_00402d64();
    local_28 = (char **)0x6fb760;
    in_ST1 = in_ST0;
    FUN_00477910(*(undefined4 *)(param_1 + 0x574),
                 iVar8 + *(int *)(*(int *)(param_1 + 0x344) + 0x40) +
                         *(int *)(*(int *)(param_1 + 0x344) + 0x48));
    in_ST0 = fVar9;
  }
  local_28 = (char **)0x6fb7c0;
  FUN_00676978(*(undefined4 *)(param_1 + 0x570),0);
  local_28 = (char **)0x6fb7d3;
  FUN_00676ce8(*(undefined4 *)(param_1 + 0x570),&DAT_006fcdc4);
  local_28 = (char **)0x6fb7e3;
  FUN_004781f8(*(undefined4 *)(param_1 + 0x578),0);
  if ((*PTR_DAT_007e5fe0 == '\0') || (*PTR_DAT_007e5aac == '\0')) {
    local_28 = (char **)0x6fb942;
    FUN_004780e8(*(undefined4 *)(param_1 + 0x570),0);
    local_28 = (char **)0x6fb95c;
    FUN_00477910(*(undefined4 *)(param_1 + 0x578),*(undefined4 *)(*(int *)(param_1 + 0x570) + 0x40))
    ;
    local_28 = (char **)0x6fb96c;
    FUN_005c923c(0x69,&local_d64);
    local_28 = (char **)0x6fb980;
    FUN_004781f8(*(undefined4 *)(param_1 + 0x578),local_d64);
  }
  else if (0 < *(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x10)) {
    local_28 = (char **)0x6fb837;
    FUN_00676978(*(undefined4 *)(param_1 + 0x570),
                 *(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x10) + 5);
    local_28 = (char **)0x6fb84c;
    uVar6 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x10));
    local_28 = (char **)0x6fb857;
    FUN_0040a854(uVar6,&local_d58);
    local_28 = (char **)local_d58;
    local_2c = (int *)&DAT_006fcdb8;
    uStack_30 = (int *)0x6fb86d;
    FUN_005d2f40(&local_d5c);
    uStack_30 = (int *)local_d5c;
    uStack_34._0_2_ = 0xb883;
    uStack_34._2_2_ = 0x6f;
    FUN_00405608(&local_d54,3);
    local_28 = (char **)0x6fb897;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x570),local_d54);
    local_28 = (char **)0x6fb8a7;
    FUN_004780e8(*(undefined4 *)(param_1 + 0x570),1);
    local_28 = *(char ***)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x1c);
    local_2c = *(int **)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x18);
    uStack_30 = (int *)0x6fb8cb;
    FUN_0040e108(&DAT_006fce04,&local_d60);
    local_28 = (char **)0x6fb8df;
    FUN_004781f8(*(undefined4 *)(param_1 + 0x578),local_d60);
    local_d4c = *(int *)(*(int *)PTR_DAT_007e6a04 + 0x40) * 0x14;
    fVar9 = (float10)local_d4c / (float10)96.0;
    local_28 = (char **)0x6fb906;
    iVar8 = FUN_00402d64();
    local_28 = (char **)0x6fb930;
    in_ST1 = in_ST0;
    FUN_00477910(*(undefined4 *)(param_1 + 0x578),
                 iVar8 + *(int *)(*(int *)(param_1 + 0x344) + 0x40) +
                         *(int *)(*(int *)(param_1 + 0x344) + 0x48));
    in_ST0 = fVar9;
  }
  fVar9 = (float10)*(double *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x38);
  local_3c = SUB104(fVar9,0);
  piStack_38 = (int *)((unkuint10)fVar9 >> 0x20);
  uStack_34._0_2_ = (undefined2)((unkuint10)fVar9 >> 0x40);
  if ((float10)*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24) < fVar9) {
    fVar9 = (float10)*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24);
    local_3c = SUB104(fVar9,0);
    piStack_38 = (int *)((unkuint10)fVar9 >> 0x20);
    uStack_34._0_2_ = (undefined2)((unkuint10)fVar9 >> 0x40);
  }
  if ((float10)CONCAT28((undefined2)uStack_34,CONCAT44(piStack_38,local_3c)) <
      (float10)*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x28)) {
    fVar9 = (float10)*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x28);
    local_3c = SUB104(fVar9,0);
    piStack_38 = (int *)((unkuint10)fVar9 >> 0x20);
    uStack_34._0_2_ = (undefined2)((unkuint10)fVar9 >> 0x40);
  }
  if ((float10)CONCAT28((undefined2)uStack_34,CONCAT44(piStack_38,local_3c)) <= (float10)0.0) {
    local_28 = (char **)0x6fba2e;
    FUN_00676978(*(undefined4 *)(param_1 + 0x3a0),0);
  }
  else {
    fVar9 = (float10)CONCAT28((undefined2)uStack_34,CONCAT44(piStack_38,local_3c)) + (float10)5.0;
    local_28 = (char **)0x6fba0c;
    uVar6 = FUN_00402d64();
    local_28 = (char **)0x6fba1c;
    in_ST1 = in_ST0;
    FUN_00676978(*(undefined4 *)(param_1 + 0x3a0),uVar6);
    in_ST0 = fVar9;
  }
  fVar9 = (float10)CONCAT28((undefined2)uStack_34,CONCAT44(piStack_38,local_3c));
  local_28 = (char **)0x6fba36;
  iVar8 = FUN_00402d70();
  if (extraout_EDX == 0) {
    if (iVar8 != 0) goto LAB_006fba4b;
LAB_006fba44:
    local_24 = (int *)0x0;
  }
  else {
    if (extraout_EDX < 0) goto LAB_006fba44;
LAB_006fba4b:
    local_24 = (int *)0x5;
  }
  local_28 = (char **)0x6fba64;
  local_28 = (char **)FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x6a4));
  local_2c = (int *)0x6fba70;
  FUN_005d2f40(&local_d68);
  ppcVar3 = local_28;
  local_28 = (char **)0x6fba7f;
  local_d4c = FUN_007cfcf4(ppcVar3,local_1c,local_d68);
  local_d74 = (float10)local_d4c;
  local_28 = (char **)CONCAT22((short)((uint)local_d4c >> 0x10),(undefined2)uStack_34);
  local_2c = piStack_38;
  uStack_30 = (int *)local_3c;
  uStack_34._0_2_ = 0xbaa2;
  uStack_34._2_2_ = 0x6f;
  FUN_005d2ffc();
  if (fVar9 < local_d74) {
    local_28 = (char **)0x6fbaca;
    local_28 = (char **)FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x650));
    local_2c = (int *)0x6fbad6;
    FUN_005d2f40(&local_d78);
    ppcVar3 = local_28;
    local_28 = (char **)0x6fbae5;
    local_d4c = FUN_007cfd50(ppcVar3,local_1c,local_d78);
    local_d74 = (float10)local_d4c;
    local_28 = (char **)CONCAT22((short)((uint)local_d4c >> 0x10),(undefined2)uStack_34);
    local_2c = piStack_38;
    uStack_30 = (int *)local_3c;
    uStack_34._0_2_ = 0xbb08;
    uStack_34._2_2_ = 0x6f;
    FUN_005d2ffc();
    if (local_d74 <= in_ST0) {
      local_24 = (int *)0xb;
    }
  }
  else {
    local_24 = (int *)0x23;
    in_ST1 = in_ST0;
  }
  if ((float10)CONCAT28((undefined2)uStack_34,CONCAT44(piStack_38,local_3c)) <= (float10)0.0) {
    local_28 = (char **)0x6fbbc6;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x3a0),&DAT_006fcdc4);
    local_24 = (int *)0xe;
  }
  else {
    local_28 = &local_d80;
    local_2c = (int *)CONCAT22((short)((uint)local_28 >> 0x10),(undefined2)uStack_34);
    uStack_30 = piStack_38;
    uStack_34._0_2_ = (undefined2)local_3c;
    uStack_34._2_2_ = (undefined2)((uint)local_3c >> 0x10);
    piStack_38 = (int *)0x6fbb45;
    FUN_005d2ffc();
    local_d88 = &local_d74;
    local_d84 = 3;
    local_2c = (int *)0x6fbb71;
    local_d74 = in_ST1;
    FUN_0040bfe8("%1.2n",&local_d88,0);
    local_28 = (char **)local_d80;
    local_2c = (int *)&DAT_006fcdb8;
    uStack_30 = (int *)0x6fbb87;
    FUN_005d2f40(&local_d8c);
    uStack_30 = (int *)local_d8c;
    uStack_34._0_2_ = 0xbb9d;
    uStack_34._2_2_ = 0x6f;
    FUN_00405608(&local_d7c,3);
    local_28 = (char **)0x6fbbb1;
    FUN_00676ce8(*(undefined4 *)(param_1 + 0x3a0),local_d7c);
  }
  if (*(int **)(param_1 + 0x6c4) != local_24) {
    local_28 = *(char ***)(*(int *)(param_1 + 0x398) + 0x4c);
    local_2c = local_d18;
    uStack_30 = (int *)0x6fbc04;
    FUN_0041d2dc(0,0,*(undefined4 *)(*(int *)(param_1 + 0x398) + 0x48));
    local_28 = (char **)local_d18;
    local_2c = (int *)0x6fbc19;
    uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x398));
    ppcVar3 = local_28;
    local_28 = (char **)0x6fbc1f;
    FUN_0042c92c(uVar6,ppcVar3);
    local_28 = (char **)0x0;
    local_2c = local_24;
    uStack_30 = (int *)0x1;
    uStack_34._0_2_ = 0xbc35;
    uStack_34._2_2_ = 0x6f;
    uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x398));
    uStack_34._0_2_ = 0xbc4b;
    uStack_34._2_2_ = 0x6f;
    FUN_00485ebc(*(undefined4 *)(*(int *)PTR_DAT_007e6890 + 0x368),uVar6,0);
    *(int **)(param_1 + 0x6c4) = local_24;
  }
  if (*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c) < 1) {
    local_28 = (char **)0x6fbc77;
    FUN_005c923c(0x11a,&local_28);
  }
  else {
    local_28 = (char **)0x6fbc8e;
    local_28 = (char **)FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x6a4));
    local_2c = (int *)0x6fbc9a;
    FUN_005d2f40(&local_d90);
    ppcVar3 = local_28;
    local_28 = (char **)0x6fbca9;
    iVar8 = FUN_007cfcf4(ppcVar3,local_1c,local_d90);
    local_28 = (char **)0x6fbcc0;
    iVar5 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c));
    if (iVar5 < iVar8) {
      local_28 = (char **)0x6fbce8;
      local_28 = (char **)FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x650));
      local_2c = (int *)0x6fbcf4;
      FUN_005d2f40(&local_d94);
      ppcVar3 = local_28;
      local_28 = (char **)0x6fbd03;
      iVar8 = FUN_007cfd50(ppcVar3,local_1c,local_d94);
      local_28 = (char **)0x6fbd1a;
      iVar5 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c));
      if (iVar5 < iVar8) {
        local_28 = (char **)0x6fbd3f;
        local_28 = (char **)FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x6a4));
        local_2c = (int *)0x6fbd4b;
        FUN_005d2f40(&local_d98);
        ppcVar3 = local_28;
        local_28 = (char **)0x6fbd5a;
        iVar8 = FUN_007cfcf4(ppcVar3,local_1c,local_d98);
        local_28 = (char **)0x6fbd71;
        iVar5 = FUN_005d2f94(*(undefined4 *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x24));
        if (iVar5 < iVar8) {
          local_28 = (char **)0x6fbd91;
          FUN_005c923c(0x6f,&local_28);
        }
        else {
          local_28 = (char **)0x6fbd82;
          FUN_005c923c(0x71,&local_28);
        }
      }
      else {
        local_28 = (char **)0x6fbd2b;
        FUN_005c923c(0x27a,&local_28);
      }
    }
    else {
      local_28 = (char **)0x6fbcd1;
      FUN_005c923c(0x70,&local_28);
    }
  }
  local_28 = (char **)0x6fbda1;
  FUN_0046d9a0(*(undefined4 *)(param_1 + 0x420),0);
  local_28 = (char **)0x6fbdb5;
  FUN_0041fcac(*(undefined4 *)(*(int *)(param_1 + 0x420) + 0x248));
  local_28 = (char **)0x6fbdcb;
  FUN_0042bc80(*(undefined4 *)(*(int *)(param_1 + 0x420) + 0x68),"Arial");
  local_d4c = *(int *)(*(int *)PTR_DAT_007e6a04 + 0x40) * 0xc;
  local_28 = (char **)0x6fbdf2;
  iVar8 = FUN_00402d64();
  local_28 = (char **)0x6fbe07;
  FUN_0042bc40(*(undefined4 *)(*(int *)(param_1 + 0x420) + 0x68),-iVar8);
  local_28 = (char **)0x6fbe1d;
  FUN_0042ba58(*(undefined4 *)(*(int *)(param_1 + 0x420) + 0x68),0xff000008);
  ppcVar3 = local_28;
  local_28 = (char **)0x6fbe2e;
  FUN_004781f8(*(undefined4 *)(param_1 + 0x420),ppcVar3);
  local_28 = (char **)0x0;
  local_2c = &local_d9c;
  uStack_30 = (int *)0x6fbe47;
  FUN_004fb578(local_1c,local_cea,0);
  uStack_20._0_3_ = CONCAT12(local_d9c == 0,(undefined2)uStack_20);
  local_24 = (int *)0x6fbe65;
  FUN_00504bd4(local_cea,local_1c,(int)&uStack_30 + 3);
  if ((*(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c) < 1 & uStack_20._2_1_) != 0) {
    local_24 = (int *)0x0;
    local_28 = (char **)0x6fbe95;
    iVar8 = FUN_00504bd4(local_cea,local_1c,(int)&uStack_30 + 3);
    if (0 < iVar8) {
      local_2c = (int *)&LAB_006fbf5a;
      uStack_30 = (int *)*in_FS_OFFSET;
      *in_FS_OFFSET = (int)&uStack_30;
      piVar1 = *(int **)(*(int *)(param_1 + 0x420) + 0x248);
      uStack_34._0_2_ = 0xbec6;
      uStack_34._2_2_ = 0x6f;
      local_28 = (char **)&stack0xfffffffc;
      (**(code **)(*piVar1 + 0x38))(piVar1,0);
      piVar1 = *(int **)(*(int *)(param_1 + 0x420) + 0x248);
      uStack_34._0_2_ = 0xbedc;
      uStack_34._2_2_ = 0x6f;
      (**(code **)(*piVar1 + 0x38))(piVar1,0);
      uStack_34._0_2_ = 0xbeec;
      uStack_34._2_2_ = 0x6f;
      FUN_005c923c(0x21e,local_da4);
      uStack_34._0_2_ = local_da4._0_2_;
      uStack_34._2_2_ = local_da4._2_2_;
      piStack_38 = (int *)&DAT_006fcdb8;
      local_3c = 0x6fbeff;
      uVar6 = FUN_005d2f94(iVar8);
      local_3c = 0x6fbf0a;
      FUN_0040a854(uVar6,&local_da8);
      local_3c = local_da8;
      local_40 = &DAT_006fcdb8;
      local_44 = (int *)0x6fbf20;
      FUN_005d2f40(&local_dac);
      local_44 = local_dac;
      local_48 = (int *)0x6fbf36;
      FUN_00405608(&local_da0,5);
      piVar1 = *(int **)(*(int *)(param_1 + 0x420) + 0x248);
      local_48 = (int *)0x6fbf50;
      (**(code **)(*piVar1 + 0x38))(piVar1,local_da0);
      *in_FS_OFFSET = (int)uStack_30;
    }
  }
  local_2c = (int *)&LAB_006fc0d3;
  uStack_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&uStack_30;
  uStack_34._0_2_ = 0xbf80;
  uStack_34._2_2_ = 0x6f;
  local_28 = (char **)&stack0xfffffffc;
  cVar4 = FUN_007cff08(*(undefined4 *)(param_1 + 0x6a8));
  if (cVar4 != '\0') {
    piVar1 = *(int **)(*(int *)(param_1 + 0x420) + 0x248);
    uStack_34._0_2_ = 0xbf9e;
    uStack_34._2_2_ = 0x6f;
    (**(code **)(*piVar1 + 0x38))(piVar1,0);
    piVar1 = *(int **)(*(int *)(param_1 + 0x420) + 0x248);
    uStack_34._0_2_ = 0xbfb4;
    uStack_34._2_2_ = 0x6f;
    (**(code **)(*piVar1 + 0x38))(piVar1,0);
    uStack_30._0_3_ = (uint3)(ushort)uStack_30;
    uStack_34._0_2_ = 0xbfc3;
    uStack_34._2_2_ = 0x6f;
    FUN_005d2f40(&local_db0);
    uStack_34._0_2_ = 0xbfd1;
    uStack_34._2_2_ = 0x6f;
    FUN_007d4450(local_db0,&local_40);
    uStack_34._0_2_ = 0xbfe1;
    uStack_34._2_2_ = 0x6f;
    FUN_005c923c(0x2fa,local_db8);
    uStack_34._0_2_ = local_db8._0_2_;
    uStack_34._2_2_ = local_db8._2_2_;
    piStack_38 = (int *)&DAT_006fce3c;
    local_3c = 0x6fbffc;
    FUN_005c923c(0x2fb,&local_dbc);
    local_3c = local_dbc;
    local_40 = &DAT_006fcdb8;
    local_44 = (int *)0x6fc019;
    uVar6 = FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x650));
    local_44 = (int *)0x6fc02a;
    uVar6 = FUN_007cfd50(uVar6,*(undefined4 *)(param_1 + 0x6a8),local_40);
    local_44 = (int *)0x6fc035;
    FUN_0040a854(uVar6,&local_dc0);
    local_44 = local_dc0;
    local_48 = (int *)&DAT_006fcdb8;
    puStack_4c = local_40;
    puStack_50 = &DAT_006fce48;
    uStack_54 = 0x6fc058;
    FUN_005c923c(0x2fc,&local_dc4);
    uStack_54 = local_dc4;
    puStack_58 = &DAT_006fcdb8;
    uStack_5c = 0x6fc075;
    uVar6 = FUN_00665090(*(undefined4 *)(*(int *)PTR_DAT_007e695c + 0x6a4));
    uStack_5c = 0x6fc086;
    uVar6 = FUN_007cfcf4(uVar6,*(undefined4 *)(param_1 + 0x6a8),local_40);
    uStack_5c = 0x6fc091;
    FUN_0040a854(uVar6,&local_dc8);
    uStack_5c = local_dc8;
    puStack_60 = &DAT_006fcdb8;
    puStack_64 = local_40;
    uStack_68 = 0x6fc0af;
    FUN_00405608(&local_db4,0xd);
    piVar1 = *(int **)(*(int *)(param_1 + 0x420) + 0x248);
    uStack_68 = 0x6fc0c9;
    (**(code **)(*piVar1 + 0x38))(piVar1,local_db4);
  }
  *in_FS_OFFSET = (int)uStack_30;
  local_28 = (char **)0x6fc0f3;
  FUN_005880d4(*(undefined4 *)(param_1 + 0x6ac),0xc2,(int)&uStack_20 + 3);
  if (uStack_20._3_1_ == '\0') {
    local_28 = (char **)0x6fc10f;
    FUN_005880d4(*(undefined4 *)(param_1 + 0x6ac),0xbe,(int)&uStack_20 + 3);
  }
  if (uStack_20._3_1_ == '\0') {
    local_28 = (char **)0x6fc12b;
    FUN_005880d4(*(undefined4 *)(param_1 + 0x6ac),0xe7,(int)&uStack_20 + 3);
  }
  if ((uStack_20._3_1_ == '\0') && (uStack_30._3_1_ != '\0')) {
    uStack_20 = (undefined1 *)CONCAT13(1,(undefined3)uStack_20);
  }
  local_2c = (int *)&LAB_006fc24a;
  uStack_30 = (int *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&uStack_30;
  local_28 = (char **)&stack0xfffffffc;
  if (((uStack_20._3_1_ == '\0') &&
      (local_28 = (char **)&stack0xfffffffc,
      -1 < *(int *)(PTR_DAT_007e5ea0 + (int)local_1c * 0x48 + 0x2c))) &&
     (local_28 = (char **)&stack0xfffffffc, PTR_DAT_007e5b60[(int)local_1c] == '\0')) {
    local_44 = *(int **)(param_1 + 0x420);
    piStack_38 = (int *)&LAB_006fc1c6;
    local_3c = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)&local_3c;
    local_40 = (undefined *)0x6fc1a6;
    local_28 = (char **)&stack0xfffffffc;
    uStack_34 = &stack0xfffffffc;
    (**(code **)(*(int *)local_44[0x92] + 0x38))((int *)local_44[0x92],0);
    puVar2 = uStack_34;
    if (uStack_30._2_1_ != '\0') {
      local_40 = (undefined *)0x6fc1bc;
      (**(code **)(*(int *)local_44[0x92] + 0x38))((int *)local_44[0x92],0);
      puVar2 = uStack_34;
    }
    *in_FS_OFFSET = local_3c;
    uStack_34._0_2_ = 0xc1db;
    uStack_34._2_2_ = 0x6f;
    uVar6 = (**(code **)(*local_44 + 0xd0))(local_44,*local_44,puVar2);
    uStack_34._0_2_ = 0xc1ee;
    uStack_34._2_2_ = 0x6f;
    FUN_005c923c(0x1a0,&local_dcc);
    uStack_34._0_2_ = 0xc202;
    uStack_34._2_2_ = 0x6f;
    (**(code **)(*(int *)local_44[0x92] + 0x38))((int *)local_44[0x92],local_dcc);
    uStack_34._0_2_ = 0xc210;
    uStack_34._2_2_ = 0x6f;
    (**(code **)(*local_44 + 0xdc))(local_44,uVar6);
    uStack_34._0_2_ = 0xc220;
    uStack_34._2_2_ = 0x6f;
    (**(code **)(*local_44 + 0xd8))(local_44,1000);
    uStack_34._0_2_ = 0xc233;
    uStack_34._2_2_ = 0x6f;
    FUN_00456668(local_44[0x8d],0xff0000);
    uStack_34._0_2_ = 0xc240;
    uStack_34._2_2_ = 0x6f;
    (**(code **)(*local_44 + 0xd8))(local_44,0);
  }
  ppcVar3 = local_28;
  *in_FS_OFFSET = (int)uStack_30;
  local_28 = (char **)0x6fc268;
  FUN_0041fd68(*(undefined4 *)(*(int *)(param_1 + 0x420) + 0x248),uStack_30,ppcVar3);
  local_28 = (char **)0x6fc278;
  FUN_0046d9a0(*(undefined4 *)(param_1 + 0x420),1);
  if (uStack_20._2_1_ != '\0') {
    local_28 = (char **)0x6fc290;
    FUN_00588a08(local_1c,&local_dd0);
    local_28 = (char **)0x6fc2a4;
    uVar7 = FUN_00507c0c(local_cea,local_dd0,local_1c);
    local_28 = (char **)0x6fc2b5;
    FUN_00588a08(local_1c,&local_dd4);
    local_28 = (char **)0x6fc2c9;
    iVar8 = FUN_00508608(local_1c,local_cea,local_dd4);
    local_28 = (char **)0x6fc2e5;
    FUN_0042bc80(*(undefined4 *)(*(int *)(param_1 + 0x364) + 0x288),"Arial");
    local_28 = (char **)0x6fc2fe;
    FUN_0042bc80(*(undefined4 *)(*(int *)(param_1 + 0x368) + 0x288),"Verdana");
    local_28 = (char **)0x6fc30f;
    FUN_00676978(*(undefined4 *)(param_1 + 0x364),uVar7);
    if ((int)uVar7 < 0) {
      local_28 = (char **)0x6fc35c;
      FUN_00676ce8(*(undefined4 *)(param_1 + 0x364),&DAT_006fcdc4);
    }
    else {
      local_28 = (char **)0x6fc323;
      FUN_0040a854(uVar7,&local_dd8);
      local_28 = (char **)0x6fc333;
      FUN_00405550(&local_dd8,&DAT_006fce64);
      local_28 = (char **)0x6fc347;
      FUN_00676ce8(*(undefined4 *)(param_1 + 0x364),local_dd8);
    }
    local_28 = (char **)0x6fc36d;
    FUN_00676978(*(undefined4 *)(param_1 + 0x368),iVar8);
    if (iVar8 < 0) {
      local_28 = (char **)0x6fc3ba;
      FUN_00676ce8(*(undefined4 *)(param_1 + 0x368),&DAT_006fcdc4);
    }
    else {
      local_28 = (char **)0x6fc381;
      FUN_0040a854(iVar8,&local_ddc);
      local_28 = (char **)0x6fc391;
      FUN_00405550(&local_ddc,&DAT_006fce64);
      local_28 = (char **)0x6fc3a5;
      FUN_00676ce8(*(undefined4 *)(param_1 + 0x368),local_ddc);
    }
    if ((int)uVar7 < 0x29) {
      if (uVar7 == 0xffffffff) {
        local_28 = (char **)0x6fc4f3;
        FUN_005c923c(0x9d,&local_df4);
        local_28 = (char **)0x6fc507;
        FUN_004781f8(*(undefined4 *)(param_1 + 0x374),local_df4);
        local_24 = (int *)0xe;
      }
      else if (uVar7 < 0x15) {
        local_28 = (char **)0x6fc4c6;
        FUN_005c923c(0x78,&local_df0);
        local_28 = (char **)0x6fc4da;
        FUN_004781f8(*(undefined4 *)(param_1 + 0x374),local_df0);
        local_24 = (int *)0x6;
      }
      else if (uVar7 - 0x15 < 0x14) {
        local_28 = (char **)0x6fc499;
        FUN_005c923c(0x77,&local_dec);
        local_28 = (char **)0x6fc4ad;
        FUN_004781f8(*(undefined4 *)(param_1 + 0x374),local_dec);
        local_24 = (int *)0xb;
      }
    }
    else if (uVar7 - 0x29 < 0x14) {
      local_28 = (char **)0x6fc469;
      FUN_005c923c(0x76,&local_de8);
      local_28 = (char **)0x6fc47d;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x374),local_de8);
      local_24 = (int *)0xb;
    }
    else if (uVar7 - 0x3d < 0x14) {
      local_28 = (char **)0x6fc439;
      FUN_005c923c(0x75,&local_de4);
      local_28 = (char **)0x6fc44d;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x374),local_de4);
      local_24 = (int *)0x5;
    }
    else if (uVar7 - 0x51 < 0x14) {
      local_28 = (char **)0x6fc409;
      FUN_005c923c(0x74,&local_de0);
      local_28 = (char **)0x6fc41d;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x374),local_de0);
      local_24 = (int *)0x5;
    }
    if (*(int **)(param_1 + 0x6bc) != local_24) {
      local_28 = *(char ***)(*(int *)(param_1 + 0x35c) + 0x4c);
      local_2c = local_d18;
      uStack_30 = (int *)0x6fc549;
      FUN_0041d2dc(0,0,*(undefined4 *)(*(int *)(param_1 + 0x35c) + 0x48));
      local_28 = (char **)local_d18;
      local_2c = (int *)0x6fc55e;
      uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x35c));
      ppcVar3 = local_28;
      local_28 = (char **)0x6fc564;
      FUN_0042c92c(uVar6,ppcVar3);
      local_28 = (char **)0x6fc569;
      iVar5 = FUN_004ab0c0();
      if (iVar5 < 0x61) {
        local_28 = (char **)0x0;
        local_2c = local_24;
        uStack_30 = (int *)0x1;
        uStack_34._0_2_ = 0xc5b6;
        uStack_34._2_2_ = 0x6f;
        uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x35c));
        uStack_34._0_2_ = 0xc5cc;
        uStack_34._2_2_ = 0x6f;
        FUN_00485ebc(*(undefined4 *)(*(int *)PTR_DAT_007e6890 + 0x368),uVar6,0);
      }
      else {
        local_28 = (char **)0x0;
        local_2c = (int *)0x6fc57b;
        local_2c = (int *)FUN_0072b5c4(param_1,local_24);
        uStack_30 = (int *)0x1;
        uStack_34._0_2_ = 0xc58c;
        uStack_34._2_2_ = 0x6f;
        uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x35c));
        uStack_34._0_2_ = 0xc59e;
        uStack_34._2_2_ = 0x6f;
        FUN_00485ebc(*(undefined4 *)(param_1 + 0x40c),uVar6,0);
      }
      *(int **)(param_1 + 0x6bc) = local_24;
      local_28 = (char **)0x6fc5dd;
      iVar5 = FUN_004ab0c0();
      if ((0x60 < iVar5) && (*(int *)(*(int *)(param_1 + 0x4e4) + 0xc) == 0)) {
        *(undefined4 *)(*(int *)(param_1 + 0x4e4) + 0xc) = 1;
        local_28 = (char **)0x6fc61f;
        FUN_006fcebc(param_1,*(undefined4 *)(param_1 + 0x4e4),8);
        local_28 = (char **)0x6fc635;
        FUN_006fcebc(param_1,*(undefined4 *)(param_1 + 0x4e8),8);
        local_28 = (char **)0x6fc64b;
        FUN_006fcebc(param_1,*(undefined4 *)(param_1 + 0x520),8);
        local_28 = (char **)0x6fc661;
        FUN_006fcebc(param_1,*(undefined4 *)(param_1 + 0x51c),8);
        local_28 = (char **)0x6fc677;
        FUN_006fcebc(param_1,*(undefined4 *)(param_1 + 0x5ac),0xc);
        local_28 = (char **)0x6fc68d;
        FUN_006fcebc(param_1,*(undefined4 *)(param_1 + 0x5a8),0xc);
        local_28 = (char **)0x6fc69b;
        FUN_00443f90(*(undefined4 *)(param_1 + 0x488));
        local_28 = (char **)0x6fc6a0;
        FUN_004ab138();
        local_28 = (char **)0x6fc6ae;
        FUN_00443f90(*(undefined4 *)(param_1 + 0x5cc));
        local_28 = (char **)0x6fc6b3;
        FUN_004ab138();
        local_28 = (char **)0x6fc6c1;
        FUN_00443f90(*(undefined4 *)(param_1 + 0x560));
        local_28 = (char **)0x6fc6c6;
        FUN_004ab138();
        local_28 = (char **)0x6fc6d4;
        FUN_00443f90(*(undefined4 *)(param_1 + 0x434));
        local_28 = (char **)0x6fc6d9;
        FUN_004ab138();
        local_28 = (char **)0x6fc6e7;
        FUN_00443f90(*(undefined4 *)(param_1 + 0x444));
        local_28 = (char **)0x6fc6ec;
        FUN_004ab138();
        local_28 = (char **)0x6fc6fa;
        FUN_00443f90(*(undefined4 *)(param_1 + 0x618));
        local_28 = (char **)0x6fc6ff;
        FUN_004ab138();
      }
    }
    local_28 = (char **)0x6fc707;
    FUN_00405278(&local_2c);
    local_c = &DAT_00beffbe;
    local_28 = (char **)0x6fc716;
    local_28 = (char **)FUN_007d0294(local_1c);
    local_2c = (int *)0x6fc71f;
    uVar6 = FUN_007d0274(local_1c);
    ppcVar3 = local_28;
    local_28 = (char **)0x6fc72a;
    uVar6 = FUN_007cef34(iVar8,uVar6,ppcVar3);
    switch(uVar6) {
    case 0:
      local_28 = (char **)0x6fc7e0;
      FUN_005c923c(3,&local_e04);
      local_28 = (char **)0x6fc7f4;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x378),local_e04);
      local_24 = (int *)0x6;
      local_28 = (char **)0x6fc808;
      FUN_005c923c(0x27d,&local_2c);
      local_c = &DAT_004246ff;
      break;
    case 1:
      local_28 = (char **)0x6fc824;
      FUN_005c923c(0x27c,&local_e08);
      local_28 = (char **)0x6fc838;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x378),local_e08);
      local_24 = (int *)0x6;
      local_28 = (char **)0x6fc84c;
      FUN_005c923c(0x27d,&local_2c);
      local_c = &DAT_004246ff;
      break;
    case 2:
      local_28 = (char **)0x6fc868;
      FUN_005c923c(0x78,&local_e0c);
      local_28 = (char **)0x6fc87c;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x378),local_e0c);
      local_24 = (int *)0x6;
      local_28 = (char **)0x6fc890;
      FUN_005c923c(0x27d,&local_2c);
      local_c = &DAT_004246ff;
      break;
    case 3:
      local_28 = (char **)0x6fc8ac;
      FUN_005c923c(0x77,&local_e10);
      local_28 = (char **)0x6fc8c0;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x378),local_e10);
      local_24 = (int *)0xb;
      local_28 = (char **)0x6fc8d4;
      FUN_005c923c(0x7a,&local_2c);
      local_c = &DAT_00befffa;
      break;
    case 4:
      local_28 = (char **)0x6fc8f0;
      FUN_005c923c(0x76,&local_e14);
      local_28 = (char **)0x6fc904;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x378),local_e14);
      local_24 = (int *)0x5;
      local_28 = (char **)0x6fc918;
      FUN_005c923c(0x1b2,&local_2c);
      break;
    case 5:
      local_28 = (char **)0x6fc92d;
      FUN_005c923c(0x75,&local_e18);
      local_28 = (char **)0x6fc941;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x378),local_e18);
      local_24 = (int *)0x5;
      local_28 = (char **)0x6fc955;
      FUN_005c923c(0x1b2,&local_2c);
      break;
    case 6:
      local_28 = (char **)0x6fc96a;
      FUN_005c923c(0x74,&local_e1c);
      local_28 = (char **)0x6fc97e;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x378),local_e1c);
      local_24 = (int *)0x5;
      local_28 = (char **)0x6fc992;
      FUN_005c923c(0x79,&local_2c);
      if (((iVar8 < 100) && (PTR_DAT_007e61a4[(int)local_1c * 0x110] != '\0')) &&
         (((byte)PTR_DAT_007e61a4[(int)local_1c * 0x110] < 100 &&
          ((0 < *(int *)(PTR_DAT_007e61a4 + (int)local_1c * 0x110 + 8) ||
           (0 < *(int *)(PTR_DAT_007e61a4 + (int)local_1c * 0x110 + 4))))))) {
        local_28 = (char **)0x6fc9e7;
        FUN_005c923c(0x1b2,&local_2c);
      }
      break;
    case 0xffffffff:
      local_28 = (char **)0x6fc76b;
      FUN_005c923c(0x9d,&local_df8);
      local_28 = (char **)0x6fc77f;
      FUN_004781f8(*(undefined4 *)(param_1 + 0x378),local_df8);
      local_24 = (int *)0xe;
      local_28 = (char **)0x6fc796;
      FUN_005c923c(0x26e,&local_dfc);
      local_28 = (char **)local_dfc;
      local_2c = (int *)&DAT_006fce70;
      uStack_30 = (int *)0x6fc7b1;
      FUN_005c923c(0x26f,&local_e00);
      uStack_30 = (int *)local_e00;
      uStack_34._0_2_ = 0xc7c4;
      uStack_34._2_2_ = 0x6f;
      FUN_00405608(&local_2c,3);
      local_c = &DAT_00eaeaea;
    }
    local_28 = (char **)0x6fc9f7;
    uVar6 = FUN_004543f8(*(undefined4 *)(param_1 + 0x2f8),0);
    local_28 = (char **)0x6fc9ff;
    FUN_00453b2c(uVar6,local_24);
    if (*(int **)(param_1 + 0x6c0) != local_24) {
      local_28 = *(char ***)(*(int *)(param_1 + 0x370) + 0x4c);
      local_2c = local_d18;
      uStack_30 = (int *)0x6fca3a;
      FUN_0041d2dc(0,0,*(undefined4 *)(*(int *)(param_1 + 0x370) + 0x48));
      local_28 = (char **)local_d18;
      local_2c = (int *)0x6fca4f;
      uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x370));
      ppcVar3 = local_28;
      local_28 = (char **)0x6fca55;
      FUN_0042c92c(uVar6,ppcVar3);
      local_28 = (char **)0x6fca5a;
      iVar8 = FUN_004ab0c0();
      if (iVar8 < 0x61) {
        local_28 = (char **)0x0;
        local_2c = local_24;
        uStack_30 = (int *)0x1;
        uStack_34._0_2_ = 0xcaa7;
        uStack_34._2_2_ = 0x6f;
        uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x370));
        uStack_34._0_2_ = 0xcabd;
        uStack_34._2_2_ = 0x6f;
        FUN_00485ebc(*(undefined4 *)(*(int *)PTR_DAT_007e6890 + 0x368),uVar6,0);
      }
      else {
        local_28 = (char **)0x0;
        local_2c = (int *)0x6fca6c;
        local_2c = (int *)FUN_0072b5c4(param_1,local_24);
        uStack_30 = (int *)0x1;
        uStack_34._0_2_ = 0xca7d;
        uStack_34._2_2_ = 0x6f;
        uVar6 = FUN_0043e548(*(undefined4 *)(param_1 + 0x370));
        uStack_34._0_2_ = 0xca8f;
        uStack_34._2_2_ = 0x6f;
        FUN_00485ebc(*(undefined4 *)(param_1 + 0x40c),uVar6,0);
      }
      *(int **)(param_1 + 0x6c0) = local_24;
    }
    local_28 = (char **)0x6fcace;
    cVar4 = FUN_004c7688();
    if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
      local_28 = (char **)0x6fcaf1;
      FUN_004c67f8("HardDiskSentinelService: -- Overview OK --",*(undefined4 *)PTR_DAT_007e5e04,
                   0xffffffff);
    }
    local_48 = *(int **)(param_1 + 0x41c);
    local_28 = (char **)0x6fcb07;
    FUN_0046d9a0(local_48,0);
    local_28 = (char **)0x6fcb12;
    FUN_00478368(local_48,local_c);
    local_28 = (char **)0x6fcb22;
    FUN_0042bc80(local_48[0x1a],"Arial");
    local_d4c = *(int *)(*(int *)PTR_DAT_007e6a04 + 0x40) * 0xc;
    local_28 = (char **)0x6fcb49;
    iVar8 = FUN_00402d64();
    local_28 = (char **)0x6fcb58;
    FUN_0042bc40(local_48[0x1a],-iVar8);
    local_28 = (char **)0x6fcb66;
    FUN_0041fcac(local_48[0x92]);
    local_28 = (char **)0x6fcb77;
    FUN_0042bd24(local_48[0x1a],extraout_EDX_00 & 0xffffff00);
    if (local_c == &DAT_004246ff) {
      local_28 = (char **)0x6fcb90;
      FUN_0042ba58(local_48[0x1a],0xffffff);
    }
    else {
      local_28 = (char **)0x6fcb9f;
      FUN_0042ba58(local_48[0x1a],0);
    }
    local_28 = (char **)0x6fcbad;
    (**(code **)(*(int *)local_48[0x92] + 0x44))();
    local_28 = (char **)0x6fcbc4;
    FUN_007c8124(local_1c,local_cea,local_48[0x92]);
    if (*(int *)PTR_DAT_007e6a50 != 2) {
      local_28 = (char **)0x0;
      local_2c = (int *)0x6fcbe2;
      FUN_0049e388(&local_2c,&DAT_006fce70,&DAT_006fceb4);
    }
    local_28 = (char **)0x6fcbf2;
    (**(code **)(*(int *)local_48[0x92] + 0x38))((int *)local_48[0x92],0);
    local_28 = (char **)0x6fcbfd;
    uVar6 = (**(code **)(*local_48 + 0xd0))();
    local_28 = (char **)0x6fcc11;
    (**(code **)(*(int *)local_48[0x92] + 0x38))((int *)local_48[0x92],local_2c);
    local_28 = (char **)0x6fcc1f;
    (**(code **)(*local_48 + 0xdc))(local_48,uVar6);
    local_28 = (char **)0x6fcc2f;
    (**(code **)(*local_48 + 0xd8))(local_48,1000);
    local_28 = (char **)0x6fcc43;
    FUN_00456794(local_48[0x8d],1);
    local_28 = (char **)0x6fcc50;
    (**(code **)(*local_48 + 0xd8))(local_48,0);
    local_28 = (char **)0x6fcc5d;
    (**(code **)(*local_48 + 0xdc))(local_48,0);
    local_28 = (char **)0x6fcc6b;
    FUN_0041fd68(local_48[0x92]);
    local_28 = (char **)0x6fcc75;
    FUN_0046d9a0(local_48,1);
    local_28 = (char **)0x6fcc7d;
    FUN_00726180(param_1);
    local_28 = (char **)0x6fcc85;
    FUN_00729970(param_1);
  }
LAB_006fcc85:
  puVar2 = local_1c;
  *in_FS_OFFSET = (int)local_24;
  local_1c = &LAB_006fccff;
  uStack_20 = (undefined1 *)0x6fcca2;
  FUN_0040529c(&local_e1c,0x25,puVar2);
  uStack_20 = (undefined1 *)0x6fccb2;
  FUN_0040529c(&local_d80,3);
  uStack_20 = (undefined1 *)0x6fccc2;
  FUN_0040529c(&local_d68,7);
  uStack_20 = (undefined1 *)0x6fccd2;
  FUN_0040529c(&local_d48,0xc);
  uStack_20 = (undefined1 *)0x6fcce2;
  FUN_0040529c(&local_d08,7);
  uStack_20 = (undefined1 *)0x6fccea;
  FUN_00405278(&local_40);
  uStack_20 = (undefined1 *)0x6fccf7;
  FUN_0040529c(&local_2c,2);
  return;
}


