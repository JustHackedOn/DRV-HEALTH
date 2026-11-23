// function: FUN_004052cc @ 004052cc
// reason: func_0x004052cc
// signature: undefined FUN_004052cc()

void FUN_004052cc(int *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  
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


