// entry 0x898C8


undefined8 FUN_0208a0c8(undefined4 *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  bool bVar8;
  
  uVar3 = param_4 - 1;
  iVar4 = 0;
  uVar6 = -(uVar3 & 0xffff) - 1;
  uVar5 = param_1[5];
  iVar7 = 0;
  if (0 < param_2) {
    do {
      iVar1 = FUN_02090104(*param_1,iVar7,1);
      uVar2 = uVar6 & iVar1 + (uVar3 & 0xffff);
      bVar8 = CARRY4(uVar5,uVar2);
      uVar5 = uVar5 + uVar2;
      iVar7 = iVar7 + 1;
      iVar4 = iVar4 + (uint)bVar8;
    } while (iVar7 < param_2);
  }
  iVar7 = 0;
  if (0 < param_3) {
    do {
      iVar1 = FUN_0209021c(param_1[1],iVar7,1);
      uVar2 = uVar6 & iVar1 + (uVar3 & 0xffff);
      bVar8 = CARRY4(uVar5,uVar2);
      uVar5 = uVar5 + uVar2;
      iVar7 = iVar7 + 1;
      iVar4 = iVar4 + (uint)bVar8;
    } while (iVar7 < param_3);
  }
  return CONCAT44(iVar4,uVar5);
}

