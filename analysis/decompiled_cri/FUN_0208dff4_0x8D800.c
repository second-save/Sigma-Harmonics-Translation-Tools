// FUN_0208dff4 entry 0x8D7F4


int FUN_0208dff4(int param_1,int param_2)

{
  int extraout_r1;
  int iVar1;
  
  if (param_2 < 8) {
    param_2 = 8;
  }
  FUN_020bf6a4(param_1 + 0x1c,param_2);
  iVar1 = extraout_r1;
  if (extraout_r1 != 0) {
    iVar1 = param_2 - extraout_r1;
  }
  return iVar1;
}

