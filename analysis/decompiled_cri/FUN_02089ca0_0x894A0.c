// entry 0x894A0


undefined4 FUN_02089ca0(undefined4 *param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  
  iVar4 = FUN_02089b4c();
  FUN_02089930(param_3);
  uVar3 = DAT_02089d5c;
  uVar2 = DAT_02089d58;
  uVar1 = DAT_02089d54;
  iVar8 = 0;
  if (0 < iVar4) {
    do {
      uVar5 = FUN_02089864(*param_1,iVar8,uVar1);
      uVar6 = FUN_02089864(*param_1,iVar8,uVar2);
      iVar7 = FUN_020899e0(uVar3,uVar6,uVar5);
      if (iVar7 == 0) {
        param_2[1] = uVar5;
        *param_2 = uVar6;
        FUN_02089b78(param_1,param_2,iVar8);
        return 1;
      }
      iVar8 = iVar8 + 1;
    } while (iVar8 < iVar4);
  }
  return 0;
}

