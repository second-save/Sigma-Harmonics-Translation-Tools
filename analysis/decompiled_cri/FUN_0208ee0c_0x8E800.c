// FUN_0208ee0c entry 0x8E60C


int * FUN_0208ee0c(undefined4 param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int local_18;
  undefined4 uStack_14;
  
  uStack_14 = param_4;
  iVar3 = FUN_020a8610();
  if (iVar3 == 0) {
    FUN_0208eb48(0,DAT_0208f044);
    *param_2 = 0xffffffff;
    return (int *)0x0;
  }
  iVar3 = FUN_020a9c5c();
  if (iVar3 == 0) {
    FUN_0208eb48(0,DAT_0208f048);
    *param_2 = 0xffffffff;
    return (int *)0x0;
  }
  iVar3 = FUN_020a9a78();
  uVar2 = DAT_0208f05c;
  uVar1 = DAT_0208f058;
  if (iVar3 == 0) {
    FUN_0208eb48(0,DAT_0208f04c);
    *param_2 = 0xffffffff;
    return (int *)0x0;
  }
  if (*DAT_0208f050 == 0) {
    FUN_0208eb48(0,DAT_0208f054);
    *param_2 = 0xffffffff;
    return (int *)0x0;
  }
  *param_2 = 0;
  piVar4 = (int *)FUN_0208eabc(uVar1,param_1,uVar2,4);
  if (piVar4 != (int *)0x0) {
    piVar4 = (int *)FUN_0208ed50();
  }
  if (piVar4 == (int *)0x0) {
    FUN_0208eb48(0,DAT_0208f060);
    *param_2 = 0xfffffffd;
    return (int *)0x0;
  }
  iVar3 = FUN_02090a18(param_1,&local_18);
  piVar4[0x202] = iVar3;
  if ((iVar3 == 0) || (local_18 != 0)) {
    FUN_0208eb48(0,DAT_0208f064);
    *param_2 = 0xffffffff;
    (**(code **)*piVar4)(piVar4,DAT_0208f068);
    return (int *)0x0;
  }
  iVar3 = FUN_02090a18(param_1,&local_18);
  piVar4[0x203] = iVar3;
  if ((iVar3 != 0) && (local_18 == 0)) {
    FUN_020a8eb4(piVar4 + 0x234);
    FUN_020a8620(piVar4 + 0x204,DAT_0208f070,piVar4,piVar4 + 0x201,0x800,0);
    FUN_020a8a48(piVar4 + 0x204);
    do {
    } while (piVar4[0x23e] == 0);
    piVar4[0x241] = 0;
    (**(code **)(*piVar4 + 0x20))(piVar4,0x10,DAT_0208f068);
    return piVar4;
  }
  FUN_0208eb48(0,DAT_0208f06c);
  *param_2 = 0xffffffff;
  (**(code **)*piVar4)(piVar4,DAT_0208f068);
  return (int *)0x0;
}

