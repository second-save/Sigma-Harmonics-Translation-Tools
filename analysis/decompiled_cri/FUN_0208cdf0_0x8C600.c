// FUN_0208cdf0 entry 0x8C5F0


void FUN_0208cdf0(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_2 + 0xc);
  if (iVar1 == 1) {
    FUN_0208ce34(*(undefined4 *)(param_2 + 0x14));
    return;
  }
  if (iVar1 != 2) {
    if (iVar1 != 3) {
      return;
    }
    FUN_0208ceb4();
    return;
  }
  FUN_0208ce74();
  return;
}

