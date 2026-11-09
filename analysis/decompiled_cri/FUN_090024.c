// strings: ['6112002:GetFileSize function has been called before file opened.', ' has been called before file opened.']


void FUN_02090824(undefined4 *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  if (3 < param_2) {
    FUN_0208eb48(0,DAT_02090888,param_3,param_4,param_4);
    return;
  }
  if (param_1[param_2 * 2 + 0xb] == 0) {
    FUN_0208eb48(0,DAT_0209088c,param_3,param_4,param_4);
    return;
  }
  FUN_0208defc(*param_1);
  param_1[param_2 * 2 + 10] = 0xffffffff;
  param_1[param_2 * 2 + 0xb] = 0;
  return;
}

