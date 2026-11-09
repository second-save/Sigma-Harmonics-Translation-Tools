// FUN_0208a6cc @ 0x08A000


undefined4
FUN_0208a6cc(int param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  int iVar1;
  int *piVar2;
  int local_20;
  undefined4 uStack_1c;
  
  uStack_1c = param_4;
  if ((*(int *)(param_1 + 4) == 8) || (iVar1 = FUN_0208ace0(), iVar1 == 1)) {
    FUN_0208a860(param_1);
  }
  if (*(int *)(param_1 + 4) != 0) {
    FUN_0208eb48(0,DAT_0208a854);
    return 0;
  }
  FUN_0208a5a4(param_1 + 0xc);
  piVar2 = (int *)(**(code **)*param_2)(param_2,&local_20);
  *(int **)(param_1 + 0xc) = piVar2;
  if ((piVar2 == (int *)0x0) || (local_20 != 0)) {
    FUN_0208eb48(0,DAT_0208a858);
    return 0;
  }
  (**(code **)(*piVar2 + 0x14))(piVar2,param_3,&local_20);
  if (local_20 != 0) {
    (**(code **)**(undefined4 **)(param_1 + 0xc))(*(undefined4 **)(param_1 + 0xc),DAT_0208a85c);
    return 0;
  }
  if (((*(int *)(param_1 + 0x98) != 0 || *(int *)(param_1 + 0x94) != 0) &&
      (*(int *)(param_1 + 0xa0) != 0 || *(int *)(param_1 + 0x9c) != 0)) &&
     ((**(code **)(**(int **)(param_1 + 0xc) + 0x50))(), local_20 != 0)) {
    (**(code **)**(undefined4 **)(param_1 + 0xc))(*(undefined4 **)(param_1 + 0xc),DAT_0208a85c);
    return 0;
  }
  *(undefined4 *)(param_1 + 0x94) = param_4;
  *(undefined4 *)(param_1 + 0x98) = param_5;
  *(undefined4 *)(param_1 + 0x9c) = param_6;
  *(undefined4 *)(param_1 + 0xa0) = param_7;
  *(undefined4 *)(param_1 + 4) = 1;
  return 1;
}

