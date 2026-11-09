// FUN_02088844 @ 0x088054


undefined4 *
FUN_02088844(undefined4 param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int local_18;
  undefined4 uStack_14;
  
  uVar1 = DAT_0208890c;
  *param_2 = 0;
  uStack_14 = param_4;
  puVar2 = (undefined4 *)FUN_0208eabc(0x3c,param_1,uVar1,4);
  if (puVar2 != (undefined4 *)0x0) {
    puVar2 = (undefined4 *)FUN_020887dc();
  }
  if (puVar2 == (undefined4 *)0x0) {
    FUN_0208eb48(0,DAT_02088910);
    *param_2 = 0xfffffffd;
    return (undefined4 *)0x0;
  }
  iVar3 = FUN_02090a18(param_1,&local_18);
  puVar2[4] = iVar3;
  if ((iVar3 != 0) && (local_18 == 0)) {
    return puVar2;
  }
  FUN_0208eb48(0,DAT_02088914);
  *param_2 = 0xffffffff;
  (**(code **)*puVar2)(puVar2,DAT_02088918);
  return (undefined4 *)0x0;
}

