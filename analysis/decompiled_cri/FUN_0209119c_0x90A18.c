// FUN_0209119c entry 0x9099C


void FUN_0209119c(int param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  
  iVar5 = *(int *)(param_1 + 0x28);
  iVar1 = 0;
  uVar2 = 0;
  uVar6 = 0xffffffff;
  if (iVar5 != 0) {
    uVar3 = uVar2;
    do {
      uVar4 = *(uint *)(iVar5 + 4);
      uVar2 = ~(param_3 - 1U) & (uVar4 + iVar5 + 0x10) - param_2;
      if (((-1 < (int)(uVar2 - (iVar5 + 0x10))) && (uVar4 < uVar6)) &&
         ((iVar1 = iVar5, (*(ushort *)(param_1 + 0x36) & 1) == 0 ||
          (uVar3 = uVar2, uVar6 = uVar4, uVar4 == param_2)))) break;
      uVar2 = uVar3;
      iVar5 = *(int *)(iVar5 + 8);
      uVar3 = uVar2;
    } while (iVar5 != 0);
  }
  if (iVar1 != 0) {
    FUN_02090f68(param_1 + 0x24,iVar1,uVar2,param_2,1);
    return;
  }
  return;
}

