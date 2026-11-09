// FUN_0208b1e4 @ 0x08AA00


void FUN_0208b1e4(undefined4 *param_1)

{
  int *piVar1;
  undefined8 uVar2;
  
  piVar1 = (int *)FUN_0208f654(*param_1);
  param_1[9] = piVar1;
  if (piVar1 != (int *)0x0) {
    uVar2 = (**(code **)(*piVar1 + 8))(piVar1,param_1[3],param_1[4]);
    *(undefined8 *)(param_1 + 6) = uVar2;
    (*(code *)**(undefined4 **)param_1[9])();
    param_1[9] = 0;
    return;
  }
  param_1[8] = 1;
  return;
}

