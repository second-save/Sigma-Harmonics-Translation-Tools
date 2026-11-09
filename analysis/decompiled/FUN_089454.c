// FUN_02089b78 @ 0x089454


undefined4 FUN_02089b78(int *param_1,undefined4 *param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  
  if (*param_1 == 0) {
    FUN_0208eb48(0,DAT_02089c7c);
    return 0;
  }
  if (param_1[1] < param_3) {
    FUN_0208eb48(0,DAT_02089c80);
    return 0;
  }
  uVar1 = FUN_02089864(*param_1,param_3,DAT_02089c84);
  *param_2 = uVar1;
  uVar1 = FUN_02089864(*param_1,param_3,DAT_02089c88);
  param_2[1] = uVar1;
  uVar1 = FUN_02089804(*param_1,param_3,DAT_02089c8c);
  param_2[2] = uVar1;
  uVar1 = FUN_02089804(*param_1,param_3,DAT_02089c90);
  param_2[3] = uVar1;
  iVar2 = FUN_020897d0(*param_1,param_3,DAT_02089c94);
  param_2[4] = iVar2 + 0x800;
  param_2[5] = 0;
  uVar1 = FUN_02089804(*param_1,param_3,DAT_02089c98);
  param_2[6] = uVar1;
  uVar1 = FUN_02089864(*param_1,param_3,DAT_02089c9c);
  param_2[7] = uVar1;
  if ((param_2[2] != 0) && (param_2[3] == 0)) {
    param_2[3] = param_2[2];
  }
  return 1;
}

