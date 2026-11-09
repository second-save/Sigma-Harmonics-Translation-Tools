// FUN_0208a5a4 @ 0x089E00


void FUN_0208a5a4(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)*param_1;
  if (piVar1 == (int *)0x0) {
    return;
  }
  iVar2 = (**(code **)(*piVar1 + 0x40))(piVar1,DAT_0208a604);
  if (iVar2 == 1) {
    (**(code **)(*(int *)*param_1 + 0x1c))((int *)*param_1,DAT_0208a604);
  }
  (*(code *)**(undefined4 **)*param_1)((undefined4 *)*param_1,DAT_0208a604);
  *param_1 = 0;
  return;
}

