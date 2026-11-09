// FUN_0208a388 @ 0x089C00


undefined4 FUN_0208a388(int param_1,undefined4 *param_2,int param_3,undefined4 param_4)

{
  undefined2 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  
  iVar2 = FUN_020898f0(param_3);
  if (iVar2 != 1) {
    return 0;
  }
  iVar2 = FUN_0208991c(param_3);
  if (iVar2 == 1) {
    FUN_0208a560(param_3 + 0x10,0x7f0,0);
  }
  iVar2 = FUN_0208fd10(param_4,param_3 + 0x10,0x800);
  if (iVar2 != 0) {
    uVar3 = FUN_020897d0(iVar2,0,DAT_0208a528);
    *param_2 = uVar3;
    uVar4 = FUN_020897d0(iVar2,0,DAT_0208a52c);
    *(undefined8 *)(param_2 + 1) = uVar4;
    uVar4 = FUN_020897d0(iVar2,0,DAT_0208a530);
    *(undefined8 *)(param_2 + 3) = uVar4;
    uVar4 = FUN_020897d0(iVar2,0,DAT_0208a534);
    *(undefined8 *)(param_2 + 5) = uVar4;
    uVar4 = FUN_020897d0(iVar2,0,DAT_0208a538);
    *(undefined8 *)(param_2 + 7) = uVar4;
    uVar4 = FUN_020897d0(iVar2,0,DAT_0208a53c);
    *(undefined8 *)(param_2 + 9) = uVar4;
    uVar4 = FUN_020897d0(iVar2,0,DAT_0208a540);
    *(undefined8 *)(param_2 + 0xb) = uVar4;
    uVar1 = FUN_02089834(iVar2,0,DAT_0208a544);
    *(undefined2 *)(param_2 + 0x10) = uVar1;
    uVar1 = FUN_02089834(iVar2,0,DAT_0208a548);
    *(undefined2 *)((int)param_2 + 0x42) = uVar1;
    uVar1 = FUN_02089834(iVar2,0,DAT_0208a54c);
    *(undefined2 *)(param_2 + 0x11) = uVar1;
    uVar1 = FUN_02089834(iVar2,0,DAT_0208a550);
    *(undefined2 *)((int)param_2 + 0x46) = uVar1;
    uVar3 = FUN_02089864(iVar2,0,DAT_0208a554);
    param_2[0x12] = uVar3;
    uVar3 = FUN_02089864(iVar2,0,DAT_0208a558);
    param_2[0x13] = uVar3;
    uVar3 = FUN_02089804(iVar2,0,DAT_0208a55c);
    *(undefined4 *)(param_1 + 4) = uVar3;
    param_2[0xd] = uVar3;
    FUN_0208ff3c(iVar2);
    return 1;
  }
  return 0;
}

