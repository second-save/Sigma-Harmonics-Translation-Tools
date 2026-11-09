// FUN_0208f198 entry 0x8E998


int FUN_0208f198(int *param_1,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = (**(code **)(*param_1 + 0x10))(param_1,DAT_0208f210);
  if (iVar1 == 0) {
    FUN_0208f588(param_1);
    param_1[0x23b] = param_2;
    param_1[0x23c] = param_3;
    param_1[0x23a] = 1;
    iVar1 = param_1[0x23d];
    param_1[0x23d] = iVar1 + 1;
    if (iVar1 + 1 == 0x7fffffff) {
      param_1[0x23d] = 1;
    }
    iVar1 = param_1[0x23d];
    FUN_0208f5dc(param_1);
    FUN_020a8a48(param_1 + 0x204);
    return iVar1;
  }
  return -1;
}

