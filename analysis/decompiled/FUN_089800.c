// FUN_02089fe0 @ 0x089800


uint FUN_02089fe0(undefined4 param_1,undefined4 param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar2 = 0;
  uVar3 = param_4 & 0xffff;
  if ((int)param_4 < 1) {
    return 0x80000000;
  }
  while( true ) {
    uVar4 = (uVar2 + uVar3) * 0x8000 >> 0x10;
    iVar1 = FUN_02090104(param_2,uVar4,0);
    if (iVar1 == param_3) {
      return uVar4;
    }
    if (uVar3 <= uVar2) break;
    if (param_3 < iVar1) {
      uVar3 = uVar4;
      if (uVar4 != 0) {
        uVar3 = uVar4 - 1 & 0xffff;
      }
    }
    else {
      uVar2 = uVar4 + 1 & 0xffff;
    }
  }
  if ((int)param_4 <= (int)uVar4) {
    uVar4 = param_4 - 1 & 0xffff;
  }
  if ((uVar2 == 0) && (param_3 < iVar1)) {
    return 0x80000000;
  }
  if ((uVar4 != 0) && (iVar1 = FUN_02090104(param_2,uVar4,0), param_3 < iVar1)) {
    uVar4 = uVar4 - 1 & 0xffff;
  }
  return -(uVar4 + 1);
}

