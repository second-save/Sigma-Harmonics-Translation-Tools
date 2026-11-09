// FUN_0208bf24 entry 0x8B724


void FUN_0208bf24(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined1 *puVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined1 *puVar9;
  undefined4 *puVar10;
  undefined1 local_60 [32];
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 uStack_1c;
  
  uStack_1c = param_4;
  iVar4 = FUN_0208db74();
  if (iVar4 == 0) {
    FUN_0208eb48(0,DAT_0208c228);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  iVar4 = FUN_0208cd20(param_1);
  if (iVar4 == 1) {
    FUN_0208eb48(0,DAT_0208c22c);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  if ((iVar4 == 2) && (iVar4 = FUN_0208cd78(param_1), iVar4 != 2)) {
    FUN_0208eb48(0,DAT_0208c230);
    FUN_0208dcd0(param_1,0xffffffff);
    return;
  }
  puVar10 = *(undefined4 **)(param_1 + 0x1c8);
  *(undefined1 *)(param_1 + 0x18) = 0;
  if (*(int *)(param_1 + 0x1b4) == 0) {
    FUN_020b5654(param_1 + 0x18,param_2);
  }
  else {
    FUN_02087570(*(int *)(param_1 + 0x1b4),param_2,param_1 + 0x18,0x80,DAT_0208c234);
  }
  iVar4 = (**(code **)*puVar10)(puVar10,param_1 + 0x18,local_60);
  if (iVar4 != 0) {
    *(undefined4 *)(param_1 + 0x218) = 0;
    *(undefined4 *)(param_1 + 0x21c) = 0;
    *(undefined4 *)(param_1 + 0x220) = 0;
    *(undefined4 *)(param_1 + 0x224) = 0;
    *(undefined4 *)(param_1 + 0xc4) = 0;
    *(undefined4 *)(param_1 + 0x98) = param_3;
    puVar9 = local_60;
    *(undefined4 *)(param_1 + 0x210) = param_4;
    puVar5 = (undefined1 *)(param_1 + 0x1cc);
    iVar4 = 0x10;
    do {
      uVar1 = *puVar9;
      uVar2 = puVar9[1];
      puVar9 = puVar9 + 2;
      iVar4 = iVar4 + -1;
      *puVar5 = uVar1;
      puVar5[1] = uVar2;
      puVar5 = puVar5 + 2;
    } while (iVar4 != 0);
    *(undefined4 *)(param_1 + 0x1ec) = local_40;
    *(undefined4 *)(param_1 + 0x1f0) = local_3c;
    *(undefined4 *)(param_1 + 500) = local_38;
    *(undefined4 *)(param_1 + 0x1f8) = local_34;
    *(undefined4 *)(param_1 + 0x1fc) = local_30;
    *(undefined4 *)(param_1 + 0x200) = local_2c;
    *(undefined4 *)(param_1 + 0x204) = local_28;
    *(undefined4 *)(param_1 + 0x208) = local_24;
    *(undefined4 *)(param_1 + 0x20c) = local_20;
    iVar4 = FUN_020b5520(param_1 + 0x18);
    iVar7 = 0;
    if (0 < iVar4) {
      do {
        iVar6 = param_1 + iVar7;
        iVar7 = iVar7 + 1;
        if (*(char *)(iVar6 + 0x18) == '\\') {
          *(undefined1 *)(iVar6 + 0x18) = 0x2f;
        }
      } while (iVar7 < iVar4);
    }
    iVar4 = FUN_020848b0(param_1 + 0x18,*(undefined4 *)(param_1 + 0x98),
                         *(undefined4 *)(param_1 + 0x210),param_1 + 0x214,param_1 + 0x218,
                         DAT_0208c234);
    if (iVar4 == 0) {
      uVar8 = *(undefined4 *)(DAT_0208c23c + *(int *)(param_1 + 0x1ec) * 4);
      FUN_0208dd88(param_1,param_1 + 0xd4,0x3c,0);
      *(undefined4 *)(param_1 + 0xec) = *(undefined4 *)(param_1 + 0x1c8);
      *(int *)(param_1 + 0xf4) = param_1 + 0x18;
      *(undefined4 *)(param_1 + 0xf8) = *(undefined4 *)(param_1 + 0x98);
      *(undefined4 *)(param_1 + 0xfc) = *(undefined4 *)(param_1 + 0x210);
      *(int *)(param_1 + 0x108) = param_1 + 0x214;
      uVar3 = DAT_0208c234;
      *(undefined4 *)(param_1 + 0xf0) = *(undefined4 *)(param_1 + 0x1b8);
      *(undefined4 *)(param_1 + 0xdc) = *(undefined4 *)(param_1 + 0x1c4);
      *(undefined4 *)(param_1 + 0xe0) = 1;
      *(int *)(param_1 + 0xe8) = param_1;
      *(undefined4 *)(param_1 + 0xc0) = 1;
      FUN_02088444(uVar8,param_1 + 0xd4,uVar3);
      return;
    }
    FUN_0208dd88(param_1,param_1 + 0x9c,0x20,0);
    *(int *)(param_1 + 0xa4) = param_1 + 0x18;
    *(undefined4 *)(param_1 + 0xa8) = *(undefined4 *)(param_1 + 0x98);
    *(undefined4 *)(param_1 + 0xac) = *(undefined4 *)(param_1 + 0x210);
    uVar3 = DAT_0208c234;
    *(undefined4 *)(param_1 + 0xb0) = *(undefined4 *)(param_1 + 0x214);
    *(undefined4 *)(param_1 + 0xb4) = *(undefined4 *)(param_1 + 0x218);
    *(undefined4 *)(param_1 + 0xb8) = *(undefined4 *)(param_1 + 0x21c);
    FUN_02084814(param_1 + 0x9c,uVar3);
    *(undefined4 *)(param_1 + 0xbc) = 1;
    *(undefined4 *)(param_1 + 0xc0) = 2;
    return;
  }
  FUN_0208eb48(0,DAT_0208c238);
  FUN_0208dcd0(param_1,0xffffffff);
  return;
}

