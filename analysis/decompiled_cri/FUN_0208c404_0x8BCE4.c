// FUN_0208c404 entry 0x8BC04


void FUN_0208c404(int param_1,int param_2,uint param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  int extraout_r1;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  bool bVar8;
  longlong lVar9;
  
  if (param_2 == 0) {
    FUN_0208eb48(0,DAT_0208c6e4);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  if (param_4 < 0) {
    FUN_0208eb48(0,DAT_0208c6e8);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  iVar2 = FUN_0208cd20();
  if (iVar2 == 0) {
    FUN_0208eb48(0,DAT_0208c6ec);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  iVar2 = FUN_0208cd78(param_1);
  if (iVar2 - 1U < 2) {
    FUN_0208eb48(0,DAT_0208c6f0);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  iVar2 = FUN_0208cdd0(param_1);
  if (iVar2 == 1) {
    FUN_0208eb48(0,DAT_0208c6f4);
    return;
  }
  bVar8 = *(int *)(param_1 + 0x208) != 0;
  if (bVar8) {
    iVar2 = *(int *)(param_1 + 0x1fc);
  }
  if (!bVar8 || iVar2 == 0) {
    FUN_0208eb48(0,DAT_0208c6f8);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  if (*(int *)(param_1 + 0x1f0) == 0) {
    FUN_0208eb48(0,DAT_0208c6fc);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  FUN_020bf498(param_2);
  if (extraout_r1 != 0) {
    FUN_0208eb48(1,DAT_0208c700);
  }
  lVar9 = FUN_020bf290(param_3,param_4,*(int *)(param_1 + 0x1fc),*(int *)(param_1 + 0x1fc) >> 0x1f);
  if (lVar9 != 0) {
    FUN_0208eb48(1,DAT_0208c704);
  }
  uVar6 = *(undefined4 *)(DAT_0208c708 + *(int *)(param_1 + 0x1ec) * 4);
  FUN_0208dd88(param_1,param_1 + 0x13c,0x78,0);
  iVar2 = FUN_0208cd20(param_1);
  if (1 < iVar2 - 3U) {
    uVar7 = *(uint *)(param_1 + 0x228) + *(uint *)(param_1 + 0x220);
    iVar2 = *(int *)(param_1 + 0x22c) + *(int *)(param_1 + 0x224) +
            (uint)CARRY4(*(uint *)(param_1 + 0x228),*(uint *)(param_1 + 0x220));
    lVar9 = FUN_020bf290(uVar7,iVar2,*(int *)(param_1 + 0x204),*(int *)(param_1 + 0x204) >> 0x1f);
    if (lVar9 != 0) {
      FUN_0208eb48(1,DAT_0208c70c);
    }
    uVar3 = *(uint *)(param_1 + 0x228) + *(uint *)(param_1 + 0x230);
    uVar5 = uVar3 - uVar7;
    iVar4 = (*(int *)(param_1 + 0x22c) + *(int *)(param_1 + 0x234) +
            (uint)CARRY4(*(uint *)(param_1 + 0x228),*(uint *)(param_1 + 0x230))) -
            (iVar2 + (uint)(uVar3 < uVar7));
    if ((int)(param_4 - (iVar4 + (uint)(param_3 < uVar5))) < 0 !=
        (SBORROW4(param_4,iVar4) != SBORROW4(param_4 - iVar4,(uint)(param_3 < uVar5)))) {
      iVar4 = param_4;
      uVar5 = param_3;
    }
    if (0 < (int)(iVar4 + (uint)(uVar5 != 0)) != SBORROW4(-iVar4,(uint)(uVar5 != 0))) {
      *(int *)(param_1 + 200) = param_2;
      *(uint *)(param_1 + 0xcc) = uVar5;
      *(int *)(param_1 + 0xd0) = iVar4;
      *(undefined4 *)(param_1 + 0x154) = *(undefined4 *)(param_1 + 0x1c8);
      *(undefined4 *)(param_1 + 0x158) = *(undefined4 *)(param_1 + 0x1b8);
      *(int *)(param_1 + 0x160) = param_1 + 0x1cc;
      *(int *)(param_1 + 0x164) = param_1 + 0x214;
      *(int *)(param_1 + 0x168) = param_1 + 200;
      *(undefined4 *)(param_1 + 0x16c) = 1;
      *(uint *)(param_1 + 0x17c) = uVar7;
      *(int *)(param_1 + 0x180) = iVar2;
      *(undefined4 *)(param_1 + 0x184) = *(undefined4 *)(param_1 + 0x10);
      *(undefined4 *)(param_1 + 0x188) = *(undefined4 *)(param_1 + 0x14);
      *(int *)(param_1 + 0x1a4) = param_1 + 0x218;
      *(undefined4 *)(param_1 + 0x144) = *(undefined4 *)(param_1 + 0x1c4);
      *(undefined4 *)(param_1 + 0x148) = 3;
      *(int *)(param_1 + 0x150) = param_1;
      uVar7 = *(uint *)(param_1 + 0x220);
      *(uint *)(param_1 + 0x220) = uVar7 + param_3;
      *(uint *)(param_1 + 0x224) = *(int *)(param_1 + 0x224) + param_4 + (uint)CARRY4(uVar7,param_3)
      ;
      uVar1 = DAT_0208c710;
      *(undefined4 *)(param_1 + 0x15c) = 1;
      FUN_02088444(uVar6,param_1 + 0x13c,uVar1);
      return;
    }
    *(undefined4 *)(param_1 + 0x15c) = 2;
    return;
  }
  *(undefined4 *)(param_1 + 0x15c) = 4;
  return;
}

