// FUN_020899e0 @ 0x089200


int FUN_020899e0(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  
  pcVar4 = param_2;
  if (param_2 != (char *)0x0) {
    pcVar4 = (char *)(int)*param_2;
  }
  iVar5 = 0;
  iVar7 = 0;
  if (param_2 != (char *)0x0 && pcVar4 != (char *)0x0) {
    uVar6 = (uint)(*param_1 == '/');
    if (pcVar4 == (char *)0x2f) {
      iVar7 = 1;
    }
    while (iVar5 = FUN_020899a4((int)param_1[uVar6],(int)param_2[iVar7]), iVar5 == 0) {
      uVar6 = uVar6 + 1;
      iVar7 = iVar7 + 1;
    }
    if (iVar5 < 1) {
      return iVar5;
    }
    if (param_2[iVar7] != '\0') {
      return iVar5;
    }
    iVar5 = FUN_020899a4((int)param_1[uVar6],0x2f);
    if (iVar5 != 0) {
      return iVar5;
    }
    iVar5 = uVar6 + 1;
  }
  iVar7 = 0;
  while( true ) {
    cVar1 = param_1[iVar5];
    cVar2 = *(char *)(param_3 + iVar7);
    iVar3 = FUN_020899a4((int)cVar1,(int)cVar2);
    if (iVar3 != 0) {
      return iVar3;
    }
    if (cVar1 == 0 && cVar2 == 0) break;
    iVar5 = iVar5 + 1;
    iVar7 = iVar7 + 1;
  }
  return 0;
}

