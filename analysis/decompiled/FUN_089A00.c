// FUN_0208a170 @ 0x089A00


undefined4 FUN_0208a170(undefined4 *param_1,undefined2 *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  
  iVar1 = FUN_02089fe0(param_1,*param_1,param_3,param_1[2]);
  iVar2 = FUN_02089fe0(param_1,param_1[1],param_3,param_1[3]);
  *param_2 = (short)param_3;
  if (-1 < iVar1) {
    if (iVar2 != -0x80000000) {
      iVar2 = 1 - (iVar2 + 1);
    }
    uVar4 = FUN_0208a0c8(param_1,iVar1,iVar2,*(undefined2 *)(param_1 + 4));
    *(undefined8 *)(param_2 + 6) = uVar4;
    uVar3 = FUN_02090104(*param_1,iVar1,1);
    *(undefined4 *)(param_2 + 2) = uVar3;
    uVar3 = FUN_02090104(*param_1,iVar1,2);
    *(undefined4 *)(param_2 + 4) = uVar3;
    return 1;
  }
  if (iVar2 < 0) {
    return 0;
  }
  if (iVar1 != -0x80000000) {
    iVar1 = 1 - (iVar1 + 1);
  }
  uVar4 = FUN_0208a0c8(param_1,iVar1,iVar2,*(undefined2 *)(param_1 + 4));
  *(undefined8 *)(param_2 + 6) = uVar4;
  uVar3 = FUN_0209021c(param_1[1],iVar2,1);
  *(undefined4 *)(param_2 + 2) = uVar3;
  uVar3 = FUN_0209021c(param_1[1],iVar2,2);
  *(undefined4 *)(param_2 + 4) = uVar3;
  return 1;
}

