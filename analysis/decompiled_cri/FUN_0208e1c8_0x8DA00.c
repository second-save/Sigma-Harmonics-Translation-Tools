// FUN_0208e1c8 entry 0x8D9C8


int * FUN_0208e1c8(int param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  int *piVar2;
  bool bVar3;
  
  piVar2 = *(int **)(param_1 + 0x14);
  do {
    if ((char)piVar2[3] == '\0') {
      if ((param_2 < piVar2[2]) &&
         (*(char *)((int)piVar2 + 0xd) == '\0' || *(char *)((int)piVar2 + 0xd) == '\x02')) {
        return piVar2;
      }
      if (piVar2[2] == param_2) {
        uVar1 = FUN_0208e140(piVar2,param_3);
        bVar3 = uVar1 == 1;
        if (bVar3) {
          uVar1 = (uint)*(byte *)((int)piVar2 + 0xd);
        }
        if (bVar3 && uVar1 == 2) {
          return piVar2;
        }
      }
    }
    piVar2 = (int *)*piVar2;
    if (piVar2 == (int *)0x0) {
      return (int *)0x0;
    }
  } while( true );
}

