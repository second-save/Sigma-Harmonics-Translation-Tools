// FUN_0208e4a0 entry 0x8DCA0


int * FUN_0208e4a0(int param_1,int *param_2,int param_3,int param_4,undefined4 param_5)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  
  iVar1 = FUN_0208e320();
  uVar2 = FUN_0208dff4(param_2,param_5);
  uVar3 = uVar2 << 0x10;
  if (param_3 == param_2[2]) {
    uVar3 = (uint)*(ushort *)((int)param_2 + 0xe);
  }
  if (param_3 != param_2[2] || (uVar2 & 0xffff) != uVar3) {
    iVar4 = FUN_0208df78(iVar1 - param_3,param_5);
    piVar6 = (int *)(iVar4 - 0x1cU & 0xfffffff8);
    piVar5 = (int *)FUN_0208e2ac(param_2);
    if (piVar5 <= piVar6) {
      *(short *)((int)piVar6 + 0xe) = (short)iVar4 - ((short)piVar6 + 0x1c);
      piVar6[2] = param_3;
      *(undefined1 *)((int)piVar6 + 0xd) = 2;
      piVar6[1] = param_2[1];
      *piVar6 = (int)param_2;
      *(short *)(piVar6 + 4) = (short)((uint)(((iVar1 - param_3) - iVar4) * 0x10000) >> 0x10);
      piVar6[5] = param_4;
      *(undefined1 *)(piVar6 + 3) = 1;
      FUN_0208dfbc(piVar6);
      iVar1 = FUN_0208e2bc(piVar6);
      *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + iVar1;
      if ((undefined4 *)param_2[1] != (undefined4 *)0x0) {
        *(undefined4 *)param_2[1] = piVar6;
      }
      param_2[1] = (int)piVar6;
      iVar1 = FUN_0208e2bc(piVar6);
      param_2[2] = param_2[2] - iVar1;
      iVar1 = FUN_0208df64(piVar6);
      if (iVar1 == 1) {
        *(int **)(param_1 + 0x14) = piVar6;
      }
      return piVar6;
    }
    param_2[5] = param_4;
    *(undefined1 *)((int)param_2 + 0xd) = 2;
    *(undefined1 *)(param_2 + 3) = 1;
    FUN_0208dfbc(param_2);
    iVar1 = FUN_0208e2bc(param_2);
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + iVar1;
    return param_2;
  }
  param_2[5] = param_4;
  *(undefined1 *)((int)param_2 + 0xd) = 2;
  *(undefined1 *)(param_2 + 3) = 1;
  FUN_0208dfbc(param_2);
  iVar1 = FUN_0208e2bc(param_2);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + iVar1;
  return param_2;
}

