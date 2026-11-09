// FUN_020bc9ec @ 0x0BC204


void FUN_020bc9ec(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  bool bVar7;
  undefined8 uVar8;
  int local_68;
  undefined1 auStack_64 [38];
  undefined1 auStack_3e [38];
  
  uVar8 = CONCAT44(param_3,param_2);
  iVar2 = FUN_020bd2cc(param_2,param_3);
  bVar6 = iVar2 == 0;
  bVar7 = !bVar6;
  FUN_020be64c(0,0,param_2,param_3);
  if (bVar6) {
    *(bool *)param_1 = bVar7;
    *(undefined2 *)(param_1 + 2) = 0;
    *(undefined1 *)(param_1 + 4) = 1;
    *(undefined1 *)(param_1 + 5) = 0;
    return;
  }
  iVar2 = FUN_020bd2e0(param_2,param_3);
  if (2 < iVar2) {
    if (bVar7) {
      uVar8 = FUN_020bde04(0,0,param_2,param_3);
    }
    uVar8 = FUN_020bb970((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),&local_68);
    uVar4 = (uint)((ulonglong)uVar8 >> 0x20);
    uVar3 = (uint)uVar8;
    uVar5 = uVar4 | 0x100000;
    uVar5 = uVar5 & -(uVar5 + (uVar3 != 0));
    iVar2 = FUN_020bd238((uVar3 & -uVar3) - 1,(uVar5 - 1) + (uint)((uVar3 & -uVar3) != 0),0xffffffff
                         ,uVar5,uVar8);
    FUN_020bc204(auStack_64,local_68 - (0x35 - iVar2));
    FUN_020bba2c(uVar3,uVar4,0x35 - iVar2);
    uVar8 = FUN_020bd7e4();
    FUN_020bbf18(auStack_3e,(int)uVar8,(int)((ulonglong)uVar8 >> 0x20));
    FUN_020bbfe4(param_1,auStack_3e,auStack_64);
    *(bool *)param_1 = bVar7;
    return;
  }
  *(bool *)param_1 = bVar7;
  *(undefined2 *)(param_1 + 2) = 0;
  *(undefined1 *)(param_1 + 4) = 1;
  iVar2 = FUN_020bd2e0(param_2,param_3);
  bVar7 = iVar2 == 1;
  if (bVar7) {
    iVar2 = 0x4e;
  }
  uVar1 = (undefined1)iVar2;
  if (!bVar7) {
    uVar1 = 0x49;
  }
  *(undefined1 *)(param_1 + 5) = uVar1;
  return;
}

