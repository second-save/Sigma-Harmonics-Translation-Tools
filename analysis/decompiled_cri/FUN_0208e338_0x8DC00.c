// FUN_0208e338 entry 0x8DB38


int FUN_0208e338(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  uint uVar1;
  ushort uVar2;
  undefined2 uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  int iVar9;
  bool bVar10;
  
  iVar4 = FUN_0208e2bc(param_2);
  uVar2 = FUN_0208dff4(param_2,param_5);
  uVar5 = (uint)uVar2 << 0x10;
  bVar10 = param_3 != *(int *)(param_2 + 8);
  uVar1 = (uint)uVar2;
  if (!bVar10) {
    uVar5 = (uint)*(ushort *)(param_2 + 0xe);
  }
  if (bVar10 || uVar1 != uVar5) {
    iVar6 = FUN_0208e2d8(param_2,param_3,uVar1);
    if (iVar6 == 0) {
      return 0;
    }
    iVar9 = param_3 + 0x1c + uVar1;
    iVar6 = param_2 + iVar9;
    piVar7 = (int *)FUN_0208de80(iVar6);
    uVar5 = (int)piVar7 - iVar6;
    iVar6 = 6;
    piVar8 = piVar7;
    do {
      *(undefined1 *)piVar8 = 0;
      *(undefined1 *)((int)piVar8 + 1) = 0;
      *(undefined1 *)((int)piVar8 + 2) = 0;
      *(undefined1 *)((int)piVar8 + 3) = 0;
      piVar8 = piVar8 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
    uVar3 = FUN_0208dff4(piVar7,0);
    *(undefined2 *)((int)piVar7 + 0xe) = uVar3;
    piVar7[2] = (iVar4 - (iVar9 + (uVar5 & 0xffff))) - (*(ushort *)((int)piVar7 + 0xe) + 0x1c);
    *piVar7 = param_2;
    piVar7[1] = *(int *)(param_2 + 4);
    *(ushort *)(param_2 + 0xe) = uVar2;
    *(int **)(param_2 + 4) = piVar7;
    *(int *)(param_2 + 8) = param_3;
    *(undefined1 *)(param_2 + 0xd) = 1;
    *(undefined4 *)(param_2 + 0x14) = param_4;
    *(short *)(param_2 + 0x10) = (short)(uVar5 * 0x10000 >> 0x10);
    *(undefined1 *)(param_2 + 0xc) = 1;
    FUN_0208dfbc(param_2);
    iVar4 = FUN_0208e2bc(param_2);
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + iVar4;
    if ((undefined4 *)piVar7[1] == (undefined4 *)0x0) {
      *(int **)(param_1 + 0x14) = piVar7;
    }
    else {
      *(undefined4 *)piVar7[1] = piVar7;
    }
  }
  else {
    *(undefined4 *)(param_2 + 0x14) = param_4;
    *(undefined1 *)(param_2 + 0xd) = 1;
    *(undefined1 *)(param_2 + 0xc) = 1;
    FUN_0208dfbc(param_2);
    iVar4 = FUN_0208e2bc(param_2);
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + iVar4;
  }
  return param_2;
}

