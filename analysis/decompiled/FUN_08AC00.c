// FUN_0208b328 @ 0x08AC00


int FUN_0208b328(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  int iVar2;
  
  if (param_3 == 0) {
    FUN_0208eb48(0,DAT_0208b424);
    return 0;
  }
  switch(param_4) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    break;
  case 3:
    if (param_5 != 0) {
      FUN_0208eb48(0,DAT_0208b42c);
      return 0;
    }
    iVar1 = FUN_0208de8c(param_2,0x48,DAT_0208b430,0x20);
    if (iVar1 != 0) {
      FUN_020ad660();
      iVar2 = FUN_020ad940(iVar1,param_3);
      if (iVar2 == 0) {
        FUN_0208defc(param_2,iVar1);
        FUN_0208eb74(0,DAT_0208b438,param_3,iVar1);
        return 0;
      }
      return iVar1;
    }
    FUN_0208ebe0(0,DAT_0208b434,0xfffffffd);
    return 0;
  case 4:
    break;
  case 5:
  }
  FUN_0208eb48(0,DAT_0208b428);
  return 0;
}

