// strings: ['14CriFsReaderCpk', '000:m_rtv is null.']


undefined4 FUN_0208bbe4(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int local_10;
  
  local_10 = param_4;
  iVar1 = FUN_02090a18(param_2,&local_10);
  *(int *)(param_1 + 0x1bc) = iVar1;
  if ((iVar1 != 0) && (local_10 == 0)) {
    iVar1 = FUN_0208baf4(DAT_0208bc6c);
    *(int *)(param_1 + 0x1c8) = iVar1;
    if (iVar1 == 0) {
      FUN_0208eb48(0,DAT_0208bc70);
      FUN_0208bce4(param_1);
      return 0;
    }
    *(undefined4 *)(param_1 + 0x1b8) = param_2;
    return 1;
  }
  FUN_0208eb48(0,DAT_0208bc68);
  FUN_0208bce4(param_1);
  return 0;
}

