// entry 0xB3D9C


/* WARNING: Restarted to delay deadcode elimination for space: stack */

int FUN_020b459c(code *param_1,undefined4 param_2,byte *param_3,uint *param_4,int param_5)

{
  byte bVar1;
  bool bVar2;
  undefined8 uVar3;
  ushort uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int *piVar10;
  int *piVar11;
  uint unaff_r6;
  uint unaff_r7;
  uint unaff_r11;
  bool bVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  byte *local_a4;
  uint *local_a0;
  int local_98;
  int local_94;
  int local_7c;
  int local_74;
  int local_70;
  int local_6c;
  char local_60 [8];
  int local_58;
  uint local_54;
  char local_50;
  char local_4f;
  char local_4e;
  byte local_4d;
  int local_4c;
  byte abStack_48 [32];
  uint *puStack_28;
  
  uVar13 = CONCAT44(local_98,local_7c);
  bVar1 = *param_3;
  uVar3 = 0;
  bVar2 = false;
  iVar7 = 0;
  local_6c = 0;
  local_70 = 0;
  local_a0 = param_4;
  puStack_28 = param_4;
  local_a4 = param_3;
  iVar5 = DAT_020b52e8;
joined_r0x020b45e0:
  iVar8 = (int)(char)bVar1;
  DAT_020b52e8 = iVar5;
  if (iVar8 == 0) {
LAB_020b52b0:
    iVar7 = (*param_1)(param_2,0,2);
    if ((iVar7 != 0) && (local_70 == 0)) {
      return -1;
    }
    return local_6c;
  }
  bVar12 = true;
  if ((-1 < iVar8) && (iVar8 < 0x80)) {
    bVar12 = false;
  }
  if (bVar12) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(ushort *)(iVar5 + iVar8 * 2) & 0x100;
  }
  if (uVar4 != 0) {
    do {
      local_a4 = local_a4 + 1;
      iVar8 = (int)(char)*local_a4;
      bVar12 = true;
      if ((-1 < iVar8) && (iVar8 < 0x80)) {
        bVar12 = false;
      }
      if (bVar12) {
        uVar4 = 0;
      }
      else {
        uVar4 = *(ushort *)(iVar5 + iVar8 * 2) & 0x100;
      }
    } while (uVar4 != 0);
    if (!bVar2) {
      while( true ) {
        local_60[0] = (*param_1)(param_2,0,0);
        iVar8 = (int)local_60[0];
        if ((iVar8 < 0) || (0x7f < iVar8)) {
          uVar4 = 0;
        }
        else {
          uVar4 = *(ushort *)(iVar5 + iVar8 * 2) & 0x100;
        }
        if (uVar4 == 0) break;
        iVar7 = iVar7 + 1;
      }
      (*param_1)(param_2,iVar8,1);
    }
    goto switchD_020b524c_caseD_8;
  }
  if ((iVar8 != 0x25) && (!bVar2)) {
    local_60[0] = (*param_1)(param_2,0,0);
    if ((uint)bVar1 != (int)local_60[0]) {
      (*param_1)(param_2,(int)local_60[0],1);
      if (param_5 != 0) {
        bVar2 = true;
        local_a4 = local_a4 + 1;
        goto switchD_020b524c_caseD_8;
      }
      goto LAB_020b52b0;
    }
    iVar7 = iVar7 + 1;
    local_a4 = local_a4 + 1;
    goto switchD_020b524c_caseD_8;
  }
  local_a4 = (byte *)FUN_020b40a4(local_a4,&local_50);
  if ((local_50 == '\0') && (local_4d != 0x25)) {
    piVar9 = (int *)*local_a0;
    local_a0 = local_a0 + 1;
  }
  else {
    piVar9 = (int *)0x0;
  }
  if (((local_4d != 0x6e) && (!bVar2)) && (iVar5 = (*param_1)(param_2,0,2), iVar5 != 0)) {
    if (param_5 == 0) goto LAB_020b52b0;
    bVar2 = true;
  }
  iVar5 = DAT_020b52e8;
  if (local_4d < 0x5c) {
    if (0x5a < local_4d) {
LAB_020b4ff8:
      if (piVar9 == (int *)0x0) {
        local_54 = 0;
        while (((bVar12 = local_4c != 0, local_4c = local_4c + -1, bVar12 &&
                (unaff_r6 = (*param_1)(param_2,0,0), unaff_r6 != 0xffffffff)) &&
               (local_60[0] = (char)unaff_r6,
               ((uint)abStack_48[(int)(unaff_r6 & 0xff) >> 3] & 1 << ((int)(char)unaff_r6 & 7U)) !=
               0))) {
          local_54 = local_54 + 1;
        }
        local_60[0] = (char)unaff_r6;
        if (local_54 == 0) {
          (*param_1)(param_2,(int)local_60[0],1);
        }
        else {
LAB_020b5210:
          iVar7 = iVar7 + local_54;
          if (-1 < local_4c) {
            (*param_1)(param_2,(int)local_60[0],1);
          }
          local_70 = local_70 + 1;
        }
      }
      else {
        if (param_5 != 0) {
          unaff_r7 = 1;
          unaff_r11 = *local_a0 - 1;
          local_a0 = local_a0 + 1;
        }
        local_54 = 0;
        piVar10 = piVar9;
        if (!bVar2) {
          while ((bVar12 = local_4c != 0, local_4c = local_4c + -1, bVar12 &&
                 (((param_5 == 0 || (unaff_r7 = (uint)(local_54 <= unaff_r11), unaff_r7 != 0)) &&
                  (unaff_r6 = (*param_1)(param_2,0,0), unaff_r6 != 0xffffffff))))) {
            local_60[0] = (char)unaff_r6;
            if (((uint)abStack_48[(int)(unaff_r6 & 0xff) >> 3] & 1 << ((int)local_60[0] & 7U)) == 0)
            break;
            if (local_4e == '\n') {
              FUN_020b1d08(piVar10,local_60);
              piVar11 = (int *)((int)piVar10 + 2);
            }
            else {
              piVar11 = (int *)((int)piVar10 + 1);
              *(char *)piVar10 = local_60[0];
            }
            local_54 = local_54 + 1;
            piVar10 = piVar11;
          }
          local_60[0] = (char)unaff_r6;
          if ((local_54 != 0) && ((param_5 == 0 || (unaff_r7 != 0)))) {
            if (local_4e == '\n') {
              *(undefined2 *)piVar10 = 0;
            }
            else {
              *(char *)piVar10 = '\0';
            }
            local_6c = local_6c + 1;
            goto LAB_020b5210;
          }
          (*param_1)(param_2,(int)local_60[0],1);
          if (param_5 != 0) {
            bVar2 = true;
            if (unaff_r11 != 0) {
              *(char *)piVar9 = '\0';
            }
            goto switchD_020b524c_caseD_8;
          }
          goto LAB_020b52b0;
        }
        if (unaff_r11 != 0) {
          *(char *)piVar9 = '\0';
        }
      }
      goto switchD_020b524c_caseD_8;
    }
    if (0x47 < local_4d) {
      if (local_4d == 0x58) goto LAB_020b4ab0;
      goto LAB_020b52b0;
    }
    switch(local_4d) {
    case 0x41:
      break;
    case 0x42:
      goto LAB_020b52b0;
    case 0x43:
      goto LAB_020b52b0;
    case 0x44:
      goto LAB_020b52b0;
    case 0x45:
      break;
    case 0x46:
      break;
    case 0x47:
      break;
    default:
      if (local_4d != 0x25) goto LAB_020b52b0;
      if (!bVar2) {
        while( true ) {
          local_60[0] = (*param_1)(param_2,0,0);
          iVar8 = (int)local_60[0];
          if ((iVar8 < 0) || (0x7f < iVar8)) {
            uVar4 = 0;
          }
          else {
            uVar4 = *(ushort *)(iVar5 + iVar8 * 2) & 0x100;
          }
          if (uVar4 == 0) break;
          iVar7 = iVar7 + 1;
        }
        if (iVar8 != 0x25) {
          (*param_1)(param_2,iVar8,1);
          if (param_5 != 0) {
            bVar2 = true;
            goto switchD_020b524c_caseD_8;
          }
          goto LAB_020b52b0;
        }
        iVar7 = iVar7 + 1;
      }
      goto switchD_020b524c_caseD_8;
    }
LAB_020b4c74:
    if (bVar2) {
      uVar14 = FUN_020beca4(*DAT_020b52ec);
    }
    else {
      uVar14 = FUN_020b58c4(local_4c,param_1,param_2,&local_54);
      if (local_54 == 0) {
        if (param_5 == 0) goto LAB_020b52b0;
        bVar2 = true;
        uVar14 = FUN_020beca4(*DAT_020b52ec);
      }
      else {
        iVar7 = iVar7 + local_54;
      }
    }
    if (piVar9 != (int *)0x0) {
      if (local_4e == '\0') {
        iVar5 = FUN_020bd694();
        *piVar9 = iVar5;
      }
      else if (local_4e == '\b') {
        *(undefined8 *)piVar9 = uVar14;
      }
      else if (local_4e == '\t') {
        *(undefined8 *)piVar9 = uVar14;
      }
      if (!bVar2) {
        local_6c = local_6c + 1;
      }
    }
    local_70 = local_70 + 1;
  }
  else {
    if (0x78 < local_4d) goto LAB_020b52b0;
    switch(local_4d) {
    case 99:
      if (local_4f == '\0') {
        local_4c = 1;
      }
      if (piVar9 == (int *)0x0) {
        local_54 = 0;
        while ((bVar12 = local_4c != 0, local_4c = local_4c + -1, bVar12 &&
               (unaff_r6 = (*param_1)(param_2,0,0), unaff_r6 != 0xffffffff))) {
          local_60[0] = (char)unaff_r6;
          local_54 = local_54 + 1;
        }
        local_60[0] = (char)unaff_r6;
        if (local_54 == 0) goto LAB_020b52b0;
LAB_020b4ee0:
        local_70 = local_70 + 1;
      }
      else {
        if (param_5 != 0) {
          unaff_r7 = 1;
          unaff_r11 = *local_a0;
          local_a0 = local_a0 + 1;
        }
        local_54 = 0;
        piVar10 = piVar9;
        if (bVar2) {
          if (unaff_r11 != 0) {
            *(char *)piVar9 = '\0';
          }
        }
        else {
          while ((bVar12 = local_4c != 0, local_4c = local_4c + -1, bVar12 &&
                 (((param_5 == 0 || (unaff_r7 = (uint)(local_54 < unaff_r11), unaff_r7 != 0)) &&
                  (unaff_r6 = (*param_1)(param_2,0,0), unaff_r6 != 0xffffffff))))) {
            local_60[0] = (char)unaff_r6;
            if (local_4e == '\n') {
              FUN_020b1d08(piVar10,local_60,1);
            }
            else {
              *(char *)piVar10 = local_60[0];
            }
            local_54 = local_54 + 1;
            piVar10 = (int *)((int)piVar10 + 1);
          }
          local_60[0] = (char)unaff_r6;
          if ((local_54 != 0) && ((param_5 == 0 || (unaff_r7 != 0)))) {
            iVar7 = iVar7 + local_54;
            local_6c = local_6c + 1;
            goto LAB_020b4ee0;
          }
          if (param_5 == 0) goto LAB_020b52b0;
          bVar2 = true;
          if (unaff_r11 != 0) {
            *(char *)piVar9 = '\0';
          }
        }
      }
      break;
    case 100:
      uVar6 = 10;
      goto LAB_020b48b0;
    case 0x65:
      goto LAB_020b4c74;
    case 0x66:
      goto LAB_020b4c74;
    case 0x67:
      goto LAB_020b4c74;
    case 0x68:
      goto LAB_020b52b0;
    case 0x69:
      uVar6 = 0;
LAB_020b48b0:
      if (bVar2) {
        local_94 = 0;
        uVar3 = 0;
      }
      else {
        if (local_4e == '\a' || local_4e == '\x04') {
          uVar13 = FUN_020b6ef8(uVar6,local_4c,param_1,param_2);
        }
        else {
          local_74 = FUN_020b6b10(uVar6,local_4c,param_1,param_2);
        }
        local_98 = (int)((ulonglong)uVar13 >> 0x20);
        local_7c = (int)uVar13;
        if (local_54 == 0) {
          if (param_5 == 0) goto LAB_020b52b0;
          bVar2 = true;
          local_94 = 0;
          uVar3 = 0;
        }
        else {
          iVar7 = iVar7 + local_54;
          if (local_4e == '\a' || local_4e == '\x04') {
            uVar3 = uVar13;
            if (local_58 != 0) {
              uVar3 = CONCAT44(-(local_98 + (uint)(local_7c != 0)),-local_7c);
            }
          }
          else if (local_58 == 0) {
            local_94 = local_74;
          }
          else {
            local_94 = -local_74;
          }
        }
      }
      if (piVar9 != (int *)0x0) {
        switch(local_4e) {
        case '\0':
          *piVar9 = local_94;
          break;
        case '\x01':
          *(char *)piVar9 = (char)local_94;
          break;
        case '\x02':
          *(short *)piVar9 = (short)local_94;
          break;
        case '\x03':
          *piVar9 = local_94;
          break;
        case '\x04':
          *(undefined8 *)piVar9 = uVar3;
          break;
        case '\x05':
          *piVar9 = local_94;
          break;
        case '\x06':
          *piVar9 = local_94;
          break;
        case '\a':
          *(undefined8 *)piVar9 = uVar3;
        }
        if (!bVar2) {
          local_6c = local_6c + 1;
        }
      }
      local_70 = local_70 + 1;
      break;
    case 0x6a:
      goto LAB_020b52b0;
    case 0x6b:
      goto LAB_020b52b0;
    case 0x6c:
      goto LAB_020b52b0;
    case 0x6d:
      goto LAB_020b52b0;
    case 0x6e:
      if (piVar9 != (int *)0x0) {
        switch(local_4e) {
        case '\0':
          *piVar9 = iVar7;
          break;
        case '\x01':
          *(char *)piVar9 = (char)iVar7;
          break;
        case '\x02':
          *(short *)piVar9 = (short)iVar7;
          break;
        case '\x03':
          *piVar9 = iVar7;
          break;
        case '\x04':
          break;
        case '\x05':
          break;
        case '\x06':
          break;
        case '\a':
          *piVar9 = iVar7;
          piVar9[1] = iVar7 >> 0x1f;
        }
      }
      break;
    case 0x6f:
      uVar6 = 8;
      goto LAB_020b4ab4;
    case 0x70:
      goto LAB_020b52b0;
    case 0x71:
      goto LAB_020b52b0;
    case 0x72:
      goto LAB_020b52b0;
    case 0x73:
      if (!bVar2) {
        local_60[0] = (*param_1)(param_2,0,0);
        while( true ) {
          iVar5 = (int)local_60[0];
          if ((iVar5 < 0) || (0x7f < iVar5)) {
            uVar4 = 0;
          }
          else {
            uVar4 = *(ushort *)(DAT_020b52e8 + iVar5 * 2) & 0x100;
          }
          if (uVar4 == 0) break;
          iVar7 = iVar7 + 1;
          local_60[0] = (*param_1)(param_2,0,0);
        }
        (*param_1)(param_2,iVar5,1);
      }
      goto LAB_020b4ff8;
    case 0x74:
      goto LAB_020b52b0;
    case 0x75:
      uVar6 = 10;
      goto LAB_020b4ab4;
    case 0x76:
      goto LAB_020b52b0;
    case 0x77:
      goto LAB_020b52b0;
    case 0x78:
LAB_020b4ab0:
      uVar6 = 0x10;
LAB_020b4ab4:
      if (bVar2) {
        local_74 = 0;
        uVar13 = 0;
      }
      else {
        if (local_4e == '\a' || local_4e == '\x04') {
          uVar13 = FUN_020b6ef8(uVar6,local_4c,param_1,param_2);
        }
        else {
          local_74 = FUN_020b6b10(uVar6,local_4c,param_1,param_2);
        }
        local_98 = (int)((ulonglong)uVar13 >> 0x20);
        local_7c = (int)uVar13;
        if (local_54 == 0) {
          if (param_5 == 0) goto LAB_020b52b0;
          bVar2 = true;
          local_74 = 0;
          uVar13 = 0;
        }
        else {
          iVar7 = iVar7 + local_54;
          if (local_58 != 0) {
            if (local_4e == '\a') {
              uVar13 = CONCAT44(-(local_98 + (uint)(local_7c != 0)),-local_7c);
            }
            else {
              local_74 = -local_74;
            }
          }
        }
      }
      if (piVar9 != (int *)0x0) {
        switch(local_4e) {
        case '\0':
          *piVar9 = local_74;
          break;
        case '\x01':
          *(char *)piVar9 = (char)local_74;
          break;
        case '\x02':
          *(short *)piVar9 = (short)local_74;
          break;
        case '\x03':
          *piVar9 = local_74;
          break;
        case '\x04':
          *(undefined8 *)piVar9 = uVar13;
          break;
        case '\x05':
          *piVar9 = local_74;
          break;
        case '\x06':
          *piVar9 = local_74;
          break;
        case '\a':
          *(undefined8 *)piVar9 = uVar13;
        }
        if (!bVar2) {
          local_6c = local_6c + 1;
        }
      }
      local_70 = local_70 + 1;
      break;
    default:
      if (local_4d != 0x61) goto LAB_020b52b0;
      goto LAB_020b4c74;
    }
  }
switchD_020b524c_caseD_8:
  bVar1 = *local_a4;
  iVar5 = DAT_020b52e8;
  goto joined_r0x020b45e0;
}

