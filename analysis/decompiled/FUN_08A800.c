// FUN_0208aff8 @ 0x08A800


undefined4 * FUN_0208aff8(undefined4 param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  
  uVar1 = DAT_0208b0a8;
  *param_2 = 0;
  puVar2 = (undefined4 *)FUN_0208eabc(0x2c,param_1,uVar1,4);
  if (puVar2 != (undefined4 *)0x0) {
    puVar2 = (undefined4 *)FUN_0208af90();
  }
  if (puVar2 == (undefined4 *)0x0) {
    FUN_0208eb48(0,DAT_0208b0ac);
    *param_2 = -3;
    return (undefined4 *)0x0;
  }
  *puVar2 = param_1;
  iVar3 = FUN_0208ecfc(param_1,param_2);
  puVar2[1] = iVar3;
  if ((iVar3 != 0) && (*param_2 == 0)) {
    return puVar2;
  }
  if (puVar2 != (undefined4 *)0x0) {
    FUN_0208afc0(puVar2);
    FUN_0208eaf8(puVar2,0x2c);
  }
  return (undefined4 *)0x0;
}

