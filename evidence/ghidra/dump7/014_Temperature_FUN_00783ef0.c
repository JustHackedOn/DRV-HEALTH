// function: FUN_00783ef0 @ 00783ef0
// reason: Temperature
// signature: undefined FUN_00783ef0()

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00783ef0(undefined4 *param_1,undefined4 param_2)

{
  longlong lVar1;
  undefined1 **ppuVar2;
  char *pcVar3;
  char cVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  LCID LVar7;
  LPCSTR lpText;
  int iVar8;
  undefined1 *puVar9;
  int iVar10;
  uint extraout_EDX;
  undefined4 *puVar11;
  undefined *unaff_EDI;
  undefined4 *puVar12;
  int *in_FS_OFFSET;
  undefined1 uVar13;
  bool bVar14;
  undefined1 uVar15;
  byte bVar16;
  float10 in_ST0;
  float10 fVar17;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  undefined4 local_1098 [2];
  undefined *local_1090;
  undefined4 local_108c;
  undefined4 local_1088;
  undefined4 local_1084;
  undefined4 local_1080;
  undefined4 local_107c;
  undefined4 local_1078;
  int local_1074;
  undefined4 local_1070;
  int local_106c [2];
  undefined4 local_1064;
  undefined4 local_1060;
  undefined4 local_105c;
  undefined *local_1058;
  char *local_1054;
  undefined4 local_1050;
  undefined4 local_104c;
  undefined4 local_1048;
  undefined4 local_1044;
  undefined4 local_1040;
  undefined4 local_103c;
  undefined4 local_1038;
  undefined4 local_1034;
  undefined4 local_1030;
  undefined4 local_102c;
  undefined4 local_1028;
  undefined4 local_1024;
  undefined4 local_1020;
  undefined4 local_101c;
  undefined4 local_1018;
  undefined4 local_1014;
  undefined4 local_1010 [3];
  char *local_1004;
  undefined *local_1000;
  undefined4 local_ffc;
  undefined4 local_ff8;
  undefined1 local_ff4 [156];
  undefined1 local_f58 [152];
  undefined *local_ec0;
  undefined *local_ebc;
  undefined *local_eb8;
  undefined4 local_eb4;
  undefined4 local_eb0;
  undefined1 local_eac [132];
  undefined4 local_e28;
  undefined4 local_e24;
  undefined1 local_e20 [12];
  undefined4 local_e14;
  undefined1 local_e10 [4];
  undefined4 local_e0c;
  undefined4 local_e08;
  undefined4 local_e04;
  undefined4 local_e00;
  undefined4 local_dfc;
  undefined4 local_df8;
  undefined4 local_df4;
  int local_df0;
  undefined4 local_dec;
  undefined4 local_de8;
  undefined4 local_de4;
  undefined4 local_de0;
  undefined4 local_ddc;
  undefined4 local_dd8;
  undefined4 local_dd4;
  int local_dd0;
  undefined4 local_dcc;
  undefined4 local_dc8;
  undefined4 local_dc4;
  undefined4 local_dc0;
  undefined4 local_dbc;
  undefined4 local_db8;
  undefined4 local_db4;
  undefined4 local_db0;
  undefined4 local_dac;
  undefined4 local_da8;
  undefined4 local_da4;
  undefined4 local_da0;
  undefined4 local_d9c;
  undefined4 local_d98;
  undefined4 *local_d94;
  undefined4 local_d90;
  undefined1 local_d8c [28];
  undefined4 local_d70;
  undefined4 local_d6c;
  undefined4 local_d68;
  undefined4 local_d62 [32];
  undefined1 local_ce2 [3094];
  undefined4 uStackY_cc;
  undefined *puStackY_c8;
  char *pcStackY_c4;
  undefined *puStackY_c0;
  char *pcStackY_bc;
  undefined *puStackY_b8;
  undefined *puStackY_b4;
  undefined1 **ppuStackY_b0;
  LPCSTR lpCaption;
  undefined1 *puVar18;
  undefined1 *puVar19;
  undefined1 *puVar20;
  UINT uType;
  undefined1 **ppuStack_8c;
  undefined4 *puStack_88;
  undefined4 *puStack_84;
  undefined1 *puStack_80;
  undefined1 *puStack_7c;
  int iStack_64;
  undefined1 **ppuStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined1 **ppuStack_50;
  undefined1 **ppuStack_4c;
  undefined1 **ppuStack_48;
  undefined4 *puStack_44;
  undefined4 local_40;
  undefined1 **ppuStack_3c;
  undefined1 **local_38;
  char *pcStack_34;
  undefined1 *puStack_30;
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  int local_10;
  int local_c;
  
  bVar16 = 0;
  local_20 = &stack0xfffffffc;
  local_2c = (undefined4 *)&stack0xfffffffc;
  puVar20 = &stack0xfffffffc;
  puVar9 = &stack0xfffffffc;
  puVar18 = &stack0xfffffffc;
  puVar19 = &stack0xfffffffc;
  iVar10 = 0x212;
  do {
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  local_24 = &LAB_00785f1d;
  local_28 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_28;
  uVar13 = 1;
  puStack_30 = &LAB_0078404b;
  pcStack_34 = (char *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&pcStack_34;
  local_38 = &local_20;
  ppuStack_3c = (undefined1 **)0x783f3c;
  local_40 = param_2;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"StatusWinAlwaysOnTop",1);
  ppuStack_3c = (undefined1 **)0x783f49;
  FUN_00405694(local_20,&DAT_00785f54);
  if ((bool)uVar13) {
    DAT_007e54a4 = 0;
    ppuStack_3c = (undefined1 **)0x783f60;
    FUN_00492770(param_1,extraout_EDX & 0xffffff00);
    DAT_007e54a8 = 0;
  }
  ppuStack_3c = (undefined1 **)0x783f6f;
  FUN_00405278(&local_20);
  ppuStack_3c = (undefined1 **)0x783f79;
  cVar4 = FUN_0049d6e0("/WDRESTART");
  if (cVar4 != '\0') {
    ppuStack_3c = (undefined1 **)0x783f8a;
    FUN_00405310(&local_20," (restarted)");
  }
  ppuStack_3c = (undefined1 **)0x783f97;
  FUN_004a2b28(0,&local_d6c);
  ppuStack_3c = (undefined1 **)0x783fad;
  FUN_0049d238(local_d6c,"log.txt",&local_d68);
  ppuStack_3c = (undefined1 **)local_d68;
  local_40 = 0x783fc4;
  FUN_004032b0(local_d8c,"\tSTARTING ");
  local_40 = 0x783fd6;
  FUN_00403280(local_d8c,&DAT_007e561c,0x18);
  local_40 = 0x783fe7;
  FUN_004054ec(&local_d70,local_d8c);
  local_40 = 0x783ff5;
  FUN_00405550(&local_d70,local_20);
  ppuVar2 = ppuStack_3c;
  uVar13 = 0;
  ppuStack_3c = (undefined1 **)0x784004;
  FUN_004c67f8(local_d70,ppuVar2);
  ppuStack_3c = (undefined1 **)0x784013;
  FUN_004052cc(PTR_PTR_007e622c,"Hard Disk Sentinel");
  ppuStack_3c = &local_20;
  local_40 = 0x78402a;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"MinimizeToTaskBar",1);
  local_40 = 0x784037;
  FUN_00405694(local_20,&DAT_00785fe0);
  pcVar3 = pcStack_34;
  if ((bool)uVar13) {
    *PTR_DAT_007e65c8 = 1;
  }
  *in_FS_OFFSET = (int)ppuStack_3c;
  param_1[0xeb] = 0;
  param_1[0xec] = 0;
  param_1[0xed] = 0;
  pcStack_34 = (char *)0x784076;
  cVar4 = FUN_004c7688(param_1,0,pcVar3);
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    pcStack_34 = (char *)0x784099;
    FUN_004c67f8("HardDiskSentinelService: -- F1.1 OK --",*(undefined4 *)PTR_DAT_007e5e04,0xffffffff
                );
  }
  pcStack_34 = (char *)0x7840a3;
  FUN_004c6aec(" F1.1 OK");
  pcStack_34 = (char *)0x7840a8;
  cVar4 = FUN_004c7688();
  if (cVar4 != '\0') {
    pcStack_34 = "h0`x";
    FUN_007d5040();
  }
  pcStack_34 = " F1.1b OK ";
  local_38 = (undefined1 **)0x7840c8;
  FUN_007cf290(*PTR_DAT_007e63dc,&local_d94);
  local_38 = (undefined1 **)local_d94;
  ppuStack_3c = (undefined1 **)&DAT_00786044;
  local_40 = *(undefined4 *)(PTR_DAT_007e5afc + 4);
  puStack_44 = *(undefined4 **)PTR_DAT_007e5afc;
  ppuStack_48 = (undefined1 **)0x7840e8;
  FUN_0040a940(&local_d98);
  local_40 = local_d98;
  puStack_44 = (undefined4 *)0x7840fe;
  FUN_00405608(&local_d90,4);
  puStack_44 = (undefined4 *)0x784109;
  FUN_004c6aec(local_d90);
  puStack_44 = (undefined4 *)0x784113;
  cVar4 = FUN_007d4f5c(PTR_DAT_007e5d10);
  uVar13 = cVar4 == '\0';
  if (!(bool)uVar13) {
    puStack_44 = *(undefined4 **)(PTR_DAT_007e5d10 + 4);
    ppuStack_48 = *(undefined1 ***)PTR_DAT_007e5d10;
    ppuStack_4c = (undefined1 **)0x78412c;
    FUN_0040a940(&local_da0);
    puStack_44 = (undefined4 *)0x784142;
    FUN_00405594(&local_d9c," F1.1c SpinDown ",local_da0);
    puStack_44 = (undefined4 *)0x78414d;
    FUN_004c6aec(local_d9c);
  }
  puStack_44 = &local_da4;
  ppuStack_48 = (undefined1 **)0x784167;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"DisableSpinDown",1);
  ppuStack_48 = (undefined1 **)0x784177;
  FUN_004052cc(&DAT_007e5558,local_da4);
  ppuStack_48 = &local_20;
  ppuStack_4c = (undefined1 **)0x78418e;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"DisableVersionDisplay",1);
  ppuStack_4c = (undefined1 **)0x78419b;
  FUN_00405694(local_20,&DAT_00785fe0);
  if ((bool)uVar13) {
    DAT_007e5524 = 0;
  }
  ppuStack_4c = &local_20;
  ppuStack_50 = (undefined1 **)0x7841bb;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"DetectPerf",1);
  ppuStack_50 = (undefined1 **)0x7841c8;
  FUN_00405694(local_20,&DAT_00785f54);
  if ((bool)uVar13) {
    *PTR_DAT_007e6344 = 0;
  }
  ppuStack_50 = &local_20;
  puStack_54 = (undefined1 *)0x7841e9;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"DisableTrayFontChange",1);
  puStack_54 = (undefined1 *)0x7841f6;
  FUN_00405694(local_20,&DAT_00785fe0);
  if ((bool)uVar13) {
    DAT_007e5538 = 1;
  }
  puStack_58 = &LAB_00784277;
  ppuStack_5c = (undefined1 **)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&ppuStack_5c;
  puStack_54 = &stack0xfffffffc;
  cVar4 = FUN_0049d6e0("/FIRSTRUN");
  if (cVar4 != '\0') {
    iStack_64 = 0x784232;
    FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"DisablePerfCacheClear",1);
    uVar13 = 0;
    if (local_20 == (undefined1 *)0x0) {
      FUN_004c31a4(&local_da8);
      iStack_64 = 0x784253;
      FUN_00405694(local_da8,&DAT_0078610c);
      if (!(bool)uVar13) {
        iStack_64 = 1;
        FUN_0049edc8(*(undefined4 *)PTR_PTR_007e5b20,"DisablePerfCacheClear",&DAT_00785fe0);
      }
    }
  }
  *in_FS_OFFSET = iStack_64;
  ppuStack_5c = &local_20;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"TemperatureSymbol",1);
  if (((local_20 != (undefined1 *)0x0) && (iVar10 = FUN_0040a9fc(local_20,0xffffffff), -1 < iVar10))
     && (iVar10 < 0x10000)) {
    FUN_00405460(PTR_PTR_007e64c8,iVar10);
  }
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"OldTrayIcon",1);
  if ((local_20 != (undefined1 *)0x0) && (iVar10 = FUN_0040a9fc(local_20,0xffffffff), iVar10 == 1))
  {
    DAT_007e5434 = '\0';
  }
  cVar4 = FUN_0049d6e0("/OLDTRAYICON");
  if (cVar4 != '\0') {
    DAT_007e5434 = '\0';
  }
  cVar4 = FUN_0049d6e0("/TRAYDEBUG");
  if (cVar4 != '\0') {
    *PTR_DAT_007e6094 = 1;
  }
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"ARCTimeOut",1);
  if ((local_20 != (undefined1 *)0x0) && (iVar10 = FUN_0040a9fc(local_20,0xffffffff), -1 < iVar10))
  {
    *(int *)PTR_DAT_007e6360 = iVar10;
  }
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"HideSerialInMainWindow",1);
  if ((local_20 != (undefined1 *)0x0) && (iVar10 = FUN_0040a9fc(local_20,0xffffffff), iVar10 == 1))
  {
    DAT_007e5650 = 1;
  }
  FUN_004c6aec(" F1.1.1 OK");
  FUN_005d41c4("HDSentinel.cus");
  FUN_004c6aec(" F1.1.2 OK");
  FUN_005cacbc();
  FUN_0079b554(param_1);
  FUN_00402bf8(0,&local_dac);
  FUN_004a7a54(&DAT_007861e8,local_dac,1);
  puVar5 = (undefined1 *)FUN_00402b98();
  if (0 < (int)puVar5) {
    local_c = 1;
    local_24 = puVar5;
    do {
      FUN_00402bf8(local_c,&local_20);
      FUN_0040a110(local_20,&local_db4);
      uVar6 = local_db4;
      iVar10 = FUN_00405548(local_20);
      uVar13 = iVar10 + -3 == 0;
      FUN_004057a8(uVar6,iVar10 + -3,4);
      FUN_00405694(local_db0,&DAT_007861f4);
      if ((bool)uVar13) {
        FUN_007d2988(local_20);
      }
      local_c = local_c + 1;
      local_24 = local_24 + -1;
    } while (local_24 != (undefined1 *)0x0);
  }
  cVar4 = FUN_004c7688();
  uVar13 = cVar4 == '\0';
  if ((!(bool)uVar13) && (uVar13 = *PTR_DAT_007e5a7c == '\0', !(bool)uVar13)) {
    uVar13 = 0;
    FUN_004c67f8("HardDiskSentinelService: -- F1.2 OK --",*(undefined4 *)PTR_DAT_007e5e04);
  }
  FUN_004c6aec(" F1.2 OK");
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"TrayIconLog",1);
  FUN_00405694(local_20,&DAT_00785fe0);
  if ((bool)uVar13) {
    *PTR_DAT_007e5cd0 = 1;
  }
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"CustomIconFont",1);
  cVar4 = FUN_004c3118();
  if (cVar4 == '\0') {
    iVar10 = FUN_00405548(local_20);
    if (1 < iVar10) {
      FUN_004052cc(&PTR_s_MS_Sans_Serif_007e5530,local_20);
    }
  }
  else {
    bVar14 = local_20 == (undefined1 *)0x0;
    if (bVar14) {
      FUN_004052cc(&PTR_s_MS_Sans_Serif_007e5530,PTR_s_Segoe_UI_007e5534);
    }
    else {
      FUN_00405694(local_20,&DAT_00785f54);
      if (!bVar14) {
        FUN_004052cc(&PTR_s_MS_Sans_Serif_007e5530,local_20);
      }
    }
  }
  cVar4 = FUN_0049d6e0("/RAMUSAGE");
  uVar13 = cVar4 == '\0';
  if ((bool)uVar13) {
    FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"RamDebug",1);
    FUN_00405694(local_db8,&DAT_00785fe0);
    if (!(bool)uVar13) {
      DAT_007e553c = 0;
      goto LAB_0078456d;
    }
  }
  DAT_007e553c = 1;
LAB_0078456d:
  FUN_004c6aec(" F1.2.1 OK");
  FUN_007d0d3c();
  puStack_7c = (undefined1 *)0x78458b;
  DAT_012453c0 = (undefined1 *)RegisterWindowMessageA("TaskbarCreated");
  if (*PTR_DAT_007e5cd0 != '\0') {
    puStack_80 = (undefined1 *)0x7845ae;
    puStack_7c = DAT_012453c0;
    FUN_0040a940(&local_dc0);
    FUN_00405594(&local_dbc,"TaskBarCreated: ",local_dc0);
    FUN_005c634c(local_dbc);
  }
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.3 OK --",*(undefined4 *)PTR_DAT_007e5e04,0xffffffff
                );
  }
  FUN_004c6aec(" F1.3 OK");
  param_1[0xee] = 0;
  cVar4 = FUN_004c3118();
  if (cVar4 != '\0') {
    puStack_7c = &LAB_0078463c;
    puStack_80 = (undefined1 *)*in_FS_OFFSET;
    *in_FS_OFFSET = (int)&puStack_80;
    puStack_84 = (undefined4 *)0x784632;
    FUN_00650920(&PTR_FUN_006506e4,1,param_1);
    *in_FS_OFFSET = (int)puStack_80;
  }
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.4 OK --",*(undefined4 *)PTR_DAT_007e5e04,0xffffffff
                );
  }
  FUN_004c6aec(" F1.4 OK");
  *(undefined4 *)PTR_DAT_007e66e8 = 0;
  uVar13 = 1;
  param_1[0xef] = 0;
  puStack_7c = (undefined1 *)0x7846a6;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"DisableSCSI",1);
  puStack_7c = (undefined1 *)0x7846b6;
  FUN_00405694(local_dc4,&DAT_00785fe0);
  if ((bool)uVar13) {
    *PTR_DAT_007e672c = 0;
    *(undefined4 *)PTR_DAT_007e6230 = 0x14;
  }
  puStack_80 = &LAB_0078475f;
  puStack_84 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_84;
  puStack_88 = (undefined4 *)0x7846e4;
  puStack_7c = &stack0xfffffffc;
  FUN_004a2c8c(&local_dc8);
  puStack_88 = (undefined4 *)0x7846f4;
  FUN_00405550(&local_dc8,&DAT_00786378);
  puStack_88 = (undefined4 *)0x784706;
  local_28 = (undefined4 *)FUN_0044494c(&PTR_FUN_004448e8,1,local_dc8);
  puStack_88 = (undefined4 *)&DAT_00786388;
  ppuStack_8c = &local_20;
  (**(code **)*local_28)(local_28,&DAT_007863ac,"DisableUSBSCSI");
  FUN_0040a110(local_20,&local_dcc);
  iVar10 = FUN_0040588c(&DAT_00786388,local_dcc);
  if (iVar10 == 0) {
    *PTR_DAT_007e672c = 0;
  }
  FUN_00404448(local_28);
  puVar11 = puStack_84;
  *in_FS_OFFSET = (int)ppuStack_8c;
  puStack_84 = (undefined4 *)0x78476e;
  cVar4 = FUN_004c7688(0,ppuStack_8c,puVar11);
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    puStack_84 = (undefined4 *)0x784791;
    FUN_004c67f8("HardDiskSentinelService: -- F1.5 OK --",*(undefined4 *)PTR_DAT_007e5e04,0xffffffff
                );
  }
  puStack_84 = (undefined4 *)0x78479b;
  FUN_004c6aec(" F1.5 OK");
  puStack_84 = (undefined4 *)0x7847ab;
  iVar10 = FUN_0043e548(*(undefined4 *)(DAT_012791e4 + 0x318));
  puStack_84 = (undefined4 *)0x7847b8;
  FUN_0042c24c(*(undefined4 *)(iVar10 + 0x14),0x8000);
  puStack_84 = (undefined4 *)0x7847c8;
  iVar10 = FUN_0043e548(*(undefined4 *)(DAT_012791e4 + 0x318));
  puStack_84 = (undefined4 *)0x7847d0;
  puStack_84 = (undefined4 *)FUN_0042c244(*(undefined4 *)(iVar10 + 0x14));
  puStack_88 = (undefined4 *)0x7847e1;
  iVar10 = FUN_0043e548(*(undefined4 *)(DAT_012791e4 + 0x318));
  puVar11 = puStack_84;
  puStack_84 = (undefined4 *)0x7847ea;
  FUN_0042bf44(*(undefined4 *)(iVar10 + 0x10),puVar11);
  puStack_84 = *(undefined4 **)(*(int *)(DAT_012791e4 + 0x318) + 0x48);
  puStack_88 = *(undefined4 **)(*(int *)(DAT_012791e4 + 0x318) + 0x4c);
  ppuStack_8c = (undefined1 **)0x784818;
  uVar6 = FUN_0043e548(*(undefined4 *)(DAT_012791e4 + 0x318));
  ppuStack_8c = (undefined1 **)0x784821;
  FUN_0042caf8(uVar6,0,0);
  puStack_84 = (undefined4 *)0x784831;
  iVar10 = FUN_0043e548(*(undefined4 *)(DAT_012791e4 + 0x378));
  puStack_84 = (undefined4 *)0x78483e;
  FUN_0042c24c(*(undefined4 *)(iVar10 + 0x14),0x8000);
  puStack_84 = (undefined4 *)0x78484e;
  iVar10 = FUN_0043e548(*(undefined4 *)(DAT_012791e4 + 0x378));
  puStack_84 = (undefined4 *)0x784856;
  puStack_84 = (undefined4 *)FUN_0042c244(*(undefined4 *)(iVar10 + 0x14));
  puStack_88 = (undefined4 *)0x784867;
  iVar10 = FUN_0043e548(*(undefined4 *)(DAT_012791e4 + 0x378));
  puVar11 = puStack_84;
  puStack_84 = (undefined4 *)0x784870;
  FUN_0042bf44(*(undefined4 *)(iVar10 + 0x10),puVar11);
  puStack_84 = *(undefined4 **)(*(int *)(DAT_012791e4 + 0x378) + 0x48);
  puStack_88 = *(undefined4 **)(*(int *)(DAT_012791e4 + 0x378) + 0x4c);
  ppuStack_8c = (undefined1 **)0x78489e;
  uVar6 = FUN_0043e548(*(undefined4 *)(DAT_012791e4 + 0x378));
  ppuStack_8c = (undefined1 **)0x7848a7;
  FUN_0042caf8(uVar6,0,0);
  puStack_84 = (undefined4 *)0x7848ac;
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    puStack_84 = (undefined4 *)0x7848cf;
    FUN_004c67f8("HardDiskSentinelService: -- F1.6 OK --",*(undefined4 *)PTR_DAT_007e5e04,0xffffffff
                );
  }
  puStack_84 = (undefined4 *)0x7848d9;
  FUN_004c6aec(" F1.6 OK");
  puStack_88 = (undefined4 *)&LAB_00784904;
  ppuStack_8c = (undefined1 **)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&ppuStack_8c;
  puStack_84 = (undefined4 *)&stack0xfffffffc;
  uVar6 = FUN_005c96c0();
  FUN_004aa160(*(undefined4 *)PTR_DAT_007e66e8,uVar6);
  puVar11 = puStack_84;
  *in_FS_OFFSET = (int)ppuStack_8c;
  lVar1 = (longlong)*(int *)(*(int *)PTR_DAT_007e6a04 + 0x40) * (longlong)DAT_007e5648;
  local_dd0 = (int)lVar1;
  fVar17 = (float10)local_dd0 / (float10)96.0;
  puStack_84 = (undefined4 *)0x784935;
  DAT_007e5648 = FUN_00402d64(local_dd0,(int)((ulonglong)lVar1 >> 0x20),puVar11);
  iVar10 = *(int *)PTR_DAT_007e6464;
  *(undefined4 **)(iVar10 + 0xd4) = param_1;
  *(undefined1 **)(iVar10 + 0xd0) = &LAB_0077a5e0;
  puStack_84 = (undefined4 *)0x784959;
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    puStack_84 = (undefined4 *)0x78497c;
    FUN_004c67f8("HardDiskSentinelService: -- F1.7 OK --",*(undefined4 *)PTR_DAT_007e5e04,0xffffffff
                );
  }
  puStack_84 = (undefined4 *)0x784986;
  FUN_004c6aec(" F1.7 OK");
  if (DAT_007e5540 == '\0') {
    puStack_84 = (undefined4 *)0x7849a0;
    FUN_004a2b28(0,&local_dd4);
    puStack_84 = (undefined4 *)0x7849b3;
    FUN_0049d238(local_dd4,"HDS_sound_flag.txt",&local_20);
    puStack_84 = (undefined4 *)0x7849bb;
    cVar4 = FUN_0040ae04(local_20);
    if (cVar4 != '\0') {
      puStack_84 = (undefined4 *)0x7849c7;
      FUN_0040b0e0(local_20);
    }
    puStack_84 = (undefined4 *)0x7849d4;
    FUN_004a2b28(0,&local_dd8);
    puStack_84 = (undefined4 *)0x7849e7;
    FUN_0049d238(local_dd8,"HDS_netsend_flag.txt",&local_20);
    puStack_84 = (undefined4 *)0x7849ef;
    cVar4 = FUN_0040ae04(local_20);
    if (cVar4 != '\0') {
      puStack_84 = (undefined4 *)0x7849fb;
      FUN_0040b0e0(local_20);
    }
    puStack_88 = (undefined4 *)&LAB_00783eb4;
    ppuStack_8c = (undefined1 **)0x784a10;
    puStack_84 = param_1;
    FUN_00498650(*(undefined4 *)PTR_DAT_007e6464);
    puStack_84 = (undefined4 *)0x784a1a;
    FUN_0040a0d8(&LAB_00783e90);
  }
  puStack_84 = (undefined4 *)0x784a1f;
  FUN_0040d438();
  puStack_84 = (undefined4 *)0x784a24;
  _DAT_012d35fc = FUN_00402d70();
  puStack_84 = (undefined4 *)0x784a2e;
  DAT_012453cc = FUN_004a75e8();
  puStack_88 = (undefined4 *)&LAB_00784a5a;
  ppuStack_8c = (undefined1 **)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&ppuStack_8c;
  puStack_84 = (undefined4 *)&stack0xfffffffc;
  LVar7 = GetThreadLocale();
  FUN_00410970(LVar7,&DAT_012453d0);
  puVar11 = puStack_84;
  *in_FS_OFFSET = (int)ppuStack_8c;
  puStack_84 = (undefined4 *)0x784a75;
  cVar4 = FUN_0049d6e0("/ICONCACHE",ppuStack_8c,puVar11);
  if (cVar4 != '\0') {
    puStack_84 = (undefined4 *)0x784a7e;
    FUN_007c5180();
  }
  DAT_01245951 = 1;
  uVar13 = 0;
  uVar15 = 1;
  DAT_012d35f4 = 0;
  puStack_84 = &local_ddc;
  puStack_88 = (undefined4 *)0x784aa6;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"LastVerUsed",1);
  puStack_88 = (undefined4 *)local_ddc;
  ppuStack_8c = (undefined1 **)0x784abd;
  FUN_004054ec(&local_de0,&DAT_007e561c);
  puVar11 = puStack_88;
  puStack_88 = (undefined4 *)0x784ac9;
  FUN_00405694(puVar11,local_de0);
  if (!(bool)uVar15) {
    puStack_88 = &local_de4;
    ppuStack_8c = (undefined1 **)0x784ae9;
    FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"LastVerUsed",1);
    ppuStack_8c = (undefined1 **)0x784af9;
    FUN_00405694(local_de4,&DAT_007864ec);
    if ((bool)uVar13 || (bool)uVar15) {
      ppuStack_8c = (undefined1 **)0x784b00;
      FUN_007cc9d8();
    }
    ppuStack_8c = (undefined1 **)0x1;
    FUN_004054ec(&local_de8,&DAT_007e561c);
    FUN_0049edc8(*(undefined4 *)PTR_PTR_007e5b20,"LastVerUsed",local_de8);
    FUN_0040d438();
    FUN_00402d70();
    FUN_0040a940(&local_dec);
    FUN_0049edc8(*(undefined4 *)PTR_PTR_007e5b20,"InstallDateCurrent",local_dec);
  }
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"InstallDate",1);
  if (local_df0 == 0) {
    FUN_0040d438();
    FUN_00402d70();
    FUN_0040a940(&local_df4);
    FUN_0049edc8(*(undefined4 *)PTR_PTR_007e5b20,"InstallDate",local_df4);
  }
  FUN_007d07e8();
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.8 OK --",*(undefined4 *)PTR_DAT_007e5e04,0xffffffff
                );
  }
  FUN_004c6aec(" F1.8 OK");
  uVar13 = DAT_007e5540 == '\0';
  if ((bool)uVar13) {
    FUN_0040d438();
    FUN_00402d70();
    FUN_005e0054();
  }
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"EnableSpecialDetect",1);
  FUN_00405694(local_20,&DAT_00785fe0);
  if ((bool)uVar13) {
    *PTR_DAT_007e6248 = 1;
  }
  local_c = 0;
  do {
    local_10 = 0;
    iVar10 = local_10;
    do {
      local_10 = iVar10;
      *(undefined2 *)(&DAT_012454a0 + local_10 * 2 + local_c * 6) = 0xffff;
      iVar10 = local_10 + 1;
    } while (local_10 + 1 != 3);
    local_c = local_c + 1;
  } while (local_c != 200);
  uVar6 = FUN_00404418(&PTR_FUN_0041c4bc,CONCAT31((int3)((uint)local_10 >> 8),1));
  *(undefined4 *)PTR_DAT_007e6434 = uVar6;
  DAT_012837a0 = 0x65;
  DAT_0128379c = 0;
  param_1[0xf3] = 0;
  param_1[0xf4] = 0;
  param_1[0xf5] = 0;
  param_1[0xf6] = 0;
  param_1[0xf8] = 0xffffffff;
  param_1[0xf9] = 0xffffffff;
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.9 OK --",*(undefined4 *)PTR_DAT_007e5e04,0xffffffff
                );
  }
  FUN_004c6aec(" F1.9 OK");
  FUN_004a2b28(0,&local_dfc);
  FUN_0049d238(local_dfc,"log.txt",&local_df8);
  FUN_004052cc(PTR_PTR_007e5cf0,local_df8);
  *PTR_DAT_007e5ea4 = 0;
  DAT_01284770 = FUN_00437cc4(&LAB_00437bc4,1);
  DAT_01283adc = FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_01283ae0 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_01283ad4 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_01283ad8 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_01283acc = FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_01283ad0 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_01283ac4 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_01283ac8 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_01283ae4 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  FUN_0040d438();
  _DAT_012791f4 = (double)(fVar17 - (float10)1.0);
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.10 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  FUN_004c6aec(" F1.10 OK");
  local_c = 0;
  do {
    FUN_00403450(&DAT_01245954 + local_c * 0x1fc,0x1fc,0);
    local_2c = (undefined4 *)(&DAT_01245954 + local_c * 0x1fc);
    uVar13 = 0;
    FUN_00403450(local_d62,0x80,0);
    *local_2c = 0x1fc;
    FUN_004c31a4(&local_e00);
    FUN_00405694(local_e00,&DAT_00786618);
    if ((bool)uVar13) {
      *local_2c = 0x1e8;
    }
    uVar6 = FUN_0047eb4c(DAT_012791e4);
    local_2c[1] = uVar6;
    local_2c[2] = local_c + 1;
    local_2c[3] = 7;
    uVar13 = 0;
    if (DAT_007e5434 != '\0') {
      puVar11 = local_2c + (uint)bVar16 * -2 + 0x7b;
      local_2c[0x7a] = DAT_007e5424;
      *puVar11 = (&DAT_007e5428)[(uint)bVar16 * -2];
      puVar11[(uint)bVar16 * -2 + 1] = (&DAT_007e542c)[(uint)bVar16 * -2 + (uint)bVar16 * -2];
      (puVar11 + (uint)bVar16 * -2 + 1)[(uint)bVar16 * -2 + 1] =
           (&DAT_007e542c + (uint)bVar16 * -2 + (uint)bVar16 * -2)[(uint)bVar16 * -2 + 1];
      *(char *)(local_2c + 0x7c) = (char)local_c;
      *(undefined1 *)((int)local_2c + 0x1f1) = 0xaa;
      FUN_004c31a4(&local_e04);
      FUN_00405694(local_e04,&DAT_00786618);
      if (!(bool)uVar13) {
        uVar13 = 0;
        local_2c[3] = local_2c[3] | 0x20;
      }
    }
    FUN_004c31a4(&local_e08);
    FUN_00405694(local_e08,&DAT_00786624);
    if (!(bool)uVar13) {
      local_2c[3] = local_2c[3] | 8;
    }
    uVar6 = FUN_00433790(*(undefined4 *)(*(int *)PTR_DAT_007e6464 + 0x98));
    local_2c[5] = uVar6;
    local_2c[4] = 0x4cc;
    FUN_005c923c(2,&local_20);
    FUN_00405550(&local_20,&DAT_00786630);
    iVar10 = FUN_00405548(local_20);
    if (0x78 < iVar10) {
      FUN_004057a8(local_20,1,0x78);
    }
    puVar5 = (undefined1 *)FUN_00405548(local_20);
    if (-1 < (int)(puVar5 + -1)) {
      iVar10 = 0;
      local_24 = puVar5;
      do {
        *(undefined1 *)((int)local_d62 + iVar10) = local_20[iVar10];
        iVar10 = iVar10 + 1;
        local_24 = local_24 + -1;
      } while (local_24 != (undefined1 *)0x0);
    }
    puVar11 = local_d62;
    puVar12 = local_2c + 6;
    for (iVar10 = 0x20; iVar10 != 0; iVar10 = iVar10 + -1) {
      *puVar12 = *puVar11;
      puVar11 = puVar11 + (uint)bVar16 * -2 + 1;
      puVar12 = puVar12 + (uint)bVar16 * -2 + 1;
    }
    *(undefined4 *)(&DAT_0127887c + local_c * 0xc) = 0xffffffff;
    local_c = local_c + 1;
  } while (local_c != 0xc9);
  local_c = 0;
  do {
    *(undefined4 *)(&DAT_01279b88 + local_c * 0x48) = 0xfffffffe;
    *(undefined4 *)(&DAT_01279b80 + local_c * 0x48) = 0xfffffffe;
    *(undefined4 *)(&DAT_01279b84 + local_c * 0x48) = 0xfffffffe;
    *(undefined4 *)(&DAT_01279b94 + local_c * 0x48) = 0;
    *(undefined4 *)(&DAT_01279b98 + local_c * 0x48) = 0xc0000000;
    *(undefined4 *)(&DAT_01279b8c + local_c * 0x48) = 100;
    *(undefined4 *)(&DAT_01279b9c + local_c * 0x48) = 100;
    FUN_00405278(&DAT_01279ba0 + local_c * 0x48);
    (&DAT_0127d401)[local_c * 0x80] = 0;
    (&DAT_0127d402)[local_c * 0x80] = 0;
    *(undefined4 *)(&DAT_0127d404 + local_c * 0x80) = 0;
    *(undefined4 *)(&DAT_0127d408 + local_c * 0x80) = 0;
    *(undefined4 *)(&DAT_0127d40c + local_c * 0x80) = 0;
    *(undefined4 *)(&DAT_0127d410 + local_c * 0x80) = 0;
    (&DAT_0127d414)[local_c * 0x80] = 0xff;
    (&DAT_0127d39c)[local_c * 0x80] = 0;
    (&DAT_012787ac)[local_c] = 0;
    *(undefined4 *)(&DAT_012837a4 + local_c * 4) = 0;
    local_c = local_c + 1;
  } while (local_c != 200);
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.11 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  FUN_004c6aec(" F1.11 OK");
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_0040ac34(*PTR_DAT_007e5e34,0,local_e10);
    FUN_00405608(&local_e0c,3);
    FUN_004c67f8(local_e0c,*(undefined4 *)PTR_DAT_007e5e04,0xffffffff);
  }
  iVar10 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&stack0xffffff58;
  FUN_004e4e64(&local_e14);
  FUN_004052cc(&DAT_007e55ac,local_e14);
  *in_FS_OFFSET = iVar10;
  cVar4 = FUN_004c7688(0,iVar10,puVar20);
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.11-2 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  FUN_004c6aec(" Detecting drives");
  iVar10 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&stack0xffffff58;
  if (DAT_007e5540 == '\0') {
    uVar13 = true;
    local_c = 0;
    puVar9 = &stack0xfffffffc;
    do {
      ppuStackY_b0 = (undefined1 **)local_e20;
      puStackY_b4 = (undefined *)0x7852e8;
      FUN_004fb578(local_c,local_ce2,1);
      ppuStackY_b0 = (undefined1 **)0x78530e;
      FUN_004029ac(PTR_DAT_007e630c + local_c * 0x83,1,4);
      FUN_004054ec(&local_e28,local_eac);
      FUN_0040a110(local_e28,&local_e24);
      FUN_00405694(local_e24,&DAT_00786748);
      if ((bool)uVar13) {
        ppuStackY_b0 = (undefined1 **)0x785359;
        FUN_0040a854(local_c,&local_eb4);
        ppuStackY_b0 = (undefined1 **)local_eb4;
        puStackY_b4 = &DAT_0078676c;
        puStackY_b8 = (undefined *)0x785372;
        FUN_005882d8(local_c,&local_eb8);
        puStackY_b8 = local_eb8;
        pcStackY_bc = " S/N: ";
        puStackY_c0 = (undefined *)0x78538b;
        FUN_00588558(local_c,&local_ebc);
        puStackY_c0 = local_ebc;
        pcStackY_c4 = " Temp: ";
        puStackY_c8 = (undefined *)0x78539e;
        uVar6 = FUN_00507708(local_c);
        puStackY_c8 = (undefined *)0x7853a9;
        FUN_0040a854(uVar6,&local_ec0);
        puStackY_c8 = local_ec0;
        uStackY_cc = 0x7853bf;
        FUN_00405608(&local_eb0,8);
        FUN_004c6aec(local_eb0);
      }
      FUN_00405278(&stack0xffffffe4);
      if (PTR_DAT_007e5b60[local_c] != '\0') {
        FUN_004032b0(local_f58,&DAT_00786790);
        FUN_00403280(local_f58,PTR_DAT_007e6558 + local_c * 0x97,0x97);
        FUN_004032b0(local_ff4,local_f58);
        FUN_00403280(local_ff4,&DAT_00786794,0x9b);
        FUN_004054ec(&stack0xffffffe4,local_ff4);
      }
      cVar4 = FUN_004c7688();
      if (((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) &&
         (iVar8 = FUN_00402c58("\n4294967295",PTR_DAT_007e630c + local_c * 0x83), iVar8 == 0)) {
        ppuStackY_b0 = (undefined1 **)0x78548c;
        FUN_0040a854(local_c,&local_ffc);
        ppuStackY_b0 = (undefined1 **)local_ffc;
        puStackY_b4 = &DAT_007867d8;
        puStackY_b8 = (undefined *)0x7854b2;
        FUN_004054ec(&local_1000,PTR_DAT_007e630c + local_c * 0x83);
        puStackY_b8 = local_1000;
        pcStackY_bc = " :: ";
        pcStackY_c4 = (char *)0x7854ce;
        puStackY_c0 = unaff_EDI;
        FUN_005882d8(local_c,&local_1004);
        pcStackY_c4 = local_1004;
        puStackY_c8 = &DAT_007866ac;
        uStackY_cc = 0x7854e9;
        FUN_00405608(&local_ff8,8);
        FUN_004c67f8(local_ff8,*(undefined4 *)PTR_DAT_007e5e04,0xffffffff);
      }
      local_c = local_c + 1;
      uVar13 = local_c == 200;
    } while (!(bool)uVar13);
    FUN_004c6aec(" Verifying information");
    FUN_00519320(1);
    DAT_007e55d8 = 1;
  }
  else {
    local_c = 0;
    do {
      puVar11 = (undefined4 *)(PTR_DAT_007e630c + local_c * 0x83);
      *puVar11 = 0x4e4f4e04;
      *(undefined1 *)(puVar11 + (uint)bVar16 * -2 + 1) = (&DAT_0078673c)[(uint)bVar16 * -8];
      local_c = local_c + 1;
    } while (local_c != 200);
  }
  *in_FS_OFFSET = iVar10;
  cVar4 = FUN_004c7688(0,iVar10,puVar9);
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.12 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  FUN_004c6aec(" F1.12 OK");
  cVar4 = FUN_0065f424();
  if (cVar4 != '\0') {
    FUN_004a2b28(0,&local_1014);
    FUN_0049d238(local_1014,"diskaccess.txt",local_1010);
    FUN_004c67f8("DiskAccessDenied",local_1010[0],100);
    FUN_004c6aec(" F1.12-A");
    cVar4 = FUN_0065f6dc();
    if (cVar4 != '\0') {
      uType = 2;
      in_ST0 = in_ST1;
      FUN_0040d438();
      FUN_0040e108("dd/mm/yyyy  hh:nn:ss.zzz",&local_1018);
      FUN_0049edc8(*(undefined4 *)PTR_PTR_007e5b20,"CFADetected",local_1018);
      FUN_004a2b28(0,&local_1020);
      FUN_0049d238(local_1020,"diskaccess.txt",&local_101c);
      FUN_004c67f8("CFA Active",local_101c,100);
      FUN_004c6aec(" F1.12-B");
      FUN_00402bf8(0,&local_1024);
      cVar4 = FUN_0065f870(local_1024);
      if (cVar4 == '\0') {
        FUN_004a2b28(0,&local_102c);
        FUN_0049d238(local_102c,"diskaccess.txt",&local_1028);
        FUN_004c67f8("Not whitelisted",local_1028,100);
        FUN_004c6aec(" F1.12-C");
        FUN_004a2b28(1,&local_1034);
        FUN_0049d238(local_1034,"CFAWhiteList.txt",&local_1030);
        lpCaption = (LPCSTR)0x78574c;
        cVar4 = FUN_0040ae04(local_1030);
        if (cVar4 != '\0') {
          lpCaption = (LPCSTR)0x2;
          in_ST0 = in_ST2;
          in_ST2 = in_ST3;
          FUN_0040d438();
          ppuStackY_b0 = (undefined1 **)0x78576e;
          FUN_0040e108("dd/mm/yyyy  hh:nn:ss.zzz",&local_103c);
          FUN_00405594(&local_1038,"AUTO ",local_103c);
          FUN_0049edc8(*(undefined4 *)PTR_PTR_007e5b20,"CFAWhiteList",local_1038);
          FUN_004a2b28(1,&local_1044);
          FUN_0049d238(local_1044,"CFAWhiteList.txt",&local_1040);
          FUN_007a1338(param_1,local_1040);
        }
        FUN_005c90d4("Disk Access Blocked",&local_1048);
        FUN_00405748(local_1048);
        ppuStackY_b0 = (undefined1 **)0x7857fa;
        FUN_005c90d4("Controlled Folder Access feature of Windows Defender prevents accessing disk status information."
                     ,&local_1050);
        ppuStackY_b0 = (undefined1 **)local_1050;
        puStackY_b4 = &DAT_00786a34;
        puStackY_b8 = &DAT_00786a34;
        pcStackY_bc = (char *)0x78581a;
        FUN_005c90d4("Do you allow Hard Disk Sentinel to detect and diagnose disk status by adding to the list of allowed software (recommended) ?"
                     ,&local_1054);
        pcStackY_bc = local_1054;
        puStackY_c0 = &DAT_00786a34;
        pcStackY_c4 = "\r";
        puStackY_c8 = (undefined *)0x78583a;
        FUN_005c90d4("Note: without this permission, unstable operation and limited functionality will likely occur."
                     ,&local_1058);
        puStackY_c8 = local_1058;
        uStackY_cc = 0x785850;
        FUN_00405608(&local_104c,7);
        lpText = (LPCSTR)FUN_00405748(local_104c);
        ppuStackY_b0 = (undefined1 **)0x785863;
        iVar10 = MessageBoxA((HWND)0x0,lpText,lpCaption,uType);
        if (iVar10 == 6) {
          in_ST0 = in_ST2;
          FUN_0040d438();
          FUN_0040e108("dd/mm/yyyy  hh:nn:ss.zzz",&local_105c);
          FUN_0049edc8(*(undefined4 *)PTR_PTR_007e5b20,"CFAWhiteList",local_105c);
          FUN_007a1338(param_1,0);
        }
      }
    }
  }
  FUN_004c6aec(" F1.12-0 OK");
  FUN_007d32b4();
  FUN_004c6aec(" F1.12-1 OK");
  FUN_005d6534();
  FUN_004c6aec(" F1.12-2 OK");
  DAT_012791f0 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_012791e8 = (int *)FUN_00404418(&PTR_FUN_0041c4bc,1);
  DAT_012791ec = FUN_00404418(&PTR_FUN_0041c4bc,1);
  uVar6 = FUN_00404418(&PTR_FUN_0041c4bc,1);
  *(undefined4 *)PTR_DAT_007e5d4c = uVar6;
  if (DAT_007e5540 == '\0') {
    FUN_0040a854(*(undefined4 *)PTR_DAT_007e5e3c,&local_1064);
    FUN_00405594(&local_1060,"   N: ",local_1064);
    FUN_004c6aec(local_1060);
    FUN_007cf048();
    FUN_004c6aec(" F1.12-2b OK");
    FUN_007c5550();
    FUN_004c6aec(" F1.12-2c OK");
    FUN_007837d4(param_1,&DAT_012791e8,0);
    FUN_004c6aec(" F1.12-3 OK");
    (**(code **)(*DAT_012791e8 + 0x1c))(DAT_012791e8,&local_1070);
    FUN_0040a360(local_1070,local_106c);
    if (local_106c[0] == 0) {
      FUN_004c6aec(" F1.12-4 OK");
      FUN_005ca9f8();
      FUN_004c6aec(" F1.12-5 OK");
      (**(code **)(**(int **)PTR_DAT_007e6584 + 0x1c))(*(int **)PTR_DAT_007e6584,&local_1078);
      FUN_0040a360(local_1078,&local_1074);
      if (local_1074 != 0) {
        (**(code **)(**(int **)PTR_DAT_007e6584 + 0x1c))(*(int **)PTR_DAT_007e6584,&local_107c);
        (**(code **)(*DAT_012791e8 + 0x2c))(DAT_012791e8,local_107c);
      }
    }
  }
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.13 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  FUN_004c6aec(" F1.13 OK");
  local_c = 0;
  do {
    *(undefined4 *)(&DAT_01283af0 + local_c * 8) = 0;
    *(undefined4 *)(&DAT_01283af4 + local_c * 8) = 0;
    *(undefined4 *)(&DAT_01284130 + local_c * 8) = 0;
    *(undefined4 *)(&DAT_01284134 + local_c * 8) = 0;
    local_c = local_c + 1;
  } while (local_c != 200);
  local_c = 0;
  do {
    local_10 = 0;
    do {
      *(undefined4 *)(&DAT_012791fc + local_10 * 4 + local_c * 0xc) = 0;
      local_10 = local_10 + 1;
    } while (local_10 != 3);
    local_c = local_c + 1;
  } while (local_c != 200);
  FUN_0040d438();
  _DAT_01283ae8 = (double)in_ST0;
  if (DAT_007e5540 == '\0') {
    local_c = 0;
    do {
      FUN_0050fe08(local_c);
      local_c = local_c + 1;
    } while (local_c != 200);
  }
  cVar4 = FUN_004c7688();
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.14 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  FUN_004c6aec(" F1.14 OK");
  iVar10 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&stack0xffffff54;
  DAT_0125e830 = 0;
  local_c = -1;
  do {
    ppuStackY_b0 = (undefined1 **)0x785b71;
    FUN_00403450(&DAT_0125ea30 + local_c * 0x1fc,0x1fc,0);
    local_38 = (undefined1 **)(&DAT_0125ea30 + local_c * 0x1fc);
    uVar13 = 0;
    ppuStackY_b0 = (undefined1 **)0x785b97;
    FUN_00403450(local_d62,0x80,0);
    *local_38 = (undefined1 *)0x1fc;
    ppuStackY_b0 = (undefined1 **)0x785bab;
    FUN_004c31a4(&local_1080);
    ppuStackY_b0 = (undefined1 **)0x785bbb;
    FUN_00405694(local_1080,&DAT_00786618);
    if ((bool)uVar13) {
      *local_38 = (undefined1 *)0x1e8;
    }
    ppuStackY_b0 = (undefined1 **)0x785bd0;
    uVar6 = FUN_0047eb4c(DAT_012791e4);
    local_38[1] = (undefined1 *)uVar6;
    local_38[2] = (undefined1 *)(local_c + 1000);
    local_38[3] = (undefined1 *)0x7;
    uVar13 = 0;
    if (DAT_007e5434 != '\0') {
      puVar11 = local_38 + (uint)bVar16 * -2 + 0x7b;
      local_38[0x7a] = (undefined1 *)DAT_007e5424;
      *puVar11 = (&DAT_007e5428)[(uint)bVar16 * -2];
      puVar11[(uint)bVar16 * -2 + 1] = (&DAT_007e542c)[(uint)bVar16 * -2 + (uint)bVar16 * -2];
      (puVar11 + (uint)bVar16 * -2 + 1)[(uint)bVar16 * -2 + 1] =
           (&DAT_007e542c + (uint)bVar16 * -2 + (uint)bVar16 * -2)[(uint)bVar16 * -2 + 1];
      *(char *)(local_38 + 0x7c) = (char)local_c + '\x01';
      *(undefined1 *)((int)local_38 + 0x1f1) = 0xbb;
      ppuStackY_b0 = (undefined1 **)0x785c2b;
      FUN_004c31a4(&local_1084);
      ppuStackY_b0 = (undefined1 **)0x785c3b;
      FUN_00405694(local_1084,&DAT_00786618);
      if (!(bool)uVar13) {
        uVar13 = 0;
        local_38[3] = (undefined1 *)((uint)local_38[3] | 0x20);
        *PTR_DAT_007e684c = 1;
      }
    }
    ppuStackY_b0 = (undefined1 **)0x785c57;
    FUN_004c31a4(&local_1088);
    ppuStackY_b0 = (undefined1 **)0x785c67;
    FUN_00405694(local_1088,&DAT_00786624);
    if (!(bool)uVar13) {
      local_38[3] = (undefined1 *)((uint)local_38[3] | 8);
    }
    ppuStackY_b0 = (undefined1 **)0x785c82;
    uVar6 = FUN_00433790(*(undefined4 *)(*(int *)PTR_DAT_007e6464 + 0x98));
    local_38[5] = (undefined1 *)uVar6;
    local_38[4] = (undefined1 *)0x4cc;
    ppuStackY_b0 = (undefined1 **)0x785ca2;
    FUN_005c923c(0x14,&local_108c);
    ppuStackY_b0 = (undefined1 **)local_108c;
    puStackY_b4 = &DAT_00786c70;
    puStackY_b8 = (undefined *)0x785cbd;
    FUN_005c923c(0x252,&local_1090);
    puStackY_b8 = local_1090;
    pcStackY_bc = (char *)0x785cd0;
    FUN_00405608(&local_20,3);
    ppuStackY_b0 = (undefined1 **)0x785cdd;
    FUN_00405550(&local_20,&DAT_00786630);
    ppuStackY_b0 = (undefined1 **)0x785ce5;
    iVar8 = FUN_00405548(local_20);
    if (0x78 < iVar8) {
      ppuStackY_b0 = &local_20;
      puStackY_b4 = (undefined *)0x785d00;
      FUN_004057a8(local_20,1,0x78);
    }
    ppuStackY_b0 = (undefined1 **)0x785d08;
    puVar9 = (undefined1 *)FUN_00405548(local_20);
    if (-1 < (int)(puVar9 + -1)) {
      iVar8 = 0;
      local_24 = puVar9;
      do {
        *(undefined1 *)((int)local_d62 + iVar8) = local_20[iVar8];
        iVar8 = iVar8 + 1;
        local_24 = local_24 + -1;
      } while (local_24 != (undefined1 *)0x0);
    }
    puVar11 = local_d62;
    puVar12 = local_38 + 6;
    for (iVar8 = 0x20; iVar8 != 0; iVar8 = iVar8 + -1) {
      *puVar12 = *puVar11;
      puVar11 = puVar11 + (uint)bVar16 * -2 + 1;
      puVar12 = puVar12 + (uint)bVar16 * -2 + 1;
    }
    local_c = local_c + 1;
  } while (local_c != 0xc9);
  local_c = 0;
  do {
    ppuStackY_b0 = (undefined1 **)0x785d67;
    uVar6 = FUN_00433654(&PTR_FUN_0042ac3c,1);
    (&DAT_01277aa4)[local_c] = uVar6;
    ppuStackY_b0 = (undefined1 **)0x785d8c;
    FUN_00485940(param_1[0xe6],local_c,(&DAT_01277aa4)[local_c]);
    local_c = local_c + 1;
  } while (local_c != 0x1a);
  *in_FS_OFFSET = iVar10;
  cVar4 = FUN_004c7688(0,iVar10,puVar18);
  if ((cVar4 != '\0') && (*PTR_DAT_007e5a7c != '\0')) {
    FUN_004c67f8("HardDiskSentinelService: -- F1.15 OK --",*(undefined4 *)PTR_DAT_007e5e04,
                 0xffffffff);
  }
  iVar10 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&stack0xffffff54;
  ppuStackY_b0 = (undefined1 **)0x785e48;
  FUN_00403450(&DAT_012d5598,8,0);
  *in_FS_OFFSET = iVar10;
  puVar9 = &LAB_00785e9e;
  *in_FS_OFFSET = (int)&stack0xffffff54;
  ppuStackY_b0 = (undefined1 **)local_1098;
  puStackY_b4 = (undefined *)0x785e84;
  FUN_0049ef9c(*(undefined4 *)PTR_PTR_007e5b20,"SaveFreeSpaceFlag",1);
  puStackY_b4 = (undefined *)0x785e94;
  FUN_004052cc(PTR_DAT_007e68fc,local_1098[0]);
  *in_FS_OFFSET = (int)ppuStackY_b0;
  FUN_004c6aec(" F1 OK",ppuStackY_b0,puVar9);
  *in_FS_OFFSET = (int)puVar19;
  FUN_0040529c(local_1098,0x29,&local_20);
  FUN_0040529c(&local_ec0,5);
  FUN_0040529c(&local_e28,0x16);
  FUN_0040529c(&local_dcc,0x10);
  FUN_0040529c(&local_d70,3);
  FUN_0040529c(&local_20,2);
  return;
}


