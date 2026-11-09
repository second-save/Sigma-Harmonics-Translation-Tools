// FUN_0208e9d4 entry 0x8E1D4


undefined4 FUN_0208e9d4(int param_1,int param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  
  if (param_2 == 0) {
    return 0;
  }
  uVar1 = FUN_0208dfe0(param_2);
  uVar1 = FUN_0208e918(param_1,uVar1);
  while( true ) {
    while( true ) {
      if ((*(char *)(*(undefined4 **)(param_1 + 0x14) + 3) != '\0') ||
         (puVar3 = (uint *)**(undefined4 **)(param_1 + 0x14), puVar3 == (uint *)0x0)) {
        return uVar1;
      }
      uVar2 = *puVar3;
      if ((uVar2 == 0) || (uVar2 = (uint)(byte)puVar3[3], uVar2 != 0)) break;
      FUN_0208e918(param_1);
    }
    puVar4 = *(uint **)(param_1 + 0x10);
    if (puVar4 == puVar3) {
      uVar2 = (uint)(byte)puVar4[3];
    }
    if (puVar4 != puVar3 || uVar2 != 0) break;
    FUN_0208e918(param_1,puVar4);
  }
  return uVar1;
}

