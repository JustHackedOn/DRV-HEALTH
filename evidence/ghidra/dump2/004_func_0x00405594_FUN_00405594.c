// function: FUN_00405594 @ 00405594
// reason: func_0x00405594
// signature: undefined FUN_00405594()

void FUN_00405594(int *param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  
  if (param_2 == 0) {
    FUN_004052cc(param_1,param_3);
    return;
  }
  if (param_3 == 0) {
    if (param_2 != 0) {
      if (*(uint *)(param_2 + -8) < 0x80000000) {
        LOCK();
        *(int *)(param_2 + -8) = *(int *)(param_2 + -8) + 1;
        UNLOCK();
      }
      else {
        iVar2 = FUN_0040533c(*(undefined4 *)(param_2 + -4));
        FUN_00402a6c(param_2,iVar2,*(undefined4 *)(param_2 + -4));
        param_2 = iVar2;
      }
    }
    LOCK();
    iVar2 = *param_1;
    *param_1 = param_2;
    UNLOCK();
    if ((iVar2 != 0) && (0 < *(int *)(iVar2 + -8))) {
      LOCK();
      piVar1 = (int *)(iVar2 + -8);
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (*piVar1 == 0) {
        FUN_00402828(iVar2 + -8);
      }
    }
    return;
  }
  if (param_2 == *param_1) {
    FUN_00405550(param_1,param_3);
    return;
  }
  if (param_3 != *param_1) {
    FUN_004052cc();
    FUN_00405550(param_1,param_3);
    return;
  }
  iVar2 = FUN_0040533c(*(int *)(param_2 + -4) + *(int *)(param_3 + -4));
  FUN_00402a6c(param_2,iVar2,*(undefined4 *)(param_2 + -4));
  FUN_00402a6c(param_3,iVar2 + *(int *)(param_2 + -4),*(undefined4 *)(param_3 + -4));
  if (iVar2 != 0) {
    *(int *)(iVar2 + -8) = *(int *)(iVar2 + -8) + -1;
  }
  FUN_004052cc(param_1,iVar2);
  return;
}


