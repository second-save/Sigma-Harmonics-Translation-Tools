// FUN_0208ada8 @ 0x08A600


undefined4 FUN_0208ada8(int param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined1 auStack_28 [4];
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  uStack_14 = param_4;
  iVar1 = FUN_0208af0c();
  if ((iVar1 == 1) && (iVar1 = FUN_0208a170(param_1 + 0x7c,auStack_28,param_3), iVar1 == 1)) {
    param_2[1] = local_20;
    *param_2 = local_24;
    param_2[2] = local_1c;
    param_2[3] = uStack_18;
    return 1;
  }
  param_2[1] = 0;
  *param_2 = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  return 0;
}

