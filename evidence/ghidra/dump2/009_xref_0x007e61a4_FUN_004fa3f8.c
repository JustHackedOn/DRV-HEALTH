// function: FUN_004fa3f8 @ 004fa3f8
// reason: xref_0x007e61a4
// signature: undefined FUN_004fa3f8()

void FUN_004fa3f8(int param_1,float10 *param_2)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 auStack_28 [12];
  
  uVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_28;
  if (((PTR_DAT_007e61a4[param_1 * 0x110] != '\0') &&
      ((byte)PTR_DAT_007e61a4[param_1 * 0x110] < 100)) &&
     ((0 < *(int *)(PTR_DAT_007e61a4 + param_1 * 0x110 + 8) ||
      (0 < *(int *)(PTR_DAT_007e61a4 + param_1 * 0x110 + 4))))) {
    *param_2 = *param_2 * ((float10)(byte)PTR_DAT_007e61a4[param_1 * 0x110] / (float10)100.0);
  }
  *in_FS_OFFSET = uVar1;
  return;
}


