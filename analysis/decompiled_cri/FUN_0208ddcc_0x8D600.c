// FUN_0208ddcc entry 0x8D5CC


/* WARNING: Removing unreachable block (ram,0x0208de08) */
/* WARNING: Removing unreachable block (ram,0x0208ddec) */
/* WARNING: Removing unreachable block (ram,0x0208de24) */

void FUN_0208ddcc(void)

{
  int iVar1;
  
  *DAT_0208de64 = DAT_0208de60;
  thunk_FUN_0208ee30();
  iVar1 = FUN_02090afc(DAT_0208de74,0x40);
  *(int *)(DAT_0208de78 + 8) = iVar1;
  if (iVar1 == 0) {
    FUN_0208eb48(0,DAT_0208de7c);
    return;
  }
  return;
}

