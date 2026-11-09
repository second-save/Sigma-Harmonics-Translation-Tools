// entry 0x8DE18


undefined4 FUN_0208e618(undefined4 param_1,int param_2,int param_3,undefined4 param_4,uint param_5)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_3 < 0) {
    return 0;
  }
  iVar1 = FUN_0208e240(param_1,param_2,param_3,param_5 & 0xffff,param_4);
  if (iVar1 != 0) {
    if (param_2 == 1) {
      iVar1 = FUN_0208e338(param_1,iVar1,param_3,param_4,param_5);
    }
    else if (param_2 == 2) {
      iVar1 = FUN_0208e4a0(param_1,iVar1,param_3,param_4,param_5);
    }
    else {
      iVar1 = 0;
    }
    FUN_0208e298(param_1);
    if (iVar1 != 0) {
      uVar2 = FUN_0208e2ac(iVar1);
      return uVar2;
    }
    return 0;
  }
  return 0;
}

