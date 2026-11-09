// FUN_0208c754 entry 0x8BF54


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_0208c754(int param_1,int *param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  int extraout_r1;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int *piVar9;
  int iVar10;
  bool bVar11;
  longlong lVar12;
  
  if (param_2 == (int *)0x0) {
    FUN_0208eb48(0,DAT_0208cae8);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  if (param_3 < 0) {
    FUN_0208eb48(0,DAT_0208caec);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  iVar2 = FUN_0208cd20();
  if (iVar2 == 0) {
    FUN_0208eb48(0,DAT_0208caf0);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  iVar2 = FUN_0208cd78(param_1);
  if (iVar2 - 1U < 2) {
    FUN_0208eb48(0,DAT_0208caf4);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  iVar2 = FUN_0208cdd0(param_1);
  if (iVar2 == 1) {
    FUN_0208eb48(0,DAT_0208caf8);
    return;
  }
  iVar2 = *(int *)(param_1 + 0x208);
  bVar11 = iVar2 != 0;
  if (bVar11) {
    iVar2 = *(int *)(param_1 + 0x1fc);
  }
  if (!bVar11 || iVar2 == 0) {
    FUN_0208eb48(0,DAT_0208cafc);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  if (*(int *)(param_1 + 0x1f0) == 0) {
    FUN_0208eb48(0,DAT_0208cb00);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  uVar8 = 0;
  iVar2 = 0;
  iVar10 = 0;
  piVar9 = param_2;
  if (0 < param_3) {
    do {
      uVar7 = piVar9[1];
      iVar6 = piVar9[2];
      if (*piVar9 == 0) {
        FUN_0208eb48(0,DAT_0208cb04);
        FUN_0208dcd0(param_1,0xffffffff);
        return;
      }
      if (iVar6 < 0) {
        FUN_0208eb48(0,DAT_0208cb08);
        FUN_0208dcd0(param_1,0xffffffff);
        return;
      }
      FUN_020bf498(*piVar9,*(undefined4 *)(param_1 + 0x208));
      if (extraout_r1 != 0) {
        FUN_0208eb48(1,DAT_0208cb0c);
      }
      lVar12 = FUN_020bf290(uVar7,iVar6,*(int *)(param_1 + 0x1fc),*(int *)(param_1 + 0x1fc) >> 0x1f)
      ;
      if (lVar12 != 0) {
        FUN_0208eb48(1,DAT_0208cb10);
      }
      iVar10 = iVar10 + 1;
      bVar11 = CARRY4(uVar8,uVar7);
      uVar8 = uVar8 + uVar7;
      iVar2 = iVar2 + iVar6 + (uint)bVar11;
      piVar9 = piVar9 + 3;
    } while (iVar10 < param_3);
  }
  uVar5 = *(undefined4 *)(DAT_0208cb14 + *(int *)(param_1 + 0x1ec) * 4);
  FUN_0208dd88(param_1,param_1 + 0x13c,0x78,0);
  iVar10 = FUN_0208cd20(param_1);
  if (iVar10 - 3U < 2) {
    *(undefined4 *)(param_1 + 0x15c) = 4;
    return;
  }
  uVar7 = *(uint *)(param_1 + 0x228) + *(uint *)(param_1 + 0x220);
  iVar10 = *(int *)(param_1 + 0x22c) + *(int *)(param_1 + 0x224) +
           (uint)CARRY4(*(uint *)(param_1 + 0x228),*(uint *)(param_1 + 0x220));
  lVar12 = FUN_020bf290(uVar7,iVar10,*(int *)(param_1 + 0x204),*(int *)(param_1 + 0x204) >> 0x1f);
  if (lVar12 != 0) {
    FUN_0208eb48(1,DAT_0208cb18);
  }
  uVar3 = *(uint *)(param_1 + 0x228) + *(uint *)(param_1 + 0x230);
  uVar4 = uVar3 - uVar7;
  iVar6 = (*(int *)(param_1 + 0x22c) + *(int *)(param_1 + 0x234) +
          (uint)CARRY4(*(uint *)(param_1 + 0x228),*(uint *)(param_1 + 0x230))) -
          (iVar10 + (uint)(uVar3 < uVar7));
  if ((int)(iVar2 - (iVar6 + (uint)(uVar8 < uVar4))) < 0 !=
      (SBORROW4(iVar2,iVar6) != SBORROW4(iVar2 - iVar6,(uint)(uVar8 < uVar4)))) {
    iVar6 = iVar2;
    uVar4 = uVar8;
  }
  if (0 < (int)(iVar6 + (uint)(uVar4 != 0)) != SBORROW4(-iVar6,(uint)(uVar4 != 0))) {
    *(undefined4 *)(param_1 + 0x154) = *(undefined4 *)(param_1 + 0x1c8);
    *(undefined4 *)(param_1 + 0x158) = *(undefined4 *)(param_1 + 0x1b8);
    *(int *)(param_1 + 0x160) = param_1 + 0x1cc;
    *(int *)(param_1 + 0x164) = param_1 + 0x214;
    *(int **)(param_1 + 0x168) = param_2;
    *(int *)(param_1 + 0x16c) = param_3;
    *(uint *)(param_1 + 0x17c) = uVar7;
    *(int *)(param_1 + 0x180) = iVar10;
    *(undefined4 *)(param_1 + 0x184) = *(undefined4 *)(param_1 + 0x10);
    *(undefined4 *)(param_1 + 0x188) = *(undefined4 *)(param_1 + 0x14);
    *(int *)(param_1 + 0x1a4) = param_1 + 0x218;
    *(undefined4 *)(param_1 + 0x144) = *(undefined4 *)(param_1 + 0x1c4);
    *(undefined4 *)(param_1 + 0x148) = 3;
    *(int *)(param_1 + 0x150) = param_1;
    uVar7 = *(uint *)(param_1 + 0x220);
    *(uint *)(param_1 + 0x220) = uVar7 + uVar8;
    *(uint *)(param_1 + 0x224) = *(int *)(param_1 + 0x224) + iVar2 + (uint)CARRY4(uVar7,uVar8);
    uVar1 = DAT_0208cb1c;
    *(undefined4 *)(param_1 + 0x15c) = 1;
    FUN_02088444(uVar5,param_1 + 0x13c,uVar1);
    return;
  }
  *(undefined4 *)(param_1 + 0x15c) = 2;
  return;
}

