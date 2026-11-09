// strings: ['erCpkCommon', '12CriFsManager']


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_02088bbc(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  undefined1 *puVar5;
  int local_128;
  uint local_124;
  uint local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined1 local_114 [256];
  undefined4 uStack_14;
  
  puVar5 = local_114;
  iVar4 = 0x40;
  uStack_14 = param_4;
  do {
    *puVar5 = 0;
    puVar5[1] = 0;
    puVar5[2] = 0;
    puVar5[3] = 0;
    puVar5 = puVar5 + 4;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  iVar4 = (**(code **)(**(int **)(param_1 + 0x24) + 0x38))(*(int **)(param_1 + 0x24),DAT_02088e54);
  if (iVar4 != 2) {
    FUN_0208eb48(0,DAT_02088e58);
    FUN_02089654(param_1,0xffffffff);
    return;
  }
  uVar1 = FUN_02086ee4(*(undefined4 *)(param_1 + 0x24));
  if (*(int *)(param_1 + 0x24) == 0) {
    FUN_020b5654(local_114,param_2);
  }
  else {
    FUN_02086444(*(int *)(param_1 + 0x24),param_2,local_114,0x100);
  }
  uVar2 = FUN_02088b6c(local_114);
  if (-1 < (int)uVar2) {
    iVar4 = FUN_0208ada8(uVar1,&local_124,uVar2 & 0xffff);
    if (iVar4 == 1) {
      uVar1 = (**(code **)(**(int **)(param_1 + 0x24) + 0x48))
                        (*(int **)(param_1 + 0x24),DAT_02088e54);
      (**(code **)(**(int **)(param_1 + 0x28) + 0x14))(*(int **)(param_1 + 0x28),uVar1,&local_128);
      if (local_128 == 0) {
        (**(code **)(**(int **)(param_1 + 0x28) + 0x50))
                  (*(int **)(param_1 + 0x28),local_11c,local_118,local_124);
        (**(code **)(**(int **)(param_1 + 0x28) + 4))
                  (*(int **)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x18),DAT_02088e54);
        *(uint *)(param_1 + 0x2c) = local_120;
        *(uint *)(param_1 + 0x38) = (uint)(local_124 < local_120);
        *(uint *)(param_1 + 0x30) = local_124;
        return;
      }
    }
    FUN_0208eb48(0,DAT_02088e5c);
    FUN_02089654(param_1,0xffffffff);
    return;
  }
  iVar4 = FUN_0208acf8(uVar1,&local_124,local_114);
  piVar3 = *(int **)(param_1 + 0x24);
  if (iVar4 != 1) {
    uVar1 = (**(code **)(*piVar3 + 0x48))(piVar3,DAT_02088e54);
    FUN_0208eb74(0,DAT_02088e60,param_2,uVar1);
    FUN_02089654(param_1,0xffffffff);
    return;
  }
  uVar1 = (**(code **)(*piVar3 + 0x48))(piVar3,DAT_02088e54);
  (**(code **)(**(int **)(param_1 + 0x28) + 0x14))(*(int **)(param_1 + 0x28),uVar1,&local_128);
  if (local_128 == 0) {
    (**(code **)(**(int **)(param_1 + 0x28) + 0x50))
              (*(int **)(param_1 + 0x28),local_11c,local_118,local_124);
    (**(code **)(**(int **)(param_1 + 0x28) + 4))
              (*(int **)(param_1 + 0x28),*(undefined4 *)(param_1 + 0x18),DAT_02088e54);
    *(uint *)(param_1 + 0x2c) = local_120;
    *(uint *)(param_1 + 0x38) = (uint)(local_124 < local_120);
    *(uint *)(param_1 + 0x30) = local_124;
    return;
  }
  return;
}

