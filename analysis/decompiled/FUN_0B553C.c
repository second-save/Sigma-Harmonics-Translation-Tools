// FUN_020b58c4 @ 0x0B553C


/* WARNING: Removing unreachable block (ram,0x020b6268) */
/* WARNING: Removing unreachable block (ram,0x020b59f4) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 FUN_020b58c4(int param_1,code *param_2,uint param_3,int *param_4,int *param_5)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  bool bVar4;
  undefined8 *puVar5;
  undefined2 *puVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  int iVar10;
  uint uVar11;
  byte *pbVar12;
  undefined4 uVar13;
  char *pcVar14;
  undefined4 uVar15;
  uint uVar16;
  uint uVar17;
  int iVar18;
  undefined2 *puVar19;
  int iVar20;
  int iVar21;
  byte *pbVar22;
  uint uVar23;
  int unaff_r11;
  undefined1 uVar24;
  bool bVar25;
  undefined1 uVar26;
  bool bVar27;
  undefined8 uVar28;
  uint local_c8;
  int local_c4;
  int local_c0;
  byte *local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int local_a4;
  byte local_98 [13];
  byte local_8b [17];
  char local_7a [42];
  undefined2 local_50 [2];
  byte local_4c [2];
  undefined2 local_4a [17];
  int *piStack_28;
  
  uVar23 = 0;
  local_a4 = 0;
  uVar17 = 1;
  iVar10 = 4;
  puVar6 = local_50;
  piStack_28 = param_4;
  do {
    puVar19 = puVar6;
    *puVar19 = 0;
    puVar19[1] = 0;
    puVar19[2] = 0;
    puVar19[3] = 0;
    iVar10 = iVar10 + -1;
    puVar6 = puVar19 + 4;
  } while (iVar10 != 0);
  bVar4 = false;
  puVar19[4] = 0;
  puVar19[5] = 0;
  puVar19[6] = 0;
  *param_5 = 0;
  bVar27 = false;
  local_b0 = 0;
  local_b4 = 0;
  local_b8 = 0;
  local_c0 = 0;
  local_c4 = 0;
  local_c8 = 0;
  iVar10 = 1;
  uVar11 = (*param_2)(param_3);
  pbVar12 = local_8b + 8;
  iVar20 = 4;
  pbVar22 = DAT_020b68a4;
  do {
    bVar7 = *pbVar22;
    bVar8 = pbVar22[1];
    pbVar22 = pbVar22 + 2;
    *pbVar12 = bVar7;
    pbVar12[1] = bVar8;
    pbVar12 = pbVar12 + 2;
    iVar20 = iVar20 + -1;
  } while (iVar20 != 0);
  *pbVar12 = *pbVar22;
  uVar26 = DAT_020b68a8[1];
  uVar24 = DAT_020b68a8[2];
  uVar1 = *DAT_020b68a8;
  uVar2 = DAT_020b68a8[3];
  uVar3 = DAT_020b68a8[4];
LAB_020b66b8:
  do {
    iVar20 = DAT_020b68b0;
    if (((param_1 < iVar10) || (uVar11 == 0xffffffff)) || ((uVar17 & 0x1800) != 0)) {
      if (uVar17 == 0x8000) {
        if ((iVar10 + -1 < 3) || ((uVar23 & DAT_020b68c0) == 0)) {
          bVar25 = true;
        }
        else {
          bVar25 = false;
        }
      }
      else {
        bVar25 = (uVar17 & DAT_020b68bc) == 0;
      }
      if (bVar25) {
        local_a4 = 0;
      }
      else {
        local_a4 = iVar10 + -1 + local_a4;
      }
      *param_4 = local_a4;
      (*param_2)(param_3,uVar11,1);
      if (uVar23 != 0) {
        bVar27 = local_c4 != 0;
        if (bVar27) {
          local_c4 = local_c0;
        }
        if (bVar27) {
          local_c0 = -local_c4;
        }
        local_c0 = local_c0 + local_c8 * 4;
        for (uVar17 = 0; (uVar17 < 4 && (((uint)local_8b[0] & 0x80 >> (uVar17 & 0xff)) == 0));
            uVar17 = uVar17 + 1) {
          local_c0 = local_c0 + -1;
        }
        uVar17 = uVar17 + 1;
        if (uVar17 != 0) {
          uVar23 = 0;
          if (local_8b <= local_8b + 7) {
            local_bc = local_8b + 7;
            do {
              bVar7 = (byte)uVar23;
              uVar23 = (int)(uint)*local_bc >> (8 - uVar17 & 0xff) & 0xff;
              pbVar22 = local_bc + -1;
              *local_bc = bVar7 | *local_bc << (uVar17 & 0xff);
              local_bc = pbVar22;
            } while (local_8b <= pbVar22);
          }
        }
        uVar17 = 0;
        iVar20 = 0;
        local_98[0] = 0;
        local_98[1] = 0;
        local_98[2] = 0;
        local_98[3] = 0;
        local_98[4] = 0;
        local_98[5] = 0;
        local_98[6] = 0;
        local_98[7] = 0;
        uVar23 = 0xc;
        iVar10 = 1;
        do {
          uVar11 = (uint)local_8b[iVar20];
          if (0x34 < uVar17 + 8) {
            param_3 = 0x34 - uVar17;
          }
          if (0x34 < uVar17 + 8) {
            uVar11 = uVar11 & 0xff << (param_3 & 0xff);
          }
          local_98[iVar10] = local_98[iVar10] | (byte)((int)uVar11 >> (uVar23 & 7));
          uVar17 = uVar17 + 8;
          param_3 = (uint)local_98[iVar10 + 1];
          local_98[iVar10 + 1] = local_98[iVar10 + 1] | (byte)(uVar11 << (8 - (uVar23 & 7) & 0xff));
          uVar23 = uVar23 + 8;
          iVar20 = iVar20 + 1;
          iVar10 = iVar10 + 1;
        } while (uVar17 < 0x34);
        if ((local_c0 + 0x3feU & 0xfffff800) != 0) {
          *param_5 = 1;
          return 0;
        }
        uVar17 = (local_c0 + 0x3feU) * 0x200000;
        local_98[1] = local_98[1] | (byte)(uVar17 >> 0x11);
        bVar7 = (byte)(uVar17 >> 0x18);
        bVar8 = bVar4;
        if (bVar4) {
          bVar8 = bVar7 >> 1;
        }
        local_98[0] = bVar7 >> 1;
        if (bVar4) {
          local_98[0] = bVar8 | 0x80;
        }
        iVar10 = 0;
        do {
          iVar20 = -iVar10;
          bVar7 = local_98[iVar10];
          local_98[iVar10] = local_98[iVar20 + 7];
          iVar10 = iVar10 + 1;
          local_98[iVar20 + 7] = bVar7;
        } while (iVar10 < 4);
        return CONCAT17(local_98[7],
                        CONCAT16(local_98[6],
                                 CONCAT15(local_98[5],
                                          CONCAT14(local_98[4],
                                                   CONCAT13(local_98[3],
                                                            CONCAT12(local_98[2],
                                                                     CONCAT11(local_98[1],
                                                                              local_98[0])))))));
      }
      if (bVar27) {
        local_b0 = -local_b0;
      }
      pcVar14 = (char *)((int)local_4a + (local_4c[0] - 1));
      uVar23 = (uint)local_4c[0];
      while ((uVar23 != 0 && (pcVar14 = pcVar14 + -1, *pcVar14 == '0'))) {
        local_b4 = local_b4 + 1;
        uVar23 = uVar23 - 1;
      }
      local_4c[0] = (byte)uVar23;
      if ((uVar23 & 0xff) == 0) {
        local_4c[0] = local_4c[0] + '\x01';
        local_4c[1] = 0x30;
      }
      local_b0 = local_b0 + local_b4;
      if ((local_b0 < -0x8000) || (0x7fff < local_b0)) {
        *param_5 = 1;
      }
      uVar26 = *param_5 == 0;
      uVar24 = 1;
      if ((bool)uVar26) {
        local_50[1] = (undefined2)local_b0;
        uVar28 = FUN_020bcc14(local_50);
        uVar15 = (undefined4)((ulonglong)uVar28 >> 0x20);
        uVar13 = (undefined4)uVar28;
        FUN_020be6d8(0,0,uVar13,uVar15);
        if (((bool)uVar26) || (FUN_020be5b0(uVar13,uVar15,0,0x100000), (bool)uVar24)) {
          FUN_020be474(uVar13,uVar15,0xffffffff,DAT_020b68c8);
          puVar5 = DAT_020b68c4;
          if ((bool)uVar24 && !(bool)uVar26) {
            *param_5 = 1;
            uVar28 = *puVar5;
          }
        }
        else {
          *param_5 = 1;
        }
        if ((bVar4) && ((uVar17 & DAT_020b68bc) != 0)) {
          uVar28 = FUN_020bde04(0,0,(int)uVar28,(int)((ulonglong)uVar28 >> 0x20));
        }
        return uVar28;
      }
      if (bVar27) {
        return 0;
      }
      if (!bVar4) {
        return *DAT_020b68c4;
      }
      uVar28 = FUN_020bde04(0,0,*(undefined4 *)DAT_020b68c4,*(undefined4 *)((int)DAT_020b68c4 + 4));
      return uVar28;
    }
    if (uVar17 < 0x101) {
      if (0xff < uVar17) {
        if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
          uVar9 = 0;
        }
        else {
          uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 8;
        }
        if (uVar9 == 0) {
          uVar17 = 0x1000;
        }
        else if (uVar11 == 0x30) {
          uVar17 = 0x200;
          iVar10 = iVar10 + 1;
          uVar11 = (*param_2)(param_3);
        }
        else {
          uVar17 = 0x400;
        }
        goto LAB_020b66b8;
      }
      if (uVar17 < 0x21) {
        if (uVar17 < 0x20) {
          switch(uVar17) {
          case 0:
            break;
          case 1:
            if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
              uVar9 = 0;
            }
            else {
              uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 0x100;
            }
            if (uVar9 != 0) {
              uVar11 = (*param_2)(param_3);
              local_a4 = local_a4 + 1;
              break;
            }
            uVar16 = uVar11;
            if ((-1 < (int)uVar11) && ((int)uVar11 < 0x80)) {
              uVar16 = (uint)*(byte *)(DAT_020b68b0 + uVar11);
            }
            if ((int)uVar16 < 0x4a) {
              if (0x48 < (int)uVar16) {
                iVar10 = iVar10 + 1;
                uVar11 = (*param_2)(param_3);
                uVar17 = 0x4000;
                break;
              }
              if (((int)uVar16 < 0x2e) && (0x2a < (int)uVar16)) {
                if (uVar16 != 0x2b) {
                  if (uVar16 != 0x2d) goto LAB_020b5ba0;
                  bVar4 = true;
                }
                iVar10 = iVar10 + 1;
                uVar11 = (*param_2)(param_3);
                local_b8 = 1;
                break;
              }
            }
            else if (uVar16 == 0x4e) {
              iVar10 = iVar10 + 1;
              uVar11 = (*param_2)(param_3);
              uVar17 = 0x2000;
              break;
            }
LAB_020b5ba0:
            uVar17 = 2;
            break;
          case 2:
            if (uVar11 == 0x2e) {
              uVar17 = 0x10;
              iVar10 = iVar10 + 1;
              uVar11 = (*param_2)(param_3);
            }
            else {
              if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
                uVar9 = 0;
              }
              else {
                uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 8;
              }
              if (uVar9 == 0) {
                uVar17 = 0x1000;
              }
              else if (uVar11 == 0x30) {
                iVar10 = iVar10 + 1;
                uVar11 = (*param_2)(param_3);
                uVar17 = uVar11;
                if ((-1 < (int)uVar11) && ((int)uVar11 < 0x80)) {
                  uVar17 = (uint)*(byte *)(DAT_020b68b0 + uVar11);
                }
                if (uVar17 == 0x58) {
                  uVar17 = 0x8000;
                  uVar23 = 1;
                }
                else {
                  uVar17 = 4;
                }
              }
              else {
                uVar17 = 8;
              }
            }
            break;
          case 3:
            break;
          case 4:
            if (uVar11 == 0x30) {
              iVar10 = iVar10 + 1;
              uVar11 = (*param_2)(param_3);
            }
            else {
              uVar17 = 8;
            }
            break;
          case 5:
            break;
          case 6:
            break;
          case 7:
            break;
          case 8:
            if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
              uVar9 = 0;
            }
            else {
              uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 8;
            }
            if (uVar9 == 0) {
              if (uVar11 == 0x2e) {
                uVar17 = 0x20;
                iVar10 = iVar10 + 1;
                uVar11 = (*param_2)(param_3);
              }
              else {
                uVar17 = 0x40;
              }
            }
            else {
              uVar16 = (uint)local_4c[0];
              if (uVar16 < 0x14) {
                local_4c[0] = local_4c[0] + 1;
                *(char *)((int)local_4a + (uVar16 - 1)) = (char)uVar11;
              }
              else {
                local_b4 = local_b4 + 1;
              }
              iVar10 = iVar10 + 1;
              uVar11 = (*param_2)(param_3);
            }
            break;
          default:
            if (uVar17 == 0x10) {
              if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
                uVar9 = 0;
              }
              else {
                uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 8;
              }
              if (uVar9 == 0) {
                uVar17 = 0x1000;
              }
              else {
                uVar17 = 0x20;
              }
            }
          }
        }
        else {
          if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
            uVar9 = 0;
          }
          else {
            uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 8;
          }
          if (uVar9 == 0) {
            uVar17 = 0x40;
          }
          else {
            uVar16 = (uint)local_4c[0];
            if (uVar16 < 0x14) {
              if (uVar11 != 0x30 || uVar16 != 0) {
                local_4c[0] = local_4c[0] + 1;
                *(char *)((int)local_4a + (uVar16 - 1)) = (char)uVar11;
              }
              local_b4 = local_b4 + -1;
            }
            iVar10 = iVar10 + 1;
            uVar11 = (*param_2)(param_3);
          }
        }
      }
      else if (uVar17 < 0x41) {
        if (uVar17 == 0x40) {
          uVar17 = uVar11;
          if ((-1 < (int)uVar11) && ((int)uVar11 < 0x80)) {
            uVar17 = (uint)*(byte *)(DAT_020b68b0 + uVar11);
          }
          if (uVar17 == 0x45) {
            uVar17 = 0x80;
            iVar10 = iVar10 + 1;
            uVar11 = (*param_2)(param_3);
          }
          else {
            uVar17 = 0x800;
          }
        }
      }
      else if (uVar17 == 0x80) {
        if (uVar11 == 0x2b) {
          iVar10 = iVar10 + 1;
          uVar11 = (*param_2)(param_3);
        }
        else if (uVar11 == 0x2d) {
          iVar10 = iVar10 + 1;
          uVar11 = (*param_2)(param_3);
          bVar27 = true;
        }
        uVar17 = 0x100;
      }
      goto LAB_020b66b8;
    }
    if (uVar17 < 0x2001) {
      if (0x1fff < uVar17) {
        local_98[8] = uVar1;
        local_98[10] = uVar24;
        local_98[9] = uVar26;
        iVar18 = 1;
        local_98[0xc] = uVar3;
        iVar21 = 0;
        pcVar14 = local_7a;
        local_98[0xb] = uVar2;
        iVar20 = 8;
        do {
          *pcVar14 = '\0';
          pcVar14[1] = '\0';
          pcVar14[2] = '\0';
          pcVar14[3] = '\0';
          pcVar14 = pcVar14 + 4;
          iVar20 = iVar20 + -1;
        } while (iVar20 != 0);
        pbVar22 = local_98 + 9;
        for (; iVar20 = DAT_020b68ac, iVar18 < 4; iVar18 = iVar18 + 1) {
          uVar17 = uVar11;
          if ((-1 < (int)uVar11) && ((int)uVar11 < 0x80)) {
            uVar17 = (uint)*(byte *)(DAT_020b68b0 + uVar11);
          }
          if ((int)(char)*pbVar22 != uVar17) break;
          pbVar22 = pbVar22 + 1;
          iVar10 = iVar10 + 1;
          uVar11 = (*param_2)(param_3);
        }
        if (1 < iVar18 - 3U) {
          uVar17 = 0x1000;
          goto LAB_020b66b8;
        }
        if (iVar18 == 4) {
          for (; iVar21 < 0x20; iVar21 = iVar21 + 1) {
            if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
              uVar9 = 0;
            }
            else {
              uVar9 = *(ushort *)(iVar20 + uVar11 * 2) & 8;
            }
            if (uVar9 == 0) {
              if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
                uVar9 = 0;
              }
              else {
                uVar9 = *(ushort *)(iVar20 + uVar11 * 2) & 1;
              }
              if ((uVar9 == 0) && (uVar11 != 0x2e)) break;
            }
            local_7a[iVar21] = (char)uVar11;
            iVar10 = iVar10 + 1;
            uVar11 = (*param_2)(param_3);
          }
          if (uVar11 != 0x29) {
            uVar17 = 0x1000;
            goto LAB_020b66b8;
          }
          iVar21 = iVar21 + 1;
        }
        local_7a[iVar21] = '\0';
        if (bVar4) {
          uVar28 = FUN_020b1acc();
          uVar28 = FUN_020bde04(0,0,(int)uVar28,(int)((ulonglong)uVar28 >> 0x20));
        }
        else {
          uVar28 = FUN_020b1acc();
        }
        *param_4 = local_b8 + iVar21 + local_a4 + iVar18;
        return uVar28;
      }
      if (uVar17 < 0x201) {
        if (uVar17 == 0x200) {
          if (uVar11 == 0x30) {
            iVar10 = iVar10 + 1;
            uVar11 = (*param_2)(param_3);
          }
          else {
            uVar17 = 0x400;
          }
        }
      }
      else if (uVar17 == 0x400) {
        if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
          uVar9 = 0;
        }
        else {
          uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 8;
        }
        if (uVar9 == 0) {
          uVar17 = 0x800;
        }
        else {
          local_b0 = local_b0 * 10 + (uVar11 - 0x30);
          if (DAT_020b68b8 < local_b0) {
            *param_5 = 1;
          }
          iVar10 = iVar10 + 1;
          uVar11 = (*param_2)(param_3);
        }
      }
      goto LAB_020b66b8;
    }
    if (uVar17 < 0x4001) {
      if (uVar17 == 0x4000) {
        iVar18 = 1;
        pbVar12 = local_8b + 8;
        pbVar22 = (byte *)(local_7a + 0x20);
        iVar21 = 4;
        do {
          bVar7 = *pbVar12;
          bVar8 = pbVar12[1];
          pbVar12 = pbVar12 + 2;
          *pbVar22 = bVar7;
          pbVar22[1] = bVar8;
          pbVar22 = pbVar22 + 2;
          iVar21 = iVar21 + -1;
        } while (iVar21 != 0);
        pcVar14 = local_7a + 0x21;
        *pbVar22 = *pbVar12;
        for (; iVar18 < 8; iVar18 = iVar18 + 1) {
          uVar17 = uVar11;
          if ((-1 < (int)uVar11) && ((int)uVar11 < 0x80)) {
            uVar17 = (uint)*(byte *)(iVar20 + uVar11);
          }
          if ((int)*pcVar14 != uVar17) break;
          pcVar14 = pcVar14 + 1;
          iVar10 = iVar10 + 1;
          uVar11 = (*param_2)(param_3);
        }
        if (iVar18 == 3 || iVar18 == 8) {
          if (bVar4) {
            FUN_020bf018(0,*DAT_020b68b4);
            uVar28 = FUN_020beca4();
          }
          else {
            uVar28 = FUN_020beca4(*DAT_020b68b4);
          }
          *param_4 = local_b8 + local_a4 + iVar18;
          return uVar28;
        }
        uVar17 = 0x1000;
      }
    }
    else if (uVar17 == 0x8000) {
      if (uVar23 < 0x21) {
        if (uVar23 < 0x20) {
          if (uVar23 < 9) {
            iVar20 = unaff_r11 >> 0x1f;
            switch(uVar23) {
            case 0:
              break;
            case 1:
              local_bc = local_8b;
              local_8b[0] = 0;
              local_8b[1] = 0;
              local_8b[2] = 0;
              local_8b[3] = 0;
              local_8b[4] = 0;
              local_8b[5] = 0;
              local_8b[6] = 0;
              local_8b[7] = 0;
              local_c8 = 0;
              unaff_r11 = 0;
              uVar23 = 2;
              iVar10 = iVar10 + 1;
              uVar11 = (*param_2)(param_3);
              break;
            case 2:
              if (uVar11 == 0x30) {
                iVar10 = iVar10 + 1;
                uVar11 = (*param_2)(param_3);
              }
              else {
                uVar23 = 4;
              }
              break;
            case 3:
              break;
            case 4:
              if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
                uVar9 = 0;
              }
              else {
                uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 0x400;
              }
              if (uVar9 == 0) {
                if (uVar11 == 0x2e) {
                  uVar23 = 8;
                  iVar10 = iVar10 + 1;
                  uVar11 = (*param_2)(param_3);
                }
                else {
                  uVar23 = 0x10;
                }
              }
              else if (local_c8 < 0xe) {
                local_c8 = local_c8 + 1;
                bVar7 = local_bc[unaff_r11 / 2];
                if ((-1 < (int)uVar11) && ((int)uVar11 < 0x80)) {
                  uVar11 = (uint)*(byte *)(DAT_020b68b0 + uVar11);
                }
                if ((int)uVar11 < 0x41) {
                  uVar11 = uVar11 - 0x30;
                }
                else {
                  uVar11 = uVar11 - 0x37;
                }
                iVar20 = ((uint)(unaff_r11 * -0x80000000 + iVar20) >> 0x1f | iVar20 << 1) - iVar20;
                bVar25 = iVar20 == 0;
                if (bVar25) {
                  iVar20 = (uVar11 & 0xff) << 4;
                }
                else {
                  bVar7 = bVar7 | (byte)uVar11;
                }
                if (bVar25) {
                  bVar7 = bVar7 | (byte)iVar20;
                }
                local_bc[unaff_r11 / 2] = bVar7;
                iVar10 = iVar10 + 1;
                uVar11 = (*param_2)(param_3);
                unaff_r11 = unaff_r11 + 1;
              }
              else {
                iVar10 = iVar10 + 1;
                uVar11 = (*param_2)(param_3);
              }
              break;
            case 5:
              break;
            case 6:
              break;
            case 7:
              break;
            case 8:
              if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
                uVar9 = 0;
              }
              else {
                uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 0x400;
              }
              if (uVar9 == 0) {
                uVar23 = 0x10;
              }
              else if (local_c8 < 0xe) {
                bVar7 = local_bc[unaff_r11 / 2];
                if ((-1 < (int)uVar11) && ((int)uVar11 < 0x80)) {
                  uVar11 = (uint)*(byte *)(DAT_020b68b0 + uVar11);
                }
                if ((int)uVar11 < 0x41) {
                  uVar11 = uVar11 - 0x30;
                }
                else {
                  uVar11 = uVar11 - 0x37;
                }
                iVar20 = ((uint)(unaff_r11 * -0x80000000 + iVar20) >> 0x1f | iVar20 << 1) - iVar20;
                bVar25 = iVar20 == 0;
                if (bVar25) {
                  iVar20 = (uVar11 & 0xff) << 4;
                }
                else {
                  bVar7 = bVar7 | (byte)uVar11;
                }
                if (bVar25) {
                  bVar7 = bVar7 | (byte)iVar20;
                }
                local_bc[unaff_r11 / 2] = bVar7;
                iVar10 = iVar10 + 1;
                uVar11 = (*param_2)(param_3);
                unaff_r11 = unaff_r11 + 1;
              }
              else {
                iVar10 = iVar10 + 1;
                uVar11 = (*param_2)(param_3);
              }
            }
          }
          else if (uVar23 == 0x10) {
            uVar16 = uVar11;
            if ((-1 < (int)uVar11) && ((int)uVar11 < 0x80)) {
              uVar16 = (uint)*(byte *)(DAT_020b68b0 + uVar11);
            }
            if (uVar16 == 0x50) {
              uVar23 = 0x20;
              iVar10 = iVar10 + 1;
              uVar11 = (*param_2)(param_3);
            }
            else {
              uVar17 = 0x800;
            }
          }
        }
        else {
          if (uVar11 == 0x2d) {
            local_c4 = 1;
          }
          else if (uVar11 != 0x2b) {
            (*param_2)(param_3,uVar11,1);
            iVar10 = iVar10 + -1;
          }
          uVar23 = 0x40;
          iVar10 = iVar10 + 1;
          uVar11 = (*param_2)(param_3);
        }
      }
      else if (uVar23 < 0x81) {
        if (uVar23 < 0x80) {
          if (uVar23 == 0x40) {
            if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
              uVar9 = 0;
            }
            else {
              uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 8;
            }
            if (uVar9 == 0) {
              uVar17 = 0x1000;
            }
            else if (uVar11 == 0x30) {
              uVar23 = 0x80;
              iVar10 = iVar10 + 1;
              uVar11 = (*param_2)(param_3);
            }
            else {
              uVar23 = 0x100;
            }
          }
        }
        else if (uVar11 == 0x30) {
          iVar10 = iVar10 + 1;
          uVar11 = (*param_2)(param_3);
        }
        else {
          uVar23 = 0x100;
        }
      }
      else if (uVar23 == 0x100) {
        if (((int)uVar11 < 0) || (0x7f < (int)uVar11)) {
          uVar9 = 0;
        }
        else {
          uVar9 = *(ushort *)(DAT_020b68ac + uVar11 * 2) & 8;
        }
        if (uVar9 == 0) {
          uVar17 = 0x800;
        }
        else {
          local_c0 = local_c0 * 10 + (uVar11 - 0x30);
          iVar10 = iVar10 + 1;
          if (DAT_020b68b8 < local_b0) {
            *param_5 = 1;
          }
          uVar11 = (*param_2)(param_3);
        }
      }
    }
  } while( true );
}

