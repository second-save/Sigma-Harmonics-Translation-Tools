// FUN_0208c270 entry 0x8BA70


void FUN_0208c270(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  
  iVar2 = FUN_0208cd20();
  if (iVar2 == 0) {
    FUN_0208eb48(0,DAT_0208c3ac);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  iVar2 = FUN_0208cd78(param_1);
  if (1 < iVar2 - 1U) {
    iVar2 = FUN_0208cd20(param_1);
    if (iVar2 - 3U < 2) {
      *(undefined4 *)(param_1 + 0xc4) = 4;
      return;
    }
    uVar3 = *(undefined4 *)(DAT_0208c3b4 + *(int *)(param_1 + 0x1ec) * 4);
    FUN_0208dd88(param_1,param_1 + 0x110,0x2c,0,param_4);
    *(undefined4 *)(param_1 + 0x128) = *(undefined4 *)(param_1 + 0x1c8);
    *(int *)(param_1 + 0x130) = param_1 + 0x214;
    *(undefined4 *)(param_1 + 300) = *(undefined4 *)(param_1 + 0x1b8);
    if (*(int *)(param_1 + 0xbc) != 0) {
      FUN_02084864(param_1 + 0x9c,DAT_0208c3b8);
      iVar2 = FUN_020849a0(*(undefined4 *)(param_1 + 0x214),DAT_0208c3b8);
      if (iVar2 != 0) {
        *(undefined4 *)(param_1 + 0x134) = 1;
      }
      *(undefined4 *)(param_1 + 0xbc) = 0;
      iVar2 = FUN_0208cdd0(param_1);
      bVar4 = iVar2 != 1;
      if (bVar4) {
        iVar2 = *(int *)(param_1 + 0x134);
      }
      if (bVar4 && iVar2 != 0) {
        *(undefined4 *)(param_1 + 0xc4) = 2;
        return;
      }
    }
    *(undefined4 *)(param_1 + 0x118) = *(undefined4 *)(param_1 + 0x1c4);
    *(undefined4 *)(param_1 + 0x11c) = 2;
    uVar1 = DAT_0208c3b8;
    *(int *)(param_1 + 0x124) = param_1;
    *(undefined4 *)(param_1 + 0xc4) = 1;
    FUN_02088444(uVar3,param_1 + 0x110,uVar1);
    return;
  }
  FUN_0208eb48(0,DAT_0208c3b0);
  FUN_0208dcd0(param_1,0xffffffff);
  return;
}

