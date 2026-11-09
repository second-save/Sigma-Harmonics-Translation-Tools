// FUN_02089d60 @ 0x089600


undefined4 FUN_02089d60(undefined4 *param_1,undefined4 *param_2,undefined4 param_3)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  uint uVar8;
  
  iVar4 = FUN_02089b4c();
  uVar8 = 0;
  FUN_02089930(param_3);
  uVar3 = DAT_02089e48;
  uVar2 = DAT_02089e44;
  uVar7 = iVar4 - 1;
  while( true ) {
    uVar1 = ((uVar8 + uVar7) - ((int)(uVar8 + uVar7) >> 0x1f)) * 0x8000 >> 0x10;
    uVar5 = FUN_02089864(*param_1,uVar1,uVar2);
    uVar6 = FUN_02089864(*param_1,uVar1,uVar3);
    iVar4 = FUN_020899e0(DAT_02089e4c,uVar6,uVar5);
    if (iVar4 == 0) {
      param_2[1] = uVar5;
      *param_2 = uVar6;
      FUN_02089b78(param_1,param_2,uVar1);
      return 1;
    }
    if ((int)uVar7 <= (int)uVar8) break;
    if (iVar4 < 0) {
      uVar7 = uVar1;
      if (uVar1 != 0) {
        uVar7 = uVar1 - 1 & 0xffff;
      }
    }
    else {
      uVar8 = uVar1 + 1 & 0xffff;
    }
  }
  return 0;
}

