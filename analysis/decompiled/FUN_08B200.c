// FUN_0208b9cc @ 0x08B200


void FUN_0208b9cc(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  int local_2c;
  undefined4 uStack_28;
  
  *param_1 = 0;
  uStack_28 = param_4;
  FUN_0208dda0();
  FUN_020881a4(DAT_0208bad4);
  FUN_02084704(DAT_0208bad4);
  iVar6 = FUN_0208e020(DAT_0208bad8,0x1000);
  iVar2 = DAT_0208badc;
  *(int *)(DAT_0208badc + 4) = iVar6;
  iVar5 = DAT_0208baec;
  iVar4 = DAT_0208bae8;
  uVar3 = DAT_0208bae4;
  uVar1 = DAT_0208bad4;
  if (iVar6 == 0) {
    FUN_0208eb48(0,DAT_0208bae0);
    *param_1 = 0xffffffff;
    return;
  }
  iVar6 = 0;
  while( true ) {
    iVar7 = FUN_02088200(*(undefined4 *)(iVar2 + 4),&local_2c);
    *(int *)(iVar5 + iVar6 * 4) = iVar7;
    if ((iVar7 == 0) || (local_2c != 0)) break;
    uVar8 = FUN_020883bc(iVar7,uVar3,0,uVar1);
    *(undefined4 *)(iVar4 + iVar6 * 4) = uVar8;
    iVar6 = iVar6 + 1;
    if (0 < iVar6) {
      FUN_0208ce30();
      return;
    }
  }
  FUN_0208eb48(0,DAT_0208baf0);
  FUN_0208e118(*(undefined4 *)(DAT_0208badc + 4));
  *(undefined4 *)(DAT_0208badc + 4) = 0;
  *param_1 = 0xffffffff;
  return;
}

