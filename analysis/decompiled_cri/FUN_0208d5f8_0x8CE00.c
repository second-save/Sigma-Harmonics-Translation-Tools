// FUN_0208d5f8 entry 0x8CDF8


void FUN_0208d5f8(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  
  uVar2 = *(undefined4 *)(DAT_0208d6d4 + *(int *)(param_1 + 0x1ec) * 4);
  if (*(int *)(param_1 + 0x1b0) == 0) {
    *(undefined4 *)(param_1 + 0x15c) = 4;
    *(undefined4 *)(param_1 + 0x19c) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x1a0) = 0xffffffff;
    return;
  }
  iVar3 = *(int *)(param_1 + 0x1ac);
  bVar5 = iVar3 == 0;
  if (bVar5) {
    iVar3 = *(int *)(param_1 + 0x1a8);
  }
  if (!bVar5 || iVar3 != 0) {
    uVar4 = *(uint *)(param_1 + 0x19c);
    *(uint *)(param_1 + 0x19c) = uVar4 + *(uint *)(param_1 + 0x194);
    *(uint *)(param_1 + 0x1a0) =
         *(int *)(param_1 + 0x1a0) + *(int *)(param_1 + 0x198) +
         (uint)CARRY4(uVar4,*(uint *)(param_1 + 0x194));
    *(undefined4 *)(param_1 + 0x194) = 0;
    *(undefined4 *)(param_1 + 0x198) = 0;
    *(int *)(param_1 + 0x170) = *(int *)(param_1 + 0x170) + 1;
    *(undefined4 *)(param_1 + 0x174) = 0;
    *(undefined4 *)(param_1 + 0x178) = 0;
    uVar1 = DAT_0208d6d8;
    if (*(int *)(param_1 + 0x16c) <= *(int *)(param_1 + 0x170)) {
      if (*(int *)(param_1 + 0x1ac) == 0) {
        *(undefined4 *)(param_1 + 0x15c) = 3;
      }
      else {
        *(undefined4 *)(param_1 + 0x15c) = 2;
      }
      return;
    }
    *(undefined4 *)(param_1 + 0x1ac) = 0;
    FUN_020885d4(uVar2,param_1 + 0x13c,uVar1,param_1,param_4);
    return;
  }
  FUN_020885d4(uVar2,param_1 + 0x13c,DAT_0208d6d8,param_1,param_4);
  return;
}

