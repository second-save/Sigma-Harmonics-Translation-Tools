// FUN_0208916c @ 0x088A00


undefined4 FUN_0208916c(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 auStack_14 [4];
  
  uVar4 = 1;
  uVar2 = FUN_02086eec(*(undefined4 *)(param_1 + 0x24));
  FUN_02086ee4(*(undefined4 *)(param_1 + 0x24));
  switch(*(undefined4 *)(param_1 + 0x38)) {
  case 0:
    break;
  case 1:
    iVar3 = FUN_0208af58();
    uVar1 = DAT_02089280;
    if (iVar3 == 0) {
      *(undefined4 *)(param_1 + 0x14) = 0xffffffff;
      uVar4 = 4;
      FUN_0208eb48(0,uVar1);
    }
    else {
      iVar3 = FUN_0208b25c(uVar2,DAT_02089284);
      if (iVar3 == 0) {
        FUN_0208b100(uVar2,*(undefined4 *)(param_1 + 0x34),*(undefined4 *)(param_1 + 0x30),
                     *(undefined4 *)(param_1 + 0x2c),auStack_14);
        *(undefined4 *)(param_1 + 0x38) = 2;
      }
    }
    break;
  case 2:
    iVar3 = FUN_0208b25c(uVar2,DAT_02089284);
    if (iVar3 == 0) {
      *(undefined4 *)(param_1 + 0x38) = 3;
      uVar4 = 2;
    }
    else {
      iVar3 = FUN_0208b25c(uVar2,DAT_02089284);
      if (iVar3 == -1) {
        *(undefined4 *)(param_1 + 0x38) = 0xffffffff;
        uVar4 = 4;
      }
    }
    break;
  case 3:
    uVar4 = 2;
    break;
  case 0xffffffff:
    *(undefined4 *)(param_1 + 0x14) = 0xffffffff;
    uVar4 = 4;
  }
  return uVar4;
}

