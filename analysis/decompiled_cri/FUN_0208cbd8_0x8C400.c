// FUN_0208cbd8 entry 0x8C3D8


int FUN_0208cbd8(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_0208cd78();
  if (iVar1 != 1) {
    return 0;
  }
  if (*(int *)(param_1 + 0x134) == 0) {
    iVar1 = FUN_020884c0(*(undefined4 *)(DAT_0208cc28 + *(int *)(param_1 + 0x1ec) * 4),
                         param_1 + 0x110,DAT_0208cc2c);
    if (iVar1 != 0) {
      *(undefined4 *)(param_1 + 0xc4) = 3;
    }
    return iVar1;
  }
  return 0;
}

