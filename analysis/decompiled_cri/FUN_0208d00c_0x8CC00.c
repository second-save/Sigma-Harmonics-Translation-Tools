// FUN_0208d00c entry 0x8C80C


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_0208d00c(int param_1)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  uint uVar9;
  undefined4 uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  int iVar17;
  int *piVar18;
  undefined4 uVar19;
  int iVar20;
  uint uVar21;
  uint uVar22;
  int iVar23;
  uint uVar24;
  int iVar25;
  bool bVar26;
  bool bVar27;
  longlong lVar28;
  ulonglong uVar29;
  longlong lVar30;
  uint uStack_8c;
  int iStack_88;
  uint uStack_84;
  int iStack_80;
  uint uStack_68;
  int iStack_64;
  
  *(undefined4 *)(param_1 + 0x1b0) = 1;
  uVar24 = *(uint *)(param_1 + 0x17c) + *(uint *)(param_1 + 0x18c);
  uVar15 = **(uint **)(param_1 + 0x1a4);
  iVar23 = *(int *)(param_1 + 0x180) + *(int *)(param_1 + 400) +
           (uint)CARRY4(*(uint *)(param_1 + 0x17c),*(uint *)(param_1 + 0x18c));
  uVar16 = uVar15 - uVar24;
  bVar27 = false;
  iVar17 = (*(uint **)(param_1 + 0x1a4))[1] - (iVar23 + (uint)(uVar15 < uVar24));
  iVar13 = *(int *)(param_1 + 0x170) * 0xc;
  iVar2 = *(int *)(param_1 + 0x160);
  piVar18 = *(int **)(param_1 + 0x154);
  uVar19 = *(undefined4 *)(param_1 + 0x158);
  iVar3 = *(int *)(param_1 + 0x168) + iVar13;
  iVar20 = *(int *)(*(int *)(param_1 + 0x168) + iVar13);
  uVar10 = **(undefined4 **)(param_1 + 0x164);
  uVar11 = *(uint *)(iVar3 + 4);
  iVar3 = *(int *)(iVar3 + 8);
  iVar13 = *(int *)(param_1 + 0x174);
  uVar15 = *(uint *)(param_1 + 0x184);
  iVar4 = *(int *)(param_1 + 0x188);
  lVar30 = *(longlong *)(param_1 + 0x184);
  uVar5 = *(uint *)(param_1 + 0x194);
  iVar6 = *(int *)(param_1 + 0x198);
  uVar7 = *(uint *)(iVar2 + 0x30);
  iVar25 = *(int *)(iVar2 + 0x38);
  uVar8 = *(undefined4 *)(iVar2 + 0x3c);
  if (0 < (int)(iVar17 + (uint)(uVar16 != 0)) == SBORROW4(-iVar17,(uint)(uVar16 != 0))) {
    *(undefined4 *)(param_1 + 0x1ac) = 1;
    return;
  }
  lVar28 = FUN_020bf2a0(uVar24,iVar23,iVar25,iVar25 >> 0x1f);
  uVar14 = (uint)(lVar28 * iVar25);
  iVar25 = (int)((ulonglong)(lVar28 * iVar25) >> 0x20);
  uVar9 = uVar24 - uVar14;
  iVar23 = iVar23 - (iVar25 + (uint)(uVar24 < uVar14));
  uVar24 = uVar11 - uVar5;
  iVar6 = iVar3 - (iVar6 + (uint)(uVar11 < uVar5));
  if (0 < (int)(iVar6 + (uint)(uVar24 != 0)) == SBORROW4(-iVar6,(uint)(uVar24 != 0))) {
    *(undefined4 *)(param_1 + 0x1ac) = 1;
    return;
  }
  uVar21 = iVar20 + iVar13;
  uVar22 = -*(int *)(iVar2 + 0x3c) & (uVar21 + *(int *)(iVar2 + 0x3c)) - 1;
  uVar5 = uVar24;
  iVar2 = iVar6;
  if (uVar21 != uVar22) {
    uVar12 = uVar22 - uVar21;
    uVar5 = uVar24 - uVar12;
    iVar2 = iVar6 - (((int)uVar12 >> 0x1f) + (uint)(uVar24 < uVar12));
  }
  iVar13 = (int)uVar7 >> 0x1f;
  lVar28 = FUN_020bf2a0(uVar5,iVar2,uVar7,iVar13);
  lVar28 = lVar28 * (int)uVar7;
  iVar2 = (int)((ulonglong)lVar28 >> 0x20) - (iVar23 + (uint)((uint)lVar28 < uVar9));
  bVar26 = (uint)lVar28 - uVar9 < uVar7;
  if ((int)(iVar2 - (iVar13 + (uint)bVar26)) < 0 !=
      (SBORROW4(iVar2,iVar13) != SBORROW4(iVar2 - iVar13,(uint)bVar26))) {
    uVar5 = uVar7 - 1;
    uVar29 = FUN_020bf2a0(uVar9 + 1 + uVar5,
                          iVar23 + (uint)(0xfffffffe < uVar9) + ((int)uVar5 >> 0x1f) +
                          (uint)CARRY4(uVar9 + 1,uVar5),uVar7,iVar13);
    lVar28 = uVar29 * (longlong)(int)uVar7;
    uVar22 = FUN_0208dec4(uVar19,(int)((uVar29 & 0xffffffff) * (ulonglong)uVar7),0,uVar8);
    if (uVar22 == 0) {
      FUN_0208eb48(0,DAT_0208d53c);
      *(undefined4 *)(param_1 + 0x1b0) = 0;
      return;
    }
    bVar27 = true;
  }
  iStack_80 = (int)((ulonglong)lVar28 >> 0x20);
  uStack_84 = (uint)lVar28;
  uVar5 = uVar9 + uVar16;
  iVar2 = iVar23 + iVar17 + (uint)CARRY4(uVar9,uVar16);
  lVar1 = CONCAT44(iVar2,uVar5);
  if ((int)(iVar2 - (iStack_80 + (uint)(uVar5 < uStack_84))) < 0 ==
      (SBORROW4(iVar2,iStack_80) != SBORROW4(iVar2 - iStack_80,(uint)(uVar5 < uStack_84)))) {
    lVar1 = lVar28;
  }
  uVar5 = uVar7 - 1;
  lVar28 = FUN_020bf2a0((uint)lVar1 + uVar5,
                        (int)((ulonglong)lVar1 >> 0x20) + ((int)uVar5 >> 0x1f) +
                        (uint)CARRY4((uint)lVar1,uVar5),uVar7,iVar13);
  lVar28 = lVar28 * (int)uVar7;
  iVar2 = (int)((ulonglong)lVar28 >> 0x20);
  bVar26 = (uint)lVar28 < uVar15;
  if ((int)(iVar2 - (iVar4 + (uint)bVar26)) < 0 ==
      (SBORROW4(iVar2,iVar4) != SBORROW4(iVar2 - iVar4,(uint)bVar26))) {
    lVar28 = lVar30;
  }
  iStack_88 = (int)((ulonglong)lVar28 >> 0x20);
  uStack_8c = (uint)lVar28;
  lVar30 = (**(code **)(*piVar18 + 0x10))(piVar18,uVar10,uVar14,iVar25);
  iVar2 = (int)((ulonglong)lVar30 >> 0x20);
  uVar15 = (uint)lVar30;
  if (-1 < lVar30) {
    if ((int)(iVar2 - (iStack_88 + (uint)(uVar15 < uStack_8c))) < 0 !=
        (SBORROW4(iVar2,iStack_88) != SBORROW4(iVar2 - iStack_88,(uint)(uVar15 < uStack_8c)))) {
      FUN_0208dd88(param_1,uVar22 + uVar15,uStack_8c - uVar15,
                   iStack_88 - (iVar2 + (uint)(uStack_8c < uVar15)));
    }
    uVar5 = uVar15 - uVar9;
    iVar2 = iVar2 - (iVar23 + (uint)(uVar15 < uVar9));
    if ((uVar21 != uVar22) ||
       (uStack_68 = uVar5, iStack_64 = iVar2,
       0 < (int)(iVar23 + (uint)(uVar9 != 0)) != SBORROW4(-iVar23,(uint)(uVar9 != 0)))) {
      uVar15 = 0;
      iStack_64 = iVar6;
      uStack_68 = uVar24;
      if ((int)(iVar6 - (iVar2 + (uint)(uVar24 < uVar5))) < 0 ==
          (SBORROW4(iVar6,iVar2) != SBORROW4(iVar6 - iVar2,(uint)(uVar24 < uVar5)))) {
        iStack_64 = iVar2;
        uStack_68 = uVar5;
      }
      iVar2 = 0;
      if (0 < (int)(iStack_64 + (uint)(uStack_68 != 0)) !=
          SBORROW4(-iStack_64,(uint)(uStack_68 != 0))) {
        do {
          *(undefined1 *)(uVar21 + uVar15) = *(undefined1 *)(uVar22 + uVar9 + uVar15);
          bVar26 = 0xfffffffe < uVar15;
          uVar15 = uVar15 + 1;
          iVar2 = iVar2 + (uint)bVar26;
        } while ((int)(iVar2 - (iStack_64 + (uint)(uVar15 < uStack_68))) < 0 !=
                 (SBORROW4(iVar2,iStack_64) !=
                 SBORROW4(iVar2 - iStack_64,(uint)(uVar15 < uStack_68))));
      }
    }
    if (bVar27) {
      FUN_0208defc(uVar19,uVar22);
    }
    uVar15 = *(uint *)(param_1 + 0x174);
    uVar5 = uStack_8c - uVar9;
    iStack_88 = iStack_88 - (iVar23 + (uint)(uStack_8c < uVar9));
    *(uint *)(param_1 + 0x174) = uVar15 + uVar5;
    *(uint *)(param_1 + 0x178) = *(int *)(param_1 + 0x178) + iStack_88 + (uint)CARRY4(uVar15,uVar5);
    uVar15 = *(uint *)(param_1 + 0x18c);
    *(uint *)(param_1 + 0x18c) = uVar15 + uVar5;
    *(uint *)(param_1 + 400) = *(int *)(param_1 + 400) + iStack_88 + (uint)CARRY4(uVar15,uVar5);
    uVar15 = *(uint *)(param_1 + 0x194);
    *(uint *)(param_1 + 0x194) = uVar15 + uStack_68;
    iVar2 = *(int *)(param_1 + 0x198) + iStack_64 + (uint)CARRY4(uVar15,uStack_68);
    *(int *)(param_1 + 0x198) = iVar2;
    bVar27 = *(uint *)(param_1 + 0x194) < uVar11;
    if (((int)(iVar2 - (iVar3 + (uint)bVar27)) < 0 !=
         (SBORROW4(iVar2,iVar3) != SBORROW4(iVar2 - iVar3,(uint)bVar27))) && (lVar28 == lVar30)) {
      return;
    }
    *(undefined4 *)(param_1 + 0x1ac) = 1;
    return;
  }
  if (bVar27) {
    FUN_0208defc(uVar19,uVar22);
  }
  *(undefined4 *)(param_1 + 0x1b0) = 0;
  return;
}

