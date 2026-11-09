// FUN_0208a898 @ 0x08A200


void FUN_0208a898(undefined4 *param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  longlong lVar6;
  undefined8 uVar7;
  ulonglong uVar8;
  
  *param_2 = 0;
  uVar5 = param_1[1];
  switch(uVar5) {
  case 0:
    break;
  case 1:
    iVar3 = (**(code **)(*(int *)param_1[3] + 0x40))();
    if (iVar3 == 1) {
      uVar5 = 2;
    }
    break;
  case 2:
    iVar3 = FUN_0208de8c(*param_1,0x800,DAT_0208acb0,0x20);
    param_1[4] = iVar3;
    if (iVar3 == 0) {
      FUN_0208eb48(0,DAT_0208acb4);
      *param_2 = 0xfffffffd;
      param_1[1] = 0xffffffff;
    }
    else {
      (**(code **)(*(int *)param_1[3] + 0x20))((int *)param_1[3],iVar3,0x800,0,DAT_0208acb8);
      uVar5 = 3;
    }
    break;
  case 3:
    iVar3 = (**(code **)(*(int *)param_1[3] + 0x38))();
    if (iVar3 == 2) {
      iVar3 = FUN_0208a388(param_1 + 7,param_1 + 9,param_1[4],*param_1);
      if (iVar3 == 1) {
        lVar6 = FUN_0208a2c4(param_1 + 9);
        if (lVar6 == 0) {
          lVar6 = FUN_0208a2e4(param_1 + 9);
          if (lVar6 != 0) {
            uVar5 = 6;
          }
        }
        else {
          uVar5 = 4;
        }
      }
      FUN_0208a608(*param_1,param_1 + 4);
    }
    break;
  case 4:
    uVar7 = FUN_0208a2b4(param_1 + 9);
    uVar8 = FUN_0208a2c4(param_1 + 9);
    (**(code **)(*(int *)param_1[3] + 0x48))
              ((int *)param_1[3],(int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,param_2);
    if ((uVar8 & 0x1f) != 0) {
      lVar6 = ((longlong)uVar8 >> 5) + 1;
      uVar4 = (uint)lVar6;
      uVar8 = CONCAT44((int)((ulonglong)lVar6 >> 0x20) * 0x20 | uVar4 >> 0x1b,uVar4 * 0x20);
    }
    iVar3 = FUN_0208de8c(*param_1,(int)uVar8,DAT_0208acbc,0x20);
    param_1[5] = iVar3;
    if (iVar3 == 0) {
      FUN_0208ebe0(0,DAT_0208acc0,0xfffffffd);
      uVar5 = 0xffffffff;
    }
    else {
      (**(code **)(*(int *)param_1[3] + 0x20))
                ((int *)param_1[3],iVar3,(int)uVar8,(int)(uVar8 >> 0x20),DAT_0208acb8);
      uVar5 = 5;
    }
    break;
  case 5:
    iVar3 = (**(code **)(*(int *)param_1[3] + 0x38))();
    if ((iVar3 == 2) &&
       (iVar3 = FUN_0208a304(param_1 + 9,param_1 + 0x1d,param_1[5],*param_1), iVar3 == 1)) {
      lVar6 = FUN_0208a2e4(param_1 + 9);
      if (lVar6 == 0) {
        uVar5 = 8;
      }
      else {
        uVar5 = 6;
      }
    }
    break;
  case 6:
    iVar3 = (**(code **)(*(int *)param_1[3] + 0x38))();
    if (iVar3 == 2) {
      uVar7 = FUN_0208a2d4(param_1 + 9);
      uVar8 = FUN_0208a2e4(param_1 + 9);
      (**(code **)(*(int *)param_1[3] + 0x48))
                ((int *)param_1[3],(int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,param_2);
      if ((uVar8 & 0x1f) != 0) {
        lVar6 = ((longlong)uVar8 >> 5) + 1;
        uVar4 = (uint)lVar6;
        uVar8 = CONCAT44((int)((ulonglong)lVar6 >> 0x20) * 0x20 | uVar4 >> 0x1b,uVar4 * 0x20);
      }
      iVar3 = FUN_0208de8c(*param_1,(int)uVar8,DAT_0208acc4,0x20);
      param_1[6] = iVar3;
      if (iVar3 == 0) {
        FUN_0208ebe0(0,DAT_0208acc8,0xfffffffd);
        uVar5 = 0xffffffff;
      }
      else {
        (**(code **)(*(int *)param_1[3] + 0x20))
                  ((int *)param_1[3],iVar3,(int)uVar8,(int)(uVar8 >> 0x20),DAT_0208acb8);
        uVar5 = 7;
      }
    }
    break;
  case 7:
    iVar3 = (**(code **)(*(int *)param_1[3] + 0x38))();
    if ((iVar3 == 2) &&
       (iVar3 = FUN_0208a328(param_1 + 9,param_1 + 0x1f,param_1[6],*param_1), iVar3 == 1)) {
      uVar5 = 8;
    }
    break;
  case 8:
    break;
  default:
    puVar1 = (undefined4 *)param_1[3];
    if (puVar1 != (undefined4 *)0x0) {
      (**(code **)*puVar1)(puVar1,param_2,*(code **)*puVar1,param_4,param_4);
      param_1[3] = 0;
    }
    *param_2 = 0xffffffff;
  }
  piVar2 = (int *)param_1[3];
  if ((piVar2 != (int *)0x0) &&
     (((iVar3 = (**(code **)(*piVar2 + 0x34))(piVar2,param_2), iVar3 == 4 ||
       (iVar3 = (**(code **)(*(int *)param_1[3] + 0x38))((int *)param_1[3],param_2), iVar3 == 4)) ||
      (iVar3 = (**(code **)(*(int *)param_1[3] + 0x3c))((int *)param_1[3],param_2), iVar3 == 4)))) {
    uVar5 = 0xffffffff;
  }
  param_1[1] = uVar5;
  return;
}

