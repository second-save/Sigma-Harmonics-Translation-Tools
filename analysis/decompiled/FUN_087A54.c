// FUN_02088200 @ 0x087A54


int * FUN_02088200(undefined4 param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int local_18;
  undefined4 uStack_14;
  
  uVar1 = DAT_02088328;
  *param_2 = 0;
  uStack_14 = param_4;
  piVar2 = (int *)FUN_0208eabc(0x5c,param_1,uVar1,4);
  if (piVar2 != (int *)0x0) {
    piVar2 = (int *)FUN_02088150();
  }
  if (piVar2 == (int *)0x0) {
    FUN_0208eb48(0,DAT_0208832c);
    *param_2 = 0xfffffffd;
    return (int *)0x0;
  }
  iVar3 = FUN_02090a18(param_1,&local_18);
  *piVar2 = iVar3;
  if ((local_18 != 0) || (*piVar2 == 0)) {
    FUN_0208eb48(0,DAT_02088330);
    uVar1 = DAT_02088334;
    *param_2 = 0xffffffff;
    FUN_02088340(piVar2,uVar1);
    return (int *)0x0;
  }
  piVar4 = (int *)FUN_0208ecfc(param_1,&local_18);
  piVar2[1] = (int)piVar4;
  if ((piVar4 != (int *)0x0) && (local_18 == 0)) {
    (**(code **)(*piVar4 + 0x20))(piVar4,0xf,DAT_0208833c);
    return piVar2;
  }
  FUN_0208eb48(0,DAT_02088338);
  uVar1 = DAT_02088334;
  *param_2 = 0xffffffff;
  FUN_02088340(piVar2,uVar1);
  return (int *)0x0;
}

