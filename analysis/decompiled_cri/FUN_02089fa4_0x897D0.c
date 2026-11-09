// entry 0x897A4


void FUN_02089fa4(int *param_1)

{
  if (*param_1 != 0) {
    FUN_0208ff3c();
    *param_1 = 0;
  }
  if (param_1[1] == 0) {
    return;
  }
  FUN_0208ff3c();
  param_1[1] = 0;
  return;
}

