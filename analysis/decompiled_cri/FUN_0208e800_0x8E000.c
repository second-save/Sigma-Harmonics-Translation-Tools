// FUN_0208e800 entry 0x8E000


void FUN_0208e800(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  
  if ((char)param_2[3] == '\x01') {
    iVar1 = FUN_0208e2bc(param_2);
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) - iVar1;
  }
  iVar1 = 0;
  piVar3 = (int *)*param_2;
  piVar5 = (int *)param_2[1];
  if (piVar5 != (int *)0x0) {
    iVar1 = piVar5[1];
  }
  *(undefined1 *)(param_2 + 3) = 0;
  piVar4 = param_2;
  if ((piVar3 != (int *)0x0) && (*(char *)(piVar3 + 3) == '\0')) {
    piVar3[1] = (int)piVar5;
    iVar2 = FUN_0208e2bc(param_2);
    piVar3[2] = piVar3[2] + iVar2;
    if (piVar5 != (int *)0x0) {
      *piVar5 = (int)piVar3;
    }
    piVar4 = piVar3;
    if (piVar3[1] == 0) {
      *(int **)(param_1 + 0x14) = piVar3;
    }
  }
  if (piVar5 == (int *)0x0) {
    return;
  }
  if ((char)piVar5[3] != '\0') {
    return;
  }
  piVar4[1] = piVar5[1];
  iVar2 = FUN_0208e2bc(piVar5);
  piVar4[2] = piVar4[2] + iVar2;
  if ((undefined4 *)piVar5[1] != (undefined4 *)0x0) {
    *(undefined4 *)piVar5[1] = piVar4;
  }
  if (piVar4 == param_2) {
    if (iVar1 == 0) {
      *(int **)(param_1 + 0x14) = param_2;
    }
  }
  else if (iVar1 == 0) {
    *(int **)(param_1 + 0x14) = piVar4;
  }
  if (*(char *)((int)piVar5 + 0xd) == '\0') {
    *(undefined1 *)((int)piVar4 + 0xd) = 0;
  }
  if (piVar5[5] == 0) {
    piVar4[5] = 0;
  }
  FUN_0208dfbc(piVar4);
  return;
}

