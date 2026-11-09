// FUN_0208cfb4 entry 0x8C7B4


void FUN_0208cfb4(int param_1)

{
  undefined4 uVar1;
  
  if (**(int **)(param_1 + 0x130) != 0) {
    if (*(int *)(param_1 + 0x134) == 0) {
      uVar1 = (**(code **)(**(int **)(param_1 + 0x128) + 8))
                        (*(int **)(param_1 + 0x128),*(undefined4 *)(param_1 + 300));
    }
    else {
      uVar1 = 1;
    }
    *(undefined4 *)(param_1 + 0x138) = uVar1;
    **(undefined4 **)(param_1 + 0x130) = 0;
    return;
  }
  *(undefined4 *)(param_1 + 0x138) = 0;
  return;
}

