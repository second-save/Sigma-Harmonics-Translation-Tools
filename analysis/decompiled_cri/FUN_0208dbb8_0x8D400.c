// FUN_0208dbb8 entry 0x8D3B8


void FUN_0208dbb8(int *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = DAT_0208dc3c;
  *param_2 = 0;
  while( true ) {
    (**(code **)(*param_1 + 0x28))(param_1,uVar1);
    (**(code **)(*param_1 + 0x2c))(param_1,uVar1);
    (**(code **)(*param_1 + 0x30))(param_1,uVar1);
    iVar2 = (**(code **)(*param_1 + 100))(param_1,uVar1);
    if (iVar2 != 0) break;
    FUN_0208dd9c(param_1,0x14);
  }
  return;
}

