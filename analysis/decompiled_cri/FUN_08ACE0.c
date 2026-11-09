// strings: ['7102302:Can not add callback function any more.', 'E2006073175:Same packet has already been on the queue.', '2007012921:Failed to enter critical section.', '012922:Failed to leave critical section.']


undefined8
FUN_0208b4e0(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
            int param_7)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  if (param_2 == 0) {
    FUN_0208eb48(0,DAT_0208b78c);
    return 0xffffffffffffffff;
  }
  if (param_4 < 0) {
    FUN_0208eb60(0,DAT_0208b790);
    return 0xfffffffffffffffe;
  }
  if (param_5 == 0) {
    FUN_0208eb48(0,DAT_0208b794);
    return 0xfffffffffffffffd;
  }
  if (param_7 < 0) {
    FUN_0208eb60(0,DAT_0208b798,param_6);
    return 0xfffffffffffffffc;
  }
  if ((param_6 < 0x200) ||
     (uVar2 = param_3 >> 0x1f, (param_3 * 0x8000000 + uVar2 >> 0x1b | uVar2 << 5) != uVar2)) {
    iVar3 = FUN_020adaec(param_2,param_3,0);
    if (iVar3 == 0) {
      FUN_0208eb60(0,DAT_0208b79c,param_3);
      iVar3 = 0;
    }
    else {
      iVar5 = FUN_020adadc(param_2,param_5,param_6);
      iVar3 = param_6;
      if (iVar5 < 0) {
        FUN_0208eb60(0,DAT_0208b7a0,iVar5);
        iVar3 = iVar5;
      }
    }
  }
  else {
    iVar5 = param_6;
    if ((((param_3 * 0x800000 + uVar2 >> 0x17 | uVar2 << 9) != uVar2) ||
        (uVar2 = param_6 >> 0x1f, (param_6 * 0x800000 + uVar2 >> 0x17 | uVar2 << 9) != uVar2)) &&
       (iVar6 = ((int)(param_3 + 0x1ff + ((uint)(param_3 + 0x1ff >> 8) >> 0x17)) >> 9) * 0x200 -
                param_3, iVar6 != 0)) {
      iVar3 = FUN_020adaec(param_2,param_3,0);
      if (iVar3 == 0) {
        FUN_0208eb60(0,DAT_0208b7a4,param_3);
        iVar3 = 0;
      }
      else {
        iVar5 = FUN_020adadc(param_2,param_5,iVar6);
        iVar3 = iVar6;
        if (iVar5 < 0) {
          FUN_0208eb60(0,DAT_0208b7a8,iVar5);
          iVar3 = iVar5;
        }
      }
      if (iVar3 < 0) goto LAB_0208b774;
      param_3 = param_3 + iVar6;
      iVar5 = param_6 - iVar6;
      param_5 = param_5 + iVar6;
    }
    iVar1 = (int)(iVar5 + ((uint)(iVar5 >> 8) >> 0x17)) >> 9;
    iVar6 = iVar1 * 0x200;
    if (iVar6 != 0) {
      iVar3 = FUN_020adaec(param_2,param_3,0);
      if (iVar3 == 0) {
        FUN_0208eb60(0,DAT_0208b7ac,param_3);
        iVar3 = 0;
      }
      else {
        iVar4 = FUN_020adadc(param_2,param_5,iVar6);
        iVar3 = iVar6;
        if (iVar4 < 0) {
          FUN_0208eb60(0,DAT_0208b7b0,iVar4);
          iVar3 = iVar4;
        }
      }
      if (iVar3 < 0) goto LAB_0208b774;
    }
    iVar3 = iVar5 + iVar1 * -0x200;
    if (0 < iVar3) {
      iVar5 = FUN_020adaec(param_2,param_3 + iVar6,0);
      if (iVar5 == 0) {
        FUN_0208eb60(0,DAT_0208b7b4,param_3 + iVar6);
        iVar3 = 0;
      }
      else {
        iVar5 = FUN_020adadc(param_2,param_5 + iVar6,iVar3);
        if (iVar5 < 0) {
          FUN_0208eb60(0,DAT_0208b7b8,iVar5);
          iVar3 = iVar5;
        }
      }
      if (iVar3 < 0) goto LAB_0208b774;
    }
    iVar3 = param_6;
  }
LAB_0208b774:
  if (iVar3 < 0) {
    iVar3 = -5;
    iVar5 = -1;
  }
  else {
    iVar5 = iVar3 >> 0x1f;
  }
  return CONCAT44(iVar5,iVar3);
}

