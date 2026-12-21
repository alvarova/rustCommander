/* Pseudocodigo Ghidra 12.2 - TOTALCMD64.EXE (Total Commander 11.51 x64) */

===== 0x41a6f0  entry  size=22  callers=0  callees=1 =====

void entry(void)

{
  DAT_00d5b0e0 = 0;
  FUN_00419860();
  return;
}



===== 0x419860  FUN_00419860  size=126  callers=1  callees=3 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00419860(void)

{
  undefined8 *puVar1;
  ushort in_SS;
  undefined8 *unaff_GS_OFFSET;
  undefined1 *puStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 local_10;
  
  DAT_00b99320 = 0;
  uStack_40 = 0x419874;
  FUN_00419dc0();
  DAT_00d5b0c0 = 0;
  uStack_40 = 0;
  uStack_48 = *unaff_GS_OFFSET;
  _DAT_00b994f0 = &uStack_48;
  uStack_50 = 0;
  local_10 = &puStack_58;
  if (DAT_00d5b0f0 == (code *)0x0) {
    puVar1 = &DAT_00d5bda8;
    _DAT_00b994f0 = &uStack_48;
    puStack_58 = (undefined1 *)((longlong)register0x00000020 + -8);
    local_10 = &puStack_58;
  }
  else {
    puStack_58 = (undefined1 *)((longlong)register0x00000020 + -8);
    puVar1 = (undefined8 *)(*DAT_00d5b0f0)(DAT_00d5bda0);
  }
  *puVar1 = local_10;
  DAT_00d5d240 = (uint)in_SS;
  FUN_00404030();
  uStack_50 = 0x4198dc;
  FUN_00419760();
  return;
}



===== 0x419dc0  FUN_00419dc0  size=27  callers=1  callees=1 =====

void FUN_00419dc0(void)

{
  AddVectoredExceptionHandler(1,(PVECTORED_EXCEPTION_HANDLER)&LAB_00419ac0);
  return;
}



===== 0x419760  FUN_00419760  size=251  callers=2  callees=4 =====

void FUN_00419760(void)

{
  undefined *puVar1;
  
  if (DAT_00b99320 != '\0') {
    FUN_00419e00(DAT_00d5b0c0);
  }
  if (DAT_00d5b0e0 == '\0') {
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar1 = &DAT_00d5bb18;
    }
    else {
      puVar1 = (undefined *)(*DAT_00d5b0f0)(DAT_00d5bb10);
    }
    FUN_00416b20(puVar1);
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar1 = &DAT_00d5b898;
    }
    else {
      puVar1 = (undefined *)(*DAT_00d5b0f0)(DAT_00d5b890);
    }
    FUN_00416b20(puVar1);
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar1 = &DAT_00d5b118;
    }
    else {
      puVar1 = (undefined *)(*DAT_00d5b0f0)(DAT_00d5b110);
    }
    FUN_00416b20(puVar1);
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar1 = &DAT_00d5b618;
    }
    else {
      puVar1 = (undefined *)(*DAT_00d5b0f0)(DAT_00d5b610);
    }
    FUN_00416b20(puVar1);
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar1 = &DAT_00d5b398;
    }
    else {
      puVar1 = (undefined *)(*DAT_00d5b0f0)(DAT_00d5b390);
    }
    FUN_00416b20(puVar1);
  }
  FUN_00419de0();
                    /* WARNING: Subroutine does not return */
  ExitProcess(DAT_00d5b0c0);
}



===== 0x404030  FUN_00404030  size=3066  callers=1  callees=45 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00404030(void)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  UINT UVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined1 local_178 [80];
  undefined1 local_128 [24];
  undefined1 local_110 [56];
  longlong local_d8;
  undefined1 local_d0 [16];
  undefined1 local_c0 [8];
  longlong local_b8;
  undefined1 local_b0 [8];
  longlong local_a8;
  longlong local_a0;
  longlong local_98;
  undefined8 local_90;
  undefined8 local_88;
  char *local_80;
  longlong local_78;
  undefined1 local_70 [80];
  undefined1 local_20 [24];
  
  FUN_004121e0();
  local_98 = 0;
  local_90 = 0;
  local_88 = 0;
  local_80 = (char *)0x0;
  uVar5 = FUN_00410030(1,local_70,local_20);
  local_78 = FUN_00412d70(uVar5);
  if ((int)local_78 == 0) {
    FUN_004473e0(DAT_00ba0bf0,0);
    DAT_00b992f0 = 0;
    DAT_00d6aa70 = GetCurrentThreadId();
    _DAT_00d5b010 = 0x68;
    GetStartupInfoA((LPSTARTUPINFOA)&DAT_00d5b010);
    if ((DAT_00d5b04c & 1) != 0) {
      DAT_00d5bfa0 = (uint)DAT_00d5b050;
    }
    if ((DAT_00d612f0 != '\0') && (iVar3 = FUN_004196b0(), iVar3 == 1)) {
      FUN_00409cf0(&local_80);
      local_80 = (char *)0x0;
      FUN_0041c1e0(&local_80,1);
      lVar6 = 0;
      if (local_80 != (char *)0x0) {
        lVar6 = *(longlong *)(local_80 + -8);
      }
      if (2 < lVar6) {
        FUN_00409cf0(&local_80);
        local_80 = (char *)0x0;
        FUN_0041c1e0(&local_80,1);
        if ((*local_80 == '-') || (*local_80 == '/')) {
          FUN_00409cf0(&local_88);
          local_88 = 0;
          FUN_00409cf0(&local_90);
          local_90 = 0;
          FUN_00409cf0(&local_98);
          local_98 = 0;
          FUN_0041c1e0(&local_98,1);
          uVar5 = 0;
          if (local_98 != 0) {
            uVar5 = *(undefined8 *)(local_98 + -8);
          }
          FUN_00409cf0(&local_98);
          local_98 = 0;
          FUN_0041c1e0(&local_98,1);
          FUN_0040a820(&local_90,local_98,uVar5,1);
          FUN_0046ce60(&local_88,local_90);
          lVar6 = FUN_0040a4f0(local_88,&DAT_00b98e50);
          DAT_00d5b090 = lVar6 == 0;
          FUN_00409cf0(&local_98);
          local_98 = 0;
          FUN_00409cf0(&local_90);
          local_90 = 0;
          FUN_00409cf0(&local_88);
          local_88 = 0;
          FUN_0041c1e0(&local_88,1);
          FUN_0040a820(&local_90,local_88,2,0xd);
          FUN_0046ce60(&local_98,local_90);
          lVar6 = FUN_0040a4f0(local_98,s_INSTALLDRIVER_00b98e68);
          if (lVar6 == 0) {
            DAT_00bc3360 = 0;
            cVar1 = FUN_004bfe90(DAT_00d5b090);
            if (cVar1 == '\0') {
              FUN_00412670(1);
            }
            else {
              if (DAT_00d5b090 != '\0') {
                MessageBeep(0);
              }
              FUN_00412670(0);
            }
          }
          else {
            FUN_00409cf0(&local_98);
            local_98 = 0;
            FUN_00409cf0(&local_90);
            local_90 = 0;
            FUN_00409cf0(&local_88);
            local_88 = 0;
            FUN_0041c1e0(&local_88,1);
            FUN_0040a820(&local_90,local_88,2,0xc);
            FUN_0046ce60(&local_98,local_90);
            lVar6 = FUN_0040a4f0(local_98,s_REMOVEDRIVER_00b98e88);
            if (lVar6 == 0) {
              DAT_00bc3360 = 0;
              cVar1 = FUN_00403f90();
              if (cVar1 == '\0') {
                FUN_00412670(0);
              }
              cVar1 = FUN_004c0550(DAT_00d5b090);
              if (cVar1 == '\0') {
                FUN_00412670(1);
              }
              else {
                if (DAT_00d5b090 != '\0') {
                  MessageBeep(0);
                }
                FUN_00412670(0);
              }
            }
          }
        }
      }
    }
    DAT_00c85f80 = FUN_004863e0(PTR_s_Configuration_00bb6c70,s_FontQuality_00b98e98,0xffffffff);
    local_a8 = CONCAT44(local_a8._4_4_,DAT_00c85f80);
    if (6 < DAT_00c85f80) {
      DAT_00c85f80 = 6;
    }
    local_a0 = CONCAT44(local_a0._4_4_,DAT_00c85f80);
    if (DAT_00c85f80 < -1) {
      DAT_00c85f80 = -1;
    }
    if (DAT_00c85f80 == -1) {
      DAT_00c85f80 = 0;
    }
    else {
      _DAT_00c85f90 =
           FUN_004863e0(PTR_s_Configuration_00bb6c70,s_FontQualityMenu_00b98ea8,DAT_00c85f80);
      local_a8 = CONCAT44(local_a8._4_4_,_DAT_00c85f90);
      if (6 < _DAT_00c85f90) {
        _DAT_00c85f90 = 6;
      }
      local_a0 = CONCAT44(local_a0._4_4_,_DAT_00c85f90);
      if (_DAT_00c85f90 < 0) {
        _DAT_00c85f90 = 0;
      }
      if (DAT_00c85f80 != 0) {
        DAT_00d5b0b0 = (longlong *)(*(code *)PTR_FUN_00ba7540)(0,&DAT_00ba7408);
        (**(code **)(*DAT_00d5b0b0 + 0x140))(DAT_00d5b0b0,s_ghisler_default_00b98ec8);
        FUN_0045a4a0(DAT_00d5b0b0,DAT_00c85f80);
        (**(code **)(*DAT_00d5b0b0 + 0x60))(DAT_00d5b0b0,1);
      }
      if (_DAT_00c85f90 != 0) {
        DAT_00d5b0b0 = (longlong *)(*(code *)PTR_FUN_00ba7540)(0,&DAT_00ba7408);
        (**(code **)(*DAT_00d5b0b0 + 0x140))(DAT_00d5b0b0,s_ghisler_defaultmenu_00b98ee8);
        FUN_0045a4a0(DAT_00d5b0b0,_DAT_00c85f90);
        (**(code **)(*DAT_00d5b0b0 + 0x60))(DAT_00d5b0b0,1);
      }
    }
    if (DAT_00bba0d0 == '\0') {
      if (DAT_00bbb610 == 0) {
        DAT_00d5b080 = FUN_004863e0(PTR_s_Configuration_00bb6c70,PTR_s_onlyonce_00bb75a0,0);
        if (DAT_00d5b080 != 0) {
          DAT_00bbb610 = DAT_00d5b080;
        }
      }
      if ((DAT_00bbb610 != 0) && (DAT_00bbb610 != 0x7fffffff)) {
        DAT_00d5b0a0 = DAT_00bbb610 == -0x7fffffff;
        if ((bool)DAT_00d5b0a0) {
          DAT_00bbb610 = -1;
        }
        DAT_00d5b000 = FindWindowA(s_TApplication_00b98f10,s_Total_Commander_00b98f00);
        if (DAT_00d5b000 == (HWND)0x0) {
          DAT_00d5b000 = FindWindowA(s_Window_00b98f20,s_Total_Commander_00b98f00);
        }
        if (DAT_00d5b000 != (HWND)0x0) {
          DAT_00d5b080 = 1;
          if (DAT_00d5b000 != (HWND)&DAT_ffffffffffffffff) {
            DAT_00d5b080 = FUN_004b81b0(0 < DAT_00bbb610);
          }
          iVar3 = DAT_00bbb610;
          if (-1 < -DAT_00bbb610) {
            iVar3 = -DAT_00bbb610;
          }
          if (iVar3 <= DAT_00d5b080) {
            FUN_004b6770(DAT_00d5b000,1,0,0,0);
            DAT_00bc3360 = 0;
            goto LAB_00404bb9;
          }
        }
        if (DAT_00d5b0a0 != '\0') goto LAB_00404bb9;
      }
    }
    FUN_004758d0(s_11_51_00b98f28,0xdf);
    if (DAT_00bbbcc0 != 0) {
      FUN_0047a500((longlong)DAT_00bbbcc0 * 1000);
    }
    uVar5 = FUN_00410030(1,local_110,local_c0);
    local_a0 = FUN_00412d70(uVar5);
    if ((int)local_a0 == 0) {
      FUN_004df7a0();
    }
    FUN_00410430();
    if (local_a0 != 0) {
      FUN_004106a0(0xffffffffffffffff);
      uVar5 = FUN_00410030(1,local_178,local_128);
      local_a8 = FUN_00412d70(uVar5);
      FUN_00410430();
      if (local_a8 != 0) {
        uVar5 = FUN_00410560();
        FUN_00410730(uVar5);
        FUN_00410620();
      }
      uVar5 = FUN_00410490();
      FUN_00410730(uVar5);
    }
    if ((DAT_00d61380 == '\0') ||
       (iVar3 = FUN_004863e0(PTR_s_Configuration_00bb6c70,s_DpiPerScreen_00b98f30,1), iVar3 == 0)) {
      DAT_00d61420 = '\0';
    }
    else {
      DAT_00d61420 = '\x01';
    }
    if (DAT_00d61420 != '\0') {
      FUN_0047d160(1);
      cVar1 = FUN_004b7e80();
      if ((cVar1 != '\0') && (cVar1 = FUN_004bc160(), cVar1 != '\0')) {
        FUN_0047d160(0);
        DAT_00d61420 = '\0';
      }
    }
    (**(code **)(*DAT_00ba0bf0 + 0x1e8))(DAT_00ba0bf0);
    FUN_00624cd0();
    FUN_00447420(DAT_00ba0bf0,1);
    DAT_00bc2650 = DAT_00d612f0;
    (**(code **)(*DAT_00ba0bf0 + 0x1b0))(DAT_00ba0bf0,s_Total_Commander_00b98f50);
    UVar4 = GetPrivateProfileIntA
                      (PTR_s_Configuration_00bb6c70,PTR_s_ForceDarkModeOptions_00bb9850,-1,
                       DAT_00d61820);
    if (UVar4 == 0) {
      DAT_00d6aac0 = '\0';
    }
    else if (UVar4 == 1) {
      DAT_00d6aac0 = '\x01';
    }
    else if (UVar4 == 2) {
      DAT_00bc2620 = '\0';
      DAT_00d6aac0 = '\x01';
    }
    else if (UVar4 == 3) {
      DAT_00bc2620 = '\0';
      DAT_00bc2630 = 0;
      DAT_00d6aac0 = '\x01';
    }
    else if (UVar4 == 4) {
      DAT_00bc2620 = '\0';
      DAT_00d6aac0 = '\x01';
      DAT_00bc2650 = '\0';
    }
    else if (UVar4 == 5) {
      DAT_00bc2620 = '\0';
      DAT_00bc2630 = 0;
      DAT_00d6aac0 = '\x01';
      DAT_00bc2650 = '\0';
    }
    else {
      DAT_00d6aac0 = DAT_00d612c0;
    }
    if (DAT_00d6aac0 != '\0') {
      if (DAT_00bbb120 == -1) {
        DAT_00bbb120 = FUN_004863e0(PTR_s_Configuration_00bb6c70,PTR_s_DarkMode_00bb9840,0);
      }
      uVar5 = FUN_00410030(1,local_178,local_b0);
      local_b8 = FUN_00412d70(uVar5);
      if (((((int)local_b8 == 0) && (DAT_00bc2620 != '\0')) && (DAT_00bbb120 == 2)) &&
         (cVar1 = FUN_004dc0b0(), cVar1 == '\0')) {
        DAT_00bc2620 = '\0';
        DAT_00bc2660 = 0;
      }
      FUN_00410430();
      if (local_b8 != 0) {
        FUN_004106a0(0xffffffffffffffff);
        uVar5 = FUN_00410030(1,local_128,local_d0);
        local_d8 = FUN_00412d70(uVar5);
        FUN_00410430();
        if (local_d8 != 0) {
          uVar5 = FUN_00410560();
          FUN_00410730(uVar5);
          FUN_00410620();
        }
        uVar5 = FUN_00410490();
        FUN_00410730(uVar5);
      }
      if ((DAT_00bbb120 != 0) && (DAT_00bc2620 != '\0')) {
        FUN_004dbc70(DAT_00bbb120);
      }
      if (DAT_00bbb120 == 1) {
        uVar2 = FUN_004dc8d0();
        FUN_004dbc00(uVar2);
      }
      else {
        FUN_004dbc00(DAT_00bbb120 == 2);
      }
    }
    cVar1 = FUN_004b5c20();
    if (cVar1 != '\0') {
      FUN_004495a0(DAT_00ba0bf0);
    }
    if (((DAT_00d6aac0 != '\0') && (DAT_00bc2620 != '\0')) && (DAT_00bbb120 != 0)) {
      FUN_004dbc70(0);
    }
    DAT_00bc3360 = 0;
    DAT_00bba570 = 1;
  }
LAB_00404bb9:
  FUN_00410430();
  FUN_00409cf0(&local_98);
  local_98 = 0;
  FUN_00409cf0(&local_90);
  local_90 = 0;
  FUN_00409cf0(&local_88);
  local_88 = 0;
  FUN_00409cf0(&local_80);
  local_80 = (char *)0x0;
  if (local_78 != 0) {
    FUN_00410620();
  }
  FUN_00412650();
  return;
}



===== 0xa102a0  FUN_00a102a0  size=4366  callers=2  callees=38 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00a102a0(undefined8 param_1,longlong param_2)

{
  char cVar1;
  DWORD DVar2;
  undefined8 uVar3;
  longlong lVar4;
  int *piVar5;
  undefined1 local_20a0 [80];
  undefined1 local_2050 [24];
  longlong local_2038;
  undefined1 local_2030 [80];
  undefined1 local_1fe0 [24];
  char local_1fc8;
  int local_1fc0;
  int local_1fb8;
  undefined1 local_1fb0 [344];
  undefined1 local_1e58 [1040];
  undefined1 *local_1a48;
  undefined2 *local_1a40;
  undefined1 local_1a38 [264];
  CHAR local_1930 [264];
  short local_1828 [1024];
  WCHAR local_1028 [1024];
  undefined2 local_828 [1024];
  UINT local_28;
  undefined1 local_20;
  longlong local_18;
  undefined8 local_10;
  
  local_20 = 0;
  if (DAT_00d02270 < 1) {
    local_18 = param_2;
    local_10 = param_1;
    uVar3 = FUN_00410030(1,local_2030,local_1fe0);
    local_2038 = FUN_00412d70(uVar3);
    if ((int)local_2038 == 0) {
      cVar1 = FUN_004aa100();
      if (cVar1 == '\0') {
        FUN_004278d0(local_828,0x3ff);
      }
      else {
        uVar3 = FUN_0041d250(s_U3_DEVICE_EXEC_PATH_00d022b0);
        FUN_004308a0(local_828,uVar3,0x3ff);
      }
      lVar4 = FUN_00431f90(local_828,0x5c);
      if (lVar4 == 0) {
        local_1a40 = local_828;
      }
      else {
        local_1a40 = (undefined2 *)(lVar4 + 2);
      }
      *local_1a40 = 0;
      FUN_00431630(local_1028,local_828,0x3ff);
      FUN_00422890(local_1028);
      local_28 = SetErrorMode(0x8001);
      DAT_00d02280 = (HMODULE)0x0;
      FUN_00431920(local_828,u_libssl___dll_00d022cc,0x3ff);
      local_1828[0] = 0;
      local_1fc0 = -1;
      FUN_004cc900(local_828,0x3f,local_1fb0);
      while( true ) {
        if (DAT_00d5b0f0 == (code *)0x0) {
          piVar5 = &DAT_00d6a838;
        }
        else {
          piVar5 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
        }
        if (*piVar5 != 0) break;
        local_1fb8 = FUN_00a10170(local_1e58);
        if (local_1fc0 < local_1fb8) {
          FUN_00431630(local_1828,local_1e58,0x3ff);
          local_1fc0 = local_1fb8;
        }
        FUN_004cccf0(local_1fb0);
      }
      FUN_004ccdc0(local_1fb0);
      if (local_1828[0] != 0) {
        *local_1a40 = 0;
        FUN_00431920(local_828,local_1828,0x3ff);
        cVar1 = FUN_00a0fff0(local_828,local_1a38,0x103);
        if (cVar1 != '\0') {
          *local_1a40 = 0;
          FUN_00431a00(local_828,local_1a38,0x3ff);
          DAT_00d02290 = (HMODULE)FUN_008d5d60(local_828,0,0);
          if (DAT_00d02290 != (HMODULE)0x0) {
            *local_1a40 = 0;
            FUN_00431920(local_828,local_1828,0x3ff);
            DAT_00d02280 = (HMODULE)FUN_008d5d60(local_828,0,0);
            if (DAT_00d02280 == (HMODULE)0x0) {
              FreeLibrary(DAT_00d02290);
              DAT_00d02290 = (HMODULE)0x0;
            }
          }
        }
      }
      *local_1a40 = 0;
      if (DAT_00d02280 == (HMODULE)0x0) {
        *local_1a40 = 0;
        FUN_00431a00(local_828,s_libeay32_dll_00d022e8,0x3ff);
        DAT_00d02290 = (HMODULE)FUN_008d5d60(local_828,0,0);
        if (DAT_00d02290 == (HMODULE)0x0) {
          *local_1a40 = 0;
          FUN_00431a00(local_828,&DAT_00d022f8,0x3ff);
          local_1a40 = (undefined2 *)FUN_00431a60(local_828);
          FUN_00431a00(local_828,s_libeay32_dll_00d022e8,0x3ff);
          DAT_00d02290 = (HMODULE)FUN_008d5d60(local_828,0,0);
        }
        *local_1a40 = 0;
        FUN_00431a00(local_828,s_libssl32_dll_00d02300,0x3ff);
        DAT_00d02280 = (HMODULE)FUN_008d5d60(local_828,0,0);
        if (DAT_00d02280 == (HMODULE)0x0) {
          *local_1a40 = 0;
          FUN_00431a00(local_828,s_ssleay32_dll_00d02310,0x3ff);
          DAT_00d02280 = (HMODULE)FUN_008d5d60(local_828,0,0);
        }
        if ((DAT_00d02280 == (HMODULE)0x0) || (DAT_00d02290 == (HMODULE)0x0)) {
          SetCurrentDirectoryW(local_1028);
        }
        if (DAT_00d02290 == (HMODULE)0x0) {
          DAT_00d02290 = (HMODULE)FUN_008d5890(s_libeay32_dll_00d022e8);
        }
        if (DAT_00d02280 == (HMODULE)0x0) {
          DAT_00d02280 = (HMODULE)FUN_008d5890(s_libssl32_dll_00d02300);
        }
        if (DAT_00d02280 == (HMODULE)0x0) {
          DAT_00d02280 = (HMODULE)FUN_008d5890(s_ssleay32_dll_00d02310);
        }
      }
      if (DAT_00d02290 == (HMODULE)0x0) {
        DAT_00d02290 = GetModuleHandleA(s_libeay32_00d02320);
        if (DAT_00d02290 != (HMODULE)0x0) {
          if (local_18 != 0) {
            FUN_00475620(local_18,s_SSL__libeay32_already_loaded__00d02330);
          }
          DVar2 = GetModuleFileNameA(DAT_00d02290,local_1930,0x103);
          if (DVar2 == 0) {
            DAT_00d02290 = (HMODULE)0x0;
          }
          else {
            DAT_00d02290 = (HMODULE)FUN_008d5890(local_1930);
            if ((DAT_00d02290 != (HMODULE)0x0) && (local_18 != 0)) {
              FUN_00475620(local_18,s_SSL__Loaded__but_libeay32_was_al_00d02350);
              FUN_00475d40(local_18,local_1930,0x103);
            }
            if ((DAT_00d02290 != (HMODULE)0x0) && (DAT_00d02280 == (HMODULE)0x0)) {
              local_1a48 = (undefined1 *)FUN_004208c0(local_1930,0x5c);
              *local_1a48 = 0;
              FUN_00475d40(local_1930,s_libssl32_dll_00d02300,0x103);
              DAT_00d02280 = (HMODULE)FUN_008d5890(local_1930);
              if (DAT_00d02280 == (HMODULE)0x0) {
                *local_1a48 = 0;
                FUN_00475d40(local_1930,s_ssleay32_dll_00d02310,0x103);
                DAT_00d02280 = (HMODULE)FUN_008d5890(local_1930);
              }
            }
          }
        }
      }
      else if (((DAT_00d02280 != (HMODULE)0x0) && (DAT_00d02290 != (HMODULE)0x0)) && (local_18 != 0)
              ) {
        FUN_00475620(local_18,s_SSL__Libraries_loaded_OK__00d02388);
        DVar2 = GetModuleFileNameA(DAT_00d02280,local_1930,0x103);
        if (DVar2 != 0) {
          FUN_00475d40(local_18,local_1930,0x103);
          FUN_00475d40(local_18,&DAT_00d023a8,0x103);
        }
        DVar2 = GetModuleFileNameA(DAT_00d02290,local_1930,0x103);
        if (DVar2 != 0) {
          FUN_00475d40(local_18,local_1930,0x103);
        }
      }
      *local_1a40 = 0;
      FUN_00a0fd40(&DAT_00d93100,local_10,0x103);
      SetErrorMode(local_28);
      local_1fc8 = '\0';
      if ((DAT_00d02280 != (HMODULE)0x0) && (DAT_00d02290 != (HMODULE)0x0)) {
        DAT_00d01e40 = GetProcAddress(DAT_00d02280,s_SSL_library_init_00d023b0);
        DAT_00d01e60 = GetProcAddress(DAT_00d02290,s_OpenSSL_add_all_digests_00d023c8);
        DAT_00d01e50 = GetProcAddress(DAT_00d02290,s_OpenSSL_add_all_ciphers_00d023e0);
        DAT_00d01e70 = GetProcAddress(DAT_00d02280,s_SSL_get_ssl_method_00d023f8);
        DAT_00d01e80 = GetProcAddress(DAT_00d02280,s_SSLv2_client_method_00d02410);
        DAT_00d01e90 = GetProcAddress(DAT_00d02280,s_SSLv3_client_method_00d02428);
        DAT_00d01ef0 = GetProcAddress(DAT_00d02280,s_SSLv23_client_method_00d02440);
        DAT_00d01ea0 = GetProcAddress(DAT_00d02280,s_TLS_client_method_00d02458);
        DAT_00d01eb0 = GetProcAddress(DAT_00d02280,s_TLSv1_client_method_00d02470);
        DAT_00d01ec0 = GetProcAddress(DAT_00d02280,s_TLSv1_1_client_method_00d02488);
        DAT_00d01ed0 = GetProcAddress(DAT_00d02280,s_TLSv1_2_client_method_00d024a0);
        DAT_00d01ee0 = GetProcAddress(DAT_00d02280,s_TLSv1_3_client_method_00d024b8);
        if ((DAT_00d01ef0 == (FARPROC)0x0) && (DAT_00d01ea0 != (FARPROC)0x0)) {
          DAT_00d01ef0 = DAT_00d01ea0;
        }
        DAT_00d01f00 = GetProcAddress(DAT_00d02280,s_SSL_load_error_strings_00d024d0);
        DAT_00d01f10 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_CTX_new_00d024e8);
        DAT_00d01f20 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_new_00d024f8);
        DAT_00d01f30 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_set_fd_00d02500);
        DAT_00d01f40 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_connect_00d02510);
        _DAT_00d01f60 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_get_session_00d02520);
        _DAT_00d01f50 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_set_session_00d02530);
        DAT_00d01f70 = GetProcAddress(DAT_00d02280,s_SSL_get_peer_certificate_00d02540);
        if (DAT_00d01f70 == (FARPROC)0x0) {
          DAT_00d01f70 = (FARPROC)FUN_00a113b0(local_828 + 0x410,DAT_00d02280,
                                               s_SSL_get1_peer_certificate_00d02560);
        }
        DAT_00d01f80 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,
                                    s_SSL_get_peer_cert_chain_00d02580);
        DAT_00d01f90 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_copy_session_id_00d02598);
        DAT_00d01fa0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_X509_NAME_oneline_00d025b0);
        DAT_00d01fb0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_X509_get_subject_name_00d025c8)
        ;
        DAT_00d01fc0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_X509_get_issuer_name_00d025e0);
        DAT_00d01fd0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_X509_digest_00d025f8);
        DAT_00d01ff0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_X509_get_ext_d2i_00d02608);
        DAT_00d02000 = GetProcAddress(DAT_00d02290,s_i2d_X509_00d02620);
        DAT_00d02010 = GetProcAddress(DAT_00d02290,s_X509_get0_notBefore_00d02630);
        DAT_00d02020 = GetProcAddress(DAT_00d02290,s_X509_get0_notAfter_00d02648);
        DAT_00d02090 = GetProcAddress(DAT_00d02290,s_sk_num_00d02660);
        if (DAT_00d02090 == (FARPROC)0x0) {
          DAT_00d02090 = (FARPROC)FUN_00a113b0(local_828 + 0x410,DAT_00d02290,
                                               s_OPENSSL_sk_num_00d02668);
        }
        DAT_00d020a0 = GetProcAddress(DAT_00d02290,s_sk_pop_00d02678);
        if (DAT_00d020a0 == (FARPROC)0x0) {
          DAT_00d020a0 = (FARPROC)FUN_00a113b0(local_828 + 0x410,DAT_00d02290,
                                               s_OPENSSL_sk_pop_00d02680);
        }
        DAT_00d020b0 = GetProcAddress(DAT_00d02290,s_sk_push_00d02690);
        if (DAT_00d020b0 == (FARPROC)0x0) {
          DAT_00d020b0 = (FARPROC)FUN_00a113b0(local_828 + 0x410,DAT_00d02290,
                                               s_OPENSSL_sk_push_00d02698);
        }
        DAT_00d01fe0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_CRYPTO_free_00d026a8);
        DAT_00d02030 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_write_00d026b8);
        DAT_00d02040 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_read_00d026c8);
        DAT_00d02050 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_pending_00d026d8);
        DAT_00d02060 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_shutdown_00d026e8);
        _DAT_00d02070 = GetProcAddress(DAT_00d02280,s_SSL_set_session_id_context_00d026f8);
        _DAT_00d02080 = GetProcAddress(DAT_00d02280,s_SSL_CTX_set_session_id_context_00d02718);
        DAT_00d020c0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_free_00d02738);
        DAT_00d020d0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_CTX_free_00d02748);
        DAT_00d020e0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_CTX_ctrl_00d02758);
        DAT_00d020f0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_ctrl_00d02768);
        DAT_00d02100 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_get_error_00d02778);
        DAT_00d02110 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_CTX_set_verify_00d02788);
        DAT_00d02120 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_get_verify_result_00d027a0)
        ;
        DAT_00d02130 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,s_SSL_set_verify_result_00d027b8)
        ;
        DAT_00d02140 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,
                                    s_SSL_CTX_set_verify_depth_00d027d0);
        DAT_00d02150 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,
                                    s_SSL_CTX_set_default_verify_paths_00d027f0);
        DAT_00d02160 = FUN_00a113b0(local_828 + 0x410,DAT_00d02280,
                                    s_SSL_CTX_load_verify_locations_00d02818);
        DAT_00d02170 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_ERR_get_error_00d02838);
        _DAT_00d02180 =
             FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_ERR_get_error_line_data_00d02848);
        _DAT_00d02190 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_ERR_print_errors_00d02860);
        DAT_00d021a0 = GetProcAddress(DAT_00d02290,s_CRYPTO_num_locks_00d02878);
        DAT_00d021b0 = GetProcAddress(DAT_00d02290,s_CRYPTO_set_locking_callback_00d02890);
        DAT_00d021c0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_PEM_write_bio_X509_00d028b0);
        DAT_00d021d0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_BIO_new_00d028c8);
        DAT_00d021e0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_BIO_s_mem_00d028d0);
        DAT_00d021f0 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_BIO_free_00d028e0);
        _DAT_00d02200 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_BIO_read_00d028f0);
        DAT_00d02210 = FUN_00a113b0(local_828 + 0x410,DAT_00d02290,s_BIO_ctrl_00d02900);
        DAT_00d02220 = GetProcAddress(DAT_00d02290,s_EVP_sha1_00d02910);
        DAT_00d02230 = GetProcAddress(DAT_00d02290,s_EVP_sha256_00d02920);
        DAT_00d02240 = GetProcAddress(DAT_00d02290,s_RAND_seed_00d02930);
        if (local_1fc8 == '\0') {
          FUN_00a115c0();
          if (DAT_00d01e40 != (FARPROC)0x0) {
            (*DAT_00d01e40)();
          }
          if (DAT_00d01e60 != (FARPROC)0x0) {
            (*DAT_00d01e60)();
          }
          if (DAT_00d01e50 != (FARPROC)0x0) {
            (*DAT_00d01e50)();
          }
          if (DAT_00d01f00 != (FARPROC)0x0) {
            (*DAT_00d01f00)();
          }
          if (DAT_00d02240 != (FARPROC)0x0) {
            cVar1 = FUN_00a185f0(local_1930,0x104);
            if (cVar1 != '\0') {
              (*DAT_00d02240)(local_1930,0x104);
            }
          }
          local_20 = 1;
          DAT_00d02270 = 1;
        }
        else {
          FreeLibrary(DAT_00d02280);
          FreeLibrary(DAT_00d02290);
          DAT_00d02280 = (HMODULE)0x0;
          DAT_00d02290 = (HMODULE)0x0;
        }
      }
    }
    FUN_00410430();
    if (local_2038 != 0) {
      FUN_004106a0(0xffffffffffffffff);
      uVar3 = FUN_00410030(1,local_20a0,local_2050);
      lVar4 = FUN_00412d70(uVar3);
      if ((int)lVar4 == 0) {
        local_20 = 0;
      }
      FUN_00410430();
      if (lVar4 != 0) {
        uVar3 = FUN_00410560();
        FUN_00410730(uVar3);
        FUN_00410620();
      }
      uVar3 = FUN_00410490();
      FUN_00410730(uVar3);
    }
  }
  else {
    local_20 = 1;
    DAT_00d02270 = DAT_00d02270 + 1;
  }
  return local_20;
}



===== 0xa95bf0  FUN_00a95bf0  size=24760  callers=0  callees=103 =====

int FUN_00a95bf0(longlong *param_1,char param_2)

{
  longlong *plVar1;
  char cVar2;
  undefined1 uVar3;
  UINT UVar4;
  int iVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  longlong lVar8;
  undefined4 *puVar9;
  char *pcVar10;
  undefined *puVar11;
  HWND pHVar12;
  undefined8 uVar13;
  undefined2 *puVar14;
  longlong *in_stack_ffffffffffffdef8;
  ulonglong uVar15;
  longlong *in_stack_ffffffffffffdf00;
  undefined8 in_stack_ffffffffffffdf08;
  undefined4 uVar16;
  undefined2 *local_20c8;
  undefined8 local_20c0;
  char *local_20b8;
  undefined8 local_20b0;
  char *local_20a8;
  undefined2 *local_20a0;
  undefined8 local_2098;
  undefined8 local_2090;
  undefined2 *local_2088;
  longlong local_2080;
  undefined1 local_2078 [80];
  undefined1 local_2028 [24];
  longlong local_2010;
  undefined1 local_2008 [80];
  char *local_1fb8;
  undefined8 local_1fb0;
  char *local_1fa8;
  undefined2 *local_1fa0;
  undefined8 local_1f98;
  longlong local_1f90;
  undefined *local_1f88;
  longlong local_1f80;
  undefined1 local_1f40 [56];
  char *local_1f08;
  undefined8 local_1f00;
  undefined *local_1ef8;
  undefined *local_1ef0;
  undefined8 local_1ee8;
  undefined8 local_1ee0;
  undefined8 local_1ed8;
  undefined8 local_1ed0;
  undefined8 local_1ec8;
  undefined *local_1ec0;
  undefined8 local_1eb8;
  undefined *local_1eb0;
  undefined8 local_1ea8;
  undefined *local_1ea0;
  undefined8 local_1e98;
  undefined *local_1e90;
  undefined *local_1e88;
  char *local_1e80;
  undefined *local_1e78;
  char *local_1e70;
  undefined8 local_1e68;
  char *local_1e60;
  char *local_1e58;
  undefined8 local_1e50;
  undefined8 local_1e48;
  undefined8 local_1e40;
  undefined1 local_1e38 [184];
  longlong local_1d80;
  undefined1 local_1d78 [64];
  undefined1 local_1d38 [8];
  undefined8 local_1d30;
  undefined *local_1d28;
  undefined8 local_1d20;
  undefined *local_1d18;
  char *local_1d10;
  undefined *local_1d08;
  char *local_1d00;
  undefined *local_1cf8;
  undefined8 local_1cf0;
  undefined8 local_1ce8;
  longlong local_1ce0;
  char *local_1cd8;
  longlong local_1cd0;
  undefined *local_1cc8;
  undefined8 local_1cc0;
  undefined *local_1cb8;
  longlong local_1cb0;
  undefined1 local_1ca8 [80];
  undefined1 local_1c58 [24];
  longlong local_1c40;
  longlong local_1c38;
  undefined1 local_1c30 [80];
  undefined1 local_1be0 [24];
  uint local_1bc8 [8];
  undefined8 local_1ba8;
  longlong local_1ba0;
  longlong local_1b98;
  longlong local_1b90;
  longlong local_1b88;
  longlong local_1b80;
  longlong local_1b78;
  undefined1 local_1b70 [4];
  undefined4 local_1b6c;
  undefined4 local_1b68;
  undefined4 local_1b64;
  char local_1b40;
  char local_1b38;
  char local_1b30;
  char local_1b28;
  char local_1b20;
  undefined4 local_1b18;
  undefined4 local_1b14;
  short local_1b10 [1024];
  short local_1310 [1024];
  undefined1 local_b10 [16];
  undefined1 local_b00 [264];
  undefined1 local_9f8 [264];
  char local_8f0 [512];
  CHAR local_6f0;
  undefined1 local_6ef [1023];
  undefined4 local_2f0;
  undefined4 local_2ec;
  undefined4 local_2e8;
  undefined2 *local_2e0;
  undefined4 local_2d8 [2];
  longlong local_2d0;
  undefined2 local_d0;
  ushort local_ce;
  int local_cc;
  ushort local_c0;
  int local_b8;
  int local_b0;
  undefined4 local_a8 [2];
  int local_a0;
  int local_98 [2];
  int local_90;
  int local_88;
  longlong local_80;
  int local_78;
  int local_70;
  short *local_68;
  short *local_60;
  char *local_58;
  char *local_50;
  int *local_48;
  longlong local_40;
  int local_38;
  int local_30;
  int local_28 [2];
  int local_20;
  longlong *local_18;
  char local_10;
  undefined1 auStack_f [7];
  
  local_2e0 = (undefined2 *)0x0;
  local_20c8 = (undefined2 *)0x0;
  local_20c0 = 0;
  local_2098 = 0;
  local_2090 = 0;
  local_2088 = (undefined2 *)0x0;
  local_1fa0 = (undefined2 *)0x0;
  local_1f98 = 0;
  local_1ef0 = (undefined *)0x0;
  local_1ee8 = 0;
  local_1ee0 = 0;
  local_1ed8 = 0;
  local_1ed0 = 0;
  local_1e68 = 0;
  local_1e60 = (char *)0x0;
  local_1e58 = (char *)0x0;
  local_1e50 = 0;
  local_1e48 = 0;
  local_1e40 = 0;
  local_1ce8 = 0;
  local_1ce0 = 0;
  local_1c40 = 0;
  local_18 = param_1;
  local_10 = param_2;
  uVar7 = FUN_00410030(1,local_1c30,local_1be0);
  local_1c38 = FUN_00412d70(uVar7);
  if ((int)local_1c38 == 0) {
    FUN_004d9c70(local_18,s____________00d24aa0,1);
    *(undefined1 *)((longlong)local_18 + 0x2c79) = 0;
    local_b0 = -1;
    if (*(char *)((longlong)local_18 + 0x2c89) == '\0') {
      if ((int)local_18[0x17] == -1) {
        *(undefined1 *)((longlong)local_18 + 0x2c89) = 1;
      }
    }
    else {
      local_b0 = (int)local_18[0x17];
      *(undefined4 *)(local_18 + 0x17) = 0xffffffff;
    }
    *(undefined4 *)((longlong)local_18 + 0x1bb4) = 0;
    *(undefined1 *)(local_18 + 0x375) = 0;
    FUN_00409cf0(&local_1c40);
    local_1c40 = 0;
    FUN_0040a820(&local_1c40,local_18[0x1e],1,7);
    lVar8 = FUN_0040a4f0(local_1c40,s_ftps____00d24ac0);
    if (lVar8 == 0) {
      *(undefined1 *)((longlong)local_18 + 0x279) = 1;
      FUN_00409cf0(&local_1c40);
      local_1c40 = 0;
      FUN_0040a820(&local_1c40,local_18[0x1e],8,0x103);
      FUN_00409d70(local_1c40);
      plVar1 = local_18;
      FUN_00409cf0(local_18 + 0x1e);
      plVar1[0x1e] = local_1c40;
    }
    else {
      FUN_00409cf0(&local_1c40);
      local_1c40 = 0;
      FUN_0040a820(&local_1c40,local_18[0x1e],1,8);
      lVar8 = FUN_0040a4f0(local_1c40,s_ftpes____00d24ad8);
      if (lVar8 == 0) {
        *(undefined1 *)((longlong)local_18 + 0x279) = 1;
        *(uint *)(local_18 + 0x55) = *(uint *)(local_18 + 0x55) & 0xfffffffe | 2;
        FUN_00409cf0(&local_1c40);
        local_1c40 = 0;
        FUN_0040a820(&local_1c40,local_18[0x1e],9,0x103);
        FUN_00409d70(local_1c40);
        plVar1 = local_18;
        FUN_00409cf0(local_18 + 0x1e);
        plVar1[0x1e] = local_1c40;
      }
      else {
        FUN_00409cf0(&local_1c40);
        local_1c40 = 0;
        FUN_0040a820(&local_1c40,local_18[0x1e],1,8);
        lVar8 = FUN_0040a4f0(local_1c40,s_ftpis____00d24af8);
        if (lVar8 == 0) {
          *(undefined1 *)((longlong)local_18 + 0x279) = 1;
          *(uint *)(local_18 + 0x55) = *(uint *)(local_18 + 0x55) & 0xfffffffd | 1;
          FUN_00409cf0(&local_1c40);
          local_1c40 = 0;
          FUN_0040a820(&local_1c40,local_18[0x1e],9,0x103);
          FUN_00409d70(local_1c40);
          plVar1 = local_18;
          FUN_00409cf0(local_18 + 0x1e);
          plVar1[0x1e] = local_1c40;
        }
      }
    }
    *(undefined4 *)((longlong)local_18 + 0x27c) = 0;
    if ((*(char *)((longlong)local_18 + 0x279) != '\0') &&
       (*(char *)((longlong)local_18 + 0x1bac) == '\0')) {
      *(undefined1 *)((longlong)local_18 + 0x136c) = 0;
      local_6f0 = '\0';
      if ((DAT_00bbaa80 == 0) ||
         (((DAT_00d61320 != '\0' && (local_18[0x21] != 0)) && (*(char *)local_18[0x21] != '\0')))) {
        cVar2 = FUN_00a82340();
        if (cVar2 != '\0') {
          FUN_00409cf0(&local_1c40);
          local_1c40 = 0;
          FUN_0040a250(&local_1c40,PTR_s_Using_sChannel__Secur32_dll__for_00bb5ec0);
          FUN_004d9c70(local_18,local_1c40,6);
          *(undefined1 *)((longlong)local_18 + 0x136c) = 1;
        }
      }
      else {
        cVar2 = FUN_00a102a0(DAT_00d61820,&local_6f0);
        if (cVar2 == '\0') {
          if (((*(char *)((longlong)local_18 + 0x279) == '\0') || (DAT_00bbaa80 < 1)) ||
             (cVar2 = FUN_00a82340(), cVar2 == '\0')) {
            if (local_6f0 != '\0') {
              FUN_00409cf0(&local_1c40);
              local_1c40 = 0;
              FUN_00475ea0(&local_1c40,&local_6f0);
              FUN_004d9c70(local_18,local_1c40,6);
            }
            local_20 = 0xb;
            *(undefined1 *)((longlong)local_18 + 0x279) = 0;
            goto LAB_00a9ba9b;
          }
          FUN_00409cf0(&local_1c40);
          local_1c40 = 0;
          FUN_0040a250(&local_1c40,PTR_s_Using_sChannel__Secur32_dll__for_00bb5ec0);
          FUN_004d9c70(local_18,local_1c40,6);
          *(undefined1 *)((longlong)local_18 + 0x136c) = 1;
        }
      }
      if (local_6f0 != '\0') {
        FUN_00409cf0(&local_1c40);
        local_1c40 = 0;
        FUN_00475ea0(&local_1c40,&local_6f0);
        FUN_004d9c70(local_18,local_1c40,3);
      }
      FUN_008d55f0(0);
      *(undefined1 *)((longlong)local_18 + 0x1bac) = 1;
    }
    *(undefined1 *)((longlong)local_18 + 0x2ce9) = 0;
    *(undefined1 *)((longlong)local_18 + 0x2cea) = 0;
    local_18[0x25b] = 0;
    *(undefined1 *)((longlong)local_18 + 0x12d) = 0;
    *(undefined4 *)((longlong)local_18 + 0x2c74) = 0xffffffff;
    *(undefined1 *)((longlong)local_18 + 0x284) = 1;
    UVar4 = GetPrivateProfileIntA
                      (PTR_s_General_00bb7b00,PTR_s_AutoResume_00bb87f0,0x1e,DAT_00d61830);
    *(UINT *)(local_18 + 0x54) = UVar4;
    *(undefined1 *)(local_18 + 0x25) = 0;
    local_1b20 = '\0';
    *(undefined1 *)((longlong)local_18 + 0x1b91) = 0;
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar9 = &DAT_00d6aa48;
    }
    else {
      puVar9 = (undefined4 *)(*DAT_00d5b0f0)(DAT_00d6aa40);
    }
    *puVar9 = 0;
    local_20 = 10;
    *(undefined1 *)(local_18 + 0x1db) = 0;
    if (((*(char *)((longlong)local_18 + 300) == '\0') &&
        (local_20 = 9, (char)local_18[0x372] != '\0')) &&
       (local_20 = 8, *(char *)((longlong)local_18 + 0x129) == '\0')) {
      local_20 = 1;
      *(undefined1 *)((longlong)local_18 + 0x1bc9) = 0;
      *(undefined1 *)(local_18 + 0x26d) = 0;
      *(undefined1 *)((longlong)local_18 + 300) = 1;
      *(undefined1 *)((longlong)local_18 + 0x12e) = 0;
      *(undefined1 *)((longlong)local_18 + 0x1b6d) = 0x58;
      *(undefined1 *)((longlong)local_18 + 0x1b6e) = 1;
      FUN_00409cf0(&local_1c40);
      local_1c40 = 0;
      FUN_0046ce60(&local_1c40,local_18[0x1c]);
      lVar8 = FUN_0040a4f0(local_1c40,s_ANONYMOUS_00d24b18);
      if (lVar8 == 0) {
        local_90 = (int)local_18[0x24] + 1;
      }
      else {
        local_90 = 0;
      }
      uVar7 = FUN_00410030(1,local_1ca8,local_1c58);
      local_1cb0 = FUN_00412d70(uVar7);
      if ((int)local_1cb0 == 0) {
        FUN_00409cf0(&local_1c40);
        local_1c40 = 0;
        local_1cd8 = s_Connect_to____00d24b38;
        FUN_00409cf0(&local_1ce0);
        local_1ce0 = 0;
        uVar7 = FUN_004729e0();
        FUN_00429eb0(&local_1ce0,uVar7);
        local_1cd0 = local_1ce0;
        local_1cc8 = &DAT_00d240a8;
        FUN_00409cf0(&local_1ce8);
        local_1ce8 = 0;
        uVar7 = FUN_004729e0();
        FUN_00472a80(&local_1ce8,uVar7);
        local_1cc0 = local_1ce8;
        local_1cb8 = &DAT_00d249a0;
        FUN_00409f80(&local_1c40,&local_1cd8,4);
        FUN_004d9c70(local_18,local_1c40,1);
      }
      FUN_00410430();
      if (local_1cb0 != 0) {
        FUN_004106a0(0xffffffffffffffff);
        uVar7 = FUN_00410030(1,local_1d38,&local_1cc8);
        local_1cd0 = FUN_00412d70(uVar7);
        FUN_00410430();
        if (local_1cd0 != 0) {
          uVar7 = FUN_00410560();
          FUN_00410730(uVar7);
          FUN_00410620();
        }
        uVar7 = FUN_00410490();
        FUN_00410730(uVar7);
      }
      FUN_00409cf0(&local_1ce8);
      local_1ce8 = 0;
      FUN_00409db0(&local_1ce8,s_hostname__00d24b58,local_18[0x1e]);
      FUN_004d9c70(local_18,local_1ce8,1);
      FUN_00409cf0(&local_1ce8);
      local_1ce8 = 0;
      FUN_00409db0(&local_1ce8,s_username__00d24b78,local_18[0x1c]);
      FUN_004d9c70(local_18,local_1ce8,3);
      FUN_00431630(local_1b10,u_startdir__00d24b8c,0x3ff);
      if (local_18[0x1f] != 0) {
        if (local_1b38 == '\0') {
          iVar5 = FUN_00431160(local_1b10);
          uVar7 = FUN_00431a60(local_1b10);
          puVar14 = (undefined2 *)local_18[0x1f];
          if (puVar14 == (undefined2 *)0x0) {
            puVar14 = &DAT_00d5bfc0;
          }
          FUN_004db980((int)local_18[0x17],uVar7,puVar14,0x3ff - iVar5);
        }
        else {
          iVar5 = FUN_00431160(local_1b10);
          uVar7 = FUN_00431a60(local_1b10);
          puVar14 = (undefined2 *)local_18[0x1f];
          if (puVar14 == (undefined2 *)0x0) {
            puVar14 = &DAT_00d5bfc0;
          }
          FUN_004db980(0xfde9,uVar7,puVar14,0x3ff - iVar5);
        }
      }
      FUN_004d9d30(local_18,local_1b10,3);
      local_1b10[0] = 0;
      local_30 = 0;
      do {
        local_1b30 = '\0';
        *(undefined1 *)(local_18 + 0x58f) = 0;
        if (*(int *)((longlong)local_18 + 0xb4) < 0) {
          FUN_00476000(&local_6f0,local_18[0x1e],0x3ff);
        }
        else {
          FUN_00409cf0(&local_1ce8);
          local_1ce8 = 0;
          FUN_00409db0(&local_1ce8,s_Firewall__00d24bb0,local_18[0x18]);
          FUN_004d9c70(local_18,local_1ce8,3);
          if (local_18[0x19] != 0) {
            FUN_00409cf0(&local_1ce8);
            local_1ce8 = 0;
            FUN_00409db0(&local_1ce8,s_Firewall_user_name__00d24bd0,local_18[0x19]);
            FUN_004d9c70(local_18,local_1ce8,3);
          }
          if (local_18[0x18] == 0) {
            FUN_00476000(&local_6f0,local_18[0x1e],0x3ff);
          }
          else {
            FUN_00476000(&local_6f0,local_18[0x18],0x3ff);
          }
        }
        local_1b28 = '\0';
        local_c0 = 0;
        local_50 = (char *)FUN_00420b70((int)local_18[0x17],&local_6f0,0x3a);
        local_58 = (char *)FUN_00420b70((int)local_18[0x17],&local_6f0,0x5d);
        if ((local_50 != (char *)0x0) &&
           ((pcVar10 = (char *)FUN_00420a60((int)local_18[0x17],&local_6f0,0x3a),
            pcVar10 == local_50 ||
            (((local_6f0 == '[' && (local_58 != (char *)0x0)) && (local_58 < local_50)))))) {
          *local_50 = '\0';
          local_50 = local_50 + 1;
          if (*local_50 != '\0') {
            FUN_00405fe0(local_1e38,0xff,local_50);
            local_c0 = FUN_00409040(local_1e38,&local_1cf0);
            local_70 = (int)local_1cf0;
            if ((int)local_1cf0 == 0) {
              local_c0 = local_c0 * 0x100 + (local_c0 >> 8);
              local_1b28 = '\x01';
            }
          }
        }
        if (local_1b28 == '\0') {
          if (*(int *)((longlong)local_18 + 0xb4) == 9) {
            local_c0 = 0x901f;
          }
          else if ((*(int *)((longlong)local_18 + 0xb4) == 6) ||
                  (*(int *)((longlong)local_18 + 0xb4) == 7)) {
            local_c0 = 0x3804;
          }
          else {
            local_c0 = 0x1500;
          }
        }
        local_b8 = *(int *)((longlong)local_18 + 0x1bbc);
        local_1b80 = 0;
        local_1b78 = 0;
        if ((DAT_00d95c10 == (code *)0x0) || (DAT_00d95c20 == (code *)0x0)) {
          local_28[0] = (*DAT_00d95ab0)(&local_6f0);
          if (local_28[0] == -1) {
            local_40 = 0;
            if (*(char *)((longlong)local_18 + 0x12e) == '\0') {
              FUN_00435430(&local_6f0,0x3ff);
              uVar7 = FUN_00410030(1,local_1e38,&local_1d00);
              local_1d08 = (undefined *)FUN_00412d70(uVar7);
              if ((int)local_1d08 == 0) {
                local_40 = (*DAT_00d95b40)(&local_6f0);
              }
              FUN_00410430();
              if (local_1d08 != (undefined *)0x0) {
                pcVar10 = (char *)FUN_004106a0(&DAT_00bb0248);
                if (pcVar10 == (char *)0x0) {
                  FUN_00410620();
                }
                else {
                  local_1d10 = pcVar10;
                  uVar7 = FUN_00410030(1,local_1d78,&local_1d28);
                  local_1d80 = FUN_00412d70(uVar7);
                  if ((int)local_1d80 != 0) {
                    FUN_00410430();
                    if (local_1d80 != 0) {
                      uVar7 = FUN_00410560();
                      FUN_00410730(uVar7);
                      FUN_00410620();
                    }
                    uVar7 = FUN_00410490();
                    FUN_00410730(uVar7);
                    goto LAB_00a96df9;
                  }
                  pHVar12 = (HWND)FUN_004da4d0(local_18);
                  MessageBoxA(pHVar12,PTR_s_Internal_Winsock_error__00bb6ab0,s_Error__00d249a8,0x30)
                  ;
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                }
                FUN_00410430();
                uVar7 = FUN_00410490();
                FUN_00410730(uVar7);
                goto LAB_00a9ba9b;
              }
            }
LAB_00a96df9:
            if (((local_30 == 0) || (local_40 != 0)) ||
               (*(char *)((longlong)local_18 + 0x12e) != '\0')) {
              if ((local_40 == 0) || (*(char *)((longlong)local_18 + 0x12e) != '\0')) {
                local_20 = 2;
                iVar5 = (*DAT_00d95bc0)();
                if (iVar5 != 0) {
                  (*DAT_00d95bf0)();
                }
                *(undefined1 *)((longlong)local_18 + 300) = 0;
                goto LAB_00a9ba9b;
              }
              local_48 = (int *)**(undefined8 **)(local_40 + 0x18);
              local_28[0] = *local_48;
            }
            else {
              local_28[0] = local_30;
            }
            local_2e8 = local_28[0];
            local_30 = local_28[0];
            FUN_00409cf0(&local_1e40);
            local_1e40 = 0;
            FUN_00409cf0(&local_1e48);
            local_1e48 = 0;
            FUN_00475ea0(&local_1e48,&local_6f0);
            local_1d30 = local_1e48;
            local_1d28 = &DAT_00d24bf8;
            FUN_00409cf0(&local_1e50);
            local_1e50 = 0;
            FUN_0046d660(&local_1e50,(undefined1)local_2e8);
            local_1d20 = local_1e50;
            local_1d18 = &DAT_00d24c10;
            FUN_00409cf0(&local_1e58);
            local_1e58 = (char *)0x0;
            FUN_0046d660(&local_1e58,local_2e8._1_1_);
            local_1d10 = local_1e58;
            local_1d08 = &DAT_00d24c10;
            FUN_00409cf0(&local_1e60);
            local_1e60 = (char *)0x0;
            FUN_0046d660(&local_1e60,local_2e8._2_1_);
            local_1d00 = local_1e60;
            local_1cf8 = &DAT_00d24c10;
            FUN_00409cf0(&local_1e68);
            local_1e68 = 0;
            FUN_0046d660(&local_1e68,local_2e8._3_1_);
            local_1cf0 = local_1e68;
            FUN_00409f80(&local_1e40,&local_1d30,8);
            FUN_004d9c70(local_18,local_1e40,3);
          }
          uVar3 = FUN_00a95b90(local_28);
          *(undefined1 *)((longlong)local_18 + 0x2c7b) = uVar3;
          *(int *)((longlong)local_18 + 0x1bb4) = local_28[0];
        }
        else {
          FUN_00427a20(local_c0 * 0x100 + (local_c0 >> 8),local_b10);
          FUN_004054d0(local_1b70,0x30,0);
          local_1b6c = 0;
          local_1b68 = 1;
          local_1b64 = 6;
          if (local_6f0 == '[') {
            uVar7 = FUN_00406120(&local_6f0);
            FUN_00404d50(local_6ef,&local_6f0,uVar7);
            local_50 = (char *)FUN_004758d0(&local_6f0,0x5d);
            if (local_50 != (char *)0x0) {
              *local_50 = '\0';
            }
          }
          local_20 = (*DAT_00d95c10)(&local_6f0,local_b10,local_1b70,&local_1b78);
          if (local_20 == 0) {
            local_1b80 = local_1b78;
            for (local_1b88 = local_1b78; local_1b88 != 0;
                local_1b88 = *(longlong *)(local_1b88 + 0x28)) {
              if ((local_b8 == 0) || (*(int *)(local_1b88 + 4) == local_b8)) {
                local_1b78 = local_1b88;
                break;
              }
            }
            local_28[0] = 1;
            if ((0 < local_b8) && (*(int *)(local_1b78 + 4) != local_b8)) {
              if (local_b8 == 2) {
                local_b8 = 0x17;
              }
              else {
                local_b8 = 2;
              }
            }
          }
          else {
            local_28[0] = 0;
          }
        }
        if ((local_28[0] == 0) || (*(char *)((longlong)local_18 + 0x12e) != '\0')) {
          local_20 = 3;
          if (local_1b80 != 0) {
            (*DAT_00d95c20)(local_1b80);
          }
          iVar5 = (*DAT_00d95bc0)();
          if (iVar5 != 0) {
            (*DAT_00d95bf0)();
          }
          *(undefined1 *)((longlong)local_18 + 300) = 0;
          goto LAB_00a9ba9b;
        }
        if (local_1b78 == 0) {
          local_1b90 = 0;
          lVar8 = (*DAT_00d95b20)(2,1,0);
          local_18[0x259] = lVar8;
        }
        else {
          local_1b90 = local_1b78;
          lVar8 = (*DAT_00d95b20)(*(undefined4 *)(local_1b78 + 4),*(undefined4 *)(local_1b78 + 8),
                                  *(undefined4 *)(local_1b78 + 0xc));
          local_18[0x259] = lVar8;
        }
        if ((local_18[0x259] == -1) || (*(char *)((longlong)local_18 + 0x12e) != '\0')) {
          local_20 = 4;
          if (local_1b80 != 0) {
            (*DAT_00d95c20)(local_1b80);
          }
          *(undefined1 *)((longlong)local_18 + 300) = 0;
          goto LAB_00a9ba9b;
        }
        FUN_004054d0(local_2d8,0x208,0);
        local_88 = 0;
        while (uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffdef8 >> 0x20),
              *(char *)((longlong)local_18 + 0x12e) == '\0') {
          if (local_1b78 == 0) {
            FUN_004054d0(&local_d0,0x10,0);
            local_d0 = 2;
            local_ce = local_c0;
            local_cc = local_28[0];
          }
          else {
            *(bool *)(local_18 + 0x377) = *(int *)(local_1b78 + 4) == 0x17;
            if ((char)local_18[0x377] == '\0') {
              local_28[0] = *(int *)(*(longlong *)(local_1b78 + 0x20) + 4);
              uVar3 = FUN_00a95b90(local_28);
              *(undefined1 *)((longlong)local_18 + 0x2c7b) = uVar3;
              local_2e8 = local_28[0];
              *(int *)((longlong)local_18 + 0x1bb4) = local_28[0];
              FUN_00409cf0(&local_1e68);
              local_1e68 = 0;
              FUN_00409cf0(&local_1ed0);
              local_1ed0 = 0;
              FUN_00475ea0(&local_1ed0,&local_6f0);
              local_1ec8 = local_1ed0;
              local_1ec0 = &DAT_00d24bf8;
              FUN_00409cf0(&local_1ed8);
              local_1ed8 = 0;
              FUN_0046d660(&local_1ed8,(undefined1)local_2e8);
              local_1eb8 = local_1ed8;
              local_1eb0 = &DAT_00d24c10;
              FUN_00409cf0(&local_1ee0);
              local_1ee0 = 0;
              FUN_0046d660(&local_1ee0,local_2e8._1_1_);
              local_1ea8 = local_1ee0;
              local_1ea0 = &DAT_00d24c10;
              FUN_00409cf0(&local_1ee8);
              local_1ee8 = 0;
              FUN_0046d660(&local_1ee8,local_2e8._2_1_);
              local_1e98 = local_1ee8;
              local_1e90 = &DAT_00d24c10;
              FUN_00409cf0(&local_1ef0);
              local_1ef0 = (undefined *)0x0;
              FUN_0046d660(&local_1ef0,local_2e8._3_1_);
              local_1e88 = local_1ef0;
              FUN_00409f80(&local_1e68,&local_1ec8,8);
              FUN_004d9c70(local_18,local_1e68,3);
            }
            else {
              local_28[0] = 1;
              FUN_00aaa350(*(longlong *)(local_1b78 + 0x20) + 8,local_9f8);
              FUN_00409cf0(&local_1e68);
              local_1e68 = 0;
              FUN_00409cf0(&local_1e60);
              local_1e60 = (char *)0x0;
              FUN_00475ea0(&local_1e60,&local_6f0);
              local_1e80 = local_1e60;
              local_1e78 = &DAT_00d24bf8;
              FUN_00409cf0(&local_1e58);
              local_1e58 = (char *)0x0;
              FUN_00475ea0(&local_1e58,local_9f8);
              local_1e70 = local_1e58;
              FUN_00409f80(&local_1e68,&local_1e80,2);
              FUN_004d9c70(local_18,local_1e68,3);
            }
            if (((*(int *)(local_1b90 + 4) != *(int *)(local_1b78 + 4)) ||
                (*(int *)(local_1b90 + 8) != *(int *)(local_1b78 + 8))) ||
               (*(int *)(local_1b90 + 0xc) != *(int *)(local_1b78 + 0xc))) {
              local_1b90 = local_1b78;
              (*DAT_00d95a60)(local_18[0x259]);
              lVar8 = (*DAT_00d95b20)(*(undefined4 *)(local_1b78 + 4),
                                      *(undefined4 *)(local_1b78 + 8),
                                      *(undefined4 *)(local_1b78 + 0xc));
              local_18[0x259] = lVar8;
            }
          }
          uVar7 = FUN_00410030(1,local_1f40,&local_1e80);
          local_1e88 = (undefined *)FUN_00412d70(uVar7);
          if ((int)local_1e88 == 0) {
            if (local_1b78 == 0) {
              local_88 = (*DAT_00d95a70)(local_18[0x259],&local_d0,0x10);
            }
            else {
              local_88 = (*DAT_00d95a70)(local_18[0x259],*(undefined8 *)(local_1b78 + 0x20),
                                         *(undefined4 *)(local_1b78 + 0x10));
            }
          }
          FUN_00410430();
          if (local_1e88 != (undefined *)0x0) {
            puVar11 = (undefined *)FUN_004106a0(&DAT_00bb0248);
            if (puVar11 == (undefined *)0x0) {
              FUN_00410620();
            }
            else {
              local_1e90 = puVar11;
              uVar7 = FUN_00410030(1,&local_1f90,&local_1ea8);
              local_1eb0 = (undefined *)FUN_00412d70(uVar7);
              if ((int)local_1eb0 != 0) {
                FUN_00410430();
                if (local_1eb0 != (undefined *)0x0) {
                  uVar7 = FUN_00410560();
                  FUN_00410730(uVar7);
                  FUN_00410620();
                }
                uVar7 = FUN_00410490();
                FUN_00410730(uVar7);
                goto LAB_00a9772d;
              }
              if (local_10 == '\0') {
                pHVar12 = (HWND)FUN_004da4d0(local_18);
                MessageBoxA(pHVar12,PTR_s_Internal_Winsock_error__00bb6ab0,s_Error__00d249a8,0x30);
              }
              if (local_1b80 != 0) {
                (*DAT_00d95c20)(local_1b80);
              }
              *(undefined1 *)((longlong)local_18 + 300) = 0;
            }
            FUN_00410430();
            uVar7 = FUN_00410490();
            FUN_00410730(uVar7);
            goto LAB_00a9ba9b;
          }
LAB_00a9772d:
          if (local_88 != 0) {
            local_88 = (*DAT_00d95ba0)();
          }
          uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffdef8 >> 0x20);
          if ((local_1b78 == 0) || (local_88 == 0)) break;
          local_1b88 = *(longlong *)(local_1b78 + 0x28);
          while (*(char *)((longlong)local_18 + 0x12e) == '\0') {
            for (; local_1b88 != 0; local_1b88 = *(longlong *)(local_1b88 + 0x28)) {
              if ((local_b8 == 0) || (*(int *)(local_1b88 + 4) == local_b8)) {
                local_1b78 = local_1b88;
                break;
              }
            }
            if (local_1b88 != 0) break;
            if (local_b8 == 0) {
              local_b8 = -1;
              break;
            }
            if (*(int *)((longlong)local_18 + 0x1bbc) != local_b8) {
              local_b8 = -1;
              break;
            }
            if (local_b8 == 0x17) {
              local_b8 = 2;
            }
            else {
              local_b8 = 0x17;
            }
            local_1b88 = local_1b80;
          }
          if (local_b8 == -1) break;
        }
        if (local_1b80 != 0) {
          (*DAT_00d95c20)(local_1b80);
        }
        local_1b78 = 0;
        local_2f0 = 1;
        local_2ec = 10;
        if (local_88 == 0) {
          uVar7 = CONCAT44(uVar6,8);
          local_78 = (*DAT_00d95b00)(local_18[0x259],0xffff,0x80,&local_2f0,uVar7);
          uVar6 = (undefined4)((ulonglong)uVar7 >> 0x20);
          if (local_78 != 0) {
            MessageBeep(0);
          }
        }
        if ((*(char *)((longlong)local_18 + 0x12e) != '\0') || (local_88 != 0)) {
          if (*(char *)((longlong)local_18 + 0x12e) == '\0') {
            local_20 = 5;
          }
          else {
            local_20 = 6;
          }
          if (local_18[0x259] != -1) {
            local_2f0 = 1;
            local_2ec = 0;
            (*DAT_00d95b00)(local_18[0x259],0xffff,0x80,&local_2f0,CONCAT44(uVar6,8));
            (*DAT_00d95b10)(local_18[0x259],1);
            do {
              local_2d8[0] = 1;
              local_2d0 = local_18[0x259];
              local_1b18 = 2;
              local_1b14 = 0;
              uVar15 = 0;
              local_a0 = FUN_00a90ea0(local_18,0,local_2d8,0,0,&local_1b18);
              if (local_a0 < 1) {
                local_78 = 0;
              }
              else {
                local_78 = FUN_00a90760(local_18,local_18[0x259],&local_6f0,0x3ff,
                                        uVar15 & 0xffffffff00000000);
                if (local_78 < 0) {
                  (*DAT_00d95ba0)();
                }
              }
            } while ((DAT_00bba440 == '\0') && (0 < local_78));
            (*DAT_00d95a60)(local_18[0x259]);
            local_18[0x259] = -1;
          }
          *(undefined1 *)((longlong)local_18 + 300) = 0;
          goto LAB_00a9ba9b;
        }
        in_stack_ffffffffffffdef8 = (longlong *)CONCAT44(uVar6,4);
        (*DAT_00d95b00)(local_18[0x259],0xffff,0x100,&DAT_00d24770,in_stack_ffffffffffffdef8);
        if ((*(int *)((longlong)local_18 + 0xb4) == 6) || (*(int *)((longlong)local_18 + 0xb4) == 7)
           ) {
          *(int *)((longlong)local_18 + 0x1b94) = local_28[0];
          *(ushort *)(local_18 + 0x373) = local_c0;
          local_1e80 = s_SOCKS_00d24c28;
          FUN_00409cf0(&local_1ef0);
          local_1ef0 = (undefined *)0x0;
          FUN_0040a210(&local_1ef0,(char)*(undefined4 *)((longlong)local_18 + 0xb4) + '.');
          local_1e78 = local_1ef0;
          local_1e70 = s_connect____00d24c40;
          FUN_00409f80(&local_2e0,&local_1e80,2);
          FUN_004d9c70(local_18,local_2e0,3);
          in_stack_ffffffffffffdef8 =
               (longlong *)((ulonglong)in_stack_ffffffffffffdef8 & 0xffffffff00000000);
          FUN_00409cf0(&local_1ef0);
          local_1ef0 = (undefined *)0x0;
          FUN_004357f0(&local_1ef0,local_18[0x1e]);
          local_20 = FUN_00a94ea0(local_18,local_18[0x259],local_1ef0,local_10,
                                  in_stack_ffffffffffffdef8);
          if (local_20 != 0) {
            FUN_00409cf0(&local_1ef0);
            local_1ef0 = (undefined *)0x0;
            FUN_00409db0(&local_1ef0,local_2e0,s_FAILED_00d24c60);
            FUN_004d9c70(local_18,local_1ef0,3);
            (*DAT_00d95a60)(local_18[0x259]);
            local_18[0x259] = -1;
            *(undefined1 *)((longlong)local_18 + 300) = 0;
            goto LAB_00a9ba9b;
          }
          FUN_00409cf0(&local_1ef0);
          local_1ef0 = (undefined *)0x0;
          FUN_00409db0(&local_1ef0,local_2e0,&DAT_00d24c78);
          FUN_004d9c70(local_18,local_1ef0,3);
        }
        if (*(int *)((longlong)local_18 + 0xb4) == 9) {
          FUN_00475620(&local_6f0,s_CONNECT_00d24c80);
          FUN_00409cf0(&local_1ef0);
          local_1ef0 = (undefined *)0x0;
          FUN_004357f0(&local_1ef0,local_18[0x1e]);
          FUN_00476000(local_8f0,local_1ef0,0x1ff);
          lVar8 = FUN_0040a9f0(0x3a,local_18[0x1e]);
          if (lVar8 == 0) {
            FUN_00475d40(local_8f0,&DAT_00d24c90,0x1ff);
          }
          FUN_00475d40(&local_6f0,local_8f0,0x3ff);
          FUN_00475d40(&local_6f0,s_HTTP_1_1_00d24c98,0x3ff);
          FUN_00475d40(&local_6f0,s_Host__00d24ca8,0x3ff);
          FUN_00475d40(&local_6f0,local_8f0,0x3ff);
          FUN_00475d40(&local_6f0,&DAT_00d23f70,0x3ff);
          if ((local_18[0x19] != 0) || (local_18[0x1a] != 0)) {
            FUN_00409cf0(&local_1ef0);
            local_1ef0 = (undefined *)0x0;
            local_1f08 = s_Proxy_Authorization__Basic_00d24cc0;
            FUN_00409cf0(&local_1f98);
            local_1f98 = 0;
            FUN_00409cf0(&local_1fa0);
            local_1fa0 = (undefined2 *)0x0;
            local_1f90 = local_18[0x19];
            local_1f88 = &DAT_00d24cf0;
            local_1f80 = local_18[0x1a];
            FUN_00409f80(&local_1fa0,&local_1f90,2);
            FUN_00435990(&local_1f98,local_1fa0);
            local_1f00 = local_1f98;
            local_1ef8 = &DAT_00d24598;
            FUN_00409f80(&local_1ef0,&local_1f08,2);
            puVar11 = local_1ef0;
            lVar8 = FUN_00406120(&local_6f0);
            uVar7 = FUN_00475790(&local_6f0);
            FUN_00476000(uVar7,puVar11,0x3ff - lVar8);
          }
          FUN_00475d40(&local_6f0,&DAT_00d23f70,0x3ff);
          local_78 = FUN_00a93900(local_18,local_18[0x259],&local_6f0);
          *(undefined1 *)((longlong)local_18 + 0x12f) = 1;
          *(undefined1 *)((longlong)local_18 + 0x1ba6) = 1;
          if ((*(char *)((longlong)local_18 + 0x12e) != '\0') || (local_78 == -1)) {
            FUN_00a9bcc0(auStack_f + 7);
            *(undefined1 *)((longlong)local_18 + 300) = 0;
            goto LAB_00a9ba9b;
          }
          local_78 = FUN_00a92910(local_18,local_18[0x259]);
          plVar1 = local_18;
          if (local_78 != 0x197) {
            if ((longlong)local_78 / 100 == 2) {
              local_20 = 0;
              *(ushort *)(local_18 + 0x373) = local_c0;
              *(int *)((longlong)local_18 + 0x1b94) = local_28[0];
              goto LAB_00a9827c;
            }
            local_20 = 5;
            FUN_00a9bcc0(auStack_f + 7);
            *(undefined1 *)((longlong)local_18 + 300) = 0;
            goto LAB_00a9ba9b;
          }
          FUN_00409d70(local_18[0x1a]);
          FUN_00409cf0(&local_2e0);
          local_2e0 = (undefined2 *)plVar1[0x1a];
          if ((local_18[0x19] == 0) || (local_1b20 != '\0')) {
            if ((local_10 == '\0') && (local_18[0x12] != 0)) {
              in_stack_ffffffffffffdf00 = &local_80;
              in_stack_ffffffffffffdef8 = (longlong *)local_18[0x1d];
              cVar2 = (*(code *)local_18[0x12])
                                (local_18[0x13],&local_18,9,&local_2e0,in_stack_ffffffffffffdef8,
                                 in_stack_ffffffffffffdf00);
              if (cVar2 != '\0') {
                FUN_00409d70(local_2e0);
                plVar1 = local_18;
                FUN_00409cf0(local_18 + 0x19);
                plVar1[0x19] = (longlong)local_2e0;
                goto LAB_00a980ef;
              }
            }
            FUN_00a9bcc0(auStack_f + 7);
            *(undefined1 *)((longlong)local_18 + 300) = 0;
            goto LAB_00a9ba9b;
          }
LAB_00a980ef:
          plVar1 = local_18;
          FUN_00409d70(local_18[0x1a]);
          FUN_00409cf0(&local_2e0);
          local_2e0 = (undefined2 *)plVar1[0x1a];
          if ((local_18[0x1a] == 0) || (local_1b20 != '\0')) {
            if ((local_10 == '\0') && (local_18[0x12] != 0)) {
              in_stack_ffffffffffffdf00 = &local_80;
              in_stack_ffffffffffffdef8 = (longlong *)local_18[0x1d];
              cVar2 = (*(code *)local_18[0x12])
                                (local_18[0x13],local_18,7,&local_2e0,in_stack_ffffffffffffdef8,
                                 in_stack_ffffffffffffdf00);
              if (cVar2 != '\0') goto LAB_00a981ab;
            }
            FUN_00a9bcc0(auStack_f + 7);
            *(undefined1 *)((longlong)local_18 + 300) = 0;
            goto LAB_00a9ba9b;
          }
LAB_00a981ab:
          FUN_00409d70(local_2e0);
          plVar1 = local_18;
          FUN_00409cf0(local_18 + 0x1a);
          plVar1[0x1a] = (longlong)local_2e0;
          if (local_18[0x259] != -1) {
            (*DAT_00d95a60)(local_18[0x259]);
            local_18[0x259] = -1;
          }
          local_1b30 = '\x01';
        }
        else {
LAB_00a9827c:
          *(undefined1 *)((longlong)local_18 + 0x1bab) = 0;
          if ((*(char *)((longlong)local_18 + 0x279) == '\0') ||
             ((*(int *)((longlong)local_18 + 0xb4) != -1 &&
              ((*(int *)((longlong)local_18 + 0xb4) < 6 || (9 < *(int *)((longlong)local_18 + 0xb4))
               ))))) {
            local_78 = FUN_00a91ce0(local_18,local_18[0x259]);
          }
          else if ((*(uint *)(local_18 + 0x55) & 1) == 0) {
            if (((*(uint *)(local_18 + 0x55) & 2) == 0) &&
               (cVar2 = FUN_00a914c0(local_18,5000), cVar2 == '\0')) {
              local_78 = 5;
              *(undefined1 *)((longlong)local_18 + 0x1bab) = 1;
            }
            else {
              *(undefined1 *)((longlong)local_18 + 0x279) = 0;
              local_78 = FUN_00a91ce0(local_18,local_18[0x259]);
              if ((local_78 == 2) &&
                 (lVar8 = FUN_00475de0((longlong)local_18 + 0x136d,s_Microsoft_FTP_00d24cf8),
                 lVar8 != 0)) {
                *(undefined1 *)((longlong)local_18 + 0x2ce9) = 1;
              }
              *(undefined1 *)((longlong)local_18 + 0x279) = 1;
            }
          }
          else {
            local_78 = 5;
            *(undefined1 *)((longlong)local_18 + 0x1bab) = 1;
          }
          if ((local_78 == 0) || (*(char *)((longlong)local_18 + 0x12e) != '\0')) {
            if (*(char *)((longlong)local_18 + 0x12e) == '\0') {
              local_20 = 7;
            }
            else {
              local_20 = 6;
            }
            FUN_00a9bcc0(auStack_f + 7);
            *(undefined1 *)((longlong)local_18 + 300) = 0;
            goto LAB_00a9ba9b;
          }
          if (*(char *)((longlong)local_18 + 0x1b91) != '\0') {
            *(undefined1 *)((longlong)local_18 + 0x284) = 0;
          }
          if ((((*(int *)((longlong)local_18 + 0xb4) != 6) &&
               (*(int *)((longlong)local_18 + 0xb4) != 7)) &&
              (*(int *)((longlong)local_18 + 0xb4) != 8)) &&
             (*(int *)((longlong)local_18 + 0xb4) != 9)) {
            local_1b20 = '\0';
            if ((local_18[0x19] != 0) && (*(int *)((longlong)local_18 + 0xb4) != 3)) {
              do {
                FUN_00475620(&local_6f0,s_USER_00d24d08);
                plVar1 = local_18;
                FUN_00409d70(local_18[0x19]);
                FUN_00409cf0(&local_2e0);
                local_2e0 = (undefined2 *)plVar1[0x19];
                if ((local_18[0x19] == 0) || (local_1b20 != '\0')) {
                  if ((local_10 == '\0') && (local_18[0x12] != 0)) {
                    in_stack_ffffffffffffdf00 = &local_80;
                    in_stack_ffffffffffffdef8 = (longlong *)local_18[0x1d];
                    cVar2 = (*(code *)local_18[0x12])
                                      (local_18[0x13],&local_18,9,&local_2e0,
                                       in_stack_ffffffffffffdef8,in_stack_ffffffffffffdf00);
                    if (cVar2 != '\0') {
                      FUN_00409d70(local_2e0);
                      plVar1 = local_18;
                      FUN_00409cf0(local_18 + 0x19);
                      plVar1[0x19] = (longlong)local_2e0;
                      goto LAB_00a98581;
                    }
                  }
                  FUN_00a9bcc0(auStack_f + 7);
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                  goto LAB_00a9ba9b;
                }
LAB_00a98581:
                lVar8 = FUN_00406120(&local_6f0);
                uVar7 = FUN_00475790(&local_6f0);
                FUN_00476000(uVar7,local_2e0,0x3ff - lVar8);
                if ((*(int *)((longlong)local_18 + 0xb4) == 4) && (local_18[0x18] != 0)) {
                  FUN_00475d40(&local_6f0,&DAT_00d24d11,0x3ff);
                  lVar8 = FUN_00406120(&local_6f0);
                  FUN_00409cf0(&local_1fa0);
                  local_1fa0 = (undefined2 *)0x0;
                  FUN_004357f0(&local_1fa0,local_18[0x1e]);
                  puVar14 = local_1fa0;
                  uVar7 = FUN_00475790(&local_6f0);
                  FUN_00476000(uVar7,puVar14,0x3ff - lVar8);
                }
                FUN_00475d40(&local_6f0,&DAT_00d23f70,0x3ff);
                *(undefined1 *)((longlong)local_18 + 0x136d) = 0;
                local_78 = FUN_00a93220(local_18,&local_6f0);
                plVar1 = local_18;
                if (*(char *)((longlong)local_18 + 0x12e) != '\0') {
                  FUN_00a9bcc0(auStack_f + 7);
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                  goto LAB_00a9ba9b;
                }
                if ((local_78 != 2) && (local_78 != 3)) {
                  if (local_78 != 0) {
                    if (*(char *)((longlong)local_18 + 0x136d) == '\0') {
                      FUN_00475620(&local_6f0,s_User_name_not_accepted__00d24d18);
                    }
                    else {
                      FUN_00475a60(&local_6f0,(longlong)local_18 + 0x136d,0x3ff);
                    }
                  }
                  if ((local_78 != 0) && (local_10 == '\0')) {
                    pHVar12 = (HWND)FUN_004da4d0(local_18);
                    iVar5 = MessageBoxA(pHVar12,&local_6f0,s_Firewall_00d24d30,0x10021);
                    if (iVar5 != 2) goto LAB_00a989dd;
                  }
                  FUN_00a9bcc0(auStack_f + 7);
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                  goto LAB_00a9ba9b;
                }
                if (local_78 != 3) {
                  *(undefined1 *)((longlong)local_18 + 0x129) = 1;
                  goto LAB_00a989dd;
                }
                FUN_00409d70(local_18[0x1a]);
                FUN_00409cf0(&local_2e0);
                local_2e0 = (undefined2 *)plVar1[0x1a];
                if ((local_18[0x1a] == 0) || (local_1b20 != '\0')) {
                  if ((local_10 == '\0') && (local_18[0x12] != 0)) {
                    in_stack_ffffffffffffdf00 = &local_80;
                    in_stack_ffffffffffffdef8 = (longlong *)local_18[0x1d];
                    cVar2 = (*(code *)local_18[0x12])
                                      (local_18[0x13],local_18,7,&local_2e0,
                                       in_stack_ffffffffffffdef8,in_stack_ffffffffffffdf00);
                    if (cVar2 != '\0') goto LAB_00a98852;
                  }
                  FUN_00a9bcc0(auStack_f + 7);
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                  goto LAB_00a9ba9b;
                }
LAB_00a98852:
                FUN_00409d70(local_2e0);
                plVar1 = local_18;
                FUN_00409cf0(local_18 + 0x1a);
                plVar1[0x1a] = (longlong)local_2e0;
                FUN_00475620(&local_6f0,s_PASS_00d24d40);
                lVar8 = FUN_00406120(&local_6f0);
                uVar7 = FUN_00475790(&local_6f0);
                FUN_00476000(uVar7,local_2e0,0x3ff - lVar8);
                FUN_00475d40(&local_6f0,&DAT_00d23f70,0x3ff);
                local_78 = FUN_00a93220(local_18,&local_6f0);
                if (*(char *)((longlong)local_18 + 0x12e) != '\0') {
                  FUN_00a9bcc0(auStack_f + 7);
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                  goto LAB_00a9ba9b;
                }
                if (local_78 != 2) {
                  if (local_78 != 0) {
                    if (*(char *)((longlong)local_18 + 0x136d) == '\0') {
                      FUN_00475620(&local_6f0,s_Password_not_accepted__00d24d48);
                    }
                    else {
                      FUN_00475a60(&local_6f0,(longlong)local_18 + 0x136d,0x3ff);
                    }
                  }
                  if (local_78 != 0) {
                    pHVar12 = (HWND)FUN_004da4d0(local_18);
                    iVar5 = MessageBoxA(pHVar12,&local_6f0,s_Firewall_00d24d30,0x10021);
                    if (iVar5 != 2) goto LAB_00a989dd;
                  }
                  FUN_00a9bcc0(auStack_f + 7);
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                  goto LAB_00a9ba9b;
                }
                *(undefined1 *)((longlong)local_18 + 0x129) = 1;
LAB_00a989dd:
                local_1b20 = '\x01';
              } while (*(char *)((longlong)local_18 + 0x129) == '\0');
            }
            iVar5 = *(int *)((longlong)local_18 + 0xb4);
            if (iVar5 < 1) {
LAB_00a98a42:
              local_6f0 = '\0';
            }
            else if (iVar5 == 1) {
              FUN_00475620(&local_6f0,s_SITE_00d24d60);
            }
            else {
              if (iVar5 != 2) goto LAB_00a98a42;
              FUN_00475620(&local_6f0,s_OPEN_00d24d68);
            }
            if (local_6f0 != '\0') {
              lVar8 = FUN_00406120(&local_6f0);
              FUN_00409cf0(&local_1fa0);
              local_1fa0 = (undefined2 *)0x0;
              FUN_004357f0(&local_1fa0,local_18[0x1e]);
              puVar14 = local_1fa0;
              uVar7 = FUN_00475790(&local_6f0);
              FUN_00476000(uVar7,puVar14,0x3ff - lVar8);
              FUN_00475d40(&local_6f0,&DAT_00d23f70,0x3ff);
              local_78 = FUN_00a93220(local_18,&local_6f0);
              if ((*(char *)((longlong)local_18 + 0x12e) != '\0') || (local_78 == 5)) {
                FUN_00a9bcc0(auStack_f + 7);
                *(undefined1 *)((longlong)local_18 + 300) = 0;
                goto LAB_00a9ba9b;
              }
            }
          }
          *(bool *)((longlong)local_18 + 0x2c7a) = (*(uint *)(local_18 + 0x55) & 4) != 0;
          uVar7 = FUN_00410030(1,local_2008,&local_1fb8);
          local_2010 = FUN_00412d70(uVar7);
          if ((int)local_2010 == 0) {
            if ((*(char *)((longlong)local_18 + 0x279) != '\0') &&
               (*(char *)((longlong)local_18 + 0x1bab) == '\0')) {
              *(undefined1 *)((longlong)local_18 + 0x279) = 0;
              local_78 = FUN_00a93220(local_18,s_AUTH_TLS_00d24d70);
              if ((local_78 == 2) || (local_78 == 3)) {
                *(undefined1 *)((longlong)local_18 + 0x2c7a) = 1;
              }
              else {
                *(undefined1 *)((longlong)local_18 + 0x2c7a) = 0;
              }
              if (*(char *)((longlong)local_18 + 0x2c7a) == '\0') {
                local_78 = FUN_00a93220(local_18,s_AUTH_SSL_00d24d80);
              }
              if ((local_78 != 2) && (local_78 != 3)) {
                FUN_00a9bcc0(auStack_f + 7);
                *(undefined1 *)((longlong)local_18 + 300) = 0;
                *(undefined1 *)((longlong)local_18 + 0x279) = 1;
                goto LAB_00a99e9e;
              }
              if ((*(uint *)(local_18 + 0x55) & 4) == 0) {
                if ((*(uint *)(local_18 + 0x55) & 8) != 0) {
                  *(undefined1 *)((longlong)local_18 + 0x2c7a) = 0;
                }
              }
              else {
                *(undefined1 *)((longlong)local_18 + 0x2c7a) = 1;
              }
              *(undefined1 *)((longlong)local_18 + 0x279) = 1;
            }
            if (*(char *)((longlong)local_18 + 0x279) != '\0') {
              FUN_00a91050(local_18,local_18[0x259]);
              *(undefined1 *)(local_18 + 0x58f) = 1;
              *(undefined1 *)((longlong)local_18 + 0x2c79) = 1;
              if (*(char *)((longlong)local_18 + 0x136c) == '\0') {
                FUN_00a11540();
                if (*(char *)((longlong)local_18 + 0x2c7a) == '\0') {
                  uVar7 = (*DAT_00d01ef0)();
                  lVar8 = (*DAT_00d01f10)(uVar7);
                  local_18[0x25d] = lVar8;
                }
                else {
                  uVar7 = (*DAT_00d01ef0)();
                  lVar8 = (*DAT_00d01f10)(uVar7);
                  local_18[0x25d] = lVar8;
                  if (local_18[0x25d] != 0) {
                    (*DAT_00d020e0)(local_18[0x25d],0x20,0x3020000,0);
                  }
                }
                local_78 = -1;
                if (local_18[0x25d] != 0) {
                  FUN_00409cf0(&local_1fa0);
                  local_1fa0 = (undefined2 *)0x0;
                  FUN_0040a2d0(&local_1fa0,&DAT_00d93100,0x103,1);
                  cVar2 = FUN_00478830(local_1fa0);
                  if (cVar2 != '\0') {
                    (*DAT_00d02110)(local_18[0x25d],1,&LAB_00a94e30);
                    (*DAT_00d02140)(local_18[0x25d],0x14);
                    (*DAT_00d02150)(local_18[0x25d]);
                    (*DAT_00d02160)(local_18[0x25d],&DAT_00d93100,0);
                  }
                  lVar8 = (*DAT_00d01f20)(local_18[0x25d]);
                  local_18[0x25b] = lVar8;
                  if (local_18[0x25b] != 0) {
                    (*DAT_00d01f30)(local_18[0x25b],(int)local_18[0x259]);
                    puVar14 = (undefined2 *)local_18[0x1e];
                    if (puVar14 == (undefined2 *)0x0) {
                      puVar14 = &DAT_00d5bfc0;
                    }
                    FUN_00a114a0(local_18[0x25b],puVar14);
                    local_78 = (*DAT_00d01f40)(local_18[0x25b]);
                    local_70 = (*DAT_00d02100)(local_18[0x25b],local_78);
                    if (local_70 != 0) {
                      FUN_00427a20(local_70,&local_6f0);
                      FUN_00475d00(&local_6f0,s_ssl_error__00d24e48);
                    }
                    local_70 = (*DAT_00d02170)();
                    if (local_70 != 0) {
                      FUN_00427a20(local_70,&local_6f0);
                      FUN_00475d00(&local_6f0,s_ERR_error__00d24e58);
                    }
                  }
                }
              }
              else {
                local_78 = FUN_00a823e0(local_18 + 0x593);
                if (local_78 == 0) {
                  *(undefined1 *)(local_18 + 0x599) = 0;
                }
                else {
                  FUN_00409cf0(&local_1fa0);
                  local_1fa0 = (undefined2 *)0x0;
                  FUN_00409cf0(&local_1f98);
                  local_1f98 = 0;
                  FUN_0046d660(&local_1f98,local_78);
                  FUN_00409db0(&local_1fa0,s_CreateCredentials_failed__00d24da0,local_1f98);
                  FUN_004d9c70(local_18,local_1fa0,6);
                  *(undefined1 *)(local_18 + 0x58f) = 0;
                }
                if ((local_18[0x21] == 0) || (*(char *)local_18[0x21] == '\0')) {
                  FUN_004d9c70(local_18,s_Client_handshake____00d24e00,3);
                }
                else {
                  FUN_004d9c70(local_18,s_Using_client_certificate____00d24dd0,3);
                }
                in_stack_ffffffffffffdf00 = local_18 + 0x599;
                in_stack_ffffffffffffdf08 = FUN_004d91e0(local_18);
                in_stack_ffffffffffffdef8 = local_18 + 0x595;
                puVar14 = (undefined2 *)local_18[0x1e];
                if (puVar14 == (undefined2 *)0x0) {
                  puVar14 = &DAT_00d5bfc0;
                }
                local_78 = FUN_00a82f30(local_18[0x259],local_18 + 0x593,puVar14,local_18 + 0x25f,
                                        in_stack_ffffffffffffdef8,in_stack_ffffffffffffdf00,
                                        in_stack_ffffffffffffdf08);
                if (local_78 != 0) {
                  FUN_00409cf0(&local_1fa0);
                  local_1fa0 = (undefined2 *)0x0;
                  FUN_00409cf0(&local_1f98);
                  local_1f98 = 0;
                  FUN_0046d660(&local_1f98,local_78);
                  FUN_00409db0(&local_1fa0,s_Client_handshake_failed__00d24e28,local_1f98);
                  FUN_004d9c70(local_18,local_1fa0,6);
                  *(undefined1 *)(local_18 + 0x58f) = 0;
                }
                if (local_78 != 0) {
                  local_78 = -1;
                }
              }
              if (local_78 == -1) {
                (*DAT_00d95b10)(local_18[0x259],1);
                do {
                  local_2d8[0] = 1;
                  local_2d0 = local_18[0x259];
                  local_1b18 = 2;
                  local_1b14 = 0;
                  uVar15 = 0;
                  local_a0 = FUN_00a90ea0(local_18,0,local_2d8,0,0,&local_1b18);
                  if (local_a0 < 1) {
                    local_78 = 0;
                  }
                  else {
                    local_78 = FUN_00a90760(local_18,local_18[0x259],&local_6f0,0x3ff,
                                            uVar15 & 0xffffffff00000000);
                    if (local_78 < 0) {
                      (*DAT_00d95ba0)();
                    }
                  }
                } while ((DAT_00bba440 == '\0') && (0 < local_78));
                (*DAT_00d95a60)(local_18[0x259]);
                local_18[0x259] = -1;
                if (local_18[0x25b] != 0) {
                  (*DAT_00d020c0)(local_18[0x25b]);
                }
                if (local_18[0x25d] != 0) {
                  (*DAT_00d020d0)(local_18[0x25d]);
                }
                local_18[0x25b] = 0;
                local_18[0x25d] = 0;
                *(undefined1 *)((longlong)local_18 + 300) = 0;
                local_20 = 1;
LAB_00a99e9e:
                FUN_00410430();
                goto LAB_00a9ba9b;
              }
              if (*(char *)((longlong)local_18 + 0x136c) == '\0') {
                if (DAT_00d01e70 != (code *)0x0) {
                  local_1ba0 = (*DAT_00d01e70)(local_18[0x25b]);
                  FUN_00475a60(local_8f0,s_Method__00d24ea0,0x1ff);
                  if ((DAT_00d01e80 == (code *)0x0) ||
                     (lVar8 = (*DAT_00d01e80)(), lVar8 != local_1ba0)) {
                    if ((DAT_00d01e90 == (code *)0x0) ||
                       (lVar8 = (*DAT_00d01e90)(), lVar8 != local_1ba0)) {
                      if ((DAT_00d01eb0 == (code *)0x0) ||
                         (lVar8 = (*DAT_00d01eb0)(), lVar8 != local_1ba0)) {
                        if ((DAT_00d01ec0 == (code *)0x0) ||
                           (lVar8 = (*DAT_00d01ec0)(), lVar8 != local_1ba0)) {
                          if ((DAT_00d01ed0 == (code *)0x0) ||
                             (lVar8 = (*DAT_00d01ed0)(), lVar8 != local_1ba0)) {
                            if ((DAT_00d01ee0 == (code *)0x0) ||
                               (lVar8 = (*DAT_00d01ee0)(), lVar8 != local_1ba0)) {
                              if (((DAT_00d01ed0 == (code *)0x0) || (DAT_00d01ee0 != (code *)0x0))
                                 || (local_1ba0 == 0)) {
                                local_8f0[0] = '\0';
                              }
                              else {
                                *(undefined1 *)((longlong)local_18 + 0x2cea) = 1;
                                FUN_00475d40(local_8f0,s_TLSv1_3_00d24ed0,0x1ff);
                              }
                            }
                            else {
                              *(undefined1 *)((longlong)local_18 + 0x2cea) = 1;
                              FUN_00475d40(local_8f0,s_TLSv1_3_00d24ed0,0x1ff);
                            }
                          }
                          else {
                            *(undefined1 *)((longlong)local_18 + 0x2cea) = 1;
                            FUN_00475d40(local_8f0,s_TLSv1_2_00d24ec8,0x1ff);
                          }
                        }
                        else {
                          FUN_00475d40(local_8f0,s_TLSv1_1_00d24ec0,0x1ff);
                        }
                      }
                      else {
                        FUN_00475d40(local_8f0,s_TLSv1_00d24eb8,0x1ff);
                      }
                    }
                    else {
                      FUN_00475d40(local_8f0,s_SSLv3_00d24eb0,0x1ff);
                    }
                  }
                  else {
                    FUN_00475d40(local_8f0,s_SSLv2_00d24ef8,0x1ff);
                  }
                  if (local_8f0[0] != '\0') {
                    FUN_00409cf0(&local_1f98);
                    local_1f98 = 0;
                    FUN_0040a2d0(&local_1f98,local_8f0,0x1ff,1);
                    FUN_004d9c70(local_18,local_1f98,3);
                  }
                }
                local_1b98 = (*DAT_00d01f70)(local_18[0x25b]);
                uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffdef8 >> 0x20);
                uVar16 = (undefined4)((ulonglong)in_stack_ffffffffffffdf08 >> 0x20);
                if (local_1b98 == 0) {
                  FUN_004d9c70(local_18,s_Could_not_get_server_certificate_00d24e78,3);
                }
                else {
                  local_6f0 = '\0';
                  local_8f0[0] = '\0';
                  uVar7 = (*DAT_00d01fb0)(local_1b98);
                  local_50 = (char *)(*DAT_00d01fa0)(uVar7,0,0);
                  if (local_50 != (char *)0x0) {
                    FUN_00475a60(local_8f0,s_Cert_subject__00d24f00,0x1ff);
                    FUN_00475d40(local_8f0,local_50,0x1ff);
                    (*DAT_00d01fe0)(local_50);
                    FUN_00409cf0(&local_1f98);
                    local_1f98 = 0;
                    FUN_0040a2d0(&local_1f98,local_8f0,0x1ff,1);
                    FUN_004d9c70(local_18,local_1f98,3);
                  }
                  uVar7 = (*DAT_00d01fc0)(local_1b98);
                  local_50 = (char *)(*DAT_00d01fa0)(uVar7,0,0);
                  if (local_50 != (char *)0x0) {
                    FUN_00475a60(&local_6f0,s_Cert_issuer__00d24f10,0x3ff);
                    FUN_00475d40(&local_6f0,local_50,0x3ff);
                    (*DAT_00d01fe0)(local_50);
                    FUN_00409cf0(&local_1f98);
                    local_1f98 = 0;
                    FUN_0040a2d0(&local_1f98,&local_6f0,0x3ff,1);
                    FUN_004d9c70(local_18,local_1f98,3);
                  }
                  in_stack_ffffffffffffdf00 =
                       (longlong *)((ulonglong)in_stack_ffffffffffffdf00 & 0xffffffff00000000);
                  in_stack_ffffffffffffdf08 =
                       CONCAT44(uVar16,(uint)*(byte *)((longlong)local_18 + 0x2ac));
                  in_stack_ffffffffffffdef8 =
                       (longlong *)CONCAT44(uVar6,(uint)*(byte *)((longlong)local_18 + 0x2ac));
                  pHVar12 = GetForegroundWindow();
                  puVar14 = (undefined2 *)local_18[0x1e];
                  if (puVar14 == (undefined2 *)0x0) {
                    puVar14 = &DAT_00d5bfc0;
                  }
                  uVar6 = FUN_004b2380(pHVar12,local_18[0x25b],local_1b98,puVar14,
                                       in_stack_ffffffffffffdef8,in_stack_ffffffffffffdf00,
                                       in_stack_ffffffffffffdf08);
                  *(undefined4 *)((longlong)local_18 + 0x27c) = uVar6;
                  if ((*(char *)((longlong)local_18 + 0x2ac) != '\0') &&
                     (*(int *)((longlong)local_18 + 0x27c) == 0)) {
                    (*DAT_00d95a60)(local_18[0x259]);
                    local_18[0x259] = -1;
                    if (local_18[0x25b] != 0) {
                      (*DAT_00d020c0)(local_18[0x25b]);
                    }
                    if (local_18[0x25d] != 0) {
                      (*DAT_00d020d0)(local_18[0x25d]);
                    }
                    local_18[0x25b] = 0;
                    local_18[0x25d] = 0;
                    *(undefined1 *)((longlong)local_18 + 300) = 0;
                    local_20 = 1;
                    goto LAB_00a99e9e;
                  }
                }
              }
              else {
                local_78 = FUN_00a831c0(local_18 + 0x25f,&local_1ba8);
                uVar6 = (undefined4)((ulonglong)in_stack_ffffffffffffdf00 >> 0x20);
                if (local_78 == 0) {
                  cVar2 = FUN_00a84200(local_18 + 0x25f,local_1bc8);
                  if (cVar2 != '\0') {
                    FUN_00475a60(local_8f0,s_Method__00d24ea0,0x1ff);
                    if (local_1bc8[0] < 0x20) {
LAB_00a99495:
                      FUN_00409cf0(&local_1fa0);
                      local_1fa0 = (undefined2 *)0x0;
                      FUN_00409cf0(&local_1f98);
                      local_1f98 = 0;
                      FUN_0046d850(&local_1f98,local_1bc8[0]);
                      FUN_00409db0(&local_1fa0,s_Unknown__00d24ee8,local_1f98);
                      puVar14 = local_1fa0;
                      if (local_1fa0 == (undefined2 *)0x0) {
                        puVar14 = &DAT_00d5bfc0;
                      }
                      FUN_00475d40(local_8f0,puVar14,0x1ff);
                    }
                    else if (local_1bc8[0] == 0x20) {
                      FUN_00475d40(local_8f0,s_SSLv3_00d24eb0,0x1ff);
                    }
                    else if (local_1bc8[0] == 0x80) {
                      FUN_00475d40(local_8f0,s_TLSv1_00d24eb8,0x1ff);
                    }
                    else if (local_1bc8[0] == 0x200) {
                      FUN_00475d40(local_8f0,s_TLSv1_1_00d24ec0,0x1ff);
                    }
                    else if (local_1bc8[0] == 0x800) {
                      *(undefined1 *)((longlong)local_18 + 0x2cea) = 1;
                      FUN_00475d40(local_8f0,s_TLSv1_2_00d24ec8,0x1ff);
                    }
                    else {
                      if (local_1bc8[0] != 0x2000) goto LAB_00a99495;
                      *(undefined1 *)((longlong)local_18 + 0x2cea) = 1;
                      FUN_00475d40(local_8f0,s_TLSv1_3_00d24ed0,0x1ff);
                    }
                    FUN_00409cf0(&local_1f98);
                    local_1f98 = 0;
                    FUN_0040a2d0(&local_1f98,local_8f0,0x1ff,1);
                    FUN_004d9c70(local_18,local_1f98,3);
                  }
                  cVar2 = FUN_00a831e0(local_1ba8,local_8f0,&local_6f0,0x3ff);
                  if (cVar2 != '\0') {
                    FUN_00409cf0(&local_1f98);
                    local_1f98 = 0;
                    FUN_0040a2d0(&local_1f98,local_8f0,0x1ff,1);
                    FUN_004d9c70(local_18,local_1f98,3);
                    FUN_00409cf0(&local_1f98);
                    local_1f98 = 0;
                    FUN_0040a2d0(&local_1f98,&local_6f0,0x3ff,1);
                    FUN_004d9c70(local_18,local_1f98,3);
                  }
                  in_stack_ffffffffffffdef8 =
                       (longlong *)((ulonglong)in_stack_ffffffffffffdef8 & 0xffffffff00000000);
                  in_stack_ffffffffffffdf00 =
                       (longlong *)CONCAT44(uVar6,(uint)*(byte *)((longlong)local_18 + 0x2ac));
                  pHVar12 = GetForegroundWindow();
                  puVar14 = (undefined2 *)local_18[0x1e];
                  if (puVar14 == (undefined2 *)0x0) {
                    puVar14 = &DAT_00d5bfc0;
                  }
                  uVar6 = FUN_004b14a0(pHVar12,local_1ba8,puVar14,
                                       *(undefined1 *)((longlong)local_18 + 0x2ac),
                                       in_stack_ffffffffffffdef8,in_stack_ffffffffffffdf00);
                  *(undefined4 *)((longlong)local_18 + 0x27c) = uVar6;
                  if ((*(char *)((longlong)local_18 + 0x2ac) != '\0') &&
                     (*(int *)((longlong)local_18 + 0x27c) == 0)) {
                    FUN_004b0700(local_1ba8);
                    FUN_00a84060(local_18[0x259],local_18 + 0x593,local_18 + 0x25f);
                    FUN_00a83ff0(local_18 + 0x25f,local_18 + 0x597);
                    local_18[0x25f] = 0;
                    local_18[0x260] = 0;
                    (*DAT_00d95a60)(local_18[0x259]);
                    local_18[0x259] = -1;
                    local_18[0x25b] = 0;
                    local_18[0x25d] = 0;
                    *(undefined1 *)((longlong)local_18 + 300) = 0;
                    local_20 = 1;
                    goto LAB_00a99e9e;
                  }
                  FUN_004b0700(local_1ba8);
                }
                else {
                  FUN_004d9c70(local_18,s_Could_not_get_server_certificate_00d24e78,3);
                }
              }
              if ((*(char *)((longlong)local_18 + 0x1bab) != '\0') &&
                 (cVar2 = FUN_00a914c0(local_18,5000), cVar2 != '\0')) {
                FUN_00a91ce0(local_18,local_18[0x259]);
              }
            }
          }
          FUN_00410430();
          if (local_2010 != 0) {
            FUN_004106a0(0xffffffffffffffff);
            uVar7 = FUN_00410030(1,local_2078,local_2028);
            local_2080 = FUN_00412d70(uVar7);
            if ((int)local_2080 == 0) {
              FUN_004d9c70(local_18,s_Exception_in_SSL_functions__DLLs_00d24f30,3);
              (*DAT_00d95a60)(local_18[0x259]);
              local_18[0x259] = -1;
              local_18[0x25b] = 0;
              local_18[0x25d] = 0;
              *(undefined1 *)((longlong)local_18 + 300) = 0;
              local_20 = 1;
              FUN_00410430();
              uVar7 = FUN_00410490();
              FUN_00410730(uVar7);
              goto LAB_00a9ba9b;
            }
            FUN_00410430();
            if (local_2080 != 0) {
              uVar7 = FUN_00410560();
              FUN_00410730(uVar7);
              FUN_00410620();
            }
            uVar7 = FUN_00410490();
            FUN_00410730(uVar7);
          }
          local_1b20 = '\0';
          do {
            FUN_00475620(&local_6f0,s_USER_00d24d08);
            plVar1 = local_18;
            FUN_00409d70(local_18[0x1c]);
            FUN_00409cf0(&local_2e0);
            local_2e0 = (undefined2 *)plVar1[0x1c];
            if ((local_18[0x1c] == 0) || (local_1b20 != '\0')) {
              if ((local_10 == '\0') && (local_18[0x12] != 0)) {
                in_stack_ffffffffffffdf00 = &local_80;
                in_stack_ffffffffffffdef8 = (longlong *)local_18[0x1d];
                cVar2 = (*(code *)local_18[0x12])
                                  (local_18[0x13],&local_18,0,&local_2e0,in_stack_ffffffffffffdef8,
                                   in_stack_ffffffffffffdf00);
                if (cVar2 != '\0') {
                  FUN_00409d70(local_2e0);
                  plVar1 = local_18;
                  FUN_00409cf0(local_18 + 0x1c);
                  plVar1[0x1c] = (longlong)local_2e0;
                  goto LAB_00a99fb1;
                }
              }
              FUN_00a9bcc0(auStack_f + 7);
              *(undefined1 *)((longlong)local_18 + 300) = 0;
              goto LAB_00a9ba9b;
            }
LAB_00a99fb1:
            lVar8 = FUN_00406120(&local_6f0);
            uVar7 = FUN_00475790(&local_6f0);
            FUN_00476000(uVar7,local_2e0,0x3ff - lVar8);
            if (*(int *)((longlong)local_18 + 0xb4) == 8) {
              FUN_00475d40(&local_6f0,&DAT_00d24d11,0x3ff);
              lVar8 = FUN_00406120(&local_6f0);
              FUN_00409cf0(&local_2088);
              local_2088 = (undefined2 *)0x0;
              FUN_004357f0(&local_2088,local_18[0x1e]);
              puVar14 = local_2088;
              uVar7 = FUN_00475790(&local_6f0);
              FUN_00476000(uVar7,puVar14,0x3ff - lVar8);
              FUN_00475d40(&local_6f0,&DAT_00d24f69,0x3ff);
              lVar8 = FUN_00406120(&local_6f0);
              uVar7 = FUN_00475790(&local_6f0);
              FUN_00476000(uVar7,local_18[0x19],0x3ff - lVar8);
            }
            if ((*(int *)((longlong)local_18 + 0xb4) == 0) ||
               (*(int *)((longlong)local_18 + 0xb4) == 3)) {
              if ((*(int *)((longlong)local_18 + 0xb4) == 3) && (local_18[0x19] != 0)) {
                FUN_00475d40(&local_6f0,&DAT_00d24d11,0x3ff);
                lVar8 = FUN_00406120(&local_6f0);
                uVar7 = FUN_00475790(&local_6f0);
                FUN_00476000(uVar7,local_18[0x19],0x3ff - lVar8);
              }
              FUN_00475d40(&local_6f0,&DAT_00d24d11,0x3ff);
              lVar8 = FUN_00406120(&local_6f0);
              FUN_00409cf0(&local_2088);
              local_2088 = (undefined2 *)0x0;
              FUN_004357f0(&local_2088,local_18[0x1e]);
              puVar14 = local_2088;
              uVar7 = FUN_00475790(&local_6f0);
              FUN_00476000(uVar7,puVar14,0x3ff - lVar8);
            }
            FUN_00475d40(&local_6f0,&DAT_00d23f70,0x3ff);
            *(undefined1 *)((longlong)local_18 + 0x136d) = 0;
            local_78 = FUN_00a93220(local_18,&local_6f0);
            if (*(char *)((longlong)local_18 + 0x12e) != '\0') {
              FUN_00a9bcc0(auStack_f + 7);
              *(undefined1 *)((longlong)local_18 + 300) = 0;
              goto LAB_00a9ba9b;
            }
            if ((local_78 == 2) || (local_78 == 3)) {
              if (local_78 == 3) {
                FUN_004d9950(local_18,local_b00,0x103);
                FUN_00409cf0(&local_2088);
                local_2088 = (undefined2 *)0x0;
                FUN_00475ea0(&local_2088,local_b00);
                FUN_00409d70(local_2088);
                FUN_00409cf0(&local_2e0);
                local_2e0 = local_2088;
                FUN_004054d0(local_b00,0x104,0);
                if ((local_2e0 == (undefined2 *)0x0) || (local_1b20 != '\0')) {
                  if ((local_10 == '\0') && (local_18[0x12] != 0)) {
                    *(undefined4 *)(local_18 + 0x175) = 0;
                  }
                  if ((local_10 == '\0') && (local_18[0x12] != 0)) {
                    in_stack_ffffffffffffdf00 = &local_80;
                    in_stack_ffffffffffffdef8 = (longlong *)local_18[0x1d];
                    cVar2 = (*(code *)local_18[0x12])
                                      (local_18[0x13],local_18,1,&local_2e0,
                                       in_stack_ffffffffffffdef8,in_stack_ffffffffffffdf00);
                    if (cVar2 != '\0') goto LAB_00a9a585;
                  }
                  FUN_00a9bcc0(auStack_f + 7);
                  if (local_10 == '\0') {
                    local_20 = 0xc;
                  }
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                  goto LAB_00a9ba9b;
                }
LAB_00a9a585:
                puVar14 = local_2e0;
                if (local_2e0 == (undefined2 *)0x0) {
                  puVar14 = &DAT_00d5bfc0;
                }
                FUN_004d9a10(local_18,puVar14,(int)local_18[0x175]);
                local_50 = (char *)FUN_00475de0((longlong)local_18 + 0x136d,s_otp_md_00d24f78);
                if (local_50 == (char *)0x0) {
                  local_50 = (char *)FUN_00475de0((longlong)local_18 + 0x136d,s_otp_sha_00d24f80);
                }
                if (local_50 != (char *)0x0) {
                  FUN_00a9bf60(auStack_f + 7,local_50,&local_2e0);
                  FUN_00409cf0(&local_2088);
                  local_2088 = (undefined2 *)0x0;
                  local_1fb8 = s_Sending_00d24f98;
                  FUN_00409cf0(&local_2090);
                  local_2090 = 0;
                  FUN_00409cf0(&local_2098);
                  local_2098 = 0;
                  FUN_00475ea0(&local_2098,local_50);
                  FUN_0040a820(&local_2090,local_2098,1,8);
                  local_1fb0 = local_2090;
                  local_1fa8 = s_password____00d24fb8;
                  FUN_00409f80(&local_2088,&local_1fb8,2);
                  FUN_004d9c70(local_18,local_2088,3);
                }
                FUN_00475620(&local_6f0,s_PASS_00d24d40);
                lVar8 = FUN_00406120(&local_6f0);
                uVar7 = FUN_00475790(&local_6f0);
                FUN_00476000(uVar7,local_2e0,0x3ff - lVar8);
                uVar13 = FUN_0040a7d0(&local_2e0);
                uVar7 = 0;
                if (local_2e0 != (undefined2 *)0x0) {
                  uVar7 = *(undefined8 *)(local_2e0 + -4);
                }
                FUN_004054d0(uVar13,uVar7,0x20);
                if (*(int *)((longlong)local_18 + 0xb4) == 3) {
                  if (local_18[0x1a] == 0) {
                    if ((local_10 == '\0') && (local_18[0x12] != 0)) {
                      in_stack_ffffffffffffdf00 = &local_80;
                      in_stack_ffffffffffffdef8 = (longlong *)local_18[0x1d];
                      cVar2 = (*(code *)local_18[0x12])
                                        (local_18[0x13],local_18,7,local_18 + 0x1a,
                                         in_stack_ffffffffffffdef8,in_stack_ffffffffffffdf00);
                      if (cVar2 != '\0') goto LAB_00a9a816;
                    }
                    FUN_00a9bcc0(auStack_f + 7);
                    *(undefined1 *)((longlong)local_18 + 300) = 0;
                    if (local_10 == '\0') {
                      local_20 = 0xc;
                    }
                    goto LAB_00a9ba9b;
                  }
LAB_00a9a816:
                  if (local_18[0x1a] != 0) {
                    FUN_00475d40(&local_6f0,&DAT_00d24d11,0x3ff);
                    lVar8 = FUN_00406120(&local_6f0);
                    uVar7 = FUN_00475790(&local_6f0);
                    FUN_00476000(uVar7,local_18[0x1a],0x3ff - lVar8);
                  }
                }
                FUN_00475d40(&local_6f0,&DAT_00d23f70,0x3ff);
                local_78 = FUN_00a93220(local_18,&local_6f0);
                FUN_004054d0(&local_6f0,0x400,0);
                if (*(char *)((longlong)local_18 + 0x12e) != '\0') {
                  FUN_00a9bcc0(auStack_f + 7);
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                  local_20 = 6;
                  goto LAB_00a9ba9b;
                }
                if ((local_78 == 2) || (local_78 == 3)) {
                  if (local_78 == 3) {
                    FUN_00475620(&local_6f0,s_ACCT_00d24fc8);
                    plVar1 = local_18;
                    if (*(int *)((longlong)local_18 + 0xb4) == 8) {
                      FUN_00409d70(local_18[0x1a]);
                      FUN_00409cf0(&local_2e0);
                      local_2e0 = (undefined2 *)plVar1[0x1a];
                      if (local_18[0x1a] == 0) {
                        if ((local_10 == '\0') && (local_18[0x12] != 0)) {
                          in_stack_ffffffffffffdf00 = &local_80;
                          in_stack_ffffffffffffdef8 = (longlong *)local_18[0x1d];
                          cVar2 = (*(code *)local_18[0x12])
                                            (local_18[0x13],local_18,7,&local_2e0,
                                             in_stack_ffffffffffffdef8,in_stack_ffffffffffffdf00);
                          if (cVar2 != '\0') goto LAB_00a9ac96;
                        }
                        FUN_00a9bcc0(auStack_f + 7);
                        *(undefined1 *)((longlong)local_18 + 300) = 0;
                        if (local_10 == '\0') {
                          local_20 = 0xc;
                        }
                        goto LAB_00a9ba9b;
                      }
                    }
                    else {
                      FUN_00409d70(local_18[0x1b]);
                      FUN_00409cf0(&local_2e0);
                      local_2e0 = (undefined2 *)plVar1[0x1b];
                      if (local_18[0x1b] == 0) {
                        if ((local_10 == '\0') && (local_18[0x12] != 0)) {
                          in_stack_ffffffffffffdf00 = &local_80;
                          in_stack_ffffffffffffdef8 = (longlong *)local_18[0x1d];
                          cVar2 = (*(code *)local_18[0x12])
                                            (local_18[0x13],local_18,2,&local_2e0,
                                             in_stack_ffffffffffffdef8,in_stack_ffffffffffffdf00);
                          if (cVar2 != '\0') {
                            FUN_00409d70(local_2e0);
                            plVar1 = local_18;
                            FUN_00409cf0(local_18 + 0x1b);
                            plVar1[0x1b] = (longlong)local_2e0;
                            goto LAB_00a9ac96;
                          }
                        }
                        FUN_00a9bcc0(auStack_f + 7);
                        *(undefined1 *)((longlong)local_18 + 300) = 0;
                        if (local_10 == '\0') {
                          local_20 = 0xc;
                        }
                        goto LAB_00a9ba9b;
                      }
                    }
LAB_00a9ac96:
                    lVar8 = FUN_00406120(&local_6f0);
                    uVar7 = FUN_00475790(&local_6f0);
                    FUN_00476000(uVar7,local_2e0,0x3ff - lVar8);
                    FUN_00475d40(&local_6f0,&DAT_00d23f70,0x3ff);
                    local_78 = FUN_00a93220(local_18,&local_6f0);
                    if (*(char *)((longlong)local_18 + 0x12e) != '\0') {
                      FUN_00a9bcc0(auStack_f + 7);
                      *(undefined1 *)((longlong)local_18 + 300) = 0;
                      local_20 = 6;
                      goto LAB_00a9ba9b;
                    }
                    if (local_78 != 2) {
                      if (local_78 != 0) {
                        if (*(char *)((longlong)local_18 + 0x136d) == '\0') {
                          FUN_00475620(&local_6f0,s_Account_not_accepted__00d24fd0);
                        }
                        else {
                          FUN_00475a60(&local_6f0,(longlong)local_18 + 0x136d,0x3ff);
                        }
                      }
                      if (local_78 != 0) {
                        pHVar12 = (HWND)FUN_004da4d0(local_18);
                        iVar5 = MessageBoxA(pHVar12,&local_6f0,&DAT_00d24fe8,0x10021);
                        if (iVar5 != 2) goto LAB_00a9ae12;
                      }
                      FUN_00a9bcc0(auStack_f + 7);
                      *(undefined1 *)((longlong)local_18 + 300) = 0;
                      if (local_10 == '\0') {
                        local_20 = 0xc;
                      }
                      else {
                        local_20 = 6;
                      }
                      goto LAB_00a9ba9b;
                    }
                    *(undefined1 *)((longlong)local_18 + 0x129) = 1;
                  }
                  else {
                    *(undefined1 *)((longlong)local_18 + 0x129) = 1;
                  }
                }
                else if (local_90 < 1) {
                  if (local_78 != 0) {
                    if (*(char *)((longlong)local_18 + 0x136d) == '\0') {
                      FUN_00475620(&local_6f0,s_Password_not_accepted__00d24d48);
                    }
                    else {
                      FUN_00475a60(&local_6f0,(longlong)local_18 + 0x136d,0x3ff);
                    }
                  }
                  if (local_78 == 0) {
                    local_98[0] = 3;
                  }
                  else if (local_10 == '\0') {
                    uVar7 = FUN_004da4d0(local_18);
                    local_98[0] = FUN_00a94a00(local_18,uVar7,&local_6f0);
                  }
                  else {
                    local_98[0] = 1;
                  }
                  if (local_98[0] != 2) {
                    FUN_00a9bcc0(auStack_f + 7);
                  }
                  if (local_98[0] == 3) {
                    *(undefined1 *)((longlong)local_18 + 300) = 0;
                    if (local_10 == '\0') {
                      local_20 = 0xc;
                    }
                    goto LAB_00a9ba9b;
                  }
                  if (local_98[0] == 1) {
                    local_90 = (int)local_18[0x24] + 1;
                    local_1b30 = '\x01';
                  }
                }
                else {
                  FUN_00a9bcc0(auStack_f + 7);
                  local_90 = local_90 + -1;
                  if (0 < local_90) {
                    FUN_00a94780(local_18,(longlong)*(int *)((longlong)local_18 + 0x124) * 1000);
                  }
                  if ((*(char *)((longlong)local_18 + 0x12e) != '\0') || (local_90 == 0)) {
                    if (*(char *)((longlong)local_18 + 0x12e) == '\0') {
                      local_20 = 1;
                    }
                    else {
                      local_20 = 6;
                    }
                    *(undefined1 *)((longlong)local_18 + 300) = 0;
                    goto LAB_00a9ba9b;
                  }
                  local_1b30 = '\x01';
                }
              }
              else {
                *(undefined1 *)((longlong)local_18 + 0x129) = 1;
              }
            }
            else if (local_90 < 1) {
              if (local_78 != 0) {
                if (*(char *)((longlong)local_18 + 0x136d) == '\0') {
                  FUN_00475620(&local_6f0,s_User_name_not_accepted__00d24d18);
                }
                else {
                  FUN_00475a60(&local_6f0,(longlong)local_18 + 0x136d,0x3ff);
                }
              }
              if ((local_78 == 0) && (*(char *)((longlong)local_18 + 0x12e) != '\0')) {
                local_98[0] = 3;
              }
              else {
                if (local_78 == 0) {
                  FUN_00475620(&local_6f0,s_OFFLINE_00d24f70);
                }
                if (local_10 == '\0') {
                  uVar7 = FUN_004da4d0(local_18);
                  local_98[0] = FUN_00a94a00(local_18,uVar7,&local_6f0);
                }
                else {
                  local_98[0] = 1;
                }
              }
              if (local_98[0] != 2) {
                FUN_00a9bcc0(auStack_f + 7);
              }
              if (local_98[0] == 3) {
                *(undefined1 *)((longlong)local_18 + 300) = 0;
                goto LAB_00a9ba9b;
              }
              if (local_98[0] == 1) {
                local_90 = (int)local_18[0x24] + 1;
                local_1b30 = '\x01';
              }
            }
            else {
              FUN_00a9bcc0(auStack_f + 7);
              local_90 = local_90 + -1;
              if (0 < local_90) {
                FUN_00a94780(local_18,(longlong)*(int *)((longlong)local_18 + 0x124) * 1000);
              }
              if ((*(char *)((longlong)local_18 + 0x12e) != '\0') || (local_90 == 0)) {
                if (*(char *)((longlong)local_18 + 0x12e) == '\0') {
                  local_20 = 1;
                }
                else {
                  local_20 = 6;
                }
                *(undefined1 *)((longlong)local_18 + 300) = 0;
                goto LAB_00a9ba9b;
              }
              local_1b30 = '\x01';
            }
LAB_00a9ae12:
            local_1b20 = '\x01';
          } while ((*(char *)((longlong)local_18 + 0x129) == '\0') && (local_1b30 == '\0'));
        }
      } while (local_1b30 != '\0');
      if (local_b0 != -1) {
        *(int *)(local_18 + 0x17) = local_b0;
      }
      local_1b38 = (int)local_18[0x17] == -1;
      uVar6 = FUN_00a93bd0(local_18);
      *(undefined4 *)(local_18 + 600) = uVar6;
      UVar4 = GetPrivateProfileIntA
                        (PTR_s_General_00bb7b00,PTR_s_TcpKeepAlive_00bb7b70,0,DAT_00d61830);
      if (UVar4 != 0) {
        local_a8[0] = 0xffffffff;
        (*DAT_00d95b00)(local_18[0x259],0xffff,8,local_a8,4);
      }
      plVar1 = local_18;
      *(undefined1 *)((longlong)local_18 + 0x28f) = 2;
      if (*(char *)((longlong)local_18 + 0x1bae) == '\0') {
        FUN_00409cf0(local_18 + 0x590);
        plVar1[0x590] = 0;
        *(undefined1 *)((longlong)local_18 + 0x1bad) = 1;
        FUN_004d7190(5000);
        iVar5 = FUN_00a93220(local_18,s_FEAT_00d24ff0);
        if ((iVar5 == 2) && (*(char *)((longlong)local_18 + 0x28f) == '\x02')) {
          *(undefined1 *)((longlong)local_18 + 0x28f) = 0;
        }
        FUN_004d70b0();
        if (((*(char *)((longlong)local_18 + 0x12e) == '\0') &&
            (*(char *)((longlong)local_18 + 0x28e) == '\0')) && ((int)local_18[600] != 4)) {
          *(undefined1 *)((longlong)local_18 + 0x1bad) = 2;
          FUN_004d7190(5000);
          FUN_00a93220(local_18,s_HELP_SITE_00d24ff8);
          FUN_004d70b0();
        }
        *(undefined1 *)((longlong)local_18 + 0x1bad) = 0;
        if (local_18[0x590] != 0) {
          puVar14 = (undefined2 *)local_18[0x590];
          if (puVar14 == (undefined2 *)0x0) {
            puVar14 = &DAT_00d5bfc0;
          }
          FUN_00a93220(local_18,puVar14);
        }
      }
      if (((*(uint *)(local_18 + 0x55) & 0x3000) != 0) &&
         (*(byte *)((longlong)local_18 + 0x28e) =
               (byte)((longlong)
                      ((longlong)(int)local_18[0x55] +
                      ((longlong)(int)local_18[0x55] >> 0x3f & 0xfffU)) >> 0xc) & 3,
         *(char *)((longlong)local_18 + 0x28e) == '\x03')) {
        *(undefined1 *)((longlong)local_18 + 0x28e) = 4;
      }
      UVar4 = GetPrivateProfileIntA(PTR_s_General_00bb7b00,PTR_s_ModeZ_00bb87e0,1,DAT_00d61830);
      *(UINT *)(local_18 + 0x53) = UVar4;
      if ((*(char *)((longlong)local_18 + 0x295) != '\0') &&
         (*(char *)((longlong)local_18 + 0x12e) == '\0')) {
        if ((int)local_18[0x53] == 0) {
          *(undefined1 *)((longlong)local_18 + 0x295) = 0;
        }
        else if (((int)local_18[0x53] == 1) && (*(int *)((longlong)local_18 + 0xb4) == -1)) {
          local_38 = (*DAT_00d95aa0)(local_28[0]);
          if ((local_38 == 0x7f000001) || ((0xeffffff < local_38 && (local_38 < 0x10000000)))) {
            *(undefined1 *)((longlong)local_18 + 0x295) = 0;
          }
          else {
            local_98[0] = 0x10;
            iVar5 = (*DAT_00d95a80)(local_18[0x259],&local_d0,local_98);
            if ((iVar5 == 0) && (cVar2 = FUN_00a959c0(local_cc,local_28[0]), cVar2 != '\0')) {
              *(undefined1 *)((longlong)local_18 + 0x295) = 0;
            }
          }
        }
      }
      *(undefined1 *)((longlong)local_18 + 0x1baa) = 0;
      if (*(char *)((longlong)local_18 + 0x12e) == '\0') {
        if (((*(char *)((longlong)local_18 + 0x279) != '\0') &&
            (iVar5 = FUN_00a93220(local_18,s_PBSZ_0_00d25008), iVar5 == 2)) &&
           ((local_18[0x20] == 0 ||
            (lVar8 = FUN_00432130(local_18[0x20],u_PROT_C_00d2501c), lVar8 == 0)))) {
          plVar1 = local_18;
          iVar5 = FUN_00a93220(local_18,s_PROT_P_00d25030);
          *(bool *)((longlong)plVar1 + 0x1baa) = iVar5 == 2;
        }
        if (*(char *)((longlong)local_18 + 0x12e) == '\0') {
          if (local_18[0x1f] == 0) {
            local_1b10[0] = 0;
          }
          else if (local_1b38 == '\0') {
            puVar14 = (undefined2 *)local_18[0x1f];
            if (puVar14 == (undefined2 *)0x0) {
              puVar14 = &DAT_00d5bfc0;
            }
            FUN_004db980((int)local_18[0x17],local_1b10,puVar14,0x3ff);
          }
          else {
            puVar14 = (undefined2 *)local_18[0x1f];
            if (puVar14 == (undefined2 *)0x0) {
              puVar14 = &DAT_00d5bfc0;
            }
            FUN_004db980(0xfde9,local_1b10,puVar14,0x3ff);
          }
          if ((local_18[0x20] == 0) || (*(short *)local_18[0x20] == 0)) {
            local_1310[0] = 0;
          }
          else {
            FUN_00431630(local_1310,local_18[0x20],0x3ff);
            FUN_00431d50(local_1310);
          }
          if (((int)local_18[0x17] == 0xfde9) ||
             ((local_1b38 != '\0' &&
              (lVar8 = FUN_00432130(local_1310,u_OPTS_UTF8_OFF_00d25044), lVar8 == 0)))) {
            if (*(char *)((longlong)local_18 + 0x28f) != '\0') {
              FUN_00a93220(local_18,s_CLNT_Total_Commander__UTF_8__00d25060);
            }
            if (*(char *)((longlong)local_18 + 0x12e) == '\0') {
              iVar5 = FUN_00a93220(local_18,s_OPTS_UTF8_ON_00d25080);
              if ((iVar5 == 2) || (*(char *)((longlong)local_18 + 0x1baf) != '\0')) {
                *(undefined4 *)(local_18 + 0x17) = 0xfde9;
              }
              else if ((int)local_18[0x17] == -1) {
                *(undefined4 *)(local_18 + 0x17) = 0;
              }
            }
          }
          *(undefined1 *)((longlong)local_18 + 300) = 0;
          if (((char)local_18[0x15a] == '\0') && (local_1b10[0] != 0)) {
            (**(code **)(*local_18 + 0x1c0))(local_18,local_1b10);
          }
          if (*(char *)((longlong)local_18 + 0x12e) == '\0') {
            FUN_004d9c70(local_18,s_Connect_ok__00d250a0,1);
            if ((local_18[0x20] != 0) && (*(short *)local_18[0x20] != 0)) {
              FUN_00431630(local_1310,local_18[0x20],0x3ff);
              local_60 = local_1310;
              local_1b40 = '\0';
              while (((local_60 != (short *)0x0 && (*local_60 != 0)) &&
                     (*(char *)((longlong)local_18 + 0x12e) == '\0'))) {
                if (*local_60 == 0x22) {
                  local_68 = (short *)FUN_00431fe0(local_60 + 1,0x22);
                  if (local_68 != (short *)0x0) {
                    local_68 = (short *)FUN_00431fe0(local_68,0x3b);
                    local_1b40 = '\x01';
                  }
                }
                else {
                  for (local_68 = local_60; *local_68 != 0; local_68 = local_68 + 1) {
                    if (*local_68 == 0x3b) {
                      if (local_68[1] != 0x3b) break;
                      local_68 = local_68 + 1;
                    }
                  }
                  if (*local_68 == 0) {
                    local_68 = (short *)0x0;
                  }
                }
                if (local_68 != (short *)0x0) {
                  *local_68 = 0;
                  local_68 = local_68 + 1;
                }
                if (local_1b40 == '\0') {
                  FUN_00a94e40(local_60);
                }
                else {
                  FUN_00421900(local_60);
                }
                iVar5 = FUN_004222f0(local_60,u_CWD_00d23f9c,4);
                if ((iVar5 == 0) && (local_60[4] != 0)) {
                  (**(code **)(*local_18 + 0x1c0))(local_18,local_60 + 4);
                }
                else {
                  cVar2 = (**(code **)(*local_18 + 0x268))(local_18,local_60);
                  if ((cVar2 != '\0') &&
                     ((*(char *)((longlong)local_18 + 0x279) != '\0' &&
                      (iVar5 = FUN_00421e40(local_60,&DAT_00d250b4), iVar5 == 0)))) {
                    if ((local_18[0x25f] == 0) && (local_18[0x260] == 0)) {
                      if (local_18[0x25b] != 0) {
                        FUN_00a11540();
                        (*DAT_00d02060)(local_18[0x25b]);
                        do {
                          FUN_00a11540();
                          (*DAT_00d02040)(local_18[0x25b],local_8f0,0x200);
                          local_78 = (*DAT_00d02100)(local_18[0x25b],local_20);
                        } while (local_78 == 2);
                        if ((local_78 != 0) && (local_78 != 6)) {
                          FUN_00409cf0(&local_2098);
                          local_2098 = 0;
                          local_20b8 = s_CCC_error__00d250d0;
                          FUN_00409cf0(&local_20c0);
                          local_20c0 = 0;
                          FUN_0046d660(&local_20c0,local_78);
                          local_20b0 = local_20c0;
                          local_20a8 = s_GetError__00d25118;
                          FUN_00409cf0(&local_20c8);
                          local_20c8 = (undefined2 *)0x0;
                          uVar6 = (*DAT_00d02170)();
                          FUN_0046d660(&local_20c8,uVar6);
                          local_20a0 = local_20c8;
                          FUN_00409f80(&local_2098,&local_20b8,3);
                          FUN_004d9c70(local_18,local_2098,3);
                        }
                        (*DAT_00d01f30)(local_18[0x25b],0);
                      }
                    }
                    else {
                      local_78 = FUN_00a84060(local_18[0x259],local_18 + 0x593,local_18 + 0x25f);
                      iVar5 = FUN_0041c130(local_78);
                      if (iVar5 != 0) {
                        FUN_00409cf0(&local_2098);
                        local_2098 = 0;
                        local_20b8 = s_CCC_error__00d250d0;
                        FUN_00409cf0(&local_2090);
                        local_2090 = 0;
                        FUN_0046d660(&local_2090,local_78);
                        local_20b0 = local_2090;
                        local_20a8 = s_WSAGetLastError__00d250f0;
                        FUN_00409cf0(&local_2088);
                        local_2088 = (undefined2 *)0x0;
                        uVar6 = (*DAT_00d95ba0)();
                        FUN_0046d660(&local_2088,uVar6);
                        local_20a0 = local_2088;
                        FUN_00409f80(&local_2098,&local_20b8,3);
                        FUN_004d9c70(local_18,local_2098,3);
                      }
                      local_18[0x25f] = 0;
                      local_18[0x260] = 0;
                      *(undefined4 *)(local_18 + 0x595) = 0;
                      local_18[0x596] = 0;
                    }
                    *(undefined1 *)(local_18 + 0x58f) = 0;
                    FUN_0047a500(1000);
                    FUN_00a91050(local_18,local_18[0x259]);
                  }
                }
                if (*(char *)((longlong)local_18 + 0x12e) != '\0') {
                  FUN_00a9bcc0(auStack_f + 7);
                  *(undefined1 *)((longlong)local_18 + 300) = 0;
                  if (local_10 == '\0') {
                    local_20 = 0xc;
                  }
                  else {
                    local_20 = 6;
                  }
                  goto LAB_00a9ba9b;
                }
                local_60 = local_68;
              }
            }
            if ((((char)local_18[0x15a] == '\0') || (local_1b10[0] == 0)) ||
               ((**(code **)(*local_18 + 0x1c0))(local_18,local_1b10),
               *(char *)((longlong)local_18 + 0x12e) == '\0')) {
              local_20 = 0;
              *(undefined1 *)(local_18 + 0x15a) = 1;
              *(undefined1 *)((longlong)local_18 + 0x12d) = 1;
            }
            else {
              FUN_00a9bcc0(auStack_f + 7);
              *(undefined1 *)((longlong)local_18 + 300) = 0;
              if (local_10 == '\0') {
                local_20 = 0xc;
              }
              else {
                local_20 = 6;
              }
            }
          }
          else {
            FUN_00a9bcc0(auStack_f + 7);
            *(undefined1 *)((longlong)local_18 + 300) = 0;
            if (local_10 == '\0') {
              local_20 = 0xc;
            }
            else {
              local_20 = 6;
            }
          }
        }
        else {
          FUN_00a9bcc0(auStack_f + 7);
          *(undefined1 *)((longlong)local_18 + 300) = 0;
          if (local_10 == '\0') {
            local_20 = 0xc;
          }
          else {
            local_20 = 6;
          }
        }
      }
      else {
        FUN_00a9bcc0(auStack_f + 7);
        *(undefined1 *)((longlong)local_18 + 300) = 0;
        if (local_10 == '\0') {
          local_20 = 0xc;
        }
        else {
          local_20 = 6;
        }
      }
    }
  }
LAB_00a9ba9b:
  FUN_00410430();
  FUN_00409cf0(&local_20c8);
  local_20c8 = (undefined2 *)0x0;
  FUN_00409cf0(&local_20c0);
  local_20c0 = 0;
  FUN_00409cf0(&local_2098);
  local_2098 = 0;
  FUN_00409cf0(&local_2090);
  local_2090 = 0;
  FUN_00409cf0(&local_2088);
  local_2088 = (undefined2 *)0x0;
  FUN_00409cf0(&local_1fa0);
  local_1fa0 = (undefined2 *)0x0;
  FUN_00409cf0(&local_1f98);
  local_1f98 = 0;
  FUN_00409cf0(&local_1ef0);
  local_1ef0 = (undefined *)0x0;
  FUN_00409cf0(&local_1ee8);
  local_1ee8 = 0;
  FUN_00409cf0(&local_1ee0);
  local_1ee0 = 0;
  FUN_00409cf0(&local_1ed8);
  local_1ed8 = 0;
  FUN_00409cf0(&local_1ed0);
  local_1ed0 = 0;
  FUN_00409cf0(&local_1e68);
  local_1e68 = 0;
  FUN_00409cf0(&local_1e60);
  local_1e60 = (char *)0x0;
  FUN_00409cf0(&local_1e58);
  local_1e58 = (char *)0x0;
  FUN_00409cf0(&local_1e50);
  local_1e50 = 0;
  FUN_00409cf0(&local_1e48);
  local_1e48 = 0;
  FUN_00409cf0(&local_1e40);
  local_1e40 = 0;
  FUN_00409cf0(&local_1ce8);
  local_1ce8 = 0;
  FUN_00409cf0(&local_1ce0);
  local_1ce0 = 0;
  FUN_00409cf0(&local_1c40);
  local_1c40 = 0;
  FUN_00409cf0(&local_2e0);
  local_2e0 = (undefined2 *)0x0;
  if (local_1c38 != 0) {
    FUN_00410620();
  }
  return local_20;
}



===== 0x955670  FUN_00955670  size=2056  callers=0  callees=6 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00955670(void)

{
  undefined8 uVar1;
  longlong lVar2;
  undefined1 local_78 [80];
  undefined1 local_28 [24];
  undefined1 local_10;
  
  uVar1 = FUN_00410030(1,local_78,local_28);
  lVar2 = FUN_00412d70(uVar1);
  if ((int)lVar2 == 0) {
    DAT_00d8f7b0 = DAT_00d8f7b0 + 1;
    if (DAT_00d8f7a0 == (HMODULE)0x0) {
      DAT_00d8f7a0 = LoadLibraryA(s_uxtheme_dll_00cef8f0);
      if (DAT_00d8f7a0 != (HMODULE)0x0) {
        DAT_00d8f340 = GetProcAddress(DAT_00d8f7a0,s_OpenThemeData_00cef900);
        DAT_00d8f360 = GetProcAddress(DAT_00d8f7a0,s_CloseThemeData_00cef910);
        DAT_00d8f370 = GetProcAddress(DAT_00d8f7a0,s_DrawThemeBackground_00cef920);
        DAT_00d8f390 = GetProcAddress(DAT_00d8f7a0,s_DrawThemeText_00cef938);
        DAT_00d8f3a0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeBackgroundContentRect_00cef948);
        _DAT_00d8f3b0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeBackgroundExtent_00cef968);
        DAT_00d8f3d0 = GetProcAddress(DAT_00d8f7a0,s_GetThemePartSize_00cef988);
        DAT_00d8f3e0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeTextExtent_00cef9a0);
        _DAT_00d8f3f0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeTextMetrics_00cef9b8);
        DAT_00d8f3c0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeBackgroundRegion_00cef9d0);
        _DAT_00d8f400 = GetProcAddress(DAT_00d8f7a0,s_HitTestThemeBackground_00cef9f0);
        DAT_00d8f410 = GetProcAddress(DAT_00d8f7a0,s_DrawThemeEdge_00cefa08);
        DAT_00d8f420 = GetProcAddress(DAT_00d8f7a0,s_DrawThemeIcon_00cefa18);
        _DAT_00d8f430 = GetProcAddress(DAT_00d8f7a0,s_IsThemePartDefined_00cefa28);
        DAT_00d8f440 = GetProcAddress(DAT_00d8f7a0,s_IsThemeBackgroundPartiallyTransp_00cefa40);
        _DAT_00d8f450 = GetProcAddress(DAT_00d8f7a0,s_GetThemeColor_00cefa68);
        _DAT_00d8f460 = GetProcAddress(DAT_00d8f7a0,s_GetThemeMetric_00cefa78);
        _DAT_00d8f470 = GetProcAddress(DAT_00d8f7a0,s_GetThemeString_00cefa88);
        _DAT_00d8f480 = GetProcAddress(DAT_00d8f7a0,s_GetThemeBool_00cefa98);
        DAT_00d8f490 = GetProcAddress(DAT_00d8f7a0,s_GetThemeInt_00cefaa8);
        _DAT_00d8f4a0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeEnumValue_00cefab8);
        _DAT_00d8f4b0 = GetProcAddress(DAT_00d8f7a0,s_GetThemePosition_00cefad0);
        _DAT_00d8f4c0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeFont_00cefae8);
        _DAT_00d8f4d0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeRect_00cefaf8);
        DAT_00d8f4e0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeMargins_00cefb08);
        _DAT_00d8f4f0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeIntList_00cefb18);
        _DAT_00d8f500 = GetProcAddress(DAT_00d8f7a0,s_GetThemePropertyOrigin_00cefb28);
        _DAT_00d8f510 = GetProcAddress(DAT_00d8f7a0,s_SetWindowTheme_00cefb40);
        _DAT_00d8f520 = GetProcAddress(DAT_00d8f7a0,s_GetThemeFilename_00cefb50);
        DAT_00d8f530 = GetProcAddress(DAT_00d8f7a0,s_GetThemeSysColor_00cefb68);
        _DAT_00d8f540 = GetProcAddress(DAT_00d8f7a0,s_GetThemeSysColorBrush_00cefb80);
        _DAT_00d8f550 = GetProcAddress(DAT_00d8f7a0,s_GetThemeSysBool_00cefb98);
        _DAT_00d8f560 = GetProcAddress(DAT_00d8f7a0,s_GetThemeSysSize_00cefba8);
        _DAT_00d8f570 = GetProcAddress(DAT_00d8f7a0,s_GetThemeSysFont_00cefbb8);
        _DAT_00d8f580 = GetProcAddress(DAT_00d8f7a0,s_GetThemeSysString_00cefbc8);
        _DAT_00d8f590 = GetProcAddress(DAT_00d8f7a0,s_GetThemeSysInt_00cefbe0);
        DAT_00d8f5a0 = GetProcAddress(DAT_00d8f7a0,s_IsThemeActive_00cefbf0);
        DAT_00d8f5b0 = GetProcAddress(DAT_00d8f7a0,s_IsAppThemed_00cefc00);
        _DAT_00d8f5c0 = GetProcAddress(DAT_00d8f7a0,s_GetWindowTheme_00cefc10);
        _DAT_00d8f5d0 = GetProcAddress(DAT_00d8f7a0,s_EnableThemeDialogTexture_00cefc20);
        _DAT_00d8f5e0 = GetProcAddress(DAT_00d8f7a0,s_IsThemeDialogTextureEnabled_00cefc40);
        DAT_00d8f5f0 = GetProcAddress(DAT_00d8f7a0,s_GetThemeAppProperties_00cefc60);
        _DAT_00d8f600 = GetProcAddress(DAT_00d8f7a0,s_SetThemeAppProperties_00cefc78);
        _DAT_00d8f610 = GetProcAddress(DAT_00d8f7a0,s_GetCurrentThemeName_00cefc90);
        _DAT_00d8f620 = GetProcAddress(DAT_00d8f7a0,s_GetThemeDocumentationProperty_00cefca8);
        DAT_00d8f630 = GetProcAddress(DAT_00d8f7a0,s_DrawThemeParentBackground_00cefcc8);
        _DAT_00d8f640 = GetProcAddress(DAT_00d8f7a0,s_EnableTheming_00cefce8);
        _DAT_00d8f350 = GetProcAddress(DAT_00d8f7a0,s_OpenThemeDataEx_00cefcf8);
        _DAT_00d8f380 = GetProcAddress(DAT_00d8f7a0,s_DrawThemeBackgroundEx_00cefd08);
        _DAT_00d8f650 = GetProcAddress(DAT_00d8f7a0,s_DrawThemeParentBackgroundEx_00cefd20);
        _DAT_00d8f660 = GetProcAddress(DAT_00d8f7a0,s_SetWindowThemeAttribute_00cefd40);
        DAT_00d8f670 = GetProcAddress(DAT_00d8f7a0,s_DrawThemeTextEx_00cefd58);
        _DAT_00d8f680 = GetProcAddress(DAT_00d8f7a0,s_GetThemeBitmap_00cefd68);
        _DAT_00d8f690 = GetProcAddress(DAT_00d8f7a0,s_GetThemeStream_00cefd78);
        _DAT_00d8f6a0 = GetProcAddress(DAT_00d8f7a0,s_BufferedPaintInit_00cefd88);
        _DAT_00d8f6b0 = GetProcAddress(DAT_00d8f7a0,s_BufferedPaintUnInit_00cefda0);
        DAT_00d8f6c0 = GetProcAddress(DAT_00d8f7a0,s_BeginBufferedPaint_00cefdb8);
        DAT_00d8f6d0 = GetProcAddress(DAT_00d8f7a0,s_EndBufferedPaint_00cefdd0);
        _DAT_00d8f6e0 = GetProcAddress(DAT_00d8f7a0,s_GetBufferedPaintTargetRect_00cefde8);
        _DAT_00d8f6f0 = GetProcAddress(DAT_00d8f7a0,s_GetBufferedPaintTargetDC_00cefe08);
        _DAT_00d8f700 = GetProcAddress(DAT_00d8f7a0,s_GetBufferedPaintDC_00cefe28);
        _DAT_00d8f710 = GetProcAddress(DAT_00d8f7a0,s_GetBufferedPaintBits_00cefe40);
        _DAT_00d8f720 = GetProcAddress(DAT_00d8f7a0,s_BufferedPaintClear_00cefe58);
        _DAT_00d8f730 = GetProcAddress(DAT_00d8f7a0,s_BufferedPaintSetAlpha_00cefe70);
        _DAT_00d8f740 = GetProcAddress(DAT_00d8f7a0,s_BufferedPaintStopAllAnimations_00cefe88);
        _DAT_00d8f750 = GetProcAddress(DAT_00d8f7a0,s_BeginBufferedAnimation_00cefea8);
        _DAT_00d8f760 = GetProcAddress(DAT_00d8f7a0,s_EndBufferedAnimation_00cefec0);
        _DAT_00d8f770 = GetProcAddress(DAT_00d8f7a0,s_BufferedPaintRenderAnimation_00cefed8);
        _DAT_00d8f780 = GetProcAddress(DAT_00d8f7a0,s_IsCompositionActive_00cefef8);
        _DAT_00d8f790 = GetProcAddress(DAT_00d8f7a0,s_GetThemeTransitionDuration_00ceff10);
        _DAT_00d8f310 = GetProcAddress(DAT_00d8f7a0,s_BeginPanningFeedback_00ceff30);
        _DAT_00d8f320 = GetProcAddress(DAT_00d8f7a0,s_UpdatePanningFeedback_00ceff48);
        _DAT_00d8f330 = GetProcAddress(DAT_00d8f7a0,s_EndPanningFeedback_00ceff60);
      }
    }
    local_10 = DAT_00d8f7a0 != (HMODULE)0x0;
  }
  FUN_00410430();
  if (lVar2 != 0) {
    FUN_00410620();
  }
  return local_10;
}



===== 0xad3990  FUN_00ad3990  size=9026  callers=1  callees=53 =====

int FUN_00ad3990(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  char *pcVar8;
  char cVar9;
  char cVar10;
  short sVar11;
  DWORD DVar12;
  DWORD DVar13;
  DWORD DVar14;
  undefined4 uVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  int iVar20;
  undefined8 uVar21;
  int *piVar22;
  char *pcVar23;
  undefined8 uVar24;
  longlong lVar25;
  bool bVar26;
  bool bVar27;
  char in_stack_00000058;
  int in_stack_00000060;
  int in_stack_00000068;
  undefined1 *in_stack_00000070;
  int local_430;
  char *local_410;
  undefined8 local_3e8;
  char *local_3e0;
  ulonglong local_3d0;
  bool local_3c8;
  char local_360;
  undefined8 local_350;
  undefined1 local_348 [256];
  int local_248 [2];
  longlong local_240;
  undefined1 local_238 [80];
  undefined1 local_1e8 [24];
  ulonglong local_1d0;
  undefined1 local_1c8;
  undefined1 local_1c0;
  char local_1b8;
  char local_1b0;
  char local_1a8;
  char local_1a0;
  undefined1 local_198;
  char local_190;
  char local_188;
  char local_180;
  char local_178;
  char local_170;
  char local_168;
  ushort local_160 [4];
  ushort local_158 [4];
  undefined8 local_150;
  int local_148;
  int local_140 [32];
  int local_c0 [32];
  char *local_40;
  char *local_38;
  undefined8 local_30;
  char *local_28;
  undefined8 local_20;
  char *local_18;
  undefined8 local_10;
  
  local_350 = 0;
  local_10 = param_4;
  uVar21 = FUN_00410030(1,local_238,local_1e8);
  local_240 = FUN_00412d70(uVar21);
  if ((int)local_240 == 0) {
    local_430 = 0;
    *in_stack_00000070 = 0;
    local_1c8 = 0;
    local_150 = FUN_004cef70(param_3,0x20,1);
    if (DAT_00d5b0f0 == (code *)0x0) {
      piVar22 = &DAT_00d6a838;
    }
    else {
      piVar22 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
    }
    if (*piVar22 == 0) {
      FUN_00412e60(&local_18,0xc001);
      local_3e0 = local_18 + 0x8000;
      local_410 = (char *)0x0;
      FUN_00412e60(&local_20,0xc001);
      FUN_00412e60(&local_38,0x1000);
      FUN_00412e60(&local_40,0x1000);
      bVar7 = true;
      bVar6 = true;
      local_1c0 = 0;
      local_148 = 0;
      local_30 = local_20;
      local_3e8 = FUN_004cef20(param_2,0,1);
      if (DAT_00d5b0f0 == (code *)0x0) {
        piVar22 = &DAT_00d6a838;
      }
      else {
        piVar22 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
      }
      if ((*piVar22 != 0) && (cVar9 = FUN_00829260(param_2), cVar9 != '\0')) {
        local_3e8 = FUN_0082a830(param_2,0);
      }
      if (DAT_00d5b0f0 == (code *)0x0) {
        piVar22 = &DAT_00d6a838;
      }
      else {
        piVar22 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
      }
      if (*piVar22 == 0) {
        local_158[0] = 0;
        local_198 = 1;
        local_190 = '\x01';
        uVar21 = FUN_004c6fb0(local_3e8);
        FUN_004d00f0(local_3e8,local_18,0xc000,local_158);
        pcVar23 = local_18;
        local_3d0 = (ulonglong)local_158[0];
        local_3c8 = local_158[0] != 0xc000;
        local_18[local_158[0]] = '\0';
        if (((*local_18 == -2) && (local_18[1] == -1)) ||
           (((*local_18 == '\0' &&
             (((local_18[1] != '\0' && (local_18[2] == '\0')) && (local_18[3] != '\0')))) &&
            (local_18[4] == '\0')))) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        if ((((0x10 < local_158[0]) && (bVar1)) || ((*local_18 == -1 && (local_18[1] == -2)))) ||
           (((*local_18 != '\0' && (local_18[1] == '\0')) &&
            ((local_18[2] != '\0' && ((local_18[3] == '\0' && (local_18[5] == '\0')))))))) {
          local_410 = local_18;
          FUN_00412e60(&local_18,0x1e001);
          lVar25 = (longlong)(ulonglong)local_158[0] >> 1;
          local_158[0] = (ushort)lVar25;
          (pcVar23 + lVar25 * 2)[0] = '\0';
          (pcVar23 + lVar25 * 2)[1] = '\0';
          if (bVar1) {
            FUN_00437ea0(pcVar23,lVar25);
          }
          sVar11 = FUN_004237f0(pcVar23,pcVar23 + (ulonglong)local_158[0] * 2 + 2,local_18,
                                local_18 + 0xbfff);
          local_158[0] = sVar11 - 1;
          local_3e0 = local_18 + ((longlong)(ulonglong)local_158[0] >> 1);
          *in_stack_00000070 = 1;
        }
        bVar5 = false;
        bVar4 = false;
        local_1a0 = '\0';
        local_1b0 = '\x01';
        iVar17 = 0;
        *local_40 = '\0';
        iVar18 = 0;
        iVar19 = 0;
        iVar20 = 0;
        FUN_004054d0(local_c0,0x80,0);
        FUN_004054d0(local_140,0x80,0);
        local_168 = '\0';
        bVar6 = false;
        bVar26 = in_stack_00000068 == 3;
        bVar27 = in_stack_00000068 == 3;
        if ((in_stack_00000068 == 2) || (in_stack_00000068 == 3)) {
          bVar2 = true;
        }
        else {
          bVar2 = false;
        }
        if ((bVar2) && (in_stack_00000060 == 0)) {
          local_168 = '\x01';
        }
        bVar7 = false;
        local_170 = '\0';
        local_1a8 = '\0';
        bVar3 = false;
        local_28 = local_18;
        local_30 = local_20;
        local_178 = '\0';
        local_180 = '\0';
        local_188 = '\0';
        local_1b8 = '\0';
        local_360 = *local_18;
        if ((local_360 == '\0') && (local_158[0] != 0)) {
          local_360 = ' ';
        }
        DVar12 = GetTickCount();
        local_1d0 = 0;
        DVar14 = DVar12;
        do {
          if (local_1d0 == 0) {
            DVar13 = GetTickCount();
            lVar25 = (longlong)(int)DVar13 - (longlong)(int)DVar12;
            if (lVar25 < 0) {
              lVar25 = -lVar25;
            }
            if (2000 < lVar25) {
              local_1d0 = FUN_00579aa0(param_1,1);
              FUN_0057bca0(local_1d0,0);
              FUN_0057bdb0(local_1d0,u_TXT_>HTML_00d2a3ec);
            }
          }
          if (local_1d0 != 0) {
            DVar13 = GetTickCount();
            lVar25 = (longlong)(int)DVar13 - (longlong)(int)DVar14;
            if (lVar25 < 0) {
              lVar25 = -lVar25;
            }
            if (100 < lVar25) {
              DVar14 = GetTickCount();
              uVar15 = FUN_0041cad0(local_3d0,uVar21);
              cVar9 = FUN_0057be00(local_1d0 & 0xffffffff,uVar15,0,0);
              if (cVar9 != '\0') break;
              FUN_00446d20(DAT_00ba0bf0);
            }
          }
          cVar9 = local_1a0;
          if (bVar3) {
            if ((local_360 == '-') && (iVar16 = FUN_00431250(local_28,&DAT_00d2a400,3), iVar16 == 0)
               ) {
              bVar3 = false;
              bVar5 = false;
              local_28 = local_28 + 2;
            }
          }
          else if (local_360 == '<') {
            local_1a0 = '\0';
            bVar5 = true;
            if (local_28[1] == '/') {
              cVar9 = FUN_00ad3690(local_28,s_<_head_00d2a5d8,6);
              if (cVar9 == '\0') {
                cVar9 = FUN_00ad3690(local_28,s_<_script_00d2a5e0,8);
                if (cVar9 == '\0') {
                  iVar16 = FUN_00431250(local_28,s_<_style_00d2a5f0,7);
                  if (iVar16 == 0) {
                    local_1a8 = '\0';
                  }
                  else {
                    cVar9 = FUN_00ad3690(local_28,&DAT_00d2a5f8,3);
                    if (cVar9 == '\0') {
                      cVar9 = FUN_00ad3690(local_28,s_<_pre_00d2a600,5);
                      if (cVar9 == '\0') {
                        cVar9 = FUN_00ad3690(local_28,s_<_w:p_00d2a608,5);
                        if ((cVar9 == '\0') &&
                           (cVar9 = FUN_00ad3690(local_28,s_<_text:p_00d2a610,8), cVar9 == '\0')) {
                          cVar9 = FUN_00ad3690(local_28,s_<_xmp_00d2a620,5);
                          if (cVar9 == '\0') {
                            cVar9 = FUN_00ad3690(local_28,&DAT_00d2a628,4);
                            if (cVar9 == '\0') {
                              cVar9 = FUN_00ad3690(local_28,s_<_table_00d2a630,7);
                              if (cVar9 == '\0') {
                                cVar9 = FUN_00ad3690(local_28,&DAT_00d2a638,4);
                                if ((((cVar9 == '\0') &&
                                     (cVar9 = FUN_00ad3690(local_28,&DAT_00d2a640,4), cVar9 == '\0')
                                     ) && (cVar9 = FUN_00ad3690(local_28,s_<_menu_00d2a648,6),
                                          cVar9 == '\0')) &&
                                   (cVar9 = FUN_00ad3690(local_28,s_<_dir_00d2a650,5), cVar9 == '\0'
                                   )) {
                                  cVar9 = FUN_00ad3690(local_28,&DAT_00d2a658,4);
                                  if ((((((cVar9 != '\0') ||
                                         (cVar9 = FUN_00ad3690(local_28,s_<_div_00d2a660,5),
                                         cVar9 != '\0')) ||
                                        ((cVar9 = FUN_00ad3690(local_28,s_<_center_00d2a668,8),
                                         cVar9 != '\0' ||
                                         ((cVar9 = FUN_00ad3690(local_28,&DAT_00d2a678,3),
                                          cVar9 != '\0' ||
                                          (cVar9 = FUN_00ad3690(local_28,&DAT_00d2a658,4),
                                          cVar9 != '\0')))))) ||
                                       (cVar9 = FUN_00ad3690(local_28,&DAT_00d2a680,4),
                                       cVar9 != '\0')) ||
                                      ((cVar9 = FUN_00ad3690(local_28,&DAT_00d2a688,4),
                                       cVar9 != '\0' ||
                                       (((cVar9 = FUN_00407300(local_28[2]), cVar9 == 'H' &&
                                         ((byte)local_28[3] - 0x30 < 10)) ||
                                        (cVar9 = FUN_00ad3690(local_28,s_<_blockquote_00d2a690,0xc),
                                        cVar9 != '\0')))))) && (local_1b0 == '\0')) {
                                    local_1b8 = '\x01';
                                  }
                                }
                                else {
                                  if (iVar18 < 0x20) {
                                    local_c0[iVar18] = 0;
                                  }
                                  iVar18 = iVar18 + -1;
                                  if (iVar18 < 0) {
                                    iVar18 = 0;
                                  }
                                  if ((iVar18 == 0) && (local_1b0 == '\0')) {
                                    FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                  }
                                }
                              }
                              else {
                                iVar19 = iVar19 + -1;
                                if (local_1b0 == '\0') {
                                  local_1b8 = '\x01';
                                }
                              }
                            }
                            else {
                              if (local_1b0 == '\0') {
                                FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                              }
                              local_180 = '\0';
                            }
                          }
                          else {
                            if (local_1b0 == '\0') {
                              FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                            }
                            local_188 = '\0';
                          }
                        }
                        else {
                          FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                        }
                      }
                      else {
                        if (local_1b0 == '\0') {
                          FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                        }
                        local_178 = '\0';
                      }
                    }
                    else {
                      if (bVar4) {
                        if (in_stack_00000058 != '\0') {
                          FUN_00ad6640(local_c0 + 0x2e,0x7d);
                        }
                        FUN_00ad6060(local_c0 + 0x2e,local_40,iVar17,local_148 - iVar17);
                        *local_40 = '\0';
                      }
                      bVar4 = false;
                    }
                  }
                }
                else {
                  local_170 = '\0';
                }
              }
              else {
                if ((bVar27) && (!bVar26)) {
                  FUN_00ad5ce0(local_c0 + 0x2e);
                }
                bVar27 = false;
                if (in_stack_00000068 == 1) {
                  if (in_stack_00000060 == 0) {
                    local_168 = '\x01';
                  }
                  bVar2 = true;
                }
                bVar7 = true;
              }
            }
            else {
              iVar16 = FUN_00431250(local_28,&DAT_00d2a408,4);
              if (iVar16 == 0) {
                bVar3 = true;
              }
              else {
                iVar16 = FUN_00431250(local_28,s_<style_00d2a410,6);
                if (iVar16 == 0) {
                  local_1a8 = '\x01';
                }
                else {
                  cVar10 = FUN_00ad3690(local_28,s_<body_00d2a418,5);
                  if (cVar10 == '\0') {
                    cVar10 = FUN_00ad3690(local_28,s_<frameset_00d2a420,9);
                    if (cVar10 == '\0') {
                      cVar10 = FUN_00ad3690(local_28,s_<script_00d2a430,7);
                      if (cVar10 == '\0') {
                        cVar10 = FUN_00ad3690(local_28,s_<meta_00d2a378,5);
                        if (cVar10 == '\0') {
                          cVar10 = FUN_00ad3690(local_28,s_<_xml_00d2a3b8,5);
                          if (cVar10 == '\0') {
                            cVar10 = FUN_00ad3690(local_28,&DAT_00d2a438,2);
                            if (cVar10 == '\0') {
                              cVar9 = FUN_00ad3690(local_28,s_<frame_00d2a450,6);
                              if (cVar9 == '\0') {
                                cVar9 = FUN_00ad3690(local_28,&DAT_00d2a470,4);
                                if (cVar9 == '\0') {
                                  cVar9 = FUN_00ad3690(local_28,s_<area_00d2a478,5);
                                  if (cVar9 == '\0') {
                                    cVar9 = FUN_00ad3690(local_28,&DAT_00d2a4a0,4);
                                    if (cVar9 == '\0') {
                                      cVar9 = FUN_00ad3690(local_28,&DAT_00d2a4a8,4);
                                      if (cVar9 == '\0') {
                                        cVar9 = FUN_00ad3690(local_28,&DAT_00d2a4b0,3);
                                        if (cVar9 == '\0') {
                                          cVar9 = FUN_00ad3690(local_28,&DAT_00d2a4b8,4);
                                          if (cVar9 == '\0') {
                                            cVar9 = FUN_00ad36f0(local_28,&DAT_00d2a4d8,3);
                                            if ((cVar9 == '\0') &&
                                               (cVar9 = FUN_00ad36f0(local_28,s_<w:br_00d2a4e0,5),
                                               cVar9 == '\0')) {
                                              cVar9 = FUN_00ad3690(local_28,s_<blockquote_00d2a4e8,
                                                                   0xb);
                                              if ((cVar9 == '\0') &&
                                                 ((cVar9 = FUN_00ad3690(local_28,&DAT_00d2a4f8,4),
                                                  cVar9 == '\0' &&
                                                  (cVar9 = FUN_00ad3690(local_28,s_<center_00d2a500,
                                                                        7), cVar9 == '\0')))) {
                                                cVar9 = FUN_00ad36f0(local_28,&DAT_00d2a508,2);
                                                if ((cVar9 == '\0') &&
                                                   ((cVar9 = FUN_00407300(local_28[1]), cVar9 != 'H'
                                                    || (9 < (byte)local_28[2] - 0x30)))) {
                                                  cVar9 = FUN_00ad3690(local_28,&DAT_00d2a518,3);
                                                  if (cVar9 == '\0') {
                                                    cVar9 = FUN_00ad3690(local_28,&DAT_00d2a520,3);
                                                    if (cVar9 == '\0') {
                                                      cVar9 = FUN_00ad3690(local_28,&DAT_00d2a530,3)
                                                      ;
                                                      if (((cVar9 == '\0') &&
                                                          (cVar9 = FUN_00ad3690(local_28,
                                                  s_<menu_00d2a538,5), cVar9 == '\0')) &&
                                                  (cVar9 = FUN_00ad3690(local_28,&DAT_00d2a540,4),
                                                  cVar9 == '\0')) {
                                                    cVar9 = FUN_00ad3690(local_28,&DAT_00d2a548,3);
                                                    if (cVar9 == '\0') {
                                                      cVar9 = FUN_00ad3690(local_28,
                                                  s_<table_00d2a568,6);
                                                  if (cVar9 == '\0') {
                                                    cVar9 = FUN_00ad3690(local_28,&DAT_00d2a570,3);
                                                    if (cVar9 == '\0') {
                                                      cVar9 = FUN_00ad3690(local_28,&DAT_00d2a578,3)
                                                      ;
                                                      if (cVar9 == '\0') {
                                                        cVar9 = FUN_00ad3690(local_28,&DAT_00d2a580,
                                                                             3);
                                                        if (cVar9 == '\0') {
                                                          cVar9 = FUN_00ad3690(local_28,&
                                                  DAT_00d2a588,3);
                                                  if (cVar9 == '\0') {
                                                    cVar9 = FUN_00ad3690(local_28,&DAT_00d2a590,3);
                                                    if (cVar9 == '\0') {
                                                      cVar9 = FUN_00ad36f0(local_28,&DAT_00d2a598,3)
                                                      ;
                                                      if (cVar9 != '\0') {
                                                        FUN_00ad6470(local_c0 + 0x2e,
                                                                                                                                          
                                                  s__________________________________00d2a5a0);
                                                  }
                                                  }
                                                  else if (local_1b0 == '\0') {
                                                    FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                                  }
                                                  }
                                                  else if (local_1b0 == '\0') {
                                                    FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                                  }
                                                  }
                                                  else if (local_1b0 == '\0') {
                                                    local_1b8 = '\x01';
                                                  }
                                                  }
                                                  else {
                                                    if ((bVar2) && (in_stack_00000060 != 0)) {
                                                      if (iVar19 == 1) {
                                                        iVar20 = iVar20 + 1;
                                                      }
                                                      local_168 = iVar20 == in_stack_00000060;
                                                    }
                                                    if (local_190 == '\0') {
                                                      FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a550);
                                                    }
                                                    else {
                                                      local_190 = '\0';
                                                    }
                                                  }
                                                  }
                                                  else if (local_190 == '\0') {
                                                    FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a550);
                                                  }
                                                  else {
                                                    local_190 = '\0';
                                                  }
                                                  }
                                                  else {
                                                    local_190 = '\x01';
                                                    iVar19 = iVar19 + 1;
                                                  }
                                                  }
                                                  else {
                                                    if (local_1b0 == '\0') {
                                                      FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                                    }
                                                    if (0 < iVar18) {
                                                      iVar16 = 0;
                                                      do {
                                                        iVar16 = iVar16 + 1;
                                                        FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a550);
                                                      } while (iVar16 < iVar18);
                                                    }
                                                    if ((iVar18 < 0x20) && (local_c0[iVar18] != 0))
                                                    {
                                                      FUN_00409cf0(&local_350);
                                                      local_350 = 0;
                                                      FUN_0046d660(&local_350,local_140[iVar18]);
                                                      FUN_00475f60(local_38,local_350);
                                                      local_140[iVar18] = local_140[iVar18] + 1;
                                                      FUN_00ad6470(local_c0 + 0x2e,local_38);
                                                      FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a560);
                                                    }
                                                    else {
                                                      FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a558);
                                                    }
                                                    local_1b0 = '\x01';
                                                  }
                                                  }
                                                  else {
                                                    if (local_1b0 == '\0') {
                                                      FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                                    }
                                                    iVar18 = iVar18 + 1;
                                                    if (iVar18 < 0x20) {
                                                      local_c0[iVar18] = 0;
                                                    }
                                                  }
                                                  }
                                                  else {
                                                    iVar18 = iVar18 + 1;
                                                    FUN_00ad3380(local_28,s_start__00d2a528,local_38
                                                                 ,0xfff,*in_stack_00000070);
                                                    if (iVar18 < 0x20) {
                                                      FUN_00405fe0(local_348,0xff,local_38);
                                                      iVar16 = FUN_00408d90(4,local_348,local_248);
                                                      local_140[iVar18] = iVar16;
                                                      if (local_248[0] != 0) {
                                                        local_140[iVar18] = 1;
                                                      }
                                                      local_c0[iVar18] = 1;
                                                    }
                                                  }
                                                  }
                                                  else {
                                                    if (local_1b0 == '\0') {
                                                      FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                                    }
                                                    local_190 = '\x01';
                                                  }
                                                }
                                                else if ((!bVar4) && (local_1b0 == '\0')) {
                                                  FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a510);
                                                }
                                              }
                                              else if (local_1b0 == '\0') {
                                                FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                              }
                                            }
                                            else {
                                              FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                            }
                                          }
                                          else {
                                            FUN_00ad3380(local_28 + 4,&DAT_00d2a480,local_38,0xfff,
                                                         *in_stack_00000070);
                                            pcVar23 = local_38;
                                            if ((*local_38 == '\0') && (bVar4)) {
                                              FUN_00ad3380(local_28 + 4,&DAT_00d2a458,local_38,0xfff
                                                           ,*in_stack_00000070);
                                              pcVar23 = (char *)FUN_004208c0(local_38,0x2f);
                                            }
                                            if ((*pcVar23 == '\0') && (bVar4)) {
                                              iVar16 = FUN_00422a80(0,0xfff - ((longlong)pcVar23 -
                                                                              (longlong)local_38));
                                              FUN_00475a60(pcVar23,s_image_00d2a4c0,(longlong)iVar16
                                                          );
                                            }
                                            pcVar8 = local_38;
                                            if (*pcVar23 == '\0') {
                                              FUN_00ad3380(local_28 + 4,s_usemap__00d2a4c8,local_38,
                                                           0xfff,*in_stack_00000070);
                                              if (*pcVar8 != '\0') {
                                                FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                              }
                                              pcVar23 = pcVar8;
                                              if (*pcVar8 == '#') {
                                                pcVar23 = pcVar8 + 1;
                                              }
                                            }
                                            lVar25 = FUN_00475740(pcVar23,&DAT_00d2a4d1);
                                            if ((lVar25 == 0) && (!bVar4)) {
                                              *pcVar23 = '\0';
                                            }
                                            if (*pcVar23 != '\0') {
                                              FUN_00ad6640(local_c0 + 0x2e,0x5b);
                                              FUN_00ad6400(local_c0 + 0x2e,pcVar23);
                                              FUN_00ad6640(local_c0 + 0x2e,0x5d);
                                            }
                                          }
                                        }
                                        else {
                                          local_180 = '\x01';
                                        }
                                      }
                                      else {
                                        local_188 = '\x01';
                                      }
                                    }
                                    else {
                                      local_178 = '\x01';
                                    }
                                  }
                                  else {
                                    FUN_00ad3380(local_28 + 6,&DAT_00d2a480,local_38,0xfff,
                                                 *in_stack_00000070);
                                    pcVar23 = local_38;
                                    FUN_00ad3380(local_28 + 6,s_nohref_00d2a488,local_40,0xfff,
                                                 *in_stack_00000070);
                                    if (*local_40 == '\0') {
                                      FUN_00ad3380(local_28 + 6,&DAT_00d2a440,local_40,0xfff,
                                                   *in_stack_00000070);
                                    }
                                    else {
                                      *local_40 = '\0';
                                    }
                                    if (*local_38 == '\0') {
                                      FUN_00475a60(local_38,local_40,0xfff);
                                      pcVar23 = (char *)FUN_004208c0(local_38,0x2f);
                                    }
                                    if (*pcVar23 == '\0') {
                                      iVar16 = FUN_00422a80(0,0xfff - ((longlong)pcVar23 -
                                                                      (longlong)local_38));
                                      FUN_00475a60(pcVar23,s_imagemap_00d2a490,(longlong)iVar16);
                                    }
                                    iVar16 = local_148;
                                    if (*local_40 == '\0') {
                                      FUN_00ad6400(local_c0 + 0x2e,pcVar23);
                                    }
                                    else {
                                      if (in_stack_00000058 != '\0') {
                                        FUN_00ad6640(local_c0 + 0x2e,0x7b);
                                      }
                                      FUN_00ad6400(local_c0 + 0x2e,pcVar23);
                                      if (in_stack_00000058 != '\0') {
                                        FUN_00ad6640(local_c0 + 0x2e,0x7d);
                                      }
                                      FUN_00ad6060(local_c0 + 0x2e,local_40,iVar16,
                                                   local_148 - iVar16);
                                      iVar17 = iVar16;
                                    }
                                    *local_40 = '\0';
                                  }
                                }
                                else if (local_1b0 == '\0') {
                                  FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                                }
                              }
                              else {
                                FUN_00ad3380(local_28 + 6,s_name__00d2a448,local_38,0xfff,
                                             *in_stack_00000070);
                                pcVar23 = local_38;
                                FUN_00ad3380(local_28 + 6,&DAT_00d2a458,local_40,0xfff,
                                             *in_stack_00000070);
                                if (*local_38 == '\0') {
                                  FUN_00475a60(local_38,local_40,0xfff);
                                  pcVar23 = (char *)FUN_004208c0(local_38,0x2f);
                                }
                                if (*pcVar23 == '\0') {
                                  iVar17 = FUN_00422a80(0,0xfff - ((longlong)pcVar23 -
                                                                  (longlong)local_38));
                                  FUN_00475a60(pcVar23,s_frame_00d2a460,(longlong)iVar17);
                                }
                                iVar17 = local_148;
                                if (in_stack_00000058 != '\0') {
                                  FUN_00ad6640(local_c0 + 0x2e,0x7b);
                                }
                                FUN_00ad6400(local_c0 + 0x2e,pcVar23);
                                if (in_stack_00000058 != '\0') {
                                  FUN_00ad6640(local_c0 + 0x2e,0x7d);
                                }
                                FUN_00ad6060(local_c0 + 0x2e,local_40,iVar17,local_148 - iVar17);
                                *local_40 = '\0';
                                FUN_00ad6470(local_c0 + 0x2e,&DAT_00d2a468);
                              }
                            }
                            else {
                              if (bVar4) {
                                if (in_stack_00000058 != '\0') {
                                  FUN_00ad6640(local_c0 + 0x2e,0x7d);
                                }
                                FUN_00ad6060(local_c0 + 0x2e,local_40,iVar17,local_148 - iVar17);
                                *local_40 = '\0';
                                bVar4 = false;
                              }
                              pcVar23 = local_28 + 2;
                              while (cVar10 = FUN_00ad3630(*pcVar23), cVar10 != '\0') {
                                pcVar23 = pcVar23 + 1;
                              }
                              FUN_00ad3380(pcVar23,&DAT_00d2a440,local_38,0xfff,*in_stack_00000070);
                              if (*local_38 != '\0') {
                                local_1a0 = cVar9;
                                FUN_00475a60(local_40,local_38,0xfff);
                                iVar17 = local_148;
                                bVar4 = true;
                                if (in_stack_00000058 != '\0') {
                                  FUN_00ad65c0(local_c0 + 0x2e,0x7b);
                                }
                              }
                              FUN_00ad3380(pcVar23,s_name__00d2a448,local_38,0xfff,
                                           *in_stack_00000070);
                              if (*local_38 != '\0') {
                                FUN_00ad5e60(local_c0 + 0x2e,local_38,local_148);
                              }
                            }
                          }
                          else {
                            FUN_00ad3380(local_28 + 4,s_encoding__00d2a3c0,local_38,0xfff,0);
                            lVar25 = FUN_00475b00(local_38,s_UTF_8_00d2a3b0);
                            if (lVar25 == 0) {
                              *in_stack_00000070 = 1;
                            }
                          }
                        }
                        else {
                          pcVar23 = local_28 + 5;
                          FUN_00ad3380(pcVar23,s_http_equiv__00d2a380,local_38,0xfff,0);
                          lVar25 = FUN_00475b00(local_38,s_Content_Type_00d2a390);
                          if (lVar25 == 0) {
                            FUN_00ad3380(pcVar23,s_charset__00d2a3a0,local_38,0xfff,0);
                            lVar25 = FUN_00475c50(local_38,s_UTF_8_00d2a3b0,5);
                            if (lVar25 == 0) {
                              *in_stack_00000070 = 1;
                            }
                          }
                          else if (*local_38 == '\0') {
                            FUN_00ad3380(pcVar23,s_charset__00d2a3a0,local_38,0xfff,0);
                            lVar25 = FUN_00475c50(local_38,s_UTF_8_00d2a3b0,5);
                            if (lVar25 == 0) {
                              *in_stack_00000070 = 1;
                            }
                          }
                        }
                      }
                      else {
                        local_170 = '\x01';
                      }
                    }
                    else {
                      if (bVar26) {
                        FUN_00ad5ce0(local_c0 + 0x2e);
                      }
                      bVar26 = false;
                      if (in_stack_00000060 == 0) {
                        local_168 = '\x01';
                      }
                      bVar2 = true;
                    }
                  }
                  else {
                    if (bVar26) {
                      FUN_00ad5ce0(local_c0 + 0x2e);
                    }
                    bVar26 = false;
                    if (in_stack_00000060 == 0) {
                      local_168 = '\x01';
                    }
                    bVar2 = true;
                    bVar6 = true;
                  }
                }
              }
              *local_38 = '\0';
              FUN_00ad3380(local_28,&DAT_00d2a5d0,local_38,0xfff,*in_stack_00000070);
              if (*local_38 != '\0') {
                FUN_00ad5e60(local_c0 + 0x2e,local_38,local_148);
              }
            }
          }
          else if (bVar5) {
            if (local_360 == '>') {
              bVar5 = false;
            }
          }
          else if (((local_168 != '\0') && (local_170 == '\0')) && (local_1a8 == '\0')) {
            cVar9 = FUN_00ad3630(local_360);
            if (((local_178 == '\0') && (local_180 == '\0')) &&
               ((local_188 == '\0' && (cVar9 != '\0')))) {
              if (((local_1a0 == '\0') && (local_1b0 == '\0')) && (local_1b8 == '\0')) {
                FUN_00ad6640(local_c0 + 0x2e,0x20);
                local_1a0 = '\x01';
              }
            }
            else {
              if (local_360 == '&') {
                uVar24 = FUN_00ad2e10(&local_28,*in_stack_00000070);
                FUN_00ad6600(local_c0 + 0x2e,uVar24);
              }
              else {
                FUN_00ad6640(local_c0 + 0x2e,local_360);
              }
              local_1a0 = '\0';
            }
          }
          if (local_360 == '\0') {
            local_3c8 = true;
          }
          else {
            local_28 = local_28 + 1;
          }
          if ((!local_3c8) && (local_3e0 < local_28)) {
            local_158[0] = local_158[0] - ((short)local_28 - (short)local_18);
            FUN_00404d50(local_28,local_18,(ulonglong)local_158[0] + 1);
            local_28 = local_18 + local_158[0];
            if (local_410 == (char *)0x0) {
              FUN_004d00f0(local_3e8,local_28,-0x4000 - local_158[0],local_160);
              local_3c8 = 0xc000 - (ulonglong)local_158[0] != (ulonglong)local_160[0];
            }
            else {
              FUN_004d00f0(local_3e8,local_410,0x4000,local_160);
              local_3c8 = local_160[0] != 0x4000;
              lVar25 = (longlong)(ulonglong)local_160[0] >> 1;
              local_160[0] = (ushort)lVar25;
              (local_410 + lVar25 * 2)[0] = '\0';
              (local_410 + lVar25 * 2)[1] = '\0';
              if (bVar1) {
                FUN_00437ea0(local_410,lVar25);
              }
              sVar11 = FUN_004237f0(local_410,local_410 + (ulonglong)local_160[0] * 2 + 2,local_28,
                                    local_18 + 0xbfff);
              local_160[0] = sVar11 - 1;
              local_3e0 = local_18 + ((ulonglong)local_158[0] + (ulonglong)local_160[0] >> 1);
            }
            local_3d0 = local_160[0] + local_3d0;
            local_158[0] = local_158[0] + local_160[0];
            local_18[local_158[0]] = '\0';
            local_28 = local_18;
          }
          local_360 = *local_28;
          if ((local_360 == '\0') &&
             ((longlong)local_28 - (longlong)local_18 < (longlong)(ulonglong)local_158[0])) {
            local_360 = ' ';
            *local_28 = ' ';
          }
        } while ((!local_3c8) || (local_360 != '\0'));
        if (local_1d0 != 0) {
          FUN_0057b530(&local_1d0);
          local_1d0 = 1;
        }
        if (bVar4) {
          if (in_stack_00000058 != '\0') {
            FUN_00ad6640(local_c0 + 0x2e,0x7d);
          }
          FUN_00ad6060(local_c0 + 0x2e,local_40,iVar17,local_148 - iVar17);
          *local_40 = '\0';
        }
        FUN_004d0010(local_3e8);
        FUN_00ad6740(local_c0 + 0x2e,1);
      }
      else {
        local_148 = -3;
      }
      FUN_004d0010(local_150);
      FUN_00412ef0(local_18);
      if (local_410 != (char *)0x0) {
        FUN_00412ef0(local_410);
      }
      FUN_00412e90(local_20,0xc001);
      FUN_00412e90(local_38,0x1000);
      FUN_00412e90(local_40,0x1000);
      if (local_148 == -3) {
        local_430 = -3;
      }
      else if (((in_stack_00000068 != 0) || (bVar6)) || (local_1d0 != 0)) {
        local_430 = local_148;
      }
      else if (bVar7) {
        local_430 = -2;
      }
      else {
        local_430 = -1;
      }
    }
  }
  FUN_00410430();
  FUN_00409cf0(&local_350);
  local_350 = 0;
  if (local_240 != 0) {
    FUN_00410620();
  }
  return local_430;
}



===== 0x83a190  FUN_0083a190  size=38544  callers=4  callees=203 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_0083a190(int param_1,longlong param_2,LPCSTR param_3,int param_4,char param_5,char param_6,
                 ushort *param_7,char param_8,tagPOINT *param_9)

{
  undefined2 uVar1;
  code *pcVar2;
  undefined1 *puVar3;
  ushort *puVar4;
  char cVar5;
  byte bVar6;
  undefined1 uVar7;
  short sVar8;
  ushort uVar9;
  undefined4 in_EAX;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  UINT UVar15;
  DWORD DVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  byte *pbVar19;
  int *piVar20;
  ulonglong uVar21;
  undefined2 *puVar22;
  undefined1 *puVar23;
  longlong lVar24;
  undefined8 uStack_1ce78;
  longlong lStack_1ce70;
  undefined1 auStack_1ce68 [112];
  longlong lStack_1cdf8;
  undefined1 auStack_1cdf0 [24];
  undefined1 auStack_1cdd8 [80];
  undefined1 auStack_1cd88 [24];
  longlong lStack_1cd70;
  undefined1 auStack_1cd68 [80];
  undefined1 auStack_1cd18 [24];
  byte bStack_1cd00;
  ushort uStack_1ccf8;
  char cStack_1ccf0;
  char cStack_1cce8;
  char cStack_1cce0;
  byte bStack_1ccd8;
  char cStack_1ccd0;
  char cStack_1ccc8;
  char cStack_1ccc0;
  char cStack_1ccb8;
  char cStack_1ccb0;
  byte bStack_1cca8;
  char cStack_1cca0;
  char cStack_1cc98;
  char cStack_1cc90;
  char cStack_1cc88;
  char cStack_1cc80;
  char cStack_1cc78;
  bool bStack_1cc70;
  char cStack_1cc68;
  char cStack_1cc60;
  char cStack_1cc58;
  byte bStack_1cc50;
  byte bStack_1cc48;
  char cStack_1cc40;
  char cStack_1cc38;
  undefined1 uStack_1cc30;
  char cStack_1cc28;
  char cStack_1cc20;
  char cStack_1cc18;
  undefined1 uStack_1cc10;
  char cStack_1cc08;
  byte bStack_1cc00;
  char cStack_1cbf8;
  char acStack_1cbf0 [8];
  tagPOINT tStack_1cbe8;
  undefined1 auStack_1cbe0 [25];
  byte bStack_1cbc7;
  undefined8 uStack_1cbae;
  undefined4 uStack_1cba6;
  undefined4 uStack_1ca9a;
  char acStack_1ca96 [1054];
  ushort uStack_1c678;
  short sStack_1c670;
  ushort uStack_1c668;
  ushort uStack_1c660;
  ushort uStack_1c658;
  char cStack_1c650;
  byte bStack_1c648;
  char cStack_1c640;
  char cStack_1c638;
  char cStack_1c630;
  char cStack_1c628;
  char cStack_1c620;
  char cStack_1c618;
  char cStack_1c610;
  char cStack_1c608;
  char cStack_1c600;
  byte bStack_1c5f8;
  char cStack_1c5f0;
  int iStack_1c5e8;
  uint uStack_1c5e0;
  int iStack_1c5d8;
  int iStack_1c5d0;
  int iStack_1c5c8;
  int iStack_1c5c0;
  int iStack_1c5b8;
  int iStack_1c5b0;
  uint uStack_1c5a8;
  int iStack_1c5a0;
  int iStack_1c598;
  int iStack_1c590;
  int iStack_1c588;
  int iStack_1c580;
  int iStack_1c578;
  int iStack_1c570;
  undefined1 auStack_1c568 [640];
  undefined1 auStack_1c2e8 [392];
  longlong lStack_1c160;
  longlong *plStack_1c158;
  int iStack_1c150;
  uint uStack_1c148;
  undefined4 uStack_1c140;
  UINT UStack_1c138;
  undefined4 uStack_1c130;
  DWORD aDStack_1c128 [2];
  int iStack_1c120;
  int aiStack_1c118 [2];
  int aiStack_1c110 [2];
  char *pcStack_1c108;
  ushort *puStack_1c100;
  undefined2 *puStack_1c0f8;
  longlong lStack_1c0f0;
  ushort *puStack_1c0e8;
  undefined2 *puStack_1c0e0;
  ushort *puStack_1c0d8;
  undefined2 *puStack_1c0d0;
  undefined2 *puStack_1c0c8;
  ushort *puStack_1c0c0;
  ushort *puStack_1c0b8;
  undefined2 *puStack_1c0b0;
  ushort *puStack_1c0a8;
  ushort *puStack_1c0a0;
  ushort *puStack_1c098;
  ushort *puStack_1c090;
  short *psStack_1c088;
  undefined4 auStack_1c080 [2];
  undefined4 auStack_1c078 [2];
  short sStack_1c070;
  undefined1 auStack_1c06e [2046];
  undefined2 auStack_1b870 [1024];
  ushort auStack_1b070 [1024];
  undefined2 auStack_1a870 [1024];
  undefined2 auStack_1a070 [8];
  ushort uStack_1a060;
  ushort auStack_1a05e [1015];
  ushort uStack_19870;
  ushort uStack_1986e;
  short sStack_1986c;
  ushort auStack_1986a [4];
  undefined1 auStack_19862 [8];
  short sStack_1985a;
  ushort auStack_19858 [107];
  undefined2 uStack_19782;
  ushort uStack_19070;
  short sStack_1906e;
  ushort uStack_1906c;
  ushort auStack_1906a [1021];
  undefined1 auStack_18870 [2048];
  ushort auStack_18070 [2];
  undefined1 auStack_1806c [2044];
  int aiStack_17870 [10];
  ushort uStack_17848;
  undefined1 auStack_17846 [65532];
  undefined2 local_784a;
  ushort local_7848;
  undefined1 auStack_7846 [2];
  ushort auStack_7844 [2046];
  char local_6848 [3];
  undefined1 local_6845;
  undefined1 uStack_6449;
  undefined1 local_6448 [2048];
  short local_5c48;
  undefined1 auStack_5c46 [2046];
  ushort local_5448 [1024];
  undefined1 local_4c48 [2048];
  undefined2 local_4448 [1024];
  undefined2 local_3c48 [1024];
  short local_3448 [1024];
  ushort local_2c48 [1024];
  ushort local_2448;
  short local_2446 [2];
  ushort local_2442 [1021];
  undefined1 local_1c48 [2048];
  undefined2 local_1448 [1024];
  undefined1 local_c48 [2048];
  undefined1 local_448 [264];
  CHAR local_340 [264];
  CHAR local_238 [264];
  CHAR local_130 [264];
  int local_28 [2];
  LPCSTR local_20;
  longlong local_18;
  int local_10;
  undefined1 auStack_c [4];
  
  lVar24 = 0x1c;
  puVar3 = auStack_c + 4;
  do {
    puVar23 = puVar3;
    *(undefined4 *)(puVar23 + -0x1000) = in_EAX;
    lVar24 = lVar24 + -1;
    puVar3 = puVar23 + -0x1000;
  } while (lVar24 != 0);
  uStack_1ce78 = 0;
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a200;
  local_28[0] = param_4;
  local_20 = param_3;
  local_18 = param_2;
  local_10 = param_1;
  uVar17 = FUN_00410030(1,auStack_1cd68,auStack_1cd18);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a208;
  lStack_1cd70 = FUN_00412d70(uVar17);
  if ((int)lStack_1cd70 != 0) goto LAB_0084383e;
  if (local_20 == (LPCSTR)0x0) {
    local_130[0] = '\0';
  }
  else if (local_18 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a25e;
    FUN_00484c50(local_20,local_130);
  }
  else {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a24c;
    FUN_00475a60(local_130,local_18,0x103);
  }
  DAT_00bbc6d0 = local_28[0];
  plStack_1c158 = (longlong *)(&DAT_00d8f820)[DAT_00bbb680];
  if (local_20 == (LPCSTR)0x0) {
LAB_0083a2ab:
    DAT_00bbc6e0 = 0;
  }
  else {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a29d;
    lVar24 = FUN_00475b00(local_20,PTR_DAT_00bb6c60);
    if (lVar24 != 0) goto LAB_0083a2ab;
    DAT_00bbc6e0 = 1;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a2bc;
  uVar17 = FUN_00845ca0(0x421);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a2cf;
  FUN_00482c10(local_238,uVar17,(longlong)local_28[0]);
  if (local_20 == (LPCSTR)0x0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a2f2;
    FUN_00431630(&uStack_19870,param_7,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a303;
    puStack_1c090 = (ushort *)FUN_00431fe0(&uStack_19870,0x20);
    if (puStack_1c090 == (ushort *)0x0) {
      param_7 = (ushort *)0x0;
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a333;
      iVar10 = FUN_004222f0(&uStack_19870,&DAT_00c80514,3);
      if (iVar10 == 0) {
LAB_0083a354:
        if (((0x2f < puStack_1c090[1]) && (puStack_1c090[1] < 0x3a)) || (puStack_1c090[1] == 0x2d))
        {
          param_7 = (ushort *)0x0;
          goto LAB_0083a3fb;
        }
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83a350;
        iVar10 = FUN_004222f0(&uStack_19870,&DAT_00c80504,3);
        if (iVar10 == 0) goto LAB_0083a354;
      }
      *puStack_1c090 = 0;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a3ab;
      param_7 = (ushort *)FUN_00431fe0(param_7,0x20);
      if (param_7 != (ushort *)0x0) {
        param_7 = param_7 + 1;
      }
    }
  }
  else {
    *(undefined4 *)(puVar23 + -0x1f00) = 0x3ff;
    *(CHAR **)(puVar23 + -0x1ef8) = local_130;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a3fb;
    FUN_00485dc0(local_20,local_238,PTR_DAT_00bb5ff0,&uStack_19870);
  }
LAB_0083a3fb:
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a405;
  uVar17 = FUN_00845ca0(0x422);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a418;
  FUN_00482c10(local_238,uVar17,(longlong)local_28[0]);
  if (local_20 == (LPCSTR)0x0) {
    local_7848 = 0;
  }
  else {
    *(undefined4 *)(puVar23 + -0x1f00) = 0x7ff;
    *(CHAR **)(puVar23 + -0x1ef8) = local_130;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a45e;
    FUN_00485dc0(local_20,local_238,PTR_DAT_00bb5ff0,&local_7848);
  }
  if (DAT_00d612c0 == '\0') {
    if (DAT_00d612f0 == '\0') {
      iStack_1c570 = 0x103;
    }
    else {
      iStack_1c570 = 0x7ff;
    }
  }
  else {
    iStack_1c570 = 0x1fff;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a4ab;
  FUN_00430b40(local_6848,&uStack_19870,0x3ff);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a4c5;
  FUN_00436720(local_6848,aiStack_1c110,aDStack_1c128);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a4de;
  iVar10 = FUN_004222f0(&uStack_19870,&DAT_00c80514,3);
  if (iVar10 != 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a4ff;
    iVar10 = FUN_004222f0(&uStack_19870,&DAT_00c80504,3);
    if ((iVar10 == 0) || (aDStack_1c128[0] == 0)) goto LAB_0083a59a;
    if ((0x2f < uStack_19870) && (uStack_19870 < 0x3a)) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a540;
      lVar24 = FUN_00431fe0(&uStack_19870,0x2c);
      if (lVar24 != 0) goto LAB_0083a59a;
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a55e;
    iVar10 = FUN_004222f0(&uStack_19870,u_cd___00c804f4,4);
    if (iVar10 == 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a579;
      lVar24 = FUN_00432130(&uStack_19870,u___cm__00c80584);
      if (lVar24 == 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83a591;
        lVar24 = FUN_00432130(&uStack_19870,u___em__00c80594);
        if (lVar24 == 0) goto LAB_0083a6e7;
      }
      goto LAB_0083a59a;
    }
    goto LAB_0083a6e7;
  }
LAB_0083a59a:
  if (((local_7848 == 0) && (param_5 != '\0')) && (param_7 == (ushort *)0x0)) {
LAB_0083a5cf:
    if (local_20 == (LPCSTR)0x0) {
      puStack_1c090 = (ushort *)0x0;
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a5fb;
      FUN_004308a0(auStack_1b070,local_20,0x3ff);
      puStack_1c090 = auStack_1b070;
    }
    *(undefined4 *)(puVar23 + -0x1ef8) = 0;
    *(undefined4 *)(puVar23 + -0x1f00) = 1;
    *(ushort **)(puVar23 + -0x1ef0) = puStack_1c090;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a63e;
    cVar5 = FUN_00843e30(local_10,&uStack_19870,param_7,0);
joined_r0x0083a6e1:
    if (cVar5 != '\0') goto LAB_0084383e;
  }
  else {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a5c6;
    lVar24 = FUN_00431fe0(&uStack_19870,0x2c);
    if (lVar24 != 0) goto LAB_0083a5cf;
    if (((param_5 != '\0') && (param_7 == (ushort *)0x0)) && (local_7848 != 0)) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a68b;
      iVar10 = FUN_004222f0(&uStack_19870,&DAT_00c80504,3);
      if (iVar10 != 0) goto LAB_0083a6e7;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a69b;
      cVar5 = FUN_00838e00(&uStack_19870);
      if (cVar5 != '\0') goto LAB_0083a6e7;
      param_7 = &local_7848;
      *(undefined4 *)(puVar23 + -0x1ef8) = 0;
      *(undefined4 *)(puVar23 + -0x1f00) = 1;
      *(ushort **)(puVar23 + -0x1ef0) = &uStack_19870;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a6df;
      cVar5 = FUN_00843e30(local_10,&uStack_19870,param_7,0);
      goto joined_r0x0083a6e1;
    }
  }
LAB_0083a6e7:
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a6f8;
  FUN_0041fd00(&uStack_19870,0x3ff);
  puStack_1c090 = &uStack_19870;
  cStack_1cc98 = '\0';
  if ((uStack_19870 == 0x2a) && (uStack_1986e == 0x2a)) {
    cStack_1cc98 = '\x01';
    puStack_1c090 = &uStack_1986e;
  }
  if (*puStack_1c090 == 0x2a) {
    puStack_1c0a0 = puStack_1c090;
    if (puStack_1c090[1] == 0x22) {
      puStack_1c0a0 = puStack_1c090 + 1;
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a792;
    cVar5 = FUN_0041ccd0(puStack_1c0a0 + 1);
    if (((cVar5 != '\0') || (puStack_1c0a0[2] == 0x3a)) || (puStack_1c0a0[1] == 0x25)) {
      param_8 = '\x01';
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a7c8;
      iVar10 = FUN_00431160(puStack_1c090);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a7eb;
      FUN_00404d50(puStack_1c090 + 1,&uStack_19870,((longlong)iVar10 + 1) * 2);
    }
  }
  if ((param_7 == (ushort *)0x0) || (*param_7 == 0)) {
LAB_0083a821:
    cStack_1cc38 = '\0';
  }
  else {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a813;
    lVar24 = FUN_00432130(&local_7848,&DAT_00c805a4);
    if (lVar24 != 0) goto LAB_0083a821;
    cStack_1cc38 = '\x01';
  }
  if (cStack_1cc38 != '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a847;
    FUN_00431630(&local_7848,param_7,0x3ff);
  }
  if (param_5 == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a861;
    lVar24 = FUN_00432130(&local_7848,&DAT_00c805b4);
    if (lVar24 == 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83a872;
      cVar5 = FUN_004adda0(&uStack_19870);
      if (cVar5 != '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83a89e;
        FUN_00431580(&local_7848,u__P_N_00c805d4);
        goto LAB_0083a89e;
      }
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a889;
    FUN_00431580(&local_7848,u__p_n_00c805c4);
  }
LAB_0083a89e:
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a8b1;
  cVar5 = FUN_00839570(&local_7848,&DAT_00c805e4);
  if (cVar5 == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a8c8;
    cVar5 = FUN_00839570(&local_7848,&DAT_00c805f4);
    if (cVar5 != '\0') goto LAB_0083a8cc;
    cStack_1c630 = '\0';
  }
  else {
LAB_0083a8cc:
    cStack_1c630 = '\x01';
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a8ef;
  cVar5 = FUN_00839570(&local_7848,&DAT_00c80604);
  if (cVar5 == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a906;
    cVar5 = FUN_00839570(&local_7848,&DAT_00c80614);
    if (cVar5 != '\0') goto LAB_0083a94f;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a91d;
    cVar5 = FUN_00839570(&local_7848,&DAT_00c805e4);
    if (cVar5 != '\0') goto LAB_0083a94f;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a934;
    cVar5 = FUN_00839570(&local_7848,&DAT_00c80624);
    if (cVar5 != '\0') goto LAB_0083a94f;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a94b;
    cVar5 = FUN_00839570(&local_7848,&DAT_00c80634);
    if (cVar5 != '\0') goto LAB_0083a94f;
    cStack_1c610 = '\0';
  }
  else {
LAB_0083a94f:
    cStack_1c610 = '\x01';
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a972;
  cVar5 = FUN_00839570(&local_7848,&DAT_00c80644);
  if (cVar5 == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a989;
    cVar5 = FUN_00839570(&local_7848,&DAT_00c80604);
    if ((cVar5 != '\0') || (cStack_1c630 != '\0')) goto LAB_0083a996;
    cStack_1c618 = '\0';
  }
  else {
LAB_0083a996:
    cStack_1c618 = '\x01';
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a9b9;
  cVar5 = FUN_00839570(&local_7848,&DAT_00c80654);
  if (cVar5 == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83a9d0;
    cVar5 = FUN_00839570(&local_7848,&DAT_00c80624);
    if (cVar5 != '\0') goto LAB_0083a9d4;
    cStack_1c620 = '\0';
  }
  else {
LAB_0083a9d4:
    cStack_1c620 = '\x01';
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83a9f7;
  cVar5 = FUN_00839570(&local_7848,&DAT_00c80664);
  if (cVar5 == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83aa0e;
    cVar5 = FUN_00839570(&local_7848,&DAT_00c80634);
    if (cVar5 != '\0') goto LAB_0083aa12;
    cStack_1c628 = '\0';
  }
  else {
LAB_0083aa12:
    cStack_1c628 = '\x01';
  }
  if (((cStack_1c630 == '\0') && (cStack_1c610 == '\0')) && (cStack_1c618 == '\0')) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83aa50;
    cVar5 = FUN_00839570(&local_7848,&DAT_00c80674);
    if (((cVar5 != '\0') || (cStack_1c620 != '\0')) || (cStack_1c628 != '\0')) goto LAB_0083aa66;
    cStack_1c608 = '\0';
  }
  else {
LAB_0083aa66:
    cStack_1c608 = '\x01';
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83aa89;
  cStack_1cce0 = FUN_00839570(&local_7848,&DAT_00c80684);
  cStack_1ccb8 = '\0';
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83aaa9;
  cStack_1ccb0 = FUN_00839570(&local_7848,&DAT_00c80694);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83aac2;
  cStack_1ccc0 = FUN_00839570(&local_7848,&DAT_00c806a4);
  if ((cStack_1ccb0 != '\0') && (cStack_1ccc0 != '\0')) {
    cStack_1ccb0 = '\0';
    cStack_1ccb8 = '\x01';
  }
  local_3c48[0] = 0;
  if (cStack_1c608 != '\0') {
    if (cStack_1ccb0 == '\0') {
      if (cStack_1ccb8 != '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ab1c;
        iVar10 = FUN_0047f570(DAT_00bbb680);
        if (0 < iVar10) goto LAB_0083ab75;
      }
      uVar17 = (&DAT_00d8f820)[DAT_00bbb680];
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ab47;
      iVar10 = FUN_00972590((longlong)local_10,DAT_00bbb680,uVar17);
      if (iVar10 < 0) {
        if (cStack_1cce0 != '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83ab6c;
          iVar10 = FUN_0047f570(DAT_00bbb680 == 0);
          if (0 < iVar10) goto LAB_0083ab75;
        }
        cStack_1c608 = '\0';
        goto LAB_0083b2f9;
      }
    }
LAB_0083ab75:
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ab93;
    FUN_004c2b00(0,&DAT_00c806b0,0,local_3c48);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83abac;
    FUN_00430b40(local_448,local_3c48,0x103);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83abb1;
    sVar8 = FUN_00412190();
    if (sVar8 != 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83abc3;
      FUN_0047a500(0);
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83abc8;
    FUN_00412190();
    if (cStack_1c628 == '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ac4a;
      FUN_00409cf0(&uStack_1ce78);
      uStack_1ce78 = 0;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ac68;
      FUN_00475ea0(&uStack_1ce78,local_448);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ac85;
      FUN_0040a150(&lStack_1ce70,0xff,uStack_1ce78);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ac98;
      FUN_004169f0(auStack_1c568,&lStack_1ce70);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83aca4;
      FUN_00416d20(auStack_1c568);
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83abdd;
      FUN_00409cf0(&uStack_1ce78);
      uStack_1ce78 = 0;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83abfb;
      FUN_00475ea0(&uStack_1ce78,local_448);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ac18;
      FUN_0040a150(&lStack_1ce70,0xff,uStack_1ce78);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ac2b;
      FUN_00418260(auStack_1c2e8,&lStack_1ce70);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ac3c;
      FUN_004182d0(auStack_1c2e8,1);
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83aca9;
    sVar8 = FUN_00412190();
    if (sVar8 != 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83acbb;
      MessageBeep(0x10);
      goto LAB_0084383e;
    }
    if (cStack_1c628 == '\0') {
      if (cStack_1c620 != '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ad0f;
        FUN_00404d50(PTR_DAT_00bb5da0,local_6848,3);
        local_6845 = 0;
        *(undefined4 *)(puVar23 + -0x1f00) = 1;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ad40;
        FUN_004174c0(0,auStack_1c568,local_6848,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ad45;
        FUN_00412130();
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ad51;
        FUN_00417290(auStack_1c568);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ad56;
        FUN_00412130();
      }
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ace2;
      FUN_004185e0(auStack_1c2e8,PTR_DAT_00bb5db0,2);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ace7;
      FUN_00412130();
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ad5b;
    FUN_00412190();
    iStack_1c5b8 = -1;
    do {
      iStack_1c5b8 = iStack_1c5b8 + 1;
      if (iStack_1c5b8 == 1) {
        if (cStack_1cce0 == '\0') break;
        bStack_1cc48 = DAT_00bbb680 == 0;
        plStack_1c158 = (longlong *)(&DAT_00d8f820)[DAT_00bbb680 == 0];
      }
      else {
        bStack_1cc48 = DAT_00bbb680;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ade4;
      uVar17 = FUN_00483580(bStack_1cc48);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83adf9;
      FUN_00431630(auStack_18070,uVar17,0x3ff);
      puStack_1c090 = auStack_18070;
      if (cStack_1c618 != '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ae23;
        FUN_004c7d30(auStack_18070,auStack_18070);
      }
      if (((auStack_18070[1] == 0x3a) && (0x2f < auStack_18070[0])) && (auStack_18070[0] < 0x3a)) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ae56;
        iVar10 = FUN_00431160(auStack_18070);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ae76;
        FUN_00404d50(auStack_1806c,auStack_18070,(longlong)iVar10 * 2 + -2);
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ae89;
        FUN_00422730(auStack_18070,0x3ff);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83aea2;
      FUN_00431630(auStack_18870,auStack_18070,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83aeae;
      iVar10 = FUN_00970a80(plStack_1c158);
      aiStack_1c110[0] = 0;
      if (-1 < iVar10 + -1) {
        aiStack_1c110[0] = -1;
        do {
          aiStack_1c110[0] = aiStack_1c110[0] + 1;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83aef0;
          iVar11 = FUN_00480880(bStack_1cc48,aiStack_1c110[0]);
          if (0 < iVar11) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83af0b;
            uVar17 = FUN_008e11b0(plStack_1c158,aiStack_1c110[0]);
            if (cStack_1c618 == '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83af5c;
              FUN_0096d630(uVar17,&uStack_19070,0x3ff);
            }
            else {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83af2c;
              FUN_0096d830(uVar17,local_6848,0);
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83af45;
              FUN_004308a0(&uStack_19070,local_6848,0x3ff);
            }
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83af6f;
            iVar11 = FUN_004311b0(&uStack_19070,&DAT_00c806bc);
            if (iVar11 != 0) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83af83;
              lVar24 = FUN_00431a60(&uStack_19070);
              puStack_1c0a0 = (ushort *)(lVar24 + -2);
              if ((uStack_19070 != 0) && (*puStack_1c0a0 == 0x2e)) {
                *puStack_1c0a0 = 0;
              }
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83afcf;
              FUN_00431630(auStack_18070,auStack_18870,0x3ff);
              if ((short)plStack_1c158[0xc] == 0) {
LAB_0083b018:
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b031;
                FUN_00431920(auStack_18070,&uStack_19070,0x3fd);
              }
              else {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83afec;
                cVar5 = FUN_00839680(bStack_1cc48);
                if (cVar5 != '\0') goto LAB_0083b018;
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b001;
                uVar18 = FUN_004208f0(&uStack_19070,0x5c);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b016;
                FUN_00431920(auStack_18070,uVar18,0x3fd);
              }
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83b03d;
              cVar5 = FUN_0041cd30(auStack_18070);
              if (cVar5 != '\0') {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b04d;
                cVar5 = FUN_0079a5d0(auStack_18070);
                if (cVar5 != '\0') {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b06a;
                  FUN_00431630(&uStack_19070,auStack_18070,0x3ff);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b07b;
                  cVar5 = FUN_0079a610(&uStack_19070,0x3ff);
                  if (cVar5 != '\0') {
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b08b;
                    cVar5 = FUN_0041d0b0(&uStack_19070);
                    if (cVar5 != '\0') {
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b0a8;
                      FUN_00431630(auStack_18070,&uStack_19070,0x3ff);
                    }
                  }
                }
              }
              if (cStack_1c618 != '\0') {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b0c4;
                FUN_004c7d30(auStack_18070,auStack_18070);
              }
              if (cStack_1c630 != '\0') {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b0e6;
                FUN_00430b40(local_6848,auStack_18070,0x3ff);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b0f9;
                FUN_00431cc0(local_6848,local_6848);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b112;
                FUN_004308a0(auStack_18070,local_6848,0x3ff);
              }
              if (cStack_1c610 != '\0') {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b12c;
                puStack_1c090 = (ushort *)FUN_004208f0(auStack_18070,0x5c);
              }
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83b13b;
              cVar5 = FUN_0096dab0(uVar17);
              if (cVar5 != '\0') {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b14b;
                cVar5 = FUN_0048f7c0(bStack_1cc48);
                if (cVar5 == '\0') {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b183;
                  FUN_00431920(auStack_18070,&DAT_00c806dc,0x3ff);
                }
                else {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b168;
                  FUN_00431920(auStack_18070,&DAT_00c806cc,0x3ff);
                }
              }
              if (cStack_1c628 == '\0') {
                if (cStack_1c620 == '\0') {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b23a;
                  FUN_00430b40(local_6848,puStack_1c090,0x3ff);
                }
                else {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b1e7;
                  iVar11 = FUN_00431160(puStack_1c090);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b21f;
                  FUN_004237f0(puStack_1c090,puStack_1c090 + (longlong)iVar11 + 1,local_6848,
                               &uStack_6449);
                }
                *(undefined4 *)(puVar23 + -0x1f00) = 1;
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b264;
                FUN_004174c0(0,auStack_1c568,local_6848,0x3ff);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b270;
                FUN_004172c0(auStack_1c568);
              }
              else {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b1a5;
                FUN_00431920(auStack_18070,&DAT_00c806ec,0x3ff);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b1b1;
                iVar11 = FUN_00431160(puStack_1c090);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b1cd;
                FUN_004185e0(auStack_1c2e8,puStack_1c090,(longlong)iVar11 << 1);
              }
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83b275;
              sVar8 = FUN_00412190();
              if (sVar8 != 0) break;
            }
          }
        } while (aiStack_1c110[0] < iVar10 + -1);
      }
    } while (iStack_1c5b8 < 1);
    plStack_1c158 = (longlong *)(&DAT_00d8f820)[DAT_00bbb680];
    if (cStack_1ccb0 == '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b2cd;
      FUN_009726f0((longlong)local_10,DAT_00bbb680);
    }
    if (cStack_1c628 == '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b2f0;
      FUN_00416b20(auStack_1c568);
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b2e2;
      FUN_00418aa0(auStack_1c2e8);
    }
  }
LAB_0083b2f9:
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b303;
  uVar17 = FUN_00845ca0(0x423);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b316;
  FUN_00482c10(local_238,uVar17,(longlong)local_28[0]);
  if (local_20 == (LPCSTR)0x0) {
    local_2448 = 0;
  }
  else {
    *(undefined4 *)(puVar23 + -0x1f00) = 0x7ff;
    *(CHAR **)(puVar23 + -0x1ef8) = local_130;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b35c;
    FUN_00485dc0(local_20,local_238,PTR_DAT_00bb5ff0,&local_2448);
  }
  if ((local_2448 == 0x2e) && (local_2446[0] == 0)) {
    local_2448 = 0;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b38f;
  FUN_0041fd00(&local_2448,0x3ff);
  if (uStack_19870 == 0) {
    if (cStack_1c608 != '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b3b9;
      FUN_004cddf0(local_3c48,0);
    }
LAB_0084383e:
    *(undefined8 *)(puVar23 + -0x1f28) = 0x843843;
    FUN_00410430();
    *(undefined8 *)(puVar23 + -0x1f28) = 0x84384f;
    FUN_00409cf0(&uStack_1ce78);
    uStack_1ce78 = 0;
    if (lStack_1cd70 != 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x84386b;
      FUN_00410620();
    }
    return;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b3c8;
  uVar17 = FUN_00845ca0(0x425);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b3db;
  FUN_00482c10(local_238,uVar17,(longlong)local_28[0]);
  if (local_20 == (LPCSTR)0x0) {
    UStack_1c138 = 0;
  }
  else {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b40d;
    UStack_1c138 = GetPrivateProfileIntA(local_20,local_238,0,local_130);
  }
  if ((int)UStack_1c138 < 1) {
    if ((int)UStack_1c138 < 0) {
      uStack_1c130 = 3;
    }
    else {
      uStack_1c130 = 1;
    }
  }
  else {
    uStack_1c130 = 2;
  }
  cStack_1cc18 = '\0';
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b463;
  lVar24 = FUN_00431fe0(&local_7848,0x25);
  if (lVar24 != 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b47f;
    puStack_1c090 = (ushort *)FUN_00432130(&local_7848,&DAT_00c806fc);
    cStack_1cc18 = puStack_1c090 != (ushort *)0x0;
    if ((!(bool)cStack_1cc18) && (*(short *)((&DAT_00d8f820)[DAT_00bbb680] + 0x60) != 0)) {
      if (cStack_1c608 != '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b4db;
        FUN_004cddf0(local_3c48,0);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b4e5;
      MessageBeep(0x30);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b4ef;
      uVar17 = FUN_00845aa0(0xa0);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b508;
      FUN_00437690((longlong)local_10,uVar17,PTR_u_Total_Commander_00bb5e00,0x30);
      goto LAB_0084383e;
    }
  }
  if (param_5 == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b52c;
    aDStack_1c128[0] = FUN_00480620(DAT_00bbb680,1,aiStack_1c110);
    if (aDStack_1c128[0] != 1) goto LAB_0083b54f;
  }
  else {
    aDStack_1c128[0] = 0xffffffff;
LAB_0083b54f:
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b55b;
    aiStack_1c110[0] = FUN_0047f550(DAT_00bbb680);
  }
  uVar17 = (&DAT_00d8f820)[DAT_00bbb680];
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b57c;
  iVar10 = FUN_00970a80(uVar17);
  if (iVar10 == 0) {
    aiStack_1c110[0] = -1;
  }
  cStack_1cc80 = '\0';
  cStack_1cca0 = '\0';
  cStack_1cc28 = '\x01';
  cStack_1ccf0 = '\0';
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b5b2;
  iVar10 = FUN_00431160(&local_7848);
  local_28[0] = 0;
  if (-1 < iVar10 + -1) {
    local_28[0] = -1;
    do {
      local_28[0] = local_28[0] + 1;
      if (*(short *)(auStack_7846 + (longlong)local_28[0] * 2 + -2) == 0x25) {
        uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 1) * 2 + -2);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b5ff;
        sVar8 = FUN_00421340(uVar1);
        if (sVar8 != *(short *)(auStack_7846 + ((longlong)local_28[0] + 1) * 2 + -2)) {
          cStack_1cca0 = '\x01';
        }
      }
    } while (local_28[0] < iVar10 + -1);
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83b631;
  cVar5 = FUN_0047de50(aiStack_1c110[0],DAT_00bbb680);
  if (cVar5 == '\0') {
    auStack_1b870[0] = 0;
    local_2c48[0] = 0;
  }
  else {
    uVar17 = (&DAT_00d8f820)[DAT_00bbb680];
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b65a;
    uVar17 = FUN_008e11b0(uVar17,aiStack_1c110[0]);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b67a;
    uVar18 = FUN_00410030(1,auStack_1cdd8,auStack_1cd88);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b682;
    lStack_1ce70 = FUN_00412d70(uVar18);
    if ((int)lStack_1ce70 == 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b6a6;
      FUN_0096d630(uVar17,local_2c48,0x3ff);
      if (cStack_1cca0 == '\0') {
        auStack_1b870[0] = 0;
      }
      else {
        *(undefined4 *)(puVar23 + -0x1ee8) = 0x3ff;
        *(undefined4 *)(puVar23 + -0x1f00) = 0;
        *(undefined2 **)(puVar23 + -0x1ef0) = auStack_1b870;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b6d7;
        uVar18 = FUN_00483800(DAT_00bbb680);
        *(undefined8 *)(puVar23 + -0x1ef8) = uVar18;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b6fc;
        FUN_008396e0(DAT_00bbb680,DAT_00bbb680,aiStack_1c110[0],1);
      }
      local_4448[0] = 0;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b718;
      cVar5 = FUN_0096dab0(uVar17);
      if (cVar5 == '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b781;
        FUN_00431630(local_4448,local_2c48,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b78d;
        uVar17 = FUN_00483800(DAT_00bbb680);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b7a2;
        FUN_00431630(auStack_18070,uVar17,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b7ae;
        cVar5 = FUN_0041cd30(auStack_18070);
        if (cVar5 != '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83b7c2;
          cVar5 = FUN_0079a5d0(auStack_18070);
          if (cVar5 != '\0') {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83b7e3;
            FUN_00431920(auStack_18070,local_2c48,0x3ff);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83b7f4;
            cVar5 = FUN_0079a610(auStack_18070,0x3ff);
            if (cVar5 != '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83b811;
              FUN_00431630(local_2c48,auStack_18070,0x3ff);
              if (cStack_1cca0 == '\0') {
                auStack_1b870[0] = 0;
              }
              else {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83b82d;
                FUN_004c7d30(local_2c48,auStack_1b870);
              }
              cStack_1cc80 = '\x01';
              local_1448[0] = 0;
            }
          }
        }
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b72f;
        iVar10 = FUN_004311b0(local_2c48,&DAT_00c806bc);
        if (iVar10 == 0) {
          auStack_1b870[0] = 0;
          local_2c48[0] = 0;
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83b763;
          FUN_00431630(local_4448,local_2c48,0x3ff);
        }
      }
      if (*(short *)((&DAT_00d8f820)[DAT_00bbb680] + 0x60) != 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b878;
        cVar5 = FUN_00839680(DAT_00bbb680);
        if (cVar5 == '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83b88d;
          puStack_1c0b0 = (undefined2 *)FUN_00431f90(local_2c48,0x5c);
          if (puStack_1c0b0 != (undefined2 *)0x0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83b8bd;
            FUN_00431630(auStack_18070,puStack_1c0b0 + 1,0x3ff);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83b8d6;
            FUN_00431630(local_2c48,auStack_18070,0x3ff);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83b8ef;
            FUN_00431630(local_4448,local_2c48,0x3ff);
          }
        }
      }
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83b8f4;
    FUN_00410430();
    if (lStack_1ce70 != 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b913;
      FUN_004106a0(0xffffffffffffffff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b930;
      uVar17 = FUN_00410030(1,auStack_1ce68,auStack_1cdf0);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b938;
      lStack_1cdf8 = FUN_00412d70(uVar17);
      if ((int)lStack_1cdf8 == 0) {
        auStack_1b870[0] = 0;
        local_2c48[0] = 0;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b95a;
      FUN_00410430();
      if (lStack_1cdf8 != 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b96b;
        uVar17 = FUN_00410560();
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b973;
        FUN_00410730(uVar17);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83b978;
        FUN_00410620();
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b97d;
      uVar17 = FUN_00410490();
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83b985;
      FUN_00410730(uVar17);
    }
  }
  local_28[0] = 0;
  uStack_17848 = 0;
  puStack_1c0b0 = (undefined2 *)0x0;
  cStack_1cbf8 = '\0';
  cStack_1cc08 = '\0';
  puStack_1c0c8 = (undefined2 *)0x0;
  puStack_1c0d0 = (undefined2 *)0x0;
  cStack_1cc40 = '\0';
  uStack_1c658 = 0;
LAB_0083f104:
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83f110;
  iVar10 = FUN_00431160(&local_7848);
  if (iVar10 <= local_28[0]) goto LAB_0083f11b;
  if (*(short *)(auStack_7846 + (longlong)local_28[0] * 2 + -2) != 0x25) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ef86;
    iVar10 = FUN_00431160(&uStack_17848);
    if (iVar10 < 0x7fff) {
      uStack_1c658 = *(ushort *)(auStack_7846 + (longlong)local_28[0] * 2 + -2);
      if (uStack_1c658 == 0x22) {
        cStack_1ccf0 = cStack_1ccf0 == '\0';
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83efea;
        puStack_1c090 = (ushort *)FUN_00431fe0(auStack_7846 + (longlong)local_28[0] * 2,0x22);
        if ((cStack_1ccf0 == '\0') || (puStack_1c090 == (ushort *)0x0)) {
          puStack_1c0d0 = (undefined2 *)0x0;
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83f030;
          puStack_1c0a0 = (ushort *)FUN_00431fe0(auStack_7846 + (longlong)local_28[0] * 2,0x53);
          if ((puStack_1c0a0 == (ushort *)0x0) || (puStack_1c090 < puStack_1c0a0)) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83f075;
            puStack_1c0a0 = (ushort *)FUN_00431fe0(auStack_7846 + (longlong)local_28[0] * 2,0x52);
          }
          if ((puStack_1c0a0 != (ushort *)0x0) && (puStack_1c0a0 < puStack_1c090)) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83f0a7;
            lVar24 = FUN_00431a60(&uStack_17848);
            puStack_1c0d0 = (undefined2 *)(lVar24 + 2);
          }
        }
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f0ce;
      puStack_1c090 = (ushort *)FUN_00431a60(&uStack_17848);
      *puStack_1c090 = uStack_1c658;
      puStack_1c090[1] = 0;
      puStack_1c0b0 = (undefined2 *)0x0;
    }
    goto LAB_0083f101;
  }
  if (cStack_1cbf8 == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ba24;
    cVar5 = FUN_0048f7c0(DAT_00bbb680);
    if (cVar5 == '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bb05;
      uVar17 = FUN_004843f0(DAT_00bbb680);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bb1a;
      FUN_00431630(local_4c48,uVar17,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bb33;
      FUN_00431630(local_6448,local_4c48,0x3ff);
      if (*(short *)((&DAT_00d8f820)[DAT_00bbb680] + 0x60) == 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bb94;
        FUN_00431920(local_4c48,auStack_1b870,0x3ff);
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bb64;
        uVar17 = FUN_004208f0(auStack_1b870,0x5c);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bb79;
        FUN_00431920(local_4c48,uVar17,0x3ff);
      }
      if ((&DAT_00d61980)[DAT_00bbb680] == 2) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bbbc;
        iVar10 = FUN_00431160(local_4c48);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bbe0;
        uVar17 = FUN_00431a60(local_4c48);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bbf2;
        FUN_00481cf0(DAT_00bbb680,uVar17,0x3fe - iVar10);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bc13;
      FUN_004c68b0(local_4c48,local_5448,&local_5c48,&sStack_1c070);
      if (cStack_1cc80 == '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bc40;
        FUN_00431630(local_1448,local_5448,0x3ff);
      }
      else {
        local_1448[0] = 0;
      }
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ba45;
      FUN_0058d040(local_4c48,0x3fe,0);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ba51;
      FUN_00422890(local_4c48);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ba62;
      FUN_00422630(local_4c48,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ba7b;
      FUN_00431630(local_6448,local_4c48,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ba94;
      FUN_00431630(local_1448,local_4c48,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83baad;
      FUN_00431920(local_4c48,auStack_1b870,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83babe;
      uVar17 = FUN_004208f0(local_4c48,0x2f);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83badb;
      FUN_004c68b0(uVar17,local_5448,&local_5c48,&sStack_1c070);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83baf4;
      FUN_00431920(local_1448,local_5448,0x3ff);
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83bc53;
    cVar5 = FUN_0048f7c0(DAT_00bbb680 == 0);
    if (cVar5 == '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bc88;
      uVar17 = FUN_004843f0(DAT_00bbb680 == 0);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bc9d;
      FUN_00431630(local_1c48,uVar17,0x3ff);
      if ((&DAT_00d61980)[DAT_00bbb680 == 0] == 2) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bce0;
        FUN_00481cf0(DAT_00bbb680 == 0,local_5448,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bcf9;
        FUN_00431920(local_1c48,local_5448,0x3ff);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bd0a;
      FUN_00422730(local_1c48,0x3ff);
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bc70;
      FUN_004b8ca0(local_1c48,0x3fe,0);
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83bd1b;
    lVar24 = FUN_00431fe0(local_1448,0x20);
    if (lVar24 != 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bd2f;
      cVar5 = FUN_0041cd30(local_1448);
      if (cVar5 == '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bd4e;
        FUN_00430b40(local_6848,local_1448,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83bd67;
        aDStack_1c128[0] = GetShortPathNameA(local_6848,local_340,0x103);
        if (aDStack_1c128[0] != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83bd92;
          FUN_004308a0(local_1448,local_340,0x3ff);
        }
      }
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83bd9e;
    cVar5 = FUN_0048f7c0(DAT_00bbb680);
    if (cVar5 == '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bdb5;
      FUN_00422730(local_1448,0x3ff);
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83bdce;
    FUN_00431630(local_c48,&local_5c48,0x3ff);
    if (cStack_1cc80 == '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bde4;
      cVar5 = FUN_00839680(DAT_00bbb680);
      if (cVar5 == '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83be03;
        FUN_00431630(auStack_1b870,&local_5c48,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83be1c;
        FUN_00431920(auStack_1b870,&sStack_1c070,0x3ff);
      }
    }
    cStack_1cbf8 = '\x01';
  }
  uStack_1c660 = uStack_1c658;
  uStack_1c658 = *(ushort *)(auStack_7846 + ((longlong)local_28[0] + 1) * 2 + -2);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83be5d;
  lVar24 = FUN_00431fe0(u_PpTt_00c8070c,uStack_1c658);
  if ((lVar24 == 0) || (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) != 0x25)) {
LAB_0083bedf:
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83beeb;
    sVar8 = FUN_00421340(uStack_1c658);
    if (sVar8 != 0x53) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bf01;
      sVar8 = FUN_00421340(uStack_1c658);
      if (sVar8 != 0x52) {
        puStack_1c0c8 = (undefined2 *)0x0;
      }
    }
  }
  else {
    uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83be9b;
    sVar8 = FUN_00421340(uVar1);
    if (sVar8 != 0x53) {
      uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83bebd;
      sVar8 = FUN_00421340(uVar1);
      if (sVar8 != 0x52) goto LAB_0083bedf;
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83bed3;
    puStack_1c0c8 = (undefined2 *)FUN_00431a60(&uStack_17848);
  }
  if ((cStack_1cc40 != '\0') && (uStack_1c658 < 0xff)) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83bf41;
    bVar6 = FUN_0040ca50(uStack_1c658);
    if (0x4c < bVar6) {
      if (bVar6 == 0x4d) {
        uStack_1c658 = 0x4e;
      }
      else if (bVar6 == 0x4e) {
        uStack_1c658 = 0x4d;
      }
      else if (bVar6 == 0x50) {
        uStack_1c658 = 0x54;
      }
      else if (bVar6 == 0x52) {
        uStack_1c658 = 0x53;
      }
      else if (bVar6 == 0x53) {
        uStack_1c658 = 0x52;
      }
      else if (bVar6 == 0x54) {
        uStack_1c658 = 0x50;
      }
      else if (bVar6 == 0x6d) {
        uStack_1c658 = 0x6e;
      }
      else if (bVar6 == 0x6e) {
        uStack_1c658 = 0x6d;
      }
      else if (bVar6 == 0x70) {
        uStack_1c658 = 0x74;
      }
      else if (bVar6 == 0x72) {
        uStack_1c658 = 0x73;
      }
      else if (bVar6 == 0x73) {
        uStack_1c658 = 0x72;
      }
      else if (bVar6 == 0x74) {
        uStack_1c658 = 0x70;
      }
    }
  }
  if (0xfe < uStack_1c658) goto LAB_0083ee23;
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83c092;
  bVar6 = FUN_0040ca50(uStack_1c658);
  if (bVar6 < 0x25) goto LAB_0083ee23;
  if (bVar6 == 0x25) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83df2f;
    FUN_00431920(&uStack_17848,&DAT_00c8072c,0x7fff);
    goto LAB_0083ee23;
  }
  if (bVar6 == 0x41) {
    cStack_1cc20 = '\0';
    if ((cStack_1cc38 == '\0') && (param_7 != (ushort *)0x0)) {
      cStack_1cc20 = '\x01';
      puStack_1c090 = auStack_7844 + local_28[0];
      if ((*puStack_1c090 < 0x30) || (0x39 < *puStack_1c090)) {
        *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83de8c;
        FUN_00839e20(&local_7848,local_28,&uStack_17848,param_7);
      }
      else {
        local_28[0] = local_28[0] + 1;
        if (*puStack_1c090 == 0x30) {
          *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83dd49;
          FUN_00839e20(&local_7848,local_28,&uStack_17848,param_7);
        }
        else {
          uVar9 = *puStack_1c090;
          puStack_1c090 = param_7;
          for (iStack_1c598 = uVar9 - 0x31; 0 < iStack_1c598; iStack_1c598 = iStack_1c598 + -1) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83dd7c;
            for (puStack_1c090 = (ushort *)FUN_00839620(puStack_1c090); *puStack_1c090 == 0x20;
                puStack_1c090 = puStack_1c090 + 1) {
            }
          }
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83ddbe;
          puStack_1c0d8 = (ushort *)FUN_00839620(puStack_1c090);
          if (puStack_1c090 < puStack_1c0d8) {
            uStack_1ccf8 = *puStack_1c0d8;
            *puStack_1c0d8 = 0;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83de05;
            iVar10 = FUN_00431160(&uStack_17848);
            *(int *)(puVar23 + -0x1f00) = 0x7fff - iVar10;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83de2d;
            uVar17 = FUN_00431a60(&uStack_17848);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83de47;
            FUN_00839e20(&local_7848,local_28,uVar17,puStack_1c090);
            *puStack_1c0d8 = uStack_1ccf8;
          }
          else {
            cStack_1cc20 = '\0';
          }
        }
      }
    }
    else {
      puStack_1c090 = auStack_7844 + local_28[0];
      if ((0x2f < *puStack_1c090) && (*puStack_1c090 < 0x3a)) {
        local_28[0] = local_28[0] + 1;
      }
    }
    if (cStack_1cc20 == '\0') {
      *(undefined4 *)(puVar23 + -0x1f00) = 0;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83df11;
      FUN_00839e20(&local_7848,local_28,&uStack_17848,&DAT_00d5bfc0);
    }
    goto LAB_0083ee23;
  }
  if (bVar6 == 0x42) {
LAB_0083cef8:
    puStack_1c090 = auStack_7844 + local_28[0];
    aiStack_1c118[0] = 0;
    cStack_1cc58 = '\x01';
    cStack_1cc60 = '\0';
    if ((*puStack_1c090 == 0x74) || (*puStack_1c090 == 0x54)) {
      cStack_1cc60 = '\x01';
      cStack_1cc58 = '\0';
      puStack_1c090 = auStack_7844 + (longlong)local_28[0] + 1;
      local_28[0] = local_28[0] + 1;
    }
    cStack_1cc68 = *puStack_1c090 == 0x2b;
    if ((bool)cStack_1cc68) {
      puStack_1c090 = puStack_1c090 + 1;
      local_28[0] = local_28[0] + 1;
    }
    if (*puStack_1c090 == 0x2d) {
      cStack_1cc58 = '\0';
      puStack_1c090 = puStack_1c090 + 1;
      local_28[0] = local_28[0] + 1;
    }
    bStack_1cc70 = false;
    if ((0x2f < *puStack_1c090) && (*puStack_1c090 < 0x3a)) {
      aiStack_1c118[0] = *puStack_1c090 - 0x30;
      local_28[0] = local_28[0] + 1;
      bStack_1cc70 = aiStack_1c118[0] == 0;
    }
    puStack_1c0b0 = (undefined2 *)0x0;
    if (cStack_1cc60 == '\0') {
      if (cStack_1cc80 == '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d10f;
        uVar17 = FUN_00483580(DAT_00bbb680);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d124;
        FUN_00431630(&uStack_19070,uVar17,0x3ff);
        if ((&DAT_00d61980)[DAT_00bbb680] == 2) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d14c;
          iVar10 = FUN_00431160(&uStack_19070);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d170;
          uVar17 = FUN_00431a60(&uStack_19070);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d182;
          FUN_00481cf0(DAT_00bbb680,uVar17,0x3fe - iVar10);
        }
      }
      else {
        uStack_19070 = 0;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83d193;
      FUN_00422790(&uStack_19070,0x3ff);
      if ((cStack_1cc58 == '\0') || (local_2c48[0] == 0)) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d1c2;
        FUN_00431920(&uStack_19070,u_none_00c8071c,0x3ff);
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d1dd;
        FUN_00431920(&uStack_19070,local_2c48,0x3ff);
      }
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83d03c;
      uVar17 = FUN_00483580(DAT_00bbb680 == 0);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83d051;
      FUN_00431630(&uStack_19070,uVar17,0x3ff);
      if ((&DAT_00d61980)[DAT_00bbb680 == 0] == 2) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d080;
        iVar10 = FUN_00431160(&uStack_19070);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d0a4;
        uVar17 = FUN_00431a60(&uStack_19070);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d0bd;
        FUN_00481cf0(DAT_00bbb680 == 0,uVar17,0x3fe - iVar10);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83d0ce;
      FUN_00422790(&uStack_19070,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83d0e7;
      FUN_00431920(&uStack_19070,u_none_00c8071c,0x3ff);
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83d1f5;
    FUN_00420e00(&uStack_19070,0x2f,&DAT_00c806dc);
    puStack_1c090 = &uStack_19070;
    cStack_1cc78 = '\0';
    if (cStack_1cc68 == '\0') {
      if ((uStack_19070 == 0) || (sStack_1906e != 0x3a)) {
        if ((uStack_19070 == 0x5c) && (sStack_1906e == 0x5c)) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d278;
          puStack_1c0a0 = (ushort *)FUN_00431fe0(auStack_1906a,0x5c);
          if (puStack_1c0a0 != (ushort *)0x0) {
            puStack_1c090 = puStack_1c0a0;
          }
        }
      }
      else {
        puStack_1c090 = &uStack_1906c;
      }
    }
    else if (((uStack_19070 == 0x5c) && (sStack_1906e == 0x5c)) &&
            (puStack_1c090 = &uStack_1906c, uStack_1906c == 0x5c)) {
      puStack_1c090 = auStack_1906a;
      cStack_1cc78 = '\x01';
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83d2f5;
    FUN_00422890(puStack_1c090);
    if (cStack_1cc68 == '\0') {
      for (; -1 < aiStack_1c118[0]; aiStack_1c118[0] = aiStack_1c118[0] + -1) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d3f9;
        puStack_1c0a0 = (ushort *)FUN_00431f90(puStack_1c090,0x5c);
        if (puStack_1c0a0 == (ushort *)0x0) {
          *puStack_1c090 = 0;
        }
        else {
          *puStack_1c0a0 = 0;
        }
      }
    }
    else {
      puStack_1c0a0 = puStack_1c090;
      for (; -1 < aiStack_1c118[0]; aiStack_1c118[0] = aiStack_1c118[0] + -1) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d329;
        puStack_1c0a0 = (ushort *)FUN_00431fe0(puStack_1c0a0,0x5c);
        if (puStack_1c0a0 == (ushort *)0x0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d34b;
          puStack_1c090 = (ushort *)FUN_00431a60(puStack_1c090);
          break;
        }
        puStack_1c0a0 = puStack_1c0a0 + 1;
      }
      if ((puStack_1c0a0 != (ushort *)0x0) && (puStack_1c090 < puStack_1c0a0)) {
        puVar4 = puStack_1c0a0 + -1;
        if ((bStack_1cc70 != false) &&
           ((puStack_1c090 < puVar4 && (puVar4 = puStack_1c0a0 + -2, puStack_1c0a0[-2] != 0x3a)))) {
          puVar4 = puStack_1c0a0 + -1;
        }
        puStack_1c0a0 = puVar4;
        *puStack_1c0a0 = 0;
      }
    }
    if ((uStack_1c658 == 0x62) && (cStack_1cc78 == '\0')) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83d478;
      FUN_004cc0e0(&uStack_19070,0x3f,auStack_1cbe0,8);
      if (DAT_00d5b0f0 == (code *)0x0) {
        piVar20 = &DAT_00d6a838;
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d48d;
        piVar20 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
      }
      if ((*piVar20 == 0) && (acStack_1ca96[0] != '\0')) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d4ba;
        puStack_1c0a0 = (ushort *)FUN_004208f0(puStack_1c090,0x5c);
        *puStack_1c0a0 = 0;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d4e9;
        FUN_00431a00(&uStack_19070,acStack_1ca96,0x3ff);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83d4f5;
      FUN_004ccdc0(auStack_1cbe0);
    }
    *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83d50e;
    uVar17 = FUN_004208f0(puStack_1c090,0x5c);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83d528;
    FUN_00839e20(&local_7848,local_28,&uStack_17848,uVar17);
    goto LAB_0083ee23;
  }
  if (bVar6 == 0x43) {
LAB_0083c3d9:
    cStack_1cc20 = '\0';
    puStack_1c090 = auStack_7844 + local_28[0];
    aiStack_1c118[0] = 0;
    if (*puStack_1c090 == 0x31) {
      local_28[0] = local_28[0] + 1;
      aiStack_1c118[0] = 1;
    }
    else if ((0x31 < *puStack_1c090) && (*puStack_1c090 < 0x3a)) {
      aiStack_1c118[0] = *puStack_1c090 - 0x30;
      local_28[0] = local_28[0] + 1;
    }
    if ((DAT_00bbb680 == 0) && ((aiStack_1c118[0] == 1 || (aiStack_1c118[0] == 2)))) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83c499;
      iVar10 = FUN_0047f570(0);
      if (iVar10 < 2) {
        aiStack_1c118[0] = 3 - aiStack_1c118[0];
      }
    }
    if (0 < aiStack_1c118[0]) {
      aiStack_1c118[0] = aiStack_1c118[0] + -1;
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83c4da;
    puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
    if (aiStack_1c118[0] == 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83c4fe;
      iVar10 = FUN_0047f570(DAT_00bbb680);
      if (iVar10 != 0) goto LAB_0083c5ae;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83c514;
      aiStack_1c110[0] = FUN_0047f550(DAT_00bbb680);
      *(undefined4 *)(puVar23 + -0x1ee8) = 0x3ff;
      *(undefined4 *)(puVar23 + -0x1f00) = 1;
      *(ushort **)(puVar23 + -0x1ef0) = &uStack_19070;
      *(undefined2 **)(puVar23 + -0x1ef8) = local_1448;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83c572;
      cVar5 = FUN_008396e0(DAT_00bbb680,DAT_00bbb680,aiStack_1c110[0],uStack_1c658 == 99);
      if (cVar5 != '\0') {
        cStack_1cc20 = '\x01';
        *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83c5a9;
        FUN_00839e20(&local_7848,local_28,&uStack_17848,&uStack_19070);
      }
    }
    else {
LAB_0083c5ae:
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83c5ba;
      iVar10 = FUN_0047f570(DAT_00bbb680);
      if ((longlong)iVar10 < (longlong)aiStack_1c118[0] + 1) {
        if (aiStack_1c118[0] == 1) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83c6d9;
          iVar10 = FUN_0047f570(DAT_00bbb680 == 0);
          if (0 < iVar10) {
            aiStack_1c110[0] = -1;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83c70d;
            aDStack_1c128[0] = FUN_00480620(DAT_00bbb680 == 0,1,aiStack_1c110);
            *(undefined4 *)(puVar23 + -0x1ee8) = 0x3ff;
            *(undefined4 *)(puVar23 + -0x1f00) = 1;
            *(ushort **)(puVar23 + -0x1ef0) = &uStack_19070;
            *(undefined1 **)(puVar23 + -0x1ef8) = local_1c48;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83c779;
            cVar5 = FUN_008396e0(DAT_00bbb680 == 0,DAT_00bbb680 == 0,aiStack_1c110[0],
                                 uStack_1c658 == 99);
            if (cVar5 != '\0') {
              cStack_1cc20 = '\x01';
              *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83c7b0;
              FUN_00839e20(&local_7848,local_28,&uStack_17848,&uStack_19070);
            }
            goto LAB_0083c8b4;
          }
        }
        if (aiStack_1c118[0] == 1) {
          aiStack_17870[0] = -1;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83c7da;
          iVar10 = FUN_0047f570(DAT_00bbb680);
          if (0 < iVar10) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83c7f9;
            FUN_00480620(DAT_00bbb680,1,aiStack_17870);
          }
          aiStack_1c110[0] = aiStack_17870[0];
          if (aiStack_17870[0] < 0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83c81c;
            aiStack_1c110[0] = FUN_0047f550(DAT_00bbb680);
          }
          *(undefined4 *)(puVar23 + -0x1ee8) = 0x3ff;
          *(undefined4 *)(puVar23 + -0x1f00) = 1;
          *(ushort **)(puVar23 + -0x1ef0) = &uStack_19070;
          *(undefined1 **)(puVar23 + -0x1ef8) = local_1c48;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83c881;
          cVar5 = FUN_008396e0(DAT_00bbb680,DAT_00bbb680 == 0,aiStack_1c110[0],uStack_1c658 == 99);
          if (cVar5 != '\0') {
            cStack_1cc20 = '\x01';
            *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83c8b4;
            FUN_00839e20(&local_7848,local_28,&uStack_17848,&uStack_19070);
          }
        }
      }
      else {
        aiStack_17870[aiStack_1c118[0]] = -1;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83c605;
        aDStack_1c128[0] = FUN_00480620(DAT_00bbb680,(longlong)aiStack_1c118[0] + 1,aiStack_17870);
        aiStack_1c110[0] = aiStack_17870[aiStack_1c118[0]];
        *(undefined4 *)(puVar23 + -0x1ee8) = 0x3ff;
        *(undefined4 *)(puVar23 + -0x1f00) = 1;
        *(ushort **)(puVar23 + -0x1ef0) = &uStack_19070;
        *(undefined2 **)(puVar23 + -0x1ef8) = local_1448;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83c67b;
        cVar5 = FUN_008396e0(DAT_00bbb680,DAT_00bbb680,aiStack_1c110[0],uStack_1c658 == 99);
        if (cVar5 != '\0') {
          cStack_1cc20 = '\x01';
          *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83c6b2;
          FUN_00839e20(&local_7848,local_28,&uStack_17848,&uStack_19070);
        }
      }
    }
LAB_0083c8b4:
    if (cStack_1cc20 == '\0') {
      *(undefined4 *)(puVar23 + -0x1f00) = 0;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83c8e4;
      FUN_00839e20(&local_7848,local_28,&uStack_17848,&DAT_00d5bfc0);
    }
    if (cStack_1cc28 != '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83c8fd;
      lVar24 = FUN_00420560(puStack_1c0b0);
      if (lVar24 != 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83c94d;
        FUN_00420720(puStack_1c0b0,
                     0x7fff - ((longlong)
                               (((longlong)puStack_1c0b0 - (longlong)&uStack_17848) +
                               ((longlong)puStack_1c0b0 - (longlong)&uStack_17848 >> 0x3f & 1U)) >>
                              1));
      }
    }
    goto LAB_0083ee23;
  }
  if (bVar6 == 0x44) {
LAB_0083c2c6:
    if (cStack_1c608 != '\0') {
      *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83c2f5;
      FUN_00839e20(&local_7848,local_28,&uStack_17848,local_3c48);
      goto LAB_0083ee23;
    }
    if (cStack_1ccc0 == '\0') {
      uStack_17848 = 0;
      goto LAB_0083f11b;
    }
  }
  else {
    if (bVar6 == 0x45) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83dc07;
      FUN_00431630(&uStack_19070,local_2c48,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83dc18;
      uVar17 = FUN_004208f0(&uStack_19070,0x5c);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83dc25;
      puStack_1c090 = (ushort *)FUN_00431f90(uVar17,0x2e);
      if (puStack_1c090 == (ushort *)0x0) {
        *(undefined4 *)(puVar23 + -0x1f00) = 0;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83dc90;
        FUN_00839e20(&local_7848,local_28,&uStack_17848,&DAT_00d5bfc0);
      }
      else {
        *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83dc65;
        FUN_00839e20(&local_7848,local_28,&uStack_17848,puStack_1c090 + 1);
      }
      goto LAB_0083ee23;
    }
    if ((bVar6 == 0x46) || (bVar6 == 0x4c)) goto LAB_0083c2c6;
    if (bVar6 == 0x4d) {
LAB_0083cbd3:
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83cbe6;
      aiStack_1c110[0] = FUN_0047f550(DAT_00bbb680 == 0);
      uVar17 = (&DAT_00d8f820)[DAT_00bbb680 == 0];
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83cc10;
      iVar10 = FUN_00970a80(uVar17);
      if (iVar10 == 0) {
        aiStack_1c110[0] = -1;
      }
      if (aiStack_1c110[0] == -1) {
        *(undefined4 *)(puVar23 + -0x1f00) = 0;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83cee8;
        FUN_00839e20(&local_7848,local_28,&uStack_17848,&DAT_00d5bfc0);
      }
      else {
        uVar17 = (&DAT_00d8f820)[DAT_00bbb680 == 0];
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83cc57;
        uVar17 = FUN_008e11b0(uVar17,aiStack_1c110[0]);
        if (puStack_1c0b0 == (undefined2 *)0x0) {
LAB_0083cc85:
          bStack_1cca8 = 0;
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83cc72;
          sVar8 = FUN_00421340(uStack_1c660);
          if (sVar8 != 0x54) goto LAB_0083cc85;
          bStack_1cca8 = 1;
        }
        if (uStack_1c658 == 0x6d) {
          *(undefined4 *)(puVar23 + -0x1ee8) = 0x3ff;
          *(uint *)(puVar23 + -0x1f00) = (uint)bStack_1cca8;
          *(ushort **)(puVar23 + -0x1ef0) = &uStack_19070;
          *(undefined1 **)(puVar23 + -0x1ef8) = local_1c48;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83ccf3;
          FUN_008396e0(DAT_00bbb680 == 0,DAT_00bbb680 == 0,aiStack_1c110[0],1);
        }
        else {
          *(undefined4 *)(puVar23 + -0x1ee8) = 0x3ff;
          *(uint *)(puVar23 + -0x1f00) = (uint)bStack_1cca8;
          *(ushort **)(puVar23 + -0x1ef0) = &uStack_19070;
          *(undefined1 **)(puVar23 + -0x1ef8) = local_1c48;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83cd4e;
          FUN_008396e0(DAT_00bbb680 == 0,DAT_00bbb680 == 0,aiStack_1c110[0],0);
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83cd56;
        cVar5 = FUN_0096dab0(uVar17);
        if (cVar5 != '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83cd6d;
          uVar17 = FUN_004208f0(&uStack_19070,0x5c);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83cd7c;
          iVar10 = FUN_004311b0(uVar17,&DAT_00c806bc);
          if (iVar10 == 0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83cd93;
            puVar22 = (undefined2 *)FUN_004208f0(&uStack_19070,0x5c);
            *puVar22 = 0;
          }
        }
        if (*(short *)((&DAT_00d8f820)[DAT_00bbb680 == 0] + 0x60) == 0) {
LAB_0083ce10:
          if (bStack_1cca8 != 0) {
            *puStack_1c0b0 = 0;
          }
          *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83ce4b;
          FUN_00839e20(&local_7848,local_28,&uStack_17848,&uStack_19070);
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83cdd5;
          cVar5 = FUN_00839680(DAT_00bbb680 == 0);
          if (cVar5 != '\0') goto LAB_0083ce10;
          *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83cdf4;
          uVar17 = FUN_004208f0(&uStack_19070,0x5c);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83ce0e;
          FUN_00839e20(&local_7848,local_28,&uStack_17848,uVar17);
        }
        if ((cStack_1cc28 != '\0') && (puStack_1c0b0 != (undefined2 *)0x0)) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83ce74;
          lVar24 = FUN_00420560(puStack_1c0b0);
          if (lVar24 != 0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83cec0;
            FUN_00420720(puStack_1c0b0,
                         0x7fff - ((longlong)
                                   (((longlong)puStack_1c0b0 - (longlong)&uStack_17848) +
                                   ((longlong)puStack_1c0b0 - (longlong)&uStack_17848 >> 0x3f & 1U))
                                  >> 1));
          }
        }
      }
      puStack_1c0b0 = (undefined2 *)0x0;
      goto LAB_0083ee23;
    }
    if (bVar6 == 0x4e) {
      if (puStack_1c0b0 == (undefined2 *)0x0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ca23;
        puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
      }
      *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83ca53;
      FUN_00839e20(&local_7848,local_28,&uStack_17848,local_2c48);
      if (cStack_1cc28 != '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ca68;
        lVar24 = FUN_00420560(puStack_1c0b0);
        if (lVar24 != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83cab4;
          FUN_00420720(puStack_1c0b0,
                       0x7fff - ((longlong)
                                 (((longlong)puStack_1c0b0 - (longlong)&uStack_17848) +
                                 ((longlong)puStack_1c0b0 - (longlong)&uStack_17848 >> 0x3f & 1U))
                                >> 1));
        }
      }
      puStack_1c0b0 = (undefined2 *)0x0;
      goto LAB_0083ee23;
    }
    if (bVar6 == 0x4f) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83dad9;
      FUN_00431630(&uStack_19070,local_2c48,0x3ff);
      if ((uStack_19070 == 0x5c) && (sStack_1906e != 0x5c)) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83db01;
        iVar10 = FUN_00431160(&uStack_19070);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83db1d;
        FUN_00404d50(&sStack_1906e,&uStack_19070,(longlong)iVar10 << 1);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83db2e;
      uVar17 = FUN_004208f0(&uStack_19070,0x5c);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83db3b;
      puStack_1c090 = (ushort *)FUN_00431f90(uVar17,0x2e);
      if (puStack_1c090 != (ushort *)0x0) {
        *puStack_1c090 = 0;
      }
      *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83db83;
      FUN_00839e20(&local_7848,local_28,&uStack_17848,&uStack_19070);
      goto LAB_0083ee23;
    }
    if (bVar6 == 0x50) {
      if (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x25) {
        uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d55f;
        sVar8 = FUN_00421340(uVar1);
        if (sVar8 != 0x4e) {
          uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d581;
          sVar8 = FUN_00421340(uVar1);
          if (sVar8 != 0x4d) goto LAB_0083d5a3;
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d597;
        puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
      }
      else {
LAB_0083d5a3:
        puStack_1c0b0 = (undefined2 *)0x0;
      }
      if (cStack_1cc80 == '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d5d1;
        uVar17 = FUN_00483580(DAT_00bbb680);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d5e6;
        FUN_00431630(&uStack_19070,uVar17,0x3ff);
        if ((&DAT_00d61980)[DAT_00bbb680] == 2) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d60e;
          iVar10 = FUN_00431160(&uStack_19070);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d632;
          uVar17 = FUN_00431a60(&uStack_19070);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d644;
          FUN_00481cf0(DAT_00bbb680,uVar17,0x3fe - iVar10);
        }
      }
      else {
        uStack_19070 = 0;
      }
      if (((sStack_1906e == 0x3a) && (0x2f < uStack_19070)) && (uStack_19070 < 0x3a)) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d67a;
        iVar10 = FUN_00431160(&uStack_19070);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d69a;
        FUN_00404d50(&uStack_1906c,&uStack_19070,(longlong)iVar10 * 2 + -2);
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d6ad;
        FUN_00422730(&uStack_19070,0x3ff);
      }
      *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83d6d3;
      FUN_00839e20(&local_7848,local_28,&uStack_17848,&uStack_19070);
      goto LAB_0083ee23;
    }
    if (bVar6 == 0x51) {
      cStack_1cc28 = '\0';
      goto LAB_0083ee23;
    }
    if (bVar6 == 0x51) goto LAB_0083ee23;
    if ((byte)(bVar6 + 0xae) < 2) {
LAB_0083df34:
      if ((uStack_1c658 == 0x53) || (uStack_1c658 == 0x73)) {
        bStack_1cc48 = DAT_00bbb680;
      }
      else {
        bStack_1cc48 = DAT_00bbb680 == 0;
      }
      lStack_1c160 = (&DAT_00d8f820)[bStack_1cc48];
      puStack_1c090 = auStack_7844 + local_28[0];
      if ((*puStack_1c090 < 0x30) || (0x39 < *puStack_1c090)) {
        iStack_1c580 = 0x7fffffff;
      }
      else {
        iStack_1c580 = 0;
        for (; (0x2f < *puStack_1c090 && (*puStack_1c090 < 0x3a)); puStack_1c090 = puStack_1c090 + 1
            ) {
          iStack_1c580 = iStack_1c580 * 10 + (uint)*puStack_1c090 + -0x30;
          local_28[0] = local_28[0] + 1;
        }
      }
      if (1 < iStack_1c580) {
        cStack_1cc08 = '\x01';
      }
      iStack_1c578 = 0;
      if (cStack_1ccb0 != '\0') {
LAB_0083e0a2:
        if (puStack_1c0d0 != (undefined2 *)0x0) {
          puStack_1c0c8 = puStack_1c0d0;
        }
        if (puStack_1c0c8 == (undefined2 *)0x0) {
          auStack_1a870[0] = 0;
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e0e1;
          FUN_00431630(auStack_1a870,puStack_1c0c8,0x3fe);
          *puStack_1c0c8 = 0;
        }
        cStack_1ccc8 = '\0';
        iStack_1c120 = local_28[0];
        if ((*puStack_1c090 == 0x3a) && (puStack_1c090[1] == 0x7e)) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e13f;
          puStack_1c0a0 = (ushort *)FUN_00839db0(puStack_1c090 + 2);
          if (*puStack_1c0a0 == 0x7e) {
            puStack_1c0a0 = puStack_1c0a0 + 1;
          }
          local_28[0] = local_28[0] +
                        (int)((longlong)
                              (((longlong)puStack_1c0a0 - (longlong)puStack_1c090) +
                              ((longlong)puStack_1c0a0 - (longlong)puStack_1c090 >> 0x3f & 1U)) >> 1
                             );
          puStack_1c090 = puStack_1c0a0;
        }
        puStack_1c0e8 = (ushort *)0x0;
        lStack_1c0f0 = 0;
        iStack_1c150 = 0;
        iStack_1c5c0 = -1;
        if (uStack_17848 != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e1db;
          iVar10 = FUN_00431160(&uStack_17848);
          if (*(short *)((longlong)aiStack_17870 + ((longlong)iVar10 + -1) * 2 + 0x28) != 0x22)
          goto LAB_0083e555;
          if (*puStack_1c090 != 0x22) {
            for (puStack_1c0a0 = puStack_1c090; (*puStack_1c0a0 != 0 && (*puStack_1c0a0 != 0x22));
                puStack_1c0a0 = puStack_1c0a0 + 1) {
            }
            if (*puStack_1c0a0 == 0x22) {
              iStack_1c150 = (int)((longlong)
                                   (((longlong)puStack_1c0a0 - (longlong)puStack_1c090) +
                                   ((longlong)puStack_1c0a0 - (longlong)puStack_1c090 >> 0x3f & 1U))
                                  >> 1);
              local_28[0] = local_28[0] + iStack_1c150;
              puStack_1c0e8 = puStack_1c090;
              puStack_1c090 = puStack_1c0a0;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83e2c0;
              FUN_00412e60(&lStack_1c0f0,0x800);
              iStack_1c5c8 = 0;
              do {
                if ((iStack_1c150 < 1) || (0x3fd < iStack_1c5c8)) goto LAB_0083e502;
                if ((*puStack_1c0e8 == 0x25) && (1 < iStack_1c150)) {
                  puVar4 = puStack_1c0e8 + 1;
                  iVar10 = iStack_1c150 + -1;
                  if (*puVar4 == 0x45) {
                    iStack_1c5c0 = iStack_1c5c8;
                    iStack_1c150 = iStack_1c150 + -2;
                    puStack_1c0e8 = puStack_1c0e8 + 2;
                  }
                  else {
                    iStack_1c150 = iVar10;
                    puStack_1c0e8 = puVar4;
                    if (*puVar4 == 0x7c) {
                      for (iStack_1c5d0 = 1; iStack_1c5d0 < iVar10; iStack_1c5d0 = iStack_1c5d0 + 1)
                      {
                        if (puVar4[iStack_1c5d0] == 0x7c) {
                          puVar4[iStack_1c5d0] = 0;
                          *(undefined2 *)(lStack_1c0f0 + (longlong)iStack_1c5c8 * 2) = 0;
                          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e3b2;
                          puStack_1c0a0 = (ushort *)FUN_00431a60(lStack_1c0f0);
                          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e3d5;
                          FUN_00431920(lStack_1c0f0,&DAT_00c8072c,0x3ff);
                          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e3f2;
                          FUN_00431920(lStack_1c0f0,puStack_1c0e8 + 1,0x3ff);
                          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e40b;
                          FUN_00431920(lStack_1c0f0,&DAT_00c8072c,0x3ff);
                          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e41c;
                          FUN_0041fd00(puStack_1c0a0,0x3ff);
                          puStack_1c0e8[iStack_1c5d0] = 0x7c;
                          puStack_1c0e8 = puStack_1c0e8 + (longlong)iStack_1c5d0 + 1;
                          iStack_1c150 = iStack_1c150 - (iStack_1c5d0 + 1);
                          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e46e;
                          iStack_1c5c8 = FUN_00431160(lStack_1c0f0);
                          break;
                        }
                      }
                    }
                    else {
                      *(undefined2 *)(lStack_1c0f0 + (longlong)iStack_1c5c8 * 2) = 0x25;
                      iStack_1c5c8 = iStack_1c5c8 + 1;
                    }
                  }
                }
                else {
                  *(ushort *)(lStack_1c0f0 + (longlong)iStack_1c5c8 * 2) = *puStack_1c0e8;
                  iStack_1c5c8 = iStack_1c5c8 + 1;
                  iStack_1c150 = iStack_1c150 + -1;
                  puStack_1c0e8 = puStack_1c0e8 + 1;
                }
              } while( true );
            }
          }
          goto LAB_0083e519;
        }
        goto LAB_0083e555;
      }
      uVar17 = (&DAT_00d8f820)[bStack_1cc48];
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83e08e;
      iVar10 = FUN_00972590((longlong)local_10,bStack_1cc48,uVar17);
      if ((-1 < iVar10) || (cStack_1ccb8 != '\0')) goto LAB_0083e0a2;
      if (puStack_1c0c8 == (undefined2 *)0x0) {
LAB_0083ec84:
        *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ecaa;
        FUN_00839e20(&local_7848,local_28,&uStack_17848,&DAT_00d5bfc0);
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ebdf;
        lVar24 = FUN_00420560(puStack_1c0c8);
        if (lVar24 == 0) goto LAB_0083ec84;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ec04;
        FUN_00431630(auStack_18070,puStack_1c0c8,0x3fe);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ec15;
        FUN_00422790(auStack_18070,0x3ff);
        *puStack_1c0c8 = 0;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ec2d;
        puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
        *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83ec5d;
        FUN_00839e20(&local_7848,local_28,&uStack_17848,auStack_18070);
        if (cStack_1cc28 != '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83ec77;
          FUN_00420720(puStack_1c0b0,0x3ff);
        }
        puStack_1c0b0 = (undefined2 *)0x0;
      }
      goto LAB_0083ecaa;
    }
    if (bVar6 == 0x54) {
      if (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x25) {
        uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d8eb;
        sVar8 = FUN_00421340(uVar1);
        if (sVar8 != 0x4e) {
          uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83d90d;
          sVar8 = FUN_00421340(uVar1);
          if (sVar8 != 0x4d) goto LAB_0083d92f;
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d923;
        puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
      }
      else {
LAB_0083d92f:
        puStack_1c0b0 = (undefined2 *)0x0;
      }
      if (cStack_1cc18 == '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d980;
        uVar17 = FUN_00483bf0(DAT_00bbb680 == 0);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d995;
        FUN_00431630(&uStack_19070,uVar17,0x3ff);
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d956;
        uVar17 = FUN_00483580(DAT_00bbb680 == 0);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d96b;
        FUN_00431630(&uStack_19070,uVar17,0x3ff);
      }
      if ((&DAT_00d61980)[DAT_00bbb680 == 0] == 2) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d9c4;
        iVar10 = FUN_00431160(&uStack_19070);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83d9e8;
        uVar17 = FUN_00431a60(&uStack_19070);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83da01;
        FUN_00481cf0(DAT_00bbb680 == 0,uVar17,0x3ff - iVar10);
      }
      if (((sStack_1906e == 0x3a) && (0x2f < uStack_19070)) && (uStack_19070 < 0x3a)) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83da37;
        iVar10 = FUN_00431160(&uStack_19070);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83da57;
        FUN_00404d50(&uStack_1906c,&uStack_19070,(longlong)iVar10 * 2 + -2);
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83da6a;
        FUN_00422730(&uStack_19070,0x3ff);
      }
      *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83da90;
      FUN_00839e20(&local_7848,local_28,&uStack_17848,&uStack_19070);
    }
    else if (bVar6 == 0x55) {
LAB_0083c316:
      if ((cStack_1c608 != '\0') &&
         ((*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x4c ||
          (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x46)))) {
        local_28[0] = local_28[0] + 1;
        *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83c37c;
        FUN_00839e20(&local_7848,local_28,&uStack_17848,local_3c48);
        goto LAB_0083ee23;
      }
      if (cStack_1ccc0 == '\0') {
        uStack_17848 = 0;
        goto LAB_0083f11b;
      }
      if ((*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x4c) ||
         (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x46)) {
        local_28[0] = local_28[0] + 1;
      }
    }
    else if (bVar6 == 0x56) {
LAB_0083cac4:
      uStack_19070 = 0;
      if (uStack_1c658 == 0x56) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83cae7;
        uVar17 = FUN_00483580(DAT_00bbb680);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83cafc;
        FUN_00431920(&uStack_19070,uVar17,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83cb0d;
        FUN_00422730(&uStack_19070,0x3ff);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83cb26;
      FUN_00431920(&uStack_19070,local_4448,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83cb32;
      puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
      *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83cb62;
      FUN_00839e20(&local_7848,local_28,&uStack_17848,&uStack_19070);
      if (cStack_1cc28 != '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83cb77;
        lVar24 = FUN_00420560(puStack_1c0b0);
        if (lVar24 != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83cbc3;
          FUN_00420720(puStack_1c0b0,
                       0x7fff - ((longlong)
                                 (((longlong)puStack_1c0b0 - (longlong)&uStack_17848) +
                                 ((longlong)puStack_1c0b0 - (longlong)&uStack_17848 >> 0x3f & 1U))
                                >> 1));
        }
      }
      puStack_1c0b0 = (undefined2 *)0x0;
    }
    else {
      if (bVar6 == 0x57) goto LAB_0083c316;
      if (bVar6 == 0x58) {
        cStack_1cc40 = DAT_00bbb680 == 0;
      }
      else if ((bVar6 != 0x58) && (1 < (byte)(bVar6 + 0xa7))) {
        if (bVar6 == 0x62) goto LAB_0083cef8;
        if (bVar6 == 99) goto LAB_0083c3d9;
        if (bVar6 != 100) {
          if (bVar6 == 0x65) {
            if (sStack_1c070 == 0) {
              *(undefined4 *)(puVar23 + -0x1f00) = 0;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83dbe9;
              FUN_00839e20(&local_7848,local_28,&uStack_17848,&DAT_00d5bfc0);
            }
            else {
              *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83dbbe;
              FUN_00839e20(&local_7848,local_28,&uStack_17848,auStack_1c06e);
            }
            goto LAB_0083ee23;
          }
          if ((bVar6 != 0x66) && (bVar6 != 0x6c)) {
            if (bVar6 == 0x6d) goto LAB_0083cbd3;
            if (bVar6 == 0x6e) {
              if (puStack_1c0b0 == (undefined2 *)0x0) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83c96a;
                puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
              }
              *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83c99a;
              FUN_00839e20(&local_7848,local_28,&uStack_17848,auStack_1b870);
              if (cStack_1cc28 != '\0') {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83c9af;
                lVar24 = FUN_00420560(puStack_1c0b0);
                if (lVar24 != 0) {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83c9fb;
                  FUN_00420720(puStack_1c0b0,
                               0x7fff - ((longlong)
                                         (((longlong)puStack_1c0b0 - (longlong)&uStack_17848) +
                                         ((longlong)puStack_1c0b0 - (longlong)&uStack_17848 >> 0x3f
                                         & 1U)) >> 1));
                }
              }
              puStack_1c0b0 = (undefined2 *)0x0;
            }
            else if (bVar6 == 0x6f) {
              *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83dabb;
              FUN_00839e20(&local_7848,local_28,&uStack_17848,local_c48);
            }
            else if (bVar6 == 0x70) {
              if (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x25) {
                uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83d70a;
                sVar8 = FUN_00421340(uVar1);
                if (sVar8 != 0x4e) {
                  uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83d72c;
                  sVar8 = FUN_00421340(uVar1);
                  if (sVar8 != 0x4d) goto LAB_0083d74e;
                }
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83d742;
                puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
              }
              else {
LAB_0083d74e:
                puStack_1c0b0 = (undefined2 *)0x0;
              }
              if (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x25) {
                uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83d78b;
                sVar8 = FUN_00421340(uVar1);
                if (sVar8 != 0x53) {
                  uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83d7ad;
                  sVar8 = FUN_00421340(uVar1);
                  if (sVar8 != 0x52) goto LAB_0083d7e2;
                }
                *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83d7dd;
                FUN_00839e20(&local_7848,local_28,&uStack_17848,local_6448);
              }
              else {
LAB_0083d7e2:
                *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83d808;
                FUN_00839e20(&local_7848,local_28,&uStack_17848,local_1448);
              }
            }
            else if (1 < (byte)(bVar6 + 0x90)) {
              if ((byte)(bVar6 + 0x8e) < 2) goto LAB_0083df34;
              if (bVar6 == 0x74) {
                if (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x25) {
                  uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83d83f;
                  sVar8 = FUN_00421340(uVar1);
                  if (sVar8 != 0x4e) {
                    uVar1 = *(undefined2 *)(auStack_7846 + ((longlong)local_28[0] + 3) * 2 + -2);
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83d861;
                    sVar8 = FUN_00421340(uVar1);
                    if (sVar8 != 0x4d) goto LAB_0083d883;
                  }
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83d877;
                  puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
                }
                else {
LAB_0083d883:
                  puStack_1c0b0 = (undefined2 *)0x0;
                }
                *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83d8b4;
                FUN_00839e20(&local_7848,local_28,&uStack_17848,local_1c48);
              }
              else {
                if (bVar6 == 0x76) goto LAB_0083cac4;
                if (bVar6 == 0x78) {
                  cStack_1cc40 = '\0';
                }
                else if (bVar6 == 0x7c) {
                  puStack_1c090 = auStack_7844 + local_28[0];
                  for (aiStack_1c118[0] = 0;
                      (puStack_1c090[aiStack_1c118[0]] != 0 &&
                      (puStack_1c090[aiStack_1c118[0]] != 0x7c));
                      aiStack_1c118[0] = aiStack_1c118[0] + 1) {
                  }
                  if (puStack_1c090[aiStack_1c118[0]] == 0x7c) {
                    puStack_1c090[aiStack_1c118[0]] = 0;
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ed6f;
                    puStack_1c0a0 = (ushort *)FUN_00431a60(&uStack_17848);
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ed85;
                    aiStack_1c110[0] = FUN_00431160(&uStack_17848);
                    aiStack_1c110[0] = 0x7fff - aiStack_1c110[0];
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83edb9;
                    FUN_00431920(&uStack_17848,&DAT_00c8072c,0x7fff);
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83edd2;
                    FUN_00431920(&uStack_17848,puStack_1c090,0x7fff);
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83edeb;
                    FUN_00431920(&uStack_17848,&DAT_00c8072c,0x7fff);
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83edfd;
                    FUN_0041fd00(puStack_1c0a0,aiStack_1c110[0]);
                    puStack_1c090[aiStack_1c118[0]] = 0x7c;
                    local_28[0] = local_28[0] + aiStack_1c118[0] + 1;
                  }
                }
              }
            }
            goto LAB_0083ee23;
          }
        }
        goto LAB_0083c2c6;
      }
    }
  }
  goto LAB_0083ee23;
LAB_0083e502:
  *(undefined2 *)(lStack_1c0f0 + (longlong)iStack_1c5c8 * 2) = 0;
LAB_0083e519:
  if (*puStack_1c090 == 0x22) {
    cStack_1ccc8 = '\x01';
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83e53d;
    iVar10 = FUN_00431160(&uStack_17848);
    *(undefined2 *)((longlong)aiStack_17870 + ((longlong)iVar10 + -1) * 2 + 0x28) = 0;
    local_28[0] = local_28[0] + 1;
  }
LAB_0083e555:
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83e561;
  iVar10 = FUN_00970a80(lStack_1c160);
  aiStack_1c110[0] = 0;
  if (-1 < iVar10 + -1) {
    aiStack_1c110[0] = -1;
    do {
      aiStack_1c110[0] = aiStack_1c110[0] + 1;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83e5a0;
      iVar11 = FUN_00480880(bStack_1cc48,aiStack_1c110[0]);
      if (0 < iVar11) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83e5bd;
        uVar17 = FUN_008e11b0(lStack_1c160,aiStack_1c110[0]);
        if ((uStack_1c658 == 0x73) || (uStack_1c658 == 0x72)) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e5f5;
          FUN_0096d830(uVar17,local_6848,1);
          if (local_6848[0] == '\0') {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e60f;
            uVar18 = FUN_00483580(bStack_1cc48);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e624;
            FUN_00431630(&uStack_19070,uVar18,0x3ff);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e635;
            iStack_1c5e8 = FUN_0042b430(&uStack_19070,0x5c);
            *(undefined4 *)(puVar23 + -0x1ee8) = 0x3ff;
            *(undefined4 *)(puVar23 + -0x1f00) = 1;
            *(ushort **)(puVar23 + -0x1ef0) = auStack_18070;
            *(ushort **)(puVar23 + -0x1ef8) = &uStack_19070;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e685;
            FUN_008396e0(bStack_1cc48,bStack_1cc48,aiStack_1c110[0],1);
            puStack_1c090 = auStack_18070;
            while ((*puStack_1c090 != 0 && (0 < iStack_1c5e8))) {
              if (*puStack_1c090 == 0x5c) {
                iStack_1c5e8 = iStack_1c5e8 + -1;
              }
              puStack_1c090 = puStack_1c090 + 1;
            }
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e6ea;
            FUN_00431630(&uStack_19070,puStack_1c090,0x3ff);
          }
          else {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e708;
            FUN_004308a0(&uStack_19070,local_6848,0x3ff);
          }
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e71f;
          FUN_0096d630(uVar17,&uStack_19070,0x3ff);
          if ((uStack_19070 == 0x5c) && (sStack_1906e != 0x5c)) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e747;
            iVar11 = FUN_00431160(&uStack_19070);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e763;
            FUN_00404d50(&sStack_1906e,&uStack_19070,(longlong)iVar11 << 1);
          }
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83e776;
        iVar11 = FUN_004311b0(&uStack_19070,&DAT_00c806bc);
        if (iVar11 != 0) {
          if (*(short *)(lStack_1c160 + 0x60) != 0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e79d;
            cVar5 = FUN_00839680(DAT_00bbb680);
            if (cVar5 == '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83e7b4;
              uVar18 = FUN_004208f0(&uStack_19070,0x5c);
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83e7c9;
              FUN_00431630(auStack_18070,uVar18,0x3ff);
            }
            else {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83e7e4;
              FUN_00431630(auStack_18070,&uStack_19070,0x3ff);
            }
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e7fd;
            FUN_00431630(&uStack_19070,auStack_18070,0x3ff);
            auStack_18070[0] = 0;
          }
          if (0 < iStack_1c578) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e82a;
            FUN_00431920(&uStack_17848,&DAT_00c8073c,0x7fff);
          }
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e836;
          iVar11 = FUN_00431160(auStack_1a870);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e847;
          iVar12 = FUN_00431160(&uStack_19070);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e85b;
          iVar13 = FUN_00431160(&uStack_17848);
          if (0x7fff < (longlong)iVar11 + (longlong)iVar12 + (longlong)iVar13 + 2 +
                       (longlong)iStack_1c150) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e884;
            uVar17 = FUN_00845aa0(0x73);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e89d;
            FUN_00437690((longlong)local_10,uVar17,PTR_u_Total_Commander_00bb5e00,0x10);
            if (cStack_1c608 != '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83e8b7;
              FUN_004cddf0(local_3c48,0);
            }
            if (cStack_1ccb0 == '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83e8d5;
              FUN_009726f0((longlong)local_10,bStack_1cc48);
            }
            goto LAB_0084383e;
          }
          aiStack_1c118[0] = iStack_1c120;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e8f2;
          puStack_1c0b0 = (undefined2 *)FUN_00431a60(&uStack_17848);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e915;
          FUN_00431920(&uStack_17848,auStack_1a870,0x7fff);
          *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83e93e;
          FUN_00839e20(&local_7848,aiStack_1c118,&uStack_17848,&uStack_19070);
          if (lStack_1c0f0 != 0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e95f;
            uVar18 = FUN_004208f0(puStack_1c0b0,0x2f);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e96c;
            uVar18 = FUN_004208f0(uVar18,0x5c);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e979;
            puStack_1c0f8 = (undefined2 *)FUN_00431f90(uVar18,0x2e);
            if (iStack_1c5c0 != -1) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83e996;
              cVar5 = FUN_0096dab0(uVar17);
              if ((cVar5 == '\0') && (puStack_1c0f8 != (undefined2 *)0x0)) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83ea05;
                FUN_00431630(&uStack_19070,puStack_1c0f8,0x3ff);
                *puStack_1c0f8 = 0;
                if (0 < iStack_1c5c0) {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83ea28;
                  iVar11 = FUN_00431160(&uStack_17848);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83ea48;
                  uVar14 = FUN_00422a70(iStack_1c5c0,0x7fff - (longlong)iVar11);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83ea56;
                  uVar17 = FUN_00431a60(&uStack_17848);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83ea68;
                  FUN_00431920(uVar17,lStack_1c0f0,uVar14);
                }
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83ea74;
                iVar11 = FUN_00431160(&uStack_17848);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83ea95;
                uVar17 = FUN_00431a60(&uStack_17848);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83eaa7;
                FUN_00431920(uVar17,&uStack_19070,0x7fff - iVar11);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83eab3;
                iVar11 = FUN_00431160(&uStack_17848);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83ead4;
                uVar17 = FUN_00431a60(&uStack_17848);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83eaf3;
                FUN_00431920(uVar17,(longlong)iStack_1c5c0 * 2 + lStack_1c0f0,0x7fff - iVar11);
                goto LAB_0083eaf3;
              }
            }
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e9b4;
            iVar11 = FUN_00431160(&uStack_17848);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e9d5;
            uVar17 = FUN_00431a60(&uStack_17848);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83e9e7;
            FUN_00431630(uVar17,lStack_1c0f0,0x7fff - iVar11);
          }
LAB_0083eaf3:
          if (cStack_1ccc8 == '\0') {
            if (cStack_1cc28 != '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83eb11;
              lVar24 = FUN_00420560(puStack_1c0b0);
              if (lVar24 != 0) goto LAB_0083eb19;
            }
          }
          else {
LAB_0083eb19:
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83eb5d;
            FUN_00420720(puStack_1c0b0,
                         0x7fff - ((longlong)
                                   (((longlong)puStack_1c0b0 - (longlong)&uStack_17848) +
                                   ((longlong)puStack_1c0b0 - (longlong)&uStack_17848 >> 0x3f & 1U))
                                  >> 1));
          }
          puStack_1c0b0 = (undefined2 *)0x0;
          iStack_1c578 = iStack_1c578 + 1;
          if (iStack_1c580 <= iStack_1c578) break;
        }
      }
    } while (aiStack_1c110[0] < iVar10 + -1);
  }
  if (lStack_1c0f0 != 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83eba0;
    FUN_00412ef0(lStack_1c0f0);
  }
  if (cStack_1ccb0 == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ebbe;
    FUN_009726f0((longlong)local_10,bStack_1cc48);
  }
LAB_0083ecaa:
  puStack_1c0c8 = (undefined2 *)0x0;
LAB_0083ee23:
  if ((((uStack_1c658 == 0x70) || (uStack_1c658 == 0x50)) &&
      (*(short *)((&DAT_00d8f820)[DAT_00bbb680] + 0x60) != 0)) &&
     (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) != 0x25)) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ee89;
    uVar17 = FUN_00483580(DAT_00bbb680);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ee91;
    iVar10 = FUN_00431160(uVar17);
    if ((longlong)iVar10 != (ulonglong)*(ushort *)((&DAT_00d8f820)[DAT_00bbb680] + 0x60) + 1)
    goto LAB_0083eebc;
  }
  else {
LAB_0083eebc:
    if (((uStack_1c658 != 0x74) && (uStack_1c658 != 0x54)) ||
       ((*(short *)((&DAT_00d8f820)[DAT_00bbb680 == 0] + 0x60) == 0 ||
        (*(short *)(auStack_7846 + ((longlong)local_28[0] + 2) * 2 + -2) == 0x25))))
    goto LAB_0083ef72;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ef30;
    uVar17 = FUN_00483580(DAT_00bbb680 == 0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ef38;
    iVar10 = FUN_00431160(uVar17);
    if ((longlong)iVar10 != (ulonglong)*(ushort *)((&DAT_00d8f820)[DAT_00bbb680 == 0] + 0x60) + 1)
    goto LAB_0083ef72;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83ef72;
  FUN_00422890(&uStack_17848);
LAB_0083ef72:
  local_28[0] = local_28[0] + 1;
LAB_0083f101:
  local_28[0] = local_28[0] + 1;
  goto LAB_0083f104;
LAB_0083f11b:
  local_28[0] = 1;
  if (uStack_17848 == 0x3f) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f140;
    iVar10 = FUN_00431160(&uStack_17848);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f160;
    FUN_00404d50(auStack_17846,&uStack_17848,(longlong)iVar10 * 2 + 2);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f16a;
    uVar17 = FUN_00845aa0(3);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f17f;
    FUN_00431630(auStack_1b070,uVar17,0x3ff);
    *(undefined4 *)(puVar23 + -0x1f00) = 0x7fff;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f1a5;
    local_28[0] = FUN_0051f000((longlong)local_10,PTR_u_Total_Commander_00bb5e00,auStack_1b070,
                               &uStack_17848);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f1b6;
    FUN_004d10c0(&DAT_00c804e0);
  }
  if (local_28[0] != 1) {
    if (cStack_1c608 != '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x84383e;
      FUN_004cddf0(local_3c48,0);
    }
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83f1db;
  iVar10 = FUN_004222f0(&uStack_19870,&DAT_00c80514,3);
  if (iVar10 == 0) {
LAB_0083f2a8:
    if (local_20 == (LPCSTR)0x0) {
      puStack_1c090 = (ushort *)0x0;
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f2d4;
      FUN_004308a0(auStack_1b070,local_20,0x3ff);
      puStack_1c090 = auStack_1b070;
    }
    *(undefined4 *)(puVar23 + -0x1ef8) = 0;
    *(undefined4 *)(puVar23 + -0x1f00) = 1;
    *(ushort **)(puVar23 + -0x1ef0) = puStack_1c090;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f31a;
    cVar5 = FUN_00843e30(local_10,&uStack_19870,&uStack_17848,0);
    if (cVar5 != '\0') goto LAB_0084383e;
  }
  else {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f1fe;
    iVar10 = FUN_004222f0(&uStack_19870,&DAT_00c80504,3);
    if ((iVar10 == 0) || (aDStack_1c128[0] == 0)) goto LAB_0083f2a8;
    if ((0x2f < uStack_19870) && (uStack_19870 < 0x3a)) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f243;
      lVar24 = FUN_00431fe0(&uStack_19870,0x2c);
      if (lVar24 != 0) goto LAB_0083f2a8;
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f264;
    iVar10 = FUN_004222f0(&uStack_19870,u_cd___00c804f4,4);
    if (iVar10 == 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f281;
      lVar24 = FUN_00432130(&uStack_19870,u___cm__00c80584);
      if (lVar24 == 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f29c;
        lVar24 = FUN_00432130(&uStack_19870,u___em__00c80594);
        if (lVar24 == 0) goto LAB_0083f324;
      }
      goto LAB_0083f2a8;
    }
  }
LAB_0083f324:
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83f32e;
  SetErrorMode(0x8001);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83f333;
  _DAT_00bbc6f0 = GetTickCount();
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83f354;
  FUN_00431630(auStack_1a070,&uStack_19870,0x3ff);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83f365;
  lVar24 = FUN_00431fe0(auStack_1a070,0x20);
  if ((lVar24 == 0) && (uStack_17848 != 0)) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f392;
    FUN_00431920(auStack_1a070,&DAT_00c8073c,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f3ab;
    FUN_00431920(auStack_1a070,&uStack_17848,0x3ff);
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x83f3b7;
  sVar8 = FUN_00421340(uStack_19870);
  if (sVar8 == 0x43) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x83f3d1;
    sVar8 = FUN_00421340(uStack_1986e);
    if ((sVar8 == 0x44) && ((sStack_1986c == 0x20 || (sStack_1986c == 0)))) {
      if (sStack_1986c == 0) {
        auStack_1986a[0] = 0;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f427;
      FUN_00436570(auStack_1986a,0x3ff);
      if (param_6 != '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f441;
        FUN_00421900(auStack_1986a);
        *(undefined4 *)(puVar23 + -0x1ef8) = 0xffffffff;
        *(undefined4 *)(puVar23 + -0x1f00) = 1;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f47c;
        FUN_00805700(DAT_00bbb680,auStack_1986a,0,0);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f486;
        uVar17 = FUN_00845ca0(0x423);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f49c;
        FUN_00482c10(local_238,uVar17,(longlong)DAT_00bbc6d0);
        if (local_20 == (LPCSTR)0x0) {
          local_2448 = 0;
        }
        else {
          *(undefined4 *)(puVar23 + -0x1f00) = 0x3ff;
          *(CHAR **)(puVar23 + -0x1ef8) = local_130;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83f4e2;
          FUN_00485dc0(local_20,local_238,PTR_DAT_00bb5ff0,&local_2448);
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f4f3;
        FUN_0041fd00(&local_2448,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f50c;
        iVar10 = FUN_004222f0(&local_2448,&DAT_00c8074c,3);
        if (iVar10 == 0) {
          puStack_1c090 = local_2442;
        }
        else {
          puStack_1c090 = &local_2448;
        }
        if (*puStack_1c090 != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83f54f;
          FUN_00421900(puStack_1c090);
          uStack_1cc30 = DAT_00d61240;
          DAT_00d61240 = 0;
          *(undefined4 *)(puVar23 + -0x1ef8) = 0xffffffff;
          *(undefined4 *)(puVar23 + -0x1f00) = 1;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83f5a0;
          FUN_00805700(DAT_00bbb680 == 0,puStack_1c090,0,0);
          DAT_00d61240 = uStack_1cc30;
        }
        if (cStack_1c608 != '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83f5ca;
          FUN_004cddf0(local_3c48,0);
        }
        goto LAB_0084383e;
      }
      bStack_1c5f8 = DAT_00bbb680;
      if ((&DAT_00d61980)[DAT_00bbb680] == 2) {
        bStack_1c5f8 = DAT_00bbb680 == 0;
      }
      if ((&DAT_00d61980)[bStack_1c5f8] == 2) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x840461;
        MessageBeep(0);
        goto LAB_0084383e;
      }
      if (((&DAT_00d609c0)[bStack_1c5f8] != '\0') && ((&DAT_00d61990)[bStack_1c5f8] == '\0')) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f663;
        iVar10 = FUN_0041c760(bStack_1c5f8 == 0);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f689;
        FUN_00469a90((longlong)local_10,0x433,(longlong)iVar10 * 100 + 0x65,0);
      }
      if (uStack_17848 != 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f6ae;
        FUN_00431920(&uStack_19870,&DAT_00c8073c,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f6c7;
        FUN_00431920(&uStack_19870,&uStack_17848,0x3ff);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f6d7;
      FUN_00421900(auStack_1986a);
      cStack_1c600 = '\x01';
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f6fb;
      iVar10 = FUN_004222f0(auStack_1986a,PTR_u_ftp____00bb6810,6);
      if (iVar10 == 0) {
LAB_0083f791:
        cStack_1cc88 = '\x01';
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f722;
        iVar10 = FUN_004222f0(auStack_1986a,PTR_u_port____00bb68d0,7);
        if (iVar10 == 0) goto LAB_0083f791;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f745;
        iVar10 = FUN_004222f0(auStack_1986a,PTR_u_ftps____00bb6830,7);
        if (iVar10 == 0) goto LAB_0083f791;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f768;
        iVar10 = FUN_004222f0(auStack_1986a,PTR_u_ftpes____00bb6850,8);
        if (iVar10 == 0) goto LAB_0083f791;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f78b;
        iVar10 = FUN_004222f0(auStack_1986a,PTR_u_ftpis____00bb6870,8);
        if (iVar10 == 0) goto LAB_0083f791;
        cStack_1cc88 = '\0';
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f7b6;
      puStack_1c098 = (ushort *)FUN_00431fe0(auStack_1986a,0x2a);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f7d5;
      puStack_1c090 = (ushort *)FUN_004208f0(auStack_1986a,0x5c);
      if (cStack_1cc88 != '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f7fd;
        puStack_1c090 = (ushort *)FUN_004208f0(auStack_1986a,0x2f);
      }
      if ((puStack_1c098 != (ushort *)0x0) && (puStack_1c098 < puStack_1c090)) {
        for (; (auStack_1986a < puStack_1c098 &&
               ((*puStack_1c098 != 0x5c && (*puStack_1c098 != 0x2f))));
            puStack_1c098 = puStack_1c098 + -1) {
        }
        if ((*puStack_1c098 == 0x5c) || (*puStack_1c098 == 0x2f)) {
          puStack_1c098 = puStack_1c098 + 1;
        }
        puStack_1c090 = puStack_1c098;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x83f8b7;
      lVar24 = FUN_00431fe0(puStack_1c090,0x2a);
      if (lVar24 == 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f8d0;
        lVar24 = FUN_00431fe0(puStack_1c090,0x3f);
        if ((lVar24 != 0) || (*puStack_1c090 == 0x3e)) goto LAB_0083f8ed;
      }
      else {
LAB_0083f8ed:
        uVar17 = (&DAT_00d619a0)[bStack_1c5f8];
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f915;
        FUN_00431630(uVar17,puStack_1c090,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83f928;
        iVar10 = FUN_004311b0(puStack_1c090,PTR_DAT_00bb5fc0);
        if (iVar10 == 0) {
          (&DAT_00d60810)[bStack_1c5f8] = 1;
          *(uint *)(puVar23 + -0x1f00) = (uint)(bStack_1c5f8 == 0);
          uVar17 = *(undefined8 *)(DAT_00d82140 + 0x608);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83f976;
          FUN_0048c730(uVar17,0x6f,0x71,0x70);
        }
        else {
          (&DAT_00d60810)[bStack_1c5f8] = 2;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83f9a0;
          iVar10 = FUN_0041c760(bStack_1c5f8 == 0);
          uVar17 = *(undefined8 *)(DAT_00d82140 + 0x608);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83f9c7;
          FUN_0048e860(uVar17,(longlong)iVar10 * 100 + 0x71,puStack_1c090);
          *(uint *)(puVar23 + -0x1f00) = (uint)(bStack_1c5f8 == 0);
          uVar17 = *(undefined8 *)(DAT_00d82140 + 0x608);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83f9fd;
          FUN_0048c730(uVar17,0x6f,0x71,0x71);
          uVar17 = (&DAT_00d61a50)[bStack_1c5f8];
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83fa1f;
          FUN_00431580(uVar17,puStack_1c090);
          if (bStack_1c5f8 == 0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83fa5e;
            FUN_00487980(PTR_s_right_00bb6bd0,PTR_s_userspec_00bb6bf0,puStack_1c090);
          }
          else {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83fa42;
            FUN_00487980(PTR_DAT_00bb6bc0,PTR_s_userspec_00bb6bf0,puStack_1c090);
          }
        }
        if (auStack_1986a == puStack_1c090) {
          iVar10 = (&DAT_00bb9b90)[bStack_1c5f8];
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83faa0;
          FUN_00469a90((longlong)local_10,0x403,(longlong)iVar10,0);
        }
        *puStack_1c090 = 0;
      }
      if (cStack_1cc88 == '\0') {
        if (auStack_1986a[0] != 0) {
          puStack_1c0c0 = auStack_1986a;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83fb62;
          puStack_1c0b8 = puStack_1c0c0;
          lVar24 = FUN_00431fe0(puStack_1c0c0,0x2f);
          if (lVar24 != 0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83fb73;
            cVar5 = FUN_0048f7e0();
            if (cVar5 != '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83fb85;
              cVar5 = FUN_0041ccd0(puStack_1c0b8);
              if (cVar5 == '\0') {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83fb97;
                cVar5 = FUN_0041cd30(puStack_1c0b8);
                if (cVar5 == '\0') {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83fbb0;
                  cVar5 = FUN_006b52c0(puStack_1c0b8,DAT_00bbb680);
                  if (cVar5 != '\0') {
                    iVar10 = (&DAT_00bb9b90)[DAT_00bbb680];
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83fbe8;
                    FUN_00469760((longlong)local_10,0x403,(longlong)iVar10,0);
                  }
                  goto LAB_0084008a;
                }
              }
            }
          }
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83fbfe;
          puStack_1c090 = (ushort *)FUN_00431f90(puStack_1c0b8,0x2e);
          if (puStack_1c090 == (ushort *)0x0) {
LAB_0083fc3a:
            cStack_1c640 = '\0';
          }
          else {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83fc2b;
            iVar10 = FUN_00421e40(puStack_1c090 + 1,PTR_DAT_00bb6520);
            if (iVar10 != 0) goto LAB_0083fc3a;
            cStack_1c640 = '\x01';
          }
          if (cStack_1c640 != '\0') {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83fc61;
            cVar5 = FUN_004addc0(puStack_1c0b8,DAT_00bbb680,(longlong)local_10);
            if (cVar5 == '\0') {
              cStack_1c640 = '\0';
            }
          }
          if (cStack_1c640 == '\0') {
            puStack_1c0e0 = (undefined2 *)0x0;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83fc93;
            cVar5 = FUN_0041ccd0(puStack_1c0b8);
            if (cVar5 != '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83fcac;
              puStack_1c0e0 = (undefined2 *)FUN_00432130(puStack_1c0b8,u__user__00c8075c);
            }
            if (puStack_1c0e0 != (undefined2 *)0x0) {
              *puStack_1c0e0 = 0;
              puStack_1c0e0 = puStack_1c0e0 + 7;
            }
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83fce2;
            cVar5 = FUN_0041cec0(puStack_1c0b8);
            if (cVar5 != '\0') {
              lVar24 = (&DAT_00d8f820)[bStack_1c5f8];
              if (*(longlong *)(lVar24 + 0x28) != 0) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83fd10;
                FUN_00604b40(lVar24 + 0x28);
              }
              *(undefined8 *)(lVar24 + 0x28) = 0;
            }
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83fd24;
            cVar5 = FUN_0041cd30(puStack_1c0b8);
            if (cVar5 == '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83fd36;
              cVar5 = FUN_0041ccd0(puStack_1c0b8);
              if (cVar5 == '\0') {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83fd48;
                iVar10 = FUN_004d4760(puStack_1c0b8);
                if (iVar10 != 4) goto LAB_0083fd4f;
              }
              cStack_1c638 = '\0';
            }
            else {
LAB_0083fd4f:
              cStack_1c638 = '\x01';
            }
            if (cStack_1c638 == '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83fd75;
              cVar5 = FUN_0041cd30(puStack_1c0b8);
              if (cVar5 == '\0') {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83fd92;
                cStack_1c638 = FUN_00622170((longlong)local_10,puStack_1c0b8,puStack_1c0e0);
              }
            }
            if (cStack_1c638 == '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83fdae;
              MessageBeep(0);
            }
            else {
              for (; (0x2f < *puStack_1c0b8 && (*puStack_1c0b8 < 0x3a));
                  puStack_1c0b8 = puStack_1c0b8 + 1) {
              }
            }
            if (puStack_1c0c0 < puStack_1c0b8) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83fdf6;
              cVar5 = FUN_0041cd30(puStack_1c0b8);
              if (cVar5 == '\0') goto LAB_0083fe03;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83fe01;
              FUN_0078c660();
            }
            else {
LAB_0083fe03:
              puStack_1c0b8 = auStack_1986a;
            }
            if (cStack_1c638 != '\0') {
              *(undefined2 *)(&DAT_00d60b20 + (ulonglong)bStack_1c5f8 * 0x100) = 0;
              DAT_00bbae30 = 1;
              cStack_1cce8 = '\0';
              puStack_1c100 = (ushort *)0x0;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83fe64;
              puStack_1c090 = (ushort *)FUN_00431f90(puStack_1c0b8,0x5c);
              if (puStack_1c090 != (ushort *)0x0) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83fe91;
                iVar10 = FUN_004311b0(puStack_1c090,&DAT_00c80774);
                if (iVar10 == 0) {
                  *puStack_1c090 = 0;
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83feb4;
                  puStack_1c090 = (ushort *)FUN_00431f90(puStack_1c0b8,0x5c);
                  if (puStack_1c090 != (ushort *)0x0) {
                    uStack_1c678 = puStack_1c090[1];
                    puStack_1c090[1] = 0;
                    puStack_1c100 = puStack_1c090 + 1;
                  }
                }
              }
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83ff07;
              cVar5 = FUN_0041d0b0(puStack_1c0b8);
              if (cVar5 != '\0') {
                bStack_1cbc7 = 0x10;
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83ff37;
                FUN_004cc900(puStack_1c0b8,DAT_00d618a0 & 0xffff | 0x10,auStack_1cbe0);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x83ff43;
                FUN_004ccdc0(auStack_1cbe0);
                if ((bStack_1cbc7 & 0x10) == 0) {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x83ff60;
                  iStack_1c5d8 = FUN_009d9ef0(puStack_1c0b8);
                  if (0 < iStack_1c5d8) {
                    *(undefined4 *)(puVar23 + -0x1f00) = 0;
                    *(int *)(puVar23 + -0x1ef8) = iStack_1c5d8;
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ff96;
                    uVar17 = FUN_00428ef0(uStack_1cba6,uStack_1ca9a);
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x83ffb4;
                    iVar10 = FUN_005839b0(puStack_1c0b8,uVar17,uStack_1cbae,bStack_1cbc7);
                    cStack_1cce8 = iVar10 == 0;
                  }
                }
              }
              if (cStack_1cce8 != '\0') {
                uStack_1c5e0 = (uint)DAT_00d609f0;
                DAT_00d609f0 = 2;
              }
              *(undefined8 *)(puVar23 + -0x1f28) = 0x83ffe1;
              FUN_0056ca40();
              *(undefined4 *)(puVar23 + -0x1ef8) = 0;
              *(undefined4 *)(puVar23 + -0x1f00) = 0;
              uVar17 = (&DAT_00d619a0)[bStack_1c5f8];
              *(undefined8 *)(puVar23 + -0x1f28) = 0x840021;
              FUN_00541470(puStack_1c0b8,uVar17,bStack_1c5f8,0);
              if (cStack_1cce8 != '\0') {
                DAT_00d609f0 = (byte)uStack_1c5e0;
              }
              DAT_00bbae30 = 0;
              if (puStack_1c100 != (ushort *)0x0) {
                *puStack_1c100 = uStack_1c678;
                *(undefined8 *)(puVar23 + -0x1f28) = 0x84006b;
                FUN_00422730(puStack_1c0b8,0x3ff);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x84008a;
                FUN_0053a840(bStack_1c5f8,puStack_1c0b8,0,0);
              }
            }
          }
        }
      }
      else {
        *(undefined4 *)(puVar23 + -0x1f00) = 1;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x83fadf;
        iVar10 = FUN_006b7680((longlong)local_10,auStack_1986a,bStack_1c5f8,0);
        if (iVar10 != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x83fb05;
          cVar5 = FUN_006b4390((longlong)local_10,auStack_1986a,bStack_1c5f8);
          if (cVar5 == '\0') {
            cStack_1c600 = '\0';
          }
          else {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x83fb10;
            FUN_0049f6f0();
          }
        }
      }
LAB_0084008a:
      *(undefined8 *)(puVar23 + -0x1f28) = 0x840096;
      uVar18 = FUN_00483bf0(bStack_1c5f8);
      uVar17 = *(undefined8 *)((&DAT_00d8f820)[bStack_1c5f8] + 0x28);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8400ca;
      FUN_00539740(uVar18,uVar17,bStack_1c5f8 == 0);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8400d4;
      uVar17 = FUN_00845ca0(0x423);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8400ea;
      FUN_00482c10(local_238,uVar17,(longlong)DAT_00bbc6d0);
      if (local_20 == (LPCSTR)0x0) {
        local_2448 = 0;
      }
      else {
        *(undefined4 *)(puVar23 + -0x1f00) = 0x3ff;
        *(CHAR **)(puVar23 + -0x1ef8) = local_130;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x840130;
        FUN_00485dc0(local_20,local_238,PTR_DAT_00bb5ff0,&local_2448);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x840141;
      FUN_0041fd00(&local_2448,0x3ff);
      if (((cStack_1c600 == '\0') || (local_2448 == 0)) || ((&DAT_00d61980)[bStack_1c5f8 == 0] == 2)
         ) goto LAB_0084383e;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x84019e;
      iVar10 = FUN_004222f0(&local_2448,&DAT_00c8074c,3);
      if (iVar10 == 0) {
        puStack_1c090 = local_2442;
      }
      else {
        puStack_1c090 = &local_2448;
      }
      if (((&DAT_00d609c0)[bStack_1c5f8 == 0] != '\0') &&
         ((&DAT_00d61990)[bStack_1c5f8 == 0] == '\0')) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x84020a;
        iVar10 = FUN_0041c760(bStack_1c5f8);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x840230;
        FUN_00469a90((longlong)local_10,0x433,(longlong)iVar10 * 100 + 0x65,0);
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x840249;
      iVar10 = FUN_004222f0(puStack_1c090,PTR_u_ftp____00bb6810,6);
      if (iVar10 == 0) {
LAB_008402cf:
        *(undefined4 *)(puVar23 + -0x1f00) = 1;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8402fd;
        iVar10 = FUN_006b7680((longlong)local_10,puStack_1c090,bStack_1c5f8 == 0,0);
        if (iVar10 != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x840327;
          cVar5 = FUN_006b4390((longlong)local_10,puStack_1c090,bStack_1c5f8 == 0);
          if (cVar5 != '\0') {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x840336;
            FUN_0049f6f0();
          }
        }
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x84026c;
        iVar10 = FUN_004222f0(puStack_1c090,PTR_u_ftps____00bb6830,7);
        if (iVar10 == 0) goto LAB_008402cf;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x84028b;
        iVar10 = FUN_004222f0(puStack_1c090,PTR_u_ftpes____00bb6850,8);
        if (iVar10 == 0) goto LAB_008402cf;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8402aa;
        iVar10 = FUN_004222f0(puStack_1c090,PTR_u_ftpis____00bb6870,8);
        if (iVar10 == 0) goto LAB_008402cf;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8402c9;
        iVar10 = FUN_004222f0(puStack_1c090,PTR_u_port____00bb68d0,7);
        if (iVar10 == 0) goto LAB_008402cf;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x840347;
        cVar5 = FUN_0041ccd0(puStack_1c090);
        if (cVar5 == '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x840359;
          iVar10 = FUN_004d4760(puStack_1c090);
          if (iVar10 == 4) goto LAB_00840369;
          cStack_1c638 = '\x01';
        }
        else {
LAB_00840369:
          cStack_1c638 = '\0';
        }
        if (cStack_1c638 == '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x840394;
          cStack_1c638 = FUN_00622170((longlong)local_10,puStack_1c090,0);
        }
        if (cStack_1c638 != '\0') {
          *(undefined4 *)(puVar23 + -0x1ef8) = 0;
          *(undefined4 *)(puVar23 + -0x1f00) = 0;
          uVar17 = (&DAT_00d619a0)[bStack_1c5f8 == 0];
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8403f4;
          cVar5 = FUN_00541470(puStack_1c090,uVar17,bStack_1c5f8 == 0,0);
          if (cVar5 != '\0') {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x8403ff;
            FUN_0056ca40();
          }
        }
      }
      if (DAT_00bba200 == 2) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x840421;
        uVar18 = FUN_00483bf0(bStack_1c5f8 == 0);
        uVar17 = *(undefined8 *)((&DAT_00d8f820)[bStack_1c5f8 == 0] + 0x28);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x840452;
        FUN_00539740(uVar18,uVar17,bStack_1c5f8);
      }
      goto LAB_0084383e;
    }
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x84047f;
  iVar10 = FUN_004222f0(auStack_1a070,u_FTPOPEN_00c80784,8);
  if (iVar10 == 0) {
    puStack_1c090 = &uStack_1a060;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x8404a7;
    FUN_00421900(puStack_1c090);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x8404c7;
    UVar15 = GetPrivateProfileIntA(PTR_s_General_00bb7b00,PTR_s_FtpOpenIn_00bb87b0,0,DAT_00d61830);
    if (UVar15 == 0) {
LAB_0084050e:
      bStack_1cc00 = DAT_00bbb680;
    }
    else if (UVar15 == 1) {
      bStack_1cc00 = 1;
    }
    else if (UVar15 == 2) {
      bStack_1cc00 = 0;
    }
    else {
      if (UVar15 != 3) goto LAB_0084050e;
      bStack_1cc00 = DAT_00bbb680 == 0;
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x84052b;
    puStack_1c0a0 = (ushort *)FUN_00431f90(puStack_1c090,0x7c);
    if (puStack_1c0a0 != (ushort *)0x0) {
      *puStack_1c0a0 = 0;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x84055d;
      pbVar19 = (byte *)FUN_00483700(DAT_00bbb680);
      aiStack_1c110[0] = *pbVar19 - 0x30;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x840585;
      FUN_006b6a50(aiStack_1c110[0],&uStack_19070,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x840598;
      iVar10 = FUN_004311b0(puStack_1c090,&uStack_19070);
      if (iVar10 == 0) {
        bStack_1cc00 = DAT_00bbb680;
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8405c2;
        pbVar19 = (byte *)FUN_00483700(DAT_00bbb680 == 0);
        aiStack_1c110[0] = *pbVar19 - 0x30;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8405ea;
        FUN_006b6a50(aiStack_1c110[0],&uStack_19070,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8405fd;
        iVar10 = FUN_004311b0(puStack_1c090,&uStack_19070);
        if (iVar10 == 0) {
          bStack_1cc00 = DAT_00bbb680 == 0;
        }
        else {
          for (aiStack_1c110[0] = 0; aiStack_1c110[0] < 10; aiStack_1c110[0] = aiStack_1c110[0] + 1)
          {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x840640;
            FUN_006b6a50(aiStack_1c110[0],&uStack_19070,0x3ff);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x840653;
            iVar10 = FUN_004311b0(puStack_1c090,&uStack_19070);
            if (iVar10 == 0) {
              if (puStack_1c0a0[1] == 0x2a) {
                bStack_1cc00 = DAT_00bbb680;
              }
              break;
            }
          }
        }
      }
      if (aiStack_1c110[0] < 10) {
        uStack_19070 = (short)aiStack_1c110[0] + 0x30;
        sStack_1906e = 0x3a;
        if (puStack_1c0a0[1] == 0x2a) {
          puStack_1c0a0 = puStack_1c0a0 + 1;
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8406ef;
        FUN_00431630(&uStack_1906c,puStack_1c0a0 + 1,0x3fd);
        *(undefined4 *)(puVar23 + -0x1f00) = 1;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x840715;
        iVar10 = FUN_006b7680((longlong)local_10,&uStack_19070,bStack_1cc00,0);
        if (iVar10 == 0) {
          iVar10 = (&DAT_00bb9b90)[bStack_1cc00];
          *(undefined8 *)(puVar23 + -0x1f28) = 0x840749;
          FUN_00469760((longlong)local_10,0x403,(longlong)iVar10,0);
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x840758;
          MessageBeep(0x10);
        }
        goto LAB_0084383e;
      }
      if (puStack_1c0a0[1] == 0x2a) {
        bStack_1cc00 = DAT_00bbb680;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x84078b;
        iVar10 = FUN_00431160(puStack_1c0a0 + 1);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8407af;
        FUN_00404d50(puStack_1c0a0 + 2,puStack_1c0a0 + 1,(longlong)iVar10 << 1);
      }
      *puStack_1c0a0 = 0x7c;
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x8407d3;
    iVar10 = FUN_006b4450((longlong)local_10,puStack_1c090,bStack_1cc00);
    if (-1 < iVar10) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8407e3;
      FUN_0049f6f0();
    }
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840801;
  iVar10 = FUN_004222f0(auStack_1a070,u_SYNCOPEN_00c8079c,8);
  if (iVar10 == 0) {
    puStack_1c090 = &uStack_1a060;
    if (uStack_1a060 == 0x20) {
      puStack_1c090 = auStack_1a05e;
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840842;
    FUN_00421900(puStack_1c090);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x84084c;
    uVar17 = FUN_00483580(1);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840861;
    FUN_00431630(auStack_18070,uVar17,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x84086b;
    uVar17 = FUN_00483580(0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840880;
    FUN_00431630(&uStack_19070,uVar17,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840899;
    FUN_00430b40(local_6848,puStack_1c090,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f00) = 0;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x8408c0;
    FUN_00754d10((longlong)local_10,auStack_18070,&uStack_19070,local_6848);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x8408e2;
    FUN_00469760((longlong)local_10,0x403,3,0);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840900;
  iVar10 = FUN_004222f0(&uStack_19870,u_ZIPFROMLIST_00c807b4,0xb);
  if ((iVar10 == 0) && (uStack_17848 != 0)) {
    if (local_2448 == 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x84093f;
      FUN_00431630(&local_2448,local_1448,0x3ff);
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x84094b;
    FUN_004c5f00(&local_2448);
    puStack_1c090 = auStack_19858;
    if (sStack_1985a == 0) {
      puStack_1c090 = (ushort *)0x0;
    }
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840987;
    FUN_009c8090(&uStack_17848,puStack_1c090);
    if (cStack_1c608 != '\0') {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8409a5;
      FUN_004cddf0(local_3c48,0);
    }
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x8409c3;
  iVar10 = FUN_004222f0(auStack_1a070,u_OPENTABS_00c807d4,9);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x8409e6;
    FUN_00430b40(local_6848,auStack_1a05e,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840a05;
    FUN_00809140(DAT_00bbb680,local_6848,0,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840a2b;
    FUN_00809140(DAT_00bbb680 == 0,local_6848,0,1);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840a49;
  iVar10 = FUN_004222f0(auStack_1a070,u_OPENTABSL_00c807ec,10);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840a6c;
    FUN_00430b40(local_6848,auStack_1a05e + 1,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840a89;
    FUN_00809140(1,local_6848,0,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840aa6;
    FUN_00809140(0,local_6848,0,1);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840ac4;
  iVar10 = FUN_004222f0(auStack_1a070,u_OPENTABSR_00c8080c,10);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840ae7;
    FUN_00430b40(local_6848,auStack_1a05e + 1,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840b04;
    FUN_00809140(0,local_6848,0,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840b21;
    FUN_00809140(1,local_6848,0,1);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840b3f;
  iVar10 = FUN_004222f0(auStack_1a070,u_APPENDTABS_00c8082c,0xb);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840b62;
    FUN_00430b40(local_6848,auStack_1a05e + 2,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840b81;
    FUN_00809140(DAT_00bbb680,local_6848,1,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840ba7;
    FUN_00809140(DAT_00bbb680 == 0,local_6848,1,1);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840bc5;
  iVar10 = FUN_004222f0(auStack_1a070,u_APPENDTABSL_00c8084c,0xc);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840be8;
    FUN_00430b40(local_6848,auStack_1a05e + 3,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840c05;
    FUN_00809140(1,local_6848,1,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840c22;
    FUN_00809140(0,local_6848,1,1);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840c40;
  iVar10 = FUN_004222f0(auStack_1a070,u_APPENDTABSR_00c8086c,0xc);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840c63;
    FUN_00430b40(local_6848,auStack_1a05e + 3,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840c80;
    FUN_00809140(0,local_6848,1,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840c9d;
    FUN_00809140(1,local_6848,1,1);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840cbb;
  iVar10 = FUN_004222f0(auStack_1a070,u_SAVETABS_00c8088c,9);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840cde;
    FUN_00430b40(local_6848,auStack_1a05e,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840cea;
    FUN_004217c0(local_6848);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840d03;
    FUN_00807640(DAT_00bbb680,local_6848,0);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840d21;
  iVar10 = FUN_004222f0(auStack_1a070,u_SAVETABSL_00c808a4,10);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840d44;
    FUN_00430b40(local_6848,auStack_1a05e + 1,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840d50;
    FUN_004217c0(local_6848);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840d67;
    FUN_00807640(1,local_6848,0);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840d85;
  iVar10 = FUN_004222f0(auStack_1a070,u_SAVETABSR_00c808c4,10);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840da8;
    FUN_00430b40(local_6848,auStack_1a05e + 1,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840db4;
    FUN_004217c0(local_6848);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840dcb;
    FUN_00807640(0,local_6848,0);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840de9;
  iVar10 = FUN_004222f0(auStack_1a070,u_SAVETABS2_00c808e4,10);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840e0c;
    FUN_00430b40(local_6848,auStack_1a05e + 1,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840e18;
    FUN_004217c0(local_6848);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840e31;
    FUN_00807640(DAT_00bbb680,local_6848,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840e51;
    FUN_00807640(DAT_00bbb680 == 0,local_6848,1);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840e6f;
  iVar10 = FUN_004222f0(auStack_1a070,u_SAVETABS2L_00c80904,0xb);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840e92;
    FUN_00430b40(local_6848,auStack_1a05e + 2,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840e9e;
    FUN_004217c0(local_6848);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840eb5;
    FUN_00807640(1,local_6848,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840ecc;
    FUN_00807640(0,local_6848,1);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840eea;
  iVar10 = FUN_004222f0(auStack_1a070,u_SAVETABS2R_00c80924,0xb);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840f0d;
    FUN_00430b40(local_6848,auStack_1a05e + 2,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840f19;
    FUN_004217c0(local_6848);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840f30;
    FUN_00807640(0,local_6848,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840f47;
    FUN_00807640(1,local_6848,1);
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x840f65;
  iVar10 = FUN_004222f0(auStack_1a070,u_SELECTFILES_00c80944,0xb);
  if (iVar10 == 0) {
    puStack_1c0a0 = (ushort *)0x0;
    *(undefined8 *)(puVar23 + -0x1f28) = 0x840f86;
    iVar10 = FUN_00431160(auStack_1a070);
    if (iVar10 < 0x3e9) {
      puStack_1c090 = auStack_1a05e + 2;
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x840fa0;
      iVar10 = FUN_00431160(&uStack_19870);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x840fb1;
      iVar11 = FUN_00431160(&uStack_17848);
      aiStack_1c118[0] = iVar10 + iVar11 + 1;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x840fdc;
      FUN_00412e60(&puStack_1c0a0,(longlong)aiStack_1c118[0] * 2 + 2);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x840ff6;
      FUN_00431630(puStack_1c0a0,&uStack_19870,aiStack_1c118[0]);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841007;
      lVar24 = FUN_00431fe0(puStack_1c0a0,0x20);
      if ((lVar24 == 0) && (uStack_17848 != 0)) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841035;
        FUN_00431920(puStack_1c0a0,&DAT_00c8073c,aiStack_1c118[0]);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x84104f;
        FUN_00431920(puStack_1c0a0,&uStack_17848,aiStack_1c118[0]);
      }
      puStack_1c090 = puStack_1c0a0 + 0xb;
    }
    uStack_1c148 = 1;
    uStack_1c140 = 1;
    bStack_1cc48 = DAT_00bbb680;
    for (; (*puStack_1c090 != 0 && (*puStack_1c090 != 0x20)); puStack_1c090 = puStack_1c090 + 1) {
      uVar9 = *puStack_1c090;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8410af;
      uVar7 = FUN_0040ca50(uVar9);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8410b9;
      bStack_1cd00 = FUN_00407300(uVar7);
      if (0x41 < bStack_1cd00) {
        if (bStack_1cd00 == 0x42) {
          uStack_1c148 = 3;
        }
        else if (bStack_1cd00 == 0x44) {
          uStack_1c148 = 2;
        }
        else if (bStack_1cd00 == 0x4c) {
          bStack_1cc48 = 1;
        }
        else if (bStack_1cd00 == 0x52) {
          bStack_1cc48 = 0;
        }
        else if (bStack_1cd00 == 0x53) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x841169;
          sVar8 = FUN_00468e00(0x10);
          if (sVar8 < 0) {
            uStack_1c148 = uStack_1c148 ^ 2;
          }
        }
        else if (bStack_1cd00 == 0x54) {
          bStack_1cc48 = DAT_00bbb680 == 0;
        }
        else if (bStack_1cd00 == 0x55) {
          uStack_1c140 = 0;
        }
      }
    }
    if (*puStack_1c090 == 0x20) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8411da;
      lVar24 = FUN_00431fe0(puStack_1c090 + 1,0x3f);
      if (lVar24 == 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8411fb;
        lVar24 = FUN_00431fe0(puStack_1c090 + 1,0x2a);
        if (lVar24 == 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84121c;
          lVar24 = FUN_00431fe0(puStack_1c090 + 1,0x3e);
          if (lVar24 == 0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x84123d;
            lVar24 = FUN_00431fe0(puStack_1c090 + 1,0x3c);
            if (lVar24 == 0) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x84125a;
              lVar24 = FUN_00431fe0(puStack_1c090 + 1,0x5c);
              if (lVar24 == 0) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x841277;
                lVar24 = FUN_00431fe0(puStack_1c090 + 1,0x7c);
                if (lVar24 == 0) {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x8412a4;
                  FUN_00581e20(puStack_1c090 + 1,bStack_1cc48,uStack_1c140,uStack_1c148);
                  goto LAB_008412d7;
                }
              }
            }
          }
        }
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8412cb;
      FUN_00581210(puStack_1c090 + 1,bStack_1cc48,uStack_1c140,uStack_1c148);
    }
    else {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8412d7;
      MessageBeep(0);
    }
LAB_008412d7:
    if (puStack_1c0a0 != (ushort *)0x0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8412f3;
      FUN_00412ef0(puStack_1c0a0);
    }
    goto LAB_0084383e;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x841311;
  iVar10 = FUN_004222f0(auStack_1a070,u_SAVETABS_00c80964,8);
  if (iVar10 == 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x841327;
    iVar10 = FUN_00431160(auStack_1a070);
    if (iVar10 < 0xb) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x84133e;
      cVar5 = FUN_0040ca50(uStack_1a060);
      cStack_1ccd0 = cVar5 == '2';
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841356;
      iVar10 = FUN_0041c760(cStack_1ccd0);
      uVar1 = auStack_1a070[(longlong)iVar10 + 8];
      *(undefined8 *)(puVar23 + -0x1f28) = 0x84136f;
      sStack_1c670 = FUN_00421340(uVar1);
      if (sStack_1c670 == 0x4c) {
        bStack_1ccd8 = 1;
      }
      else if (sStack_1c670 == 0x52) {
        bStack_1ccd8 = 0;
      }
      else {
        bStack_1ccd8 = DAT_00bbb680;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8413b8;
      FUN_0080d9e0();
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8413cf;
      FUN_004ccf50(local_6848,0,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8413e0;
      FUN_00422550(local_6848,0x3ff);
      *(undefined4 *)(puVar23 + -0x1f00) = 1;
      *(undefined8 *)(puVar23 + -0x1f28) = 0x84140c;
      cVar5 = FUN_004d2d90(local_6848,s___tab_00c80980,&DAT_00c80978,0);
      if ((cVar5 != '\0') && (local_6848[0] != '\0')) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841430;
        FUN_0080da60(local_6848);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841449;
        FUN_00807640(bStack_1ccd8,local_6848,0);
        if (cStack_1ccd0 != '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x841476;
          FUN_00807640(bStack_1ccd8 == 0,local_6848,1);
        }
      }
      goto LAB_0084383e;
    }
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x841494;
  iVar10 = FUN_004222f0(auStack_1a070,u_OPENTABS_00c8098c,8);
  if (iVar10 != 0) {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x8414b3;
    iVar10 = FUN_004222f0(auStack_1a070,u_APPENDTABS_00c809a4,10);
    if (iVar10 != 0) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841664;
      iVar10 = FUN_004222f0(auStack_1a070,u_OPENBAR_00c809c4,8);
      if (iVar10 == 0) {
        puStack_1c090 = &uStack_1a060;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841692;
        FUN_00838a10((longlong)local_10,puStack_1c090,0);
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8416b0;
      iVar10 = FUN_004222f0(auStack_1a070,u_OPENBAR1_00c809dc,9);
      if (iVar10 == 0) {
        puStack_1c090 = auStack_1a05e;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8416de;
        FUN_00838a10((longlong)local_10,puStack_1c090,0);
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8416fc;
      iVar10 = FUN_004222f0(auStack_1a070,u_OPENBAR2_00c809f4,9);
      if (iVar10 == 0) {
        puStack_1c090 = auStack_1a05e;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x84172a;
        FUN_00838a10((longlong)local_10,puStack_1c090,1);
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841748;
      iVar10 = FUN_004222f0(auStack_1a070,u_OPENBARMENU_00c80a0c,0xc);
      if (iVar10 == 0) {
        puStack_1c090 = auStack_1a05e + 3;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841777;
        iVar10 = FUN_004311b0(puStack_1c090,&DAT_00c80524);
        if (iVar10 == 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x841794;
          FUN_00482c80(local_6848,0x3ff,0);
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8417af;
          FUN_004c8360(local_6848,puStack_1c090,0x3ff);
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8417bb;
        FUN_004218a0(local_6848);
        if ((*puStack_1c090 == 0x2e) && (puStack_1c090[1] == 0x5c)) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8417ea;
          uVar17 = FUN_00483bf0(DAT_00bbb680);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8417f2;
          FUN_004cd770(uVar17);
        }
        if ((DAT_00d82140 == 0) || (*(longlong *)(DAT_00d82140 + 0x16c0) == 0)) {
          if (param_9 == (tagPOINT *)0x0) {
            tStack_1cbe8.x = 0;
            tStack_1cbe8.y = 0;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x84192b;
            ClientToScreen((HWND)(longlong)local_10,&tStack_1cbe8);
            if (DAT_00bbb680 == 0) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x841941;
              iVar10 = FUN_00905580(DAT_00d82140);
              tStack_1cbe8.x =
                   tStack_1cbe8.x +
                   (int)((longlong)((longlong)iVar10 + ((longlong)iVar10 >> 0x3f & 1U)) >> 1);
            }
          }
          else {
            tStack_1cbe8 = *param_9;
          }
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84197c;
          FUN_00839f60((ulonglong)(uint)tStack_1cbe8.x,tStack_1cbe8.y,iStack_1c5b0,local_6848);
        }
        else {
          if (param_9 == (tagPOINT *)0x0) {
            uVar17 = *(undefined8 *)(DAT_00d82140 + 0x16c0);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x841841;
            cVar5 = FUN_00ac1790(uVar17,1,&tStack_1cbe8);
            if (cVar5 == '\0') goto LAB_0084383e;
          }
          if (param_9 == (tagPOINT *)0x0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x841874;
            ClientToScreen((HWND)(longlong)local_10,&tStack_1cbe8);
            if (DAT_00bbb680 == 0) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x84188a;
              iVar10 = FUN_00905580(DAT_00d82140);
              tStack_1cbe8.x =
                   tStack_1cbe8.x +
                   (int)((longlong)((longlong)iVar10 + ((longlong)iVar10 >> 0x3f & 1U)) >> 1);
            }
          }
          else {
            tStack_1cbe8 = *param_9;
          }
          *(undefined4 *)(puVar23 + -0x1ef0) = 0;
          *(undefined4 *)(puVar23 + -0x1f00) = 0;
          *(char **)(puVar23 + -0x1ef8) = local_6848;
          uVar17 = *(undefined8 *)(DAT_00d82140 + 0x16c0);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8418e9;
          FUN_00ad0c70(uVar17,(ulonglong)(uint)tStack_1cbe8.x,tStack_1cbe8.y,iStack_1c5b0);
        }
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x84199a;
      iVar10 = FUN_004222f0(auStack_1a070,u_OPENCUSTOMVIEW_00c80a2c,0xe);
      if (iVar10 == 0) {
        puStack_1c090 = auStack_1a05e + 5;
        if (auStack_1a05e[5] == 0x20) {
          bStack_1c648 = DAT_00bbb680;
          puStack_1c090 = auStack_1a05e + 6;
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8419ef;
          uVar7 = FUN_0040ca50(auStack_1a05e[5]);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8419f9;
          bStack_1cd00 = FUN_00407300(uVar7);
          if ((*puStack_1c090 != 0) && (puStack_1c090[1] == 0x20)) {
            puStack_1c090 = puStack_1c090 + 2;
          }
          if (bStack_1cd00 < 0x42) {
LAB_00841aba:
            bStack_1c648 = DAT_00bbb680;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x841ad0;
            MessageBeep(0);
          }
          else if (bStack_1cd00 == 0x42) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x841ab1;
            FUN_008185e0((longlong)local_10,1,puStack_1c090);
            bStack_1c648 = 0;
          }
          else if (bStack_1cd00 == 0x4c) {
            bStack_1c648 = 1;
          }
          else if (bStack_1cd00 == 0x52) {
            bStack_1c648 = 0;
          }
          else if (bStack_1cd00 == 0x53) {
            bStack_1c648 = DAT_00bbb680;
          }
          else {
            if (bStack_1cd00 != 0x54) goto LAB_00841aba;
            bStack_1c648 = DAT_00bbb680 == 0;
          }
        }
        if (*puStack_1c090 != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x841afa;
          FUN_008185e0((longlong)local_10,bStack_1c648,puStack_1c090);
        }
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841b18;
      iVar10 = FUN_004222f0(auStack_1a070,u_OPENATTRIBUTES_00c80a54,0xe);
      if (iVar10 == 0) {
        for (puStack_1c090 = auStack_1a05e + 5; *puStack_1c090 == 0x20;
            puStack_1c090 = puStack_1c090 + 1) {
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841b6a;
        FUN_00430b40(local_6848,puStack_1c090,0x3ff);
        uVar17 = *(undefined8 *)(DAT_00ba0bf0 + 0x210);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841b88;
        FUN_00975940((longlong)local_10,uVar17,local_6848);
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841ba6;
      iVar10 = FUN_004222f0(auStack_1a070,u_LOADSEARCH_00c80a7c,10);
      if (iVar10 == 0) {
        puStack_1c090 = auStack_1a05e;
        do {
          puStack_1c090 = puStack_1c090 + 1;
        } while (*puStack_1c090 == 0x20);
        for (puStack_1c0a0 = puStack_1c090; *puStack_1c0a0 == 0x3d;
            puStack_1c0a0 = puStack_1c0a0 + 1) {
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841c1d;
        FUN_00421900(puStack_1c0a0);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841c38;
        FUN_005939a0((longlong)local_10,0,0,puStack_1c090);
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841c56;
      iVar10 = FUN_004222f0(auStack_1a070,u_LOADLIST_00c80a9c,9);
      if (iVar10 == 0) {
        for (puStack_1c090 = auStack_1a05e; *puStack_1c090 == 0x20;
            puStack_1c090 = puStack_1c090 + 1) {
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841c95;
        FUN_00421900(puStack_1c090);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841cb2;
        FUN_0059b870((longlong)local_10,DAT_00bbb680,puStack_1c090,1);
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841cd0;
      iVar10 = FUN_004222f0(auStack_1a070,u_LOADLIST0_00c80ab4,10);
      if (iVar10 == 0) {
        puStack_1c090 = auStack_1a05e;
        do {
          puStack_1c090 = puStack_1c090 + 1;
        } while (*puStack_1c090 == 0x20);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841d15;
        FUN_00421900(puStack_1c090);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841d32;
        FUN_0059b870((longlong)local_10,DAT_00bbb680,puStack_1c090,0);
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841d50;
      iVar10 = FUN_004222f0(auStack_1a070,u_LOADSELECTION_00c80ad4,0xe);
      if (iVar10 == 0) {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841d66;
        uVar17 = FUN_00483bf0(DAT_00bbb680);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841d7b;
        FUN_00431630(auStack_18070,uVar17,0x3ff);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841d87;
        cVar5 = FUN_0041d0b0(auStack_18070);
        if (cVar5 != '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x841d99;
          FUN_004c5f00(auStack_18070);
        }
        for (puStack_1c090 = auStack_1a05e + 5; *puStack_1c090 == 0x20;
            puStack_1c090 = puStack_1c090 + 1) {
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841dd5;
        FUN_00421900(puStack_1c090);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841dec;
        FUN_0059a880((longlong)local_10,DAT_00bbb680,puStack_1c090);
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841e0a;
      iVar10 = FUN_004222f0(auStack_1a070,u_SAVESELECTION_00c80afc,0xd);
      if (iVar10 == 0) {
        puStack_1c090 = auStack_1a05e + 4;
        cStack_1c650 = DAT_00d612f0;
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841e41;
        uVar7 = FUN_0040ca50(auStack_1a05e[4]);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x841e4b;
        bStack_1cd00 = FUN_00407300(uVar7);
        if ((bStack_1cd00 != 0x20) && (bStack_1cd00 != 0)) {
          if (0x40 < bStack_1cd00) {
            if (bStack_1cd00 == 0x41) {
              cStack_1c650 = '\0';
            }
            else if (bStack_1cd00 == 0x57) {
              cStack_1c650 = '\x01';
            }
          }
          puStack_1c090 = puStack_1c090 + 1;
        }
        if (*puStack_1c090 == 0x20) {
          for (; *puStack_1c090 == 0x20; puStack_1c090 = puStack_1c090 + 1) {
          }
          uStack_1c5a8 = (uint)((&DAT_00d609c0)[DAT_00bbb680] != '\0');
          if (cStack_1c650 == '\0') {
            *(undefined4 *)(puVar23 + -0x1ef0) = 0;
            *(undefined4 *)(puVar23 + -0x1ef8) = 0;
            *(undefined4 *)(puVar23 + -0x1f00) = 0;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x841f7e;
            FUN_00596a50((longlong)local_10,DAT_00bbb680,uStack_1c5a8,puStack_1c090);
          }
          else {
            *(undefined4 *)(puVar23 + -0x1ef0) = 0;
            *(undefined4 *)(puVar23 + -0x1ef8) = 0;
            *(undefined4 *)(puVar23 + -0x1f00) = 0;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x841f43;
            FUN_00598660((longlong)local_10,DAT_00bbb680,uStack_1c5a8,puStack_1c090);
          }
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x841f8d;
          MessageBeep(0);
        }
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x841fab;
      iVar10 = FUN_004222f0(auStack_1a070,u_SAVEDETAILS_00c80b1c,0xb);
      if (iVar10 == 0) {
        puStack_1c090 = auStack_1a05e + 2;
        cStack_1c650 = DAT_00d612f0;
        bStack_1cc50 = 0;
        iStack_1c5b0 = -1;
        do {
          iStack_1c5b0 = iStack_1c5b0 + 1;
          uVar9 = *puStack_1c090;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842005;
          uVar7 = FUN_0040ca50(uVar9);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84200f;
          bStack_1cd00 = FUN_00407300(uVar7);
          if ((bStack_1cd00 != 0x20) && (bStack_1cd00 != 0)) {
            if (0x40 < bStack_1cd00) {
              if (bStack_1cd00 == 0x41) {
                cStack_1c650 = '\0';
              }
              else if (bStack_1cd00 == 0x48) {
                bStack_1cc50 = 1;
              }
              else if (bStack_1cd00 == 0x57) {
                cStack_1c650 = '\x01';
              }
            }
            puStack_1c090 = puStack_1c090 + 1;
          }
        } while (iStack_1c5b0 < 1);
        if (*puStack_1c090 == 0x20) {
          for (; *puStack_1c090 == 0x20; puStack_1c090 = puStack_1c090 + 1) {
          }
          uStack_1c5a8 = (uint)((&DAT_00d609c0)[DAT_00bbb680] != '\0');
          if (cStack_1c650 == '\0') {
            *(undefined4 *)(puVar23 + -0x1ef0) = 0;
            *(undefined4 *)(puVar23 + -0x1f00) = 1;
            *(uint *)(puVar23 + -0x1ef8) = (uint)bStack_1cc50;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842164;
            FUN_00596a50((longlong)local_10,DAT_00bbb680,uStack_1c5a8,puStack_1c090);
          }
          else {
            *(undefined4 *)(puVar23 + -0x1ef0) = 0;
            *(undefined4 *)(puVar23 + -0x1f00) = 1;
            *(uint *)(puVar23 + -0x1ef8) = (uint)bStack_1cc50;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842126;
            FUN_00598660((longlong)local_10,DAT_00bbb680,uStack_1c5a8,puStack_1c090);
          }
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842173;
          MessageBeep(0);
        }
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x842191;
      iVar10 = FUN_004222f0(auStack_1a070,u_MULTIRENAME_00c80b3c,0xb);
      if ((iVar10 == 0) && ((auStack_1a05e[2] == 0x20 || (auStack_1a05e[2] == 0x3d)))) {
        if (*(short *)((&DAT_00d8f820)[DAT_00bbb680] + 0x60) == 0) {
          auStack_1c078[0] = 0;
          for (puStack_1c090 = auStack_1a05e + 2; *puStack_1c090 == 0x20;
              puStack_1c090 = puStack_1c090 + 1) {
          }
          puVar4 = puStack_1c090;
          if (*puStack_1c090 == 0x3d) {
            auStack_1c078[0] = 1;
            puVar4 = puStack_1c090 + 1;
            if (puStack_1c090[1] == 0x3d) {
              auStack_1c078[0] = 3;
              puVar4 = puStack_1c090 + 2;
            }
          }
          puStack_1c090 = puVar4;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842278;
          FUN_00430b40(local_6848,puStack_1c090,0x3ff);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842284;
          FUN_004217c0(local_6848);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842290;
          uVar17 = FUN_00483800(DAT_00bbb680);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84229f;
          FUN_00431580(auStack_1b070,uVar17);
          iStack_1c5a0 = (&DAT_00d60790)[DAT_00bbb680];
          if (99 < iStack_1c5a0) {
            iStack_1c5a0 = -0x7fff;
          }
          plStack_1c158 = (longlong *)0x0;
          *(int *)(puVar23 + -0x1f00) = iStack_1c5a0;
          *(uint *)(puVar23 + -0x1ef8) = (uint)(byte)(&DAT_00d60780)[DAT_00bbb680];
          *(undefined **)(puVar23 + -0x1ef0) = &DAT_00d607a0 + (ulonglong)DAT_00bbb680 * 0x20;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842332;
          FUN_0049cc40((longlong)local_10,DAT_00bbb680,0,&plStack_1c158);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84233e;
          iVar10 = FUN_00970a80(plStack_1c158);
          if (iVar10 < 1) {
            pcVar2 = *(code **)(*plStack_1c158 + 200);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x8423b3;
            (*pcVar2)(plStack_1c158,1);
          }
          else {
            *(undefined4 *)(puVar23 + -0x1f00) = auStack_1c078[0];
            *(undefined8 *)(puVar23 + -0x1f28) = 0x84236d;
            FUN_0071f120((longlong)local_10,&plStack_1c158,auStack_1b070,local_6848);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x84238f;
            FUN_00469760((longlong)local_10,0x403,3,0);
          }
          plStack_1c158 = (longlong *)0x0;
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8423cd;
          MessageBeep(0);
        }
        goto LAB_0084383e;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8423eb;
      iVar10 = FUN_004222f0(auStack_1a070,u_OPENLANGUAGEFILE_00c80b5c,0x10);
      if (iVar10 != 0) {
        if (local_2448 == 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842677;
          uVar17 = FUN_00483bf0(DAT_00bbb680);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84268c;
          FUN_00431630(&local_2448,uVar17,0x3ff);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842698;
          cVar5 = FUN_0041cd30(&local_2448);
          if (cVar5 == '\0') {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x8426aa;
            cVar5 = FUN_0048f7c0(DAT_00bbb680);
            if ((cVar5 != '\0') || (*(longlong *)((&DAT_00d8f820)[DAT_00bbb680] + 0x28) != 0))
            goto LAB_008426cf;
          }
          else {
LAB_008426cf:
            *(undefined8 *)(puVar23 + -0x1f28) = 0x8426e8;
            FUN_004308a0(&local_2448,&DAT_00bbbbe0,0x3ff);
          }
          if ((&DAT_00d61980)[DAT_00bbb680] == 2) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842710;
            iVar10 = FUN_00431160(&local_2448);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842734;
            uVar17 = FUN_00431a60(&local_2448);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842746;
            FUN_00481cf0(DAT_00bbb680,uVar17,0x3ff - iVar10);
          }
        }
        if (local_2448 == 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842769;
          FUN_004cd0c0(&local_2448,0,0x3ff);
        }
        else if ((local_2448 == 0x5c) && (local_2446[0] != 0x5c)) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84279e;
          uVar17 = FUN_00483bf0(DAT_00bbb680);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8427b3;
          FUN_00431630(&local_7848,uVar17,0x3ff);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8427bf;
          cVar5 = FUN_0041cd30(&local_7848);
          if (cVar5 == '\0') {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x8427d1;
            cVar5 = FUN_0048f7c0(DAT_00bbb680);
            if ((cVar5 != '\0') || (*(longlong *)((&DAT_00d8f820)[DAT_00bbb680] + 0x28) != 0))
            goto LAB_008427f6;
          }
          else {
LAB_008427f6:
            *(undefined8 *)(puVar23 + -0x1f28) = 0x84280d;
            FUN_004cd0c0(&local_7848,0,0x3ff);
          }
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842819;
          FUN_0041d1a0(&local_7848);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84282a;
          FUN_00422730(&local_7848,0x3ff);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842847;
          FUN_00431920(&local_7848,local_2446,0x3ff);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842860;
          FUN_00431630(&local_2448,&local_7848,0x3ff);
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x84286c;
        FUN_004c5f00(&local_2448);
        if (DAT_00d5b0f0 == (code *)0x0) {
          piVar20 = &DAT_00d6a838;
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842881;
          piVar20 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
        }
        if (*piVar20 != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84289f;
          uVar9 = FUN_00421340(local_2448);
          if (uVar9 < 0x43) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x8428b5;
            FUN_00540fa0(&DAT_00bbbbe0);
            *(undefined8 *)(puVar23 + -0x1f28) = 0x8428ce;
            FUN_004308a0(&local_2448,&DAT_00bbbbe0,0x3ff);
          }
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8428da;
        FUN_00422890(&local_2448);
        if ((DAT_00bc0300 == '\0') || (uStack_19870 != 0x22)) {
          puStack_1c090 = &uStack_19870;
          cStack_1c5f0 = '\0';
          while ((cStack_1c5f0 == '\0' && (puStack_1c090 != (ushort *)0x0))) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x8429bb;
            puStack_1c098 = (ushort *)FUN_00432130(puStack_1c090,&DAT_00c80b94);
            if (puStack_1c098 == (ushort *)0x0) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x8429e4;
              puStack_1c098 = (ushort *)FUN_00432130(puStack_1c090,&DAT_00c80ba4);
            }
            puStack_1c090 = puStack_1c098;
            if (puStack_1c098 != (ushort *)0x0) {
              if (puStack_1c098[2] == 0x20) {
                puStack_1c090 = puStack_1c098 + 1;
              }
              else {
                cStack_1c5f0 = '\x01';
              }
            }
          }
          if (puStack_1c090 != (ushort *)0x0) {
            *puStack_1c090 = 0;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842a77;
            uVar21 = FUN_004b51b0(&uStack_19870,&local_2448,&local_7848);
            if (uVar21 < 0x21) {
              *puStack_1c090 = 0x20;
              puStack_1c090 = (ushort *)0x0;
            }
            else {
              puStack_1c090 = puStack_1c090 + 1;
            }
          }
          if (puStack_1c090 == (ushort *)0x0) {
            puStack_1c098 = (ushort *)0x0;
            uStack_1c668 = 0;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842ad1;
            puStack_1c090 = (ushort *)FUN_00431a60(&uStack_19870);
            cStack_1c5f0 = '\0';
            while ((puStack_1c090 != (ushort *)0x0 && (cStack_1c5f0 == '\0'))) {
              *puStack_1c090 = 0;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x842b0e;
              uVar21 = FUN_004b51b0(&uStack_19870,&local_2448,&local_7848);
              if (uVar21 < 0x21) {
                if (puStack_1c098 != (ushort *)0x0) {
                  *puStack_1c098 = uStack_1c668;
                  uStack_1c668 = 0x20;
                }
                puStack_1c098 = puStack_1c090;
                *(undefined8 *)(puVar23 + -0x1f28) = 0x842b6d;
                puStack_1c090 = (ushort *)FUN_00431f90(&uStack_19870,0x20);
              }
              else {
                puStack_1c090 = puStack_1c090 + 1;
                cStack_1c5f0 = '\x01';
              }
            }
            if (puStack_1c098 == (ushort *)0x0) {
              puStack_1c090 = (ushort *)0x0;
            }
            else {
              *puStack_1c098 = uStack_1c668;
            }
          }
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84290e;
          puStack_1c090 = (ushort *)FUN_00431fe0(&uStack_1986e,0x22);
          if (puStack_1c090 != (ushort *)0x0) {
            if (puStack_1c090[1] == 0) {
              puStack_1c090 = (ushort *)0x0;
            }
            else {
              puStack_1c090[1] = 0;
              puStack_1c090 = puStack_1c090 + 1;
            }
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842962;
            FUN_00421900(&uStack_19870);
          }
          if (puStack_1c090 != (ushort *)0x0) {
            *puStack_1c090 = 0;
            puStack_1c090 = puStack_1c090 + 1;
          }
        }
        if ((puStack_1c090 == (ushort *)0x0) && (uStack_17848 != 0)) {
          puStack_1c090 = &uStack_17848;
        }
        else if (uStack_17848 != 0) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842c0c;
          iStack_1c588 = FUN_00431160(puStack_1c090);
          iStack_1c588 = iStack_1c588 + 1;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842c26;
          iVar10 = FUN_00431160(&uStack_17848);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842c4d;
          iStack_1c590 = FUN_00422a70((longlong)iVar10 + 1,0x7fff - (longlong)iStack_1c588);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842c7d;
          FUN_00404d50(&uStack_17848,(longlong)aiStack_17870 + (longlong)iStack_1c588 * 2 + 0x28,
                       (longlong)iStack_1c590 << 1);
          local_784a = 0;
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842ca7;
          FUN_00404d50(puStack_1c090,&uStack_17848,(longlong)iStack_1c588 * 2 + -2);
          *(undefined2 *)((longlong)aiStack_17870 + ((longlong)iStack_1c588 + -1) * 2 + 0x28) = 0x20
          ;
          *puStack_1c090 = 0;
          puStack_1c090 = &uStack_17848;
        }
        if (DAT_00bc0300 == '\0') {
          uStack_19782 = 0;
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x842cfa;
        FUN_0042d5e0(&DAT_00007f02);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x842d0b;
        puStack_1c0a0 = (ushort *)FUN_004208f0(&uStack_19870,0x2e);
        local_3448[0] = 0;
        psStack_1c088 = local_3448;
        acStack_1cbf0[0] = '\0';
        local_5448[0] = 0;
        if (cStack_1cc08 == '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842d6e;
          iVar10 = FUN_004222f0(&uStack_19870,u_http____00c80bb4,7);
          if (iVar10 != 0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842d8d;
            iVar10 = FUN_004222f0(&uStack_19870,u_www__00c80bcc,4);
            if (iVar10 != 0) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x842dc1;
              iVar10 = FUN_00421e40(puStack_1c0a0,&DAT_00c80bdc);
              if (iVar10 == 0) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x842de0;
                FUN_004308a0(local_3448,PTR_DAT_00bb6650,0x3ff);
              }
              else {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x842e02;
                uVar17 = FUN_00482700(puStack_1c0a0,acStack_1cbf0,local_5448,0);
                *(undefined8 *)(puVar23 + -0x1f28) = 0x842e11;
                FUN_00431580(local_3448,uVar17);
              }
              goto LAB_00842e11;
            }
          }
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842dac;
          FUN_004308a0(local_3448,PTR_DAT_00bb6650,0x3ff);
        }
        else {
          psStack_1c088 = (short *)0x0;
        }
LAB_00842e11:
        if (param_8 != '\0') {
          if (cStack_1c608 == '\0') {
            if (puStack_1c090 != (ushort *)0x0) {
              puStack_1c090[iStack_1c570] = 0;
            }
            psStack_1c088 = local_3448;
          }
          if ((*puStack_1c0a0 != 0) && (acStack_1cbf0[0] != '\0')) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x842e89;
            iVar10 = FUN_00421e40(puStack_1c0a0,&DAT_00c80bec);
            if ((iVar10 != 0) && (local_5448[0] != 0)) {
              psStack_1c088 = local_3448;
              if (local_3448[0] == 0) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x842ed0;
                FUN_00431580(local_3448,PTR_u_open_00bb6670);
              }
              *(undefined8 *)(puVar23 + -0x1f28) = 0x842ee9;
              FUN_00431920(local_5448,u__shell__00c80bfc,0x3ff);
              *(undefined8 *)(puVar23 + -0x1f28) = 0x842f02;
              FUN_00431920(local_5448,local_3448,0x3ff);
              *(undefined8 *)(puVar23 + -0x1f28) = 0x842f1b;
              FUN_00431920(local_5448,u__Command_00c80c14,0x3ff);
              auStack_1c078[0] = 0x7ff;
              *(undefined8 *)(puVar23 + -0x1f28) = 0x842f49;
              iVar10 = FUN_004a8470(0x80000000,local_5448,&local_5c48,auStack_1c078);
              if (iVar10 == 0) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x842f6c;
                iVar10 = FUN_004312c0(&local_5c48,&DAT_00c80c2c,3);
                if (iVar10 != 0) {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x842f8f;
                  iVar10 = FUN_004312c0(&local_5c48,&DAT_00c80c3c,2);
                  if (iVar10 != 0) {
                    if (local_5c48 == 0x22) {
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x842fc0;
                      lVar24 = FUN_00431fe0(auStack_5c46,0x22);
                      if (lVar24 == 0) {
                        local_5448[0] = 0;
                        puStack_1c0a0 = (ushort *)0x0;
                      }
                      else {
                        puStack_1c0a0 = (ushort *)(lVar24 + 2);
                        for (puStack_1c0a8 = puStack_1c0a0; *puStack_1c0a8 == 0x20;
                            puStack_1c0a8 = puStack_1c0a8 + 1) {
                        }
                        *(undefined8 *)(puVar23 + -0x1f28) = 0x843022;
                        FUN_00431630(local_5448,puStack_1c0a8,0x3ff);
                        *puStack_1c0a0 = 0;
                      }
                    }
                    else {
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x843052;
                      puStack_1c0a0 = (ushort *)FUN_00431fe0(&local_5c48,0x2e);
                      if (puStack_1c0a0 != (ushort *)0x0) {
                        *(undefined8 *)(puVar23 + -0x1f28) = 0x843085;
                        iVar10 = FUN_004222f0(puStack_1c0a0,u__exe_00c80c4c,4);
                        if (iVar10 == 0) {
                          puStack_1c0a0 = puStack_1c0a0 + 4;
                          for (puStack_1c0a8 = puStack_1c0a0; *puStack_1c0a8 == 0x20;
                              puStack_1c0a8 = puStack_1c0a8 + 1) {
                          }
                          *(undefined8 *)(puVar23 + -0x1f28) = 0x8430da;
                          FUN_00431630(local_5448,puStack_1c0a8,0x3ff);
                          *puStack_1c0a0 = 0;
                          goto LAB_00843171;
                        }
                      }
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x8430fc;
                      puStack_1c0a0 = (ushort *)FUN_00431fe0(&local_5c48,0x20);
                      if (puStack_1c0a0 == (ushort *)0x0) {
                        local_5448[0] = 0;
                      }
                      else {
                        for (puStack_1c0a8 = puStack_1c0a0; *puStack_1c0a8 == 0x20;
                            puStack_1c0a8 = puStack_1c0a8 + 1) {
                        }
                        *(undefined8 *)(puVar23 + -0x1f28) = 0x84315a;
                        FUN_00431630(local_5448,puStack_1c0a8,0x3ff);
                        *puStack_1c0a0 = 0;
                      }
                    }
LAB_00843171:
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x843184;
                    puStack_1c0a0 = (ushort *)FUN_00432130(local_5448,&DAT_00c80c3c);
                    if (puStack_1c0a0 == (ushort *)0x0) {
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x8431ad;
                      puStack_1c0a0 = (ushort *)FUN_00432130(local_5448,&DAT_00c80c5c);
                    }
                    if (puStack_1c0a0 == (ushort *)0x0) {
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x843293;
                      FUN_00431920(local_5448,&DAT_00c8073c,0x3ff);
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x8432ac;
                      FUN_00431920(local_5448,&uStack_19870,0x3ff);
                      puStack_1c0a0 = local_5448;
                    }
                    else {
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x8431ff;
                      FUN_00431630(local_2c48,local_5448,
                                   (longlong)
                                   (((longlong)puStack_1c0a0 - (longlong)local_5448) +
                                   ((longlong)puStack_1c0a0 - (longlong)local_5448 >> 0x3f & 1U)) >>
                                   1);
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x843218;
                      FUN_00431920(local_2c48,&uStack_19870,0x3ff);
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x843235;
                      FUN_00431920(local_2c48,puStack_1c0a0 + 2,0x3ff);
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x843248;
                      puVar22 = (undefined2 *)FUN_00432130(local_2c48,&DAT_00c80c6c);
                      if (puVar22 != (undefined2 *)0x0) {
                        *puVar22 = 0;
                      }
                      puStack_1c0a0 = local_2c48;
                    }
                    if ((puStack_1c090 != (ushort *)0x0) && (*puStack_1c090 != 0)) {
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x8432ee;
                      FUN_00431920(puStack_1c0a0,&DAT_00c8073c,0x3ff);
                      *(undefined8 *)(puVar23 + -0x1f28) = 0x843307;
                      FUN_00431920(puStack_1c0a0,puStack_1c090,0x3ff);
                    }
                    puStack_1c090 = puStack_1c0a0;
                    *(undefined8 *)(puVar23 + -0x1f28) = 0x84332e;
                    FUN_00431630(&uStack_19870,&local_5c48,0x3ff);
                  }
                }
              }
            }
          }
          if ((cStack_1cc98 == '\0') || (DAT_00d61320 == '\0')) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x843368;
            FUN_00431580(local_3448,u_RunAs_00c80c94);
          }
          else {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x843353;
            FUN_00431580(local_3448,u_RunAsUser_00c80c7c);
          }
        }
        if ((cStack_1cc08 == '\0') && (puStack_1c090 != (ushort *)0x0)) {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84338a;
          iVar10 = FUN_00431160(puStack_1c090);
          if (iStack_1c570 < iVar10) {
            puStack_1c090[iStack_1c570] = 0;
          }
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8433b7;
        cVar5 = FUN_00421150(&uStack_19870);
        if (cVar5 == '\0') {
          if (cStack_1c608 == '\0') {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x843426;
            cVar5 = FUN_0048fd00();
            if (cVar5 != '\0') {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x843449;
              iVar10 = FUN_004222f0(&uStack_19870,u_plugin__00c80ca4,7);
              if (iVar10 == 0) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x84346c;
                FUN_00431630(auStack_1b070,auStack_19862,0x3ff);
                if (puStack_1c090 != (ushort *)0x0) {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x843491;
                  FUN_00431920(auStack_1b070,&DAT_00c8073c,0x3ff);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x8434aa;
                  FUN_00431920(auStack_1b070,puStack_1c090,0x3ff);
                }
                *(undefined8 *)(puVar23 + -0x1f28) = 0x8434c2;
                FUN_00799f00((longlong)local_10,auStack_1b070,DAT_00bbb680);
                goto LAB_00843813;
              }
            }
          }
          if (cStack_1c608 == '\0') {
            *(undefined4 *)(puVar23 + -0x1ef0) = 0;
            *(undefined4 **)(puVar23 + -0x1ee8) = auStack_1c080;
            *(undefined4 *)(puVar23 + -0x1ef8) = uStack_1c130;
            *(ushort **)(puVar23 + -0x1f00) = &local_2448;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x84351c;
            aDStack_1c128[0] = FUN_004d2270(local_10,psStack_1c088,&uStack_19870,puStack_1c090);
            if ((psStack_1c088 == (short *)0x0) && (aDStack_1c128[0] == 2)) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x843548;
              DVar16 = GetLastError();
              if (DVar16 == 0x2e4) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x843569;
                iVar10 = FUN_00431160(puStack_1c090);
                if (iStack_1c570 < iVar10) {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x84357d;
                  uVar17 = FUN_00845aa0(0x73);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x843596;
                  FUN_00437690((longlong)local_10,uVar17,PTR_u_Total_Commander_00bb5e00,0x10);
                  aDStack_1c128[0] = 0xffffffff;
                }
                else {
                  *(undefined4 *)(puVar23 + -0x1ef0) = 0;
                  *(undefined4 **)(puVar23 + -0x1ee8) = auStack_1c080;
                  *(undefined4 *)(puVar23 + -0x1ef8) = uStack_1c130;
                  *(ushort **)(puVar23 + -0x1f00) = &local_2448;
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x8435e9;
                  aDStack_1c128[0] =
                       FUN_004d2270(local_10,&DAT_00d5bfc0,&uStack_19870,puStack_1c090);
                }
              }
            }
            if (aDStack_1c128[0] != 0xffffffff) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x843616;
              aDStack_1c128[0] = FUN_00489150((longlong)local_10,aDStack_1c128[0],&uStack_19870);
            }
          }
          else {
            *(undefined4 *)(puVar23 + -0x1ef0) = 1;
            *(undefined4 **)(puVar23 + -0x1ee8) = auStack_1c080;
            *(undefined4 *)(puVar23 + -0x1ef8) = uStack_1c130;
            *(ushort **)(puVar23 + -0x1f00) = &local_2448;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x84366a;
            aDStack_1c128[0] = FUN_004d2270(local_10,psStack_1c088,&uStack_19870,puStack_1c090);
            if ((psStack_1c088 == (short *)0x0) && (aDStack_1c128[0] == 2)) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x843696;
              DVar16 = GetLastError();
              if (DVar16 == 0x2e4) {
                *(undefined8 *)(puVar23 + -0x1f28) = 0x8436b7;
                iVar10 = FUN_00431160(puStack_1c090);
                if (iStack_1c570 < iVar10) {
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x8436cb;
                  uVar17 = FUN_00845aa0(0x73);
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x8436e4;
                  FUN_00437690((longlong)local_10,uVar17,PTR_u_Total_Commander_00bb5e00,0x10);
                  aDStack_1c128[0] = 0xffffffff;
                }
                else {
                  *(undefined4 *)(puVar23 + -0x1ef0) = 1;
                  *(undefined4 **)(puVar23 + -0x1ee8) = auStack_1c080;
                  *(undefined4 *)(puVar23 + -0x1ef8) = uStack_1c130;
                  *(ushort **)(puVar23 + -0x1f00) = &local_2448;
                  *(undefined8 *)(puVar23 + -0x1f28) = 0x843737;
                  aDStack_1c128[0] =
                       FUN_004d2270(local_10,&DAT_00d5bfc0,&uStack_19870,puStack_1c090);
                }
              }
            }
            if (aDStack_1c128[0] == 0xffffffff) {
              aDStack_1c128[0] = 2;
            }
            else {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x843760;
              aDStack_1c128[0] = FUN_00489150((longlong)local_10,aDStack_1c128[0],&uStack_19870);
            }
            *(undefined4 *)(puVar23 + -0x1ea0) = 0;
            *(undefined4 *)(puVar23 + -0x1ea8) = 0;
            *(undefined4 *)(puVar23 + -0x1eb0) = 0;
            *(undefined4 *)(puVar23 + -0x1eb8) = 0xffffffff;
            *(undefined4 *)(puVar23 + -0x1ec0) = 0;
            *(undefined4 *)(puVar23 + -0x1ec8) = 0;
            *(undefined8 *)(puVar23 + -0x1ed8) = 0;
            *(undefined4 *)(puVar23 + -0x1ee8) = 0;
            *(undefined2 **)(puVar23 + -0x1ed0) = &DAT_00d5bfc0;
            *(longlong *)(puVar23 + -0x1ee0) = (longlong)local_10;
            *(undefined1 **)(puVar23 + -0x1ef0) = &DAT_00d60920;
            *(undefined8 **)(puVar23 + -0x1ef8) = &DAT_00d8f840;
            *(undefined2 **)(puVar23 + -0x1f00) = &DAT_00d5bfc0;
            *(undefined8 *)(puVar23 + -0x1f28) = 0x843813;
            FUN_00827980(aDStack_1c128[0],auStack_1c080[0],local_3c48,0);
          }
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8433ce;
          uVar17 = FUN_004208f0(&uStack_19870,0x5c);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8433db;
          uVar18 = FUN_00845aa0(0x7e9);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8433f0;
          FUN_00437690((longlong)local_10,uVar18,uVar17,0x10);
          if (cStack_1c608 != '\0') {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x84340e;
            FUN_004cddf0(local_3c48,0);
          }
        }
LAB_00843813:
        *(undefined8 *)(puVar23 + -0x1f28) = 0x843822;
        FUN_0042d5e0(0x7f00);
        goto LAB_0084383e;
      }
      puStack_1c090 = auStack_1a05e + 7;
      if (auStack_1a05e[7] == 0x20) {
        puStack_1c090 = auStack_1a05e + 8;
      }
      *(undefined8 *)(puVar23 + -0x1f28) = 0x842439;
      FUN_00430b40(local_6848,puStack_1c090,0x3ff);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x842445;
      FUN_004217c0(local_6848);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x842456;
      pcStack_1c108 = (char *)FUN_00475960(local_6848,0x2e);
      if (pcStack_1c108 == (char *)0x0) {
LAB_00842490:
        cStack_1cc90 = '\0';
      }
      else {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x84247f;
        lVar24 = FUN_00475b00(pcStack_1c108,&DAT_00c80b80);
        if (lVar24 != 0) goto LAB_00842490;
        cStack_1cc90 = '\x01';
      }
      pcStack_1c108 = local_6848;
      if (local_6848[0] == '\0') {
        pcStack_1c108 = (char *)0x0;
      }
      if (cStack_1cc90 == '\0') {
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8424e5;
        FUN_00487120(PTR_s_Configuration_00bb6c70,PTR_s_LanguageIni_00bb7590,pcStack_1c108);
        uVar17 = *(undefined8 *)(DAT_00ba0bf0 + 0x210);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x8424f8;
        uVar17 = FUN_008fce90(uVar17);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x842519;
        FUN_00469a90(uVar17,0x419,0,0);
        *(undefined8 *)(puVar23 + -0x1f28) = 0x84251e;
        cVar5 = FUN_004aa100();
        if (cVar5 == '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84252e;
          FUN_004a7340(1);
        }
        *(undefined8 *)(puVar23 + -0x1f28) = 0x842533;
        FUN_004b5340();
        *(undefined8 *)(puVar23 + -0x1f28) = 0x842538;
        cVar5 = FUN_00a0f140();
        if (cVar5 != '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x842543;
          FUN_00a0eb70();
        }
      }
      if (pcStack_1c108 != (char *)0x0) {
        if (cStack_1cc90 == '\0') {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84259c;
          uVar17 = FUN_004208c0(local_6848,0x5c);
          *(undefined8 *)(puVar23 + -0x1f28) = 0x8425a9;
          pcStack_1c108 = (char *)FUN_00475960(uVar17,0x2e);
          if (pcStack_1c108 != (char *)0x0) {
            *(undefined8 *)(puVar23 + -0x1f28) = 0x8425d2;
            lVar24 = FUN_00475b00(pcStack_1c108,&DAT_00c80b88);
            if (lVar24 == 0) {
              *(undefined8 *)(puVar23 + -0x1f28) = 0x8425ed;
              FUN_00475620(pcStack_1c108,&DAT_00c80b80);
              pcStack_1c108 = local_6848;
              goto LAB_00842608;
            }
          }
          pcStack_1c108 = (char *)0x0;
        }
        else {
          *(undefined8 *)(puVar23 + -0x1f28) = 0x84256f;
          lVar24 = FUN_00475b00(local_6848,&DAT_00c80b80);
          if (lVar24 == 0) {
            pcStack_1c108 = (char *)0x0;
          }
        }
      }
LAB_00842608:
      *(undefined8 *)(puVar23 + -0x1f28) = 0x842622;
      FUN_00487120(PTR_s_Configuration_00bb6c70,PTR_s_Mainmenu_00bb74a0,pcStack_1c108);
      uVar17 = *(undefined8 *)(DAT_00ba0bf0 + 0x210);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x842635;
      uVar17 = FUN_008fce90(uVar17);
      *(undefined8 *)(puVar23 + -0x1f28) = 0x842656;
      FUN_00469760(uVar17,0x418,0,0);
      goto LAB_0084383e;
    }
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x8414c9;
  uVar7 = FUN_0040ca50(auStack_1a070[0]);
  *(undefined8 *)(puVar23 + -0x1f28) = 0x8414d3;
  cVar5 = FUN_00407300(uVar7);
  uStack_1cc10 = cVar5 == 'A';
  if ((bool)uStack_1cc10) {
    puStack_1c090 = auStack_1a05e + 1;
  }
  else {
    puStack_1c090 = &uStack_1a060;
  }
  uVar9 = *puStack_1c090;
  *(undefined8 *)(puVar23 + -0x1f28) = 0x84151d;
  sStack_1c670 = FUN_00421340(uVar9);
  if (sStack_1c670 == 0x4c) {
    puStack_1c090 = puStack_1c090 + 1;
    bStack_1ccd8 = 1;
  }
  else if (sStack_1c670 == 0x52) {
    puStack_1c090 = puStack_1c090 + 1;
    bStack_1ccd8 = 0;
  }
  else {
    bStack_1ccd8 = DAT_00bbb680;
  }
  *(undefined8 *)(puVar23 + -0x1f28) = 0x84158a;
  FUN_00430b40(local_6848,puStack_1c090,0x3ff);
  if (local_6848[0] == '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x841599;
    FUN_0080d9e0();
    *(undefined8 *)(puVar23 + -0x1f28) = 0x8415b0;
    FUN_004ccf50(local_6848,0,0x3ff);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x8415d3;
    cVar5 = FUN_004d2c50(local_6848,s___tab_00c80980,0,1);
    if ((cVar5 != '\0') && (local_6848[0] != '\0')) {
      *(undefined8 *)(puVar23 + -0x1f28) = 0x8415ef;
      FUN_0080da60(local_6848);
    }
  }
  if (local_6848[0] != '\0') {
    *(undefined8 *)(puVar23 + -0x1f28) = 0x84161e;
    FUN_00809140(bStack_1ccd8,local_6848,uStack_1cc10,0);
    *(undefined8 *)(puVar23 + -0x1f28) = 0x841646;
    FUN_00809140(bStack_1ccd8 == 0,local_6848,uStack_1cc10,1);
  }
  goto LAB_0084383e;
}



===== 0x87a980  FUN_0087a980  size=11003  callers=1  callees=25 =====

void FUN_0087a980(longlong *param_1,int param_2)

{
  uint uVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  int iVar5;
  char *pcVar6;
  longlong lVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  char **in_stack_fffffffffffffd08;
  char *local_2b8;
  char *local_2b0;
  char *local_2a8;
  char *local_2a0;
  undefined *local_298;
  char *local_290;
  char *local_288;
  char *local_280;
  char *local_278;
  char *local_270;
  char *local_268;
  char *local_260;
  char *local_258;
  char *local_250;
  char *local_248;
  longlong local_240;
  undefined1 local_238 [80];
  undefined1 local_1e8 [24];
  longlong local_1d0;
  undefined1 local_1c8 [80];
  undefined1 local_178 [24];
  longlong local_160;
  char local_158 [8];
  uint local_150;
  undefined4 local_148;
  ushort local_140;
  ushort local_138;
  ushort local_130;
  ushort local_128;
  ushort local_120;
  longlong *local_118;
  int local_110;
  undefined8 local_108;
  ushort local_100;
  ushort local_f8;
  ushort local_f0;
  ushort local_e8;
  ushort local_e0;
  ushort local_d8;
  ushort local_d0;
  ushort local_c8;
  ushort local_c0;
  ushort local_b8;
  longlong local_b0;
  uint local_a8 [2];
  ushort *local_a0;
  uint local_98 [2];
  uint local_90;
  uint local_88;
  uint local_80;
  uint local_78;
  uint local_70;
  byte *local_68;
  byte *local_60;
  ulonglong local_58;
  undefined4 local_50;
  int local_48 [2];
  int local_40 [2];
  uint local_38;
  longlong local_30;
  longlong local_28;
  int local_20;
  longlong *local_18;
  int local_10;
  
  local_2b8 = (char *)0x0;
  local_2b0 = (char *)0x0;
  local_278 = (char *)0x0;
  local_270 = (char *)0x0;
  local_248 = (char *)0x0;
  local_18 = param_1;
  local_10 = param_2;
  uVar3 = FUN_00410030(1,local_1c8,local_178);
  local_1d0 = FUN_00412d70(uVar3);
  if ((int)local_1d0 == 0) {
    local_118 = (longlong *)0x0;
    if (*(int *)(local_18[9] + 0x8c) == -1) {
      FUN_00878080(local_18,s_missing_PhotometricInterpretatio_00c94a58);
    }
    if (*(int *)(local_18[9] + 0x98) == 0) {
      FUN_00878080(local_18,s_missing_RowsPerStrip_00c94a90);
    }
    if (*(int *)(local_18[9] + 0x10) == 0) {
      FUN_00878080(local_18,s_missing_BitsPerSample_00c94ab8);
    }
    if (((*(int *)(local_18[9] + 0x70) != 0) && (*(int *)(local_18[9] + 0x68) != 0)) &&
       ((local_10 < 1 || (*(char *)(local_18[0xe] + 0x6e) != '\0')))) {
      local_20 = (int)((longlong)((ulonglong)*(uint *)(local_18[9] + 0x68) - 1) /
                      (longlong)(ulonglong)*(uint *)(local_18[9] + 0x98)) + 1;
      local_28 = 0;
      local_30 = 0;
      local_60 = (byte *)0x0;
      local_b0 = 0;
      local_a0 = (ushort *)0x0;
      local_a8[0] = 0;
      uVar3 = FUN_00410030(1,local_238,local_1e8);
      local_240 = FUN_00412d70(uVar3);
      if ((int)local_240 == 0) {
        FUN_0087a500(local_18,*(undefined4 *)(local_18[9] + 0xac),&local_28,local_40);
        if (local_40[0] != local_20) {
          FUN_00878080(local_18,s_number_of_StripCounts_is_wrong_00c94ae0);
        }
        FUN_0087a500(local_18,*(undefined4 *)(local_18[9] + 0xa8),&local_30,local_48);
        if (local_48[0] != local_20) {
          FUN_00878080(local_18,s_number_of_StripByteCounts_is_wro_00c94b10);
        }
        FUN_0087a700(local_18,*(undefined4 *)(local_18[9] + 0x10),&local_a0,local_98);
        if (*(uint *)(local_18[9] + 0x9c) != local_98[0]) {
          FUN_00409cf0(&local_248);
          local_248 = (char *)0x0;
          local_268 = s_Samples__00c94b48;
          FUN_00409cf0(&local_270);
          local_270 = (char *)0x0;
          FUN_0046d850(&local_270,local_98[0]);
          local_260 = local_270;
          local_258 = s_<>_SamplesPerPixel__00c94b68;
          FUN_00409cf0(&local_278);
          local_278 = (char *)0x0;
          FUN_0046d850(&local_278,*(undefined4 *)(local_18[9] + 0x9c));
          local_250 = local_278;
          FUN_00409f80(&local_248,&local_268,3);
          FUN_00878080(local_18,local_248);
        }
        if (*(int *)(local_18[9] + 0x50) != 0) {
          FUN_0087a700(local_18,*(undefined4 *)(local_18[9] + 0x50),&local_b0,local_a8);
        }
        if (local_98[0] <= local_a8[0]) {
          FUN_00409cf0(&local_278);
          local_278 = (char *)0x0;
          local_268 = s_Samples__00c94b48;
          FUN_00409cf0(&local_270);
          local_270 = (char *)0x0;
          FUN_0046d850(&local_270,local_98[0]);
          local_260 = local_270;
          local_258 = s_ExtraSampleCnt__00c94b90;
          FUN_00409cf0(&local_248);
          local_248 = (char *)0x0;
          FUN_0046d850(&local_248,local_a8[0]);
          local_250 = local_248;
          FUN_00409f80(&local_278,&local_268,3);
          FUN_00878080(local_18,local_278);
        }
        uVar9 = *(uint *)(local_18[9] + 0x8c);
        if (uVar9 < 2) {
          if ((ulonglong)local_98[0] - (ulonglong)local_a8[0] != 1) {
            FUN_00409cf0(&local_278);
            local_278 = (char *)0x0;
            FUN_00409cf0(&local_270);
            local_270 = (char *)0x0;
            FUN_0046d850(&local_270,local_98[0]);
            FUN_00409db0(&local_278,s_gray_images_expect_one_sample_pe_00c94bb8,local_270);
            FUN_00878080(local_18,local_278);
          }
        }
        else if (uVar9 == 2) {
          if ((ulonglong)local_98[0] - (ulonglong)local_a8[0] != 3) {
            FUN_00409cf0(&local_278);
            local_278 = (char *)0x0;
            FUN_00409cf0(&local_270);
            local_270 = (char *)0x0;
            FUN_0046d850(&local_270,local_98[0]);
            FUN_00409db0(&local_278,s_rgb_images_expect_three_samples_p_00c94c00,local_270);
            FUN_00878080(local_18,local_278);
          }
        }
        else if (uVar9 == 3) {
          if ((ulonglong)local_98[0] - (ulonglong)local_a8[0] != 1) {
            FUN_00409cf0(&local_278);
            local_278 = (char *)0x0;
            FUN_00409cf0(&local_270);
            local_270 = (char *)0x0;
            FUN_0046d850(&local_270,local_98[0]);
            FUN_00409db0(&local_278,s_palette_images_expect_one_sample_00c94c48,local_270);
            FUN_00878080(local_18,local_278);
          }
        }
        else if (uVar9 == 4) {
          if ((ulonglong)local_98[0] - (ulonglong)local_a8[0] != 1) {
            FUN_00409cf0(&local_278);
            local_278 = (char *)0x0;
            FUN_00409cf0(&local_270);
            local_270 = (char *)0x0;
            FUN_0046d850(&local_270,local_98[0]);
            FUN_00409db0(&local_278,s_mask_images_expect_one_sample_pe_00c94c90,local_270);
            FUN_00878080(local_18,local_278);
          }
        }
        else if ((uVar9 == 5) && ((ulonglong)local_98[0] - (ulonglong)local_a8[0] != 4)) {
          FUN_00409cf0(&local_278);
          local_278 = (char *)0x0;
          FUN_00409cf0(&local_270);
          local_270 = (char *)0x0;
          FUN_0046d850(&local_270,local_98[0]);
          FUN_00409db0(&local_278,s_cmyk_images_expect_four_samples_p_00c94cd8,local_270);
          FUN_00878080(local_18,local_278);
        }
        local_120 = 0;
        local_128 = 0;
        local_130 = 0;
        local_138 = 0;
        local_140 = 0;
        local_148 = 0;
        local_150 = 0;
        iVar8 = local_98[0] - 1;
        local_110 = 0;
        if (-1 < iVar8) {
          local_110 = -1;
          do {
            local_110 = local_110 + 1;
            if (0x40 < local_a0[local_110]) {
              FUN_00878080(local_18,s_Samples_bigger_than_64_bit_not_s_00c94d20);
            }
            if ((local_a0[local_110] & 7) != 0) {
              FUN_00878080(local_18,s_Only_samples_of_8_and_16_bit_sup_00c94d60);
            }
            local_150 = local_150 + local_a0[local_110];
          } while (local_110 < iVar8);
        }
        uVar9 = *(uint *)(local_18[9] + 0x8c);
        if (uVar9 < 2) {
          local_120 = *local_a0;
          *(ushort *)(local_18[9] + 0xd6) = local_120;
          local_110 = 0;
          if (-1 < (int)(local_a8[0] - 1)) {
            local_110 = -1;
            do {
              local_110 = local_110 + 1;
              if (*(short *)(local_b0 + (longlong)local_110 * 2) == 2) {
                local_140 = local_a0[(longlong)local_110 + 1];
                *(ushort *)(local_18[9] + 0xd8) = local_140;
              }
            } while (local_110 < (int)(local_a8[0] - 1));
          }
          if ((local_120 != 8) && (local_120 != 0x10)) {
            FUN_00878080(local_18,s_gray_image_only_supported_with_g_00c94d98);
          }
          if (((local_140 != 0) && (local_140 != 8)) && (local_140 != 0x10)) {
            FUN_00878080(local_18,s_gray_image_only_supported_with_a_00c94de8);
          }
        }
        else if (uVar9 == 2) {
          local_128 = *local_a0;
          local_130 = local_a0[1];
          local_138 = local_a0[2];
          *(ushort *)(local_18[9] + 0xd0) = local_128;
          *(ushort *)(local_18[9] + 0xd2) = local_130;
          *(ushort *)(local_18[9] + 0xd4) = local_138;
          local_110 = 0;
          if (-1 < (int)(local_a8[0] - 1)) {
            local_110 = -1;
            do {
              local_110 = local_110 + 1;
              if (*(short *)(local_b0 + (longlong)local_110 * 2) == 2) {
                local_140 = local_a0[(longlong)local_110 + 3];
                *(ushort *)(local_18[9] + 0xd8) = local_140;
              }
            } while (local_110 < (int)(local_a8[0] - 1));
          }
          if ((local_128 != 8) && (local_128 != 0x10)) {
            FUN_00878080(local_18,s_RGB_image_only_supported_with_re_00c94e38);
          }
          if ((local_130 != 8) && (local_130 != 0x10)) {
            FUN_00878080(local_18,s_RGB_image_only_supported_with_gr_00c94e80);
          }
          if ((local_138 != 8) && (local_138 != 0x10)) {
            FUN_00878080(local_18,s_RGB_image_only_supported_with_bl_00c94ed0);
          }
          if (((local_140 != 0) && (local_140 != 8)) && (local_140 != 0x10)) {
            FUN_00878080(local_18,s_RGB_image_only_supported_with_al_00c94f20);
          }
        }
        else if (uVar9 == 5) {
          local_128 = *local_a0;
          local_130 = local_a0[1];
          local_138 = local_a0[2];
          local_120 = local_a0[3];
          *(ushort *)(local_18[9] + 0xd0) = local_128;
          *(ushort *)(local_18[9] + 0xd2) = local_130;
          *(ushort *)(local_18[9] + 0xd4) = local_138;
          *(ushort *)(local_18[9] + 0xd6) = local_120;
          local_110 = 0;
          if (-1 < (int)(local_a8[0] - 1)) {
            local_110 = -1;
            do {
              local_110 = local_110 + 1;
              if (*(short *)(local_b0 + (longlong)local_110 * 2) == 2) {
                local_140 = local_a0[(longlong)local_110 + 4];
                *(ushort *)(local_18[9] + 0xd8) = local_140;
              }
            } while (local_110 < (int)(local_a8[0] - 1));
          }
          if ((local_128 != 8) && (local_128 != 0x10)) {
            FUN_00878080(local_18,s_CMYK_image_only_supported_with_c_00c94f70);
          }
          if ((local_130 != 8) && (local_130 != 0x10)) {
            FUN_00878080(local_18,s_CMYK_image_only_supported_with_m_00c94fc0);
          }
          if ((local_138 != 8) && (local_138 != 0x10)) {
            FUN_00878080(local_18,s_CMYK_image_only_supported_with_y_00c95010);
          }
          if ((local_120 != 8) && (local_120 != 0x10)) {
            FUN_00878080(local_18,s_CMYK_image_only_supported_with_b_00c95060);
          }
          if (((local_140 != 0) && (local_140 != 8)) && (local_140 != 0x10)) {
            FUN_00878080(local_18,s_CMYK_image_only_supported_with_a_00c950b0);
          }
        }
        uVar4 = (ulonglong)local_120 + (ulonglong)local_128 + (ulonglong)local_130 +
                (ulonglong)local_138 + (ulonglong)local_140 >> 3;
        uVar2 = (undefined4)uVar4;
        local_148._0_2_ = (undefined2)uVar4;
        *(undefined2 *)(local_18[9] + 0xda) = (undefined2)local_148;
        local_148 = uVar2;
        if (1 < *(uint *)(local_18[9] + 0x54)) {
          FUN_00409cf0(&local_278);
          local_278 = (char *)0x0;
          FUN_00409cf0(&local_270);
          local_270 = (char *)0x0;
          FUN_0046d850(&local_270,*(undefined4 *)(local_18[9] + 0x54));
          FUN_00409db0(&local_278,s_FillOrder_unsupported__00c95100,local_270);
          FUN_00878080(local_18,local_278);
        }
        local_38 = 0xffffffff;
        do {
          local_38 = local_38 + 1;
          if ((local_a0[local_38] != 8) && (local_a0[local_38] != 0x10)) {
            FUN_00409cf0(&local_278);
            local_278 = (char *)0x0;
            FUN_00409cf0(&local_270);
            local_270 = (char *)0x0;
            FUN_0046d660(&local_270,local_a0[local_38]);
            FUN_00409db0(&local_278,s_SampleBits_unsupported__00c95128,local_270);
            FUN_00878080(local_18,local_278);
          }
        } while (local_38 < local_98[0] - 1);
        FUN_0087e9c0(local_18[0xe],local_18[9]);
        local_118 = *(longlong **)(local_18[0xe] + 200);
        if (local_18[6] != 0) {
          (*(code *)local_18[6])(local_18[7],local_18,&local_118);
          *(longlong **)(local_18[0xe] + 200) = local_118;
        }
        if (local_118 == (longlong *)0x0) goto LAB_0087d3c2;
        FUN_0087e6a0(local_118);
        FUN_00409cf0(&local_278);
        local_278 = (char *)0x0;
        FUN_0046d850(&local_278,*(undefined4 *)(local_18[9] + 0x8c));
        FUN_0086c840(local_118,s_TiffPhotoMetricInterpretation_00c95158,local_278);
        if (*(longlong *)(local_18[9] + 8) != 0) {
          FUN_0086c840(local_118,s_TiffArtist_00c95188,*(undefined8 *)(local_18[9] + 8));
        }
        if (*(longlong *)(local_18[9] + 0x38) != 0) {
          FUN_0086c840(local_118,s_TiffCopyright_00c951a8,*(undefined8 *)(local_18[9] + 0x38));
        }
        if (*(longlong *)(local_18[9] + 0x48) != 0) {
          FUN_0086c840(local_118,s_TiffDocumentName_00c951c8,*(undefined8 *)(local_18[9] + 0x48));
        }
        if (*(longlong *)(local_18[9] + 0x40) != 0) {
          FUN_0086c840(local_118,s_TiffDateTime_00c951f0,*(undefined8 *)(local_18[9] + 0x40));
        }
        if (*(longlong *)(local_18[9] + 0x60) != 0) {
          FUN_0086c840(local_118,s_TiffImageDescription_00c95210,*(undefined8 *)(local_18[9] + 0x60)
                      );
        }
        if (7 < *(int *)(local_18[9] + 0x88) - 1U) {
          *(undefined4 *)(local_18[9] + 0x88) = 1;
        }
        FUN_00409cf0(&local_278);
        local_278 = (char *)0x0;
        FUN_0046d850(&local_278,*(undefined4 *)(local_18[9] + 0x88));
        FUN_0086c840(local_118,s_TiffOrientation_00c95238,local_278);
        if (*(int *)(local_18[9] + 0x94) != 0) {
          FUN_00409cf0(&local_278);
          local_278 = (char *)0x0;
          FUN_0046d850(&local_278,*(undefined4 *)(local_18[9] + 0x94));
          FUN_0086c840(local_118,s_TiffResolutionUnit_00c95258,local_278);
        }
        if ((*(int *)(local_18[9] + 0xb4) != 0) || (*(int *)(local_18[9] + 0xb8) != 0)) {
          FUN_00409cf0(&local_278);
          local_278 = (char *)0x0;
          FUN_0087e420(&local_278,local_18[9] + 0xb4);
          FUN_0086c840(local_118,s_TiffXResolution_00c95280,local_278);
        }
        if ((*(int *)(local_18[9] + 0xbc) != 0) || (*(int *)(local_18[9] + 0xc0) != 0)) {
          FUN_00409cf0(&local_278);
          local_278 = (char *)0x0;
          FUN_0087e420(&local_278,local_18[9] + 0xbc);
          FUN_0086c840(local_118,s_TiffYResolution_00c952a0,local_278);
        }
        FUN_00409cf0(&local_278);
        local_278 = (char *)0x0;
        FUN_0046d660(&local_278,*(undefined2 *)(local_18[9] + 0xd0));
        FUN_0086c840(local_118,s_TiffRedBits_00c952c0,local_278);
        FUN_00409cf0(&local_278);
        local_278 = (char *)0x0;
        FUN_0046d660(&local_278,*(undefined2 *)(local_18[9] + 0xd2));
        FUN_0086c840(local_118,s_TiffGreenBits_00c952e0,local_278);
        FUN_00409cf0(&local_278);
        local_278 = (char *)0x0;
        FUN_0046d660(&local_278,*(undefined2 *)(local_18[9] + 0xd4));
        FUN_0086c840(local_118,s_TiffBlueBits_00c95300,local_278);
        FUN_00409cf0(&local_278);
        local_278 = (char *)0x0;
        FUN_0046d660(&local_278,*(undefined2 *)(local_18[9] + 0xd6));
        FUN_0086c840(local_118,s_TiffGrayBits_00c95320,local_278);
        FUN_00409cf0(&local_278);
        local_278 = (char *)0x0;
        FUN_0046d660(&local_278,*(undefined2 *)(local_18[9] + 0xd8));
        FUN_0086c840(local_118,s_TiffAlphaBits_00c95340,local_278);
        uVar9 = *(uint *)(local_18[9] + 0x88);
        if (uVar9 < 5) {
          (**(code **)(*local_118 + 0x128))
                    (local_118,*(undefined4 *)(local_18[9] + 0x70),
                     *(undefined4 *)(local_18[9] + 0x68));
        }
        else if ((uVar9 != 4) && (uVar9 - 5 < 4)) {
          (**(code **)(*local_118 + 0x128))
                    (local_118,*(undefined4 *)(local_18[9] + 0x68),
                     *(undefined4 *)(local_18[9] + 0x70));
        }
        local_70 = 0;
        uVar9 = local_20 - 1;
        local_38 = 0xffffffff;
        do {
          local_38 = local_38 + 1;
          local_158[0] = '\x01';
          FUN_004ed100(&local_258,0,0,0,(ulonglong)in_stack_fffffffffffffd08 & 0xffffffff00000000);
          in_stack_fffffffffffffd08 = &local_258;
          (**(code **)(*local_18 + 200))(local_18,1,0,0,in_stack_fffffffffffffd08,0,local_158);
          if (local_158[0] == '\0') break;
          local_50 = *(undefined4 *)(local_28 + (ulonglong)local_38 * 4);
          local_58 = (ulonglong)*(uint *)(local_30 + (ulonglong)local_38 * 4);
          if (local_58 != 0) {
            FUN_00412f80(&local_60,local_58);
            FUN_00878240(local_18,local_50);
            (**(code **)(*(longlong *)local_18[0xd] + 0x100))
                      (local_18[0xd],local_60,local_58 & 0xffffffff);
            iVar8 = *(int *)(local_18[9] + 0x2c);
            iVar5 = iVar8;
            if (iVar8 == 0) {
LAB_0087bec6:
              FUN_00409cf0(&local_278,iVar5);
              local_278 = (char *)0x0;
              local_260 = s_compression_00c95360;
              FUN_00409cf0(&local_270);
              local_270 = (char *)0x0;
              FUN_0046d850(&local_270,*(undefined4 *)(local_18[9] + 0x2c));
              local_258 = local_270;
              local_250 = s_not_supported_yet_00c95380;
              FUN_00409f80(&local_278,&local_260,2);
              FUN_00878080(local_18,local_278);
            }
            else if (iVar8 != 1) {
              if (iVar8 == 2) {
                FUN_0087d4f0(local_18,&local_60,&local_58);
              }
              else {
                iVar5 = iVar8 + -5;
                if (iVar8 != 5) goto LAB_0087bec6;
                FUN_0087d6e0(local_18,&local_60,&local_58);
              }
            }
            if (0 < (longlong)local_58) {
              local_250 = (char *)((ulonglong)*(uint *)(local_18[9] + 0x68) - (ulonglong)local_70);
              local_258 = (char *)(ulonglong)*(uint *)(local_18[9] + 0x98);
              if ((longlong)local_258 < (longlong)local_250) {
                pcVar6 = local_258;
              }
              else {
                pcVar6 = local_250;
              }
              local_160 = (longlong)pcVar6 *
                          ((ulonglong)local_150 * (ulonglong)*(uint *)(local_18[9] + 0x70) + 7 >> 3)
              ;
              if ((longlong)local_58 < local_160) {
                FUN_00409cf0(&local_278);
                local_278 = (char *)0x0;
                local_2a8 = s_TFPReaderTiff_ReadImage_Strip_to_00c953a8;
                FUN_00409cf0(&local_270);
                local_270 = (char *)0x0;
                FUN_0046d760(&local_270,local_58);
                local_2a0 = local_270;
                local_298 = &DAT_00c953f0;
                FUN_00409cf0(&local_2b0);
                local_2b0 = (char *)0x0;
                FUN_0046d850(&local_2b0,local_70);
                local_290 = local_2b0;
                local_288 = s_expected__00c95408;
                FUN_00409cf0(&local_2b8);
                local_2b8 = (char *)0x0;
                FUN_0046d760(&local_2b8,local_160);
                local_280 = local_2b8;
                FUN_00409f80(&local_278,&local_2a8,5);
                FUN_00878080(local_18,local_278);
              }
              local_68 = local_60;
              local_88 = 0;
              local_90 = 0;
              iVar8 = *(int *)(local_18[9] + 0x98);
              local_78 = 0xffffffff;
              do {
                local_78 = local_78 + 1;
                if (*(uint *)(local_18[9] + 0x68) <= local_70) break;
                local_d0 = 0;
                local_e0 = 0;
                local_f0 = 0;
                local_c0 = 0;
                local_100 = 0;
                iVar5 = *(int *)(local_18[9] + 0x70);
                local_80 = 0xffffffff;
                do {
                  local_80 = local_80 + 1;
                  uVar1 = *(uint *)(local_18[9] + 0x8c);
                  if (uVar1 < 2) {
                    local_280 = (char *)CONCAT62(local_280._2_6_,*(short *)(local_18[9] + 0x30));
                    if (local_120 == 8) {
                      local_b8 = (ushort)*local_68;
                      if (*(short *)(local_18[9] + 0x30) == 2) {
                        if (local_80 != 0) {
                          local_b8 = local_b8 + local_c0 & 0xff;
                        }
                        local_c0 = local_b8;
                      }
                      local_b8 = local_b8 * 0x101;
                      local_68 = local_68 + 1;
                    }
                    else if (local_120 == 0x10) {
                      local_b8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_b8 = local_b8 + local_c0;
                        }
                        local_c0 = local_b8;
                      }
                      local_68 = local_68 + 2;
                    }
                    if (*(int *)(local_18[9] + 0x8c) == 0) {
                      local_b8 = -local_b8 - 1;
                    }
                    local_f8 = 0xffff;
                    iVar10 = local_a8[0] - 1;
                    local_110 = 0;
                    if (-1 < iVar10) {
                      local_110 = -1;
                      do {
                        local_110 = local_110 + 1;
                        if (*(short *)(local_b0 + (longlong)local_110 * 2) == 2) {
                          local_280 = (char *)CONCAT62(local_280._2_6_,
                                                       *(short *)(local_18[9] + 0x30));
                          if (local_140 == 8) {
                            local_f8 = (ushort)*local_68;
                            if (*(short *)(local_18[9] + 0x30) == 2) {
                              if (local_80 != 0) {
                                local_f8 = local_f8 + local_100 & 0xff;
                              }
                              local_100 = local_f8;
                            }
                            local_f8 = local_f8 * 0x101;
                            local_68 = local_68 + 1;
                          }
                          else if (local_140 == 0x10) {
                            local_f8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                            if ((short)local_280 == 2) {
                              if (local_80 != 0) {
                                local_f8 = local_f8 + local_100;
                              }
                              local_100 = local_f8;
                            }
                            local_68 = local_68 + 2;
                          }
                        }
                        else {
                          local_68 = local_68 +
                                     ((longlong)
                                      (ulonglong)*(ushort *)(local_b0 + (longlong)local_110 * 2) >>
                                     3);
                        }
                      } while (local_110 < iVar10);
                    }
                    local_108 = FUN_0086f0b0(local_b8,local_b8,local_b8,local_f8);
                  }
                  else if (uVar1 == 2) {
                    local_280._0_2_ = *(short *)(local_18[9] + 0x30);
                    if (local_128 == 8) {
                      local_c8 = (ushort)*local_68;
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_c8 = local_c8 + local_d0 & 0xff;
                        }
                        local_d0 = local_c8;
                      }
                      local_c8 = local_c8 * 0x101;
                      local_68 = local_68 + 1;
                    }
                    else if (local_128 == 0x10) {
                      local_c8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_c8 = local_c8 + local_d0;
                        }
                        local_d0 = local_c8;
                      }
                      local_68 = local_68 + 2;
                    }
                    local_280._0_2_ = *(short *)(local_18[9] + 0x30);
                    if (local_130 == 8) {
                      local_d8 = (ushort)*local_68;
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_d8 = local_d8 + local_e0 & 0xff;
                        }
                        local_e0 = local_d8;
                      }
                      local_d8 = local_d8 * 0x101;
                      local_68 = local_68 + 1;
                    }
                    else if (local_130 == 0x10) {
                      local_d8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_d8 = local_d8 + local_e0;
                        }
                        local_e0 = local_d8;
                      }
                      local_68 = local_68 + 2;
                    }
                    local_280 = (char *)CONCAT62(local_280._2_6_,*(short *)(local_18[9] + 0x30));
                    if (local_138 == 8) {
                      local_e8 = (ushort)*local_68;
                      if (*(short *)(local_18[9] + 0x30) == 2) {
                        if (local_80 != 0) {
                          local_e8 = local_e8 + local_f0 & 0xff;
                        }
                        local_f0 = local_e8;
                      }
                      local_e8 = local_e8 * 0x101;
                      local_68 = local_68 + 1;
                    }
                    else if (local_138 == 0x10) {
                      local_e8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_e8 = local_e8 + local_f0;
                        }
                        local_f0 = local_e8;
                      }
                      local_68 = local_68 + 2;
                    }
                    local_f8 = 0xffff;
                    iVar10 = local_a8[0] - 1;
                    local_110 = 0;
                    if (-1 < iVar10) {
                      local_110 = -1;
                      do {
                        local_110 = local_110 + 1;
                        if (*(short *)(local_b0 + (longlong)local_110 * 2) == 2) {
                          local_280 = (char *)CONCAT62(local_280._2_6_,
                                                       *(short *)(local_18[9] + 0x30));
                          if (local_140 == 8) {
                            local_f8 = (ushort)*local_68;
                            if (*(short *)(local_18[9] + 0x30) == 2) {
                              if (local_80 != 0) {
                                local_f8 = local_f8 + local_100 & 0xff;
                              }
                              local_100 = local_f8;
                            }
                            local_f8 = local_f8 * 0x101;
                            local_68 = local_68 + 1;
                          }
                          else if (local_140 == 0x10) {
                            local_f8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                            if ((short)local_280 == 2) {
                              if (local_80 != 0) {
                                local_f8 = local_f8 + local_100;
                              }
                              local_100 = local_f8;
                            }
                            local_68 = local_68 + 2;
                          }
                        }
                        else {
                          local_68 = local_68 +
                                     ((longlong)
                                      (ulonglong)*(ushort *)(local_b0 + (longlong)local_110 * 2) >>
                                     3);
                        }
                      } while (local_110 < iVar10);
                    }
                    local_108 = FUN_0086f0b0(local_c8,local_d8,local_e8,local_f8);
                  }
                  else if (uVar1 == 5) {
                    local_280._0_2_ = *(short *)(local_18[9] + 0x30);
                    if (local_128 == 8) {
                      local_c8 = (ushort)*local_68;
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_c8 = local_c8 + local_d0 & 0xff;
                        }
                        local_d0 = local_c8;
                      }
                      local_c8 = local_c8 * 0x101;
                      local_68 = local_68 + 1;
                    }
                    else if (local_128 == 0x10) {
                      local_c8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_c8 = local_c8 + local_d0;
                        }
                        local_d0 = local_c8;
                      }
                      local_68 = local_68 + 2;
                    }
                    local_280._0_2_ = *(short *)(local_18[9] + 0x30);
                    if (local_130 == 8) {
                      local_d8 = (ushort)*local_68;
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_d8 = local_d8 + local_e0 & 0xff;
                        }
                        local_e0 = local_d8;
                      }
                      local_d8 = local_d8 * 0x101;
                      local_68 = local_68 + 1;
                    }
                    else if (local_130 == 0x10) {
                      local_d8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_d8 = local_d8 + local_e0;
                        }
                        local_e0 = local_d8;
                      }
                      local_68 = local_68 + 2;
                    }
                    local_280._0_2_ = *(short *)(local_18[9] + 0x30);
                    if (local_138 == 8) {
                      local_e8 = (ushort)*local_68;
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_e8 = local_e8 + local_f0 & 0xff;
                        }
                        local_f0 = local_e8;
                      }
                      local_e8 = local_e8 * 0x101;
                      local_68 = local_68 + 1;
                    }
                    else if (local_138 == 0x10) {
                      local_e8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_e8 = local_e8 + local_f0;
                        }
                        local_f0 = local_e8;
                      }
                      local_68 = local_68 + 2;
                    }
                    local_280 = (char *)CONCAT62(local_280._2_6_,*(short *)(local_18[9] + 0x30));
                    if (local_120 == 8) {
                      local_b8 = (ushort)*local_68;
                      if (*(short *)(local_18[9] + 0x30) == 2) {
                        if (local_80 != 0) {
                          local_b8 = local_b8 + local_c0 & 0xff;
                        }
                        local_c0 = local_b8;
                      }
                      local_b8 = local_b8 * 0x101;
                      local_68 = local_68 + 1;
                    }
                    else if (local_120 == 0x10) {
                      local_b8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                      if ((short)local_280 == 2) {
                        if (local_80 != 0) {
                          local_b8 = local_b8 + local_c0;
                        }
                        local_c0 = local_b8;
                      }
                      local_68 = local_68 + 2;
                    }
                    local_f8 = 0xffff;
                    iVar10 = local_a8[0] - 1;
                    local_110 = 0;
                    if (-1 < iVar10) {
                      local_110 = -1;
                      do {
                        local_110 = local_110 + 1;
                        if (*(short *)(local_b0 + (longlong)local_110 * 2) == 2) {
                          local_280 = (char *)CONCAT62(local_280._2_6_,
                                                       *(short *)(local_18[9] + 0x30));
                          if (local_140 == 8) {
                            local_f8 = (ushort)*local_68;
                            if (*(short *)(local_18[9] + 0x30) == 2) {
                              if (local_80 != 0) {
                                local_f8 = local_f8 + local_100 & 0xff;
                              }
                              local_100 = local_f8;
                            }
                            local_f8 = local_f8 * 0x101;
                            local_68 = local_68 + 1;
                          }
                          else if (local_140 == 0x10) {
                            local_f8 = FUN_0087d480(local_18,*(undefined2 *)local_68);
                            if ((short)local_280 == 2) {
                              if (local_80 != 0) {
                                local_f8 = local_f8 + local_100;
                              }
                              local_100 = local_f8;
                            }
                            local_68 = local_68 + 2;
                          }
                        }
                        else {
                          local_68 = local_68 +
                                     ((longlong)
                                      (ulonglong)*(ushort *)(local_b0 + (longlong)local_110 * 2) >>
                                     3);
                        }
                      } while (local_110 < iVar10);
                    }
                    lVar7 = (0xffff - (ulonglong)local_c8) - (ulonglong)local_120;
                    if (lVar7 < 0) {
                      local_c8 = 0;
                    }
                    else {
                      local_c8 = (ushort)lVar7;
                    }
                    lVar7 = (0xffff - (ulonglong)local_d8) - (ulonglong)local_120;
                    if (lVar7 < 0) {
                      local_d8 = 0;
                    }
                    else {
                      local_d8 = (ushort)lVar7;
                    }
                    local_280 = (char *)((0xffff - (ulonglong)local_e8) - (ulonglong)local_120);
                    if ((longlong)local_280 < 0) {
                      local_e8 = 0;
                    }
                    else {
                      local_e8 = (ushort)local_280;
                    }
                    local_108 = FUN_0086f0b0(local_c8,local_d8,local_e8,local_f8);
                  }
                  else {
                    FUN_00409cf0(&local_2b8,uVar1 - 5);
                    local_2b8 = (char *)0x0;
                    local_290 = s_PhotometricInterpretation__00c95428;
                    FUN_00409cf0(&local_2b0);
                    local_2b0 = (char *)0x0;
                    FUN_0046d850(&local_2b0,*(undefined4 *)(local_18[9] + 0x8c));
                    local_288 = local_2b0;
                    local_280 = s_not_supported_00c95458;
                    FUN_00409f80(&local_2b8,&local_290,2);
                    FUN_00878080(local_18,local_2b8);
                  }
                  iVar10 = *(int *)(local_18[9] + 0x88);
                  if (iVar10 != 0) {
                    if (iVar10 == 1) {
                      local_88 = local_80;
                      local_90 = local_70;
                    }
                    else if (iVar10 == 2) {
                      local_88 = (*(int *)(local_18[9] + 0x70) - local_80) - 1;
                      local_90 = local_70;
                    }
                    else if (iVar10 == 3) {
                      local_88 = (*(int *)(local_18[9] + 0x70) - local_80) - 1;
                      local_90 = (*(int *)(local_18[9] + 0x68) - local_70) - 1;
                    }
                    else if (iVar10 == 4) {
                      local_88 = local_80;
                      local_90 = *(int *)(local_18[9] + 0x68) - local_70;
                    }
                    else if (iVar10 == 5) {
                      local_88 = local_70;
                      local_90 = local_80;
                    }
                    else if (iVar10 == 6) {
                      local_88 = (*(int *)(local_18[9] + 0x68) - local_70) - 1;
                      local_90 = local_80;
                    }
                    else if (iVar10 == 7) {
                      local_88 = (*(int *)(local_18[9] + 0x68) - local_70) - 1;
                      local_90 = (*(int *)(local_18[9] + 0x70) - local_80) - 1;
                    }
                    else if (iVar10 == 8) {
                      local_88 = local_70;
                      local_90 = (*(int *)(local_18[9] + 0x70) - local_80) - 1;
                    }
                  }
                  FUN_0086c9d0(local_118,local_88,local_90,&local_108);
                } while (local_80 < iVar5 - 1U);
                local_70 = local_70 + 1;
              } while (local_78 < iVar8 - 1U);
            }
          }
        } while (local_38 < uVar9);
      }
      while( true ) {
        FUN_00410430();
        FUN_00412f80(&local_b0,0);
        FUN_00412f80(&local_a0,0);
        FUN_00412f80(&local_28,0);
        FUN_00412f80(&local_30,0);
        FUN_00412f80(&local_60,0);
        FUN_0087e9c0(local_18[0xe],local_18[9]);
        if ((local_240 == 0) || ((local_240 != 1 && (local_240 == 2)))) break;
        FUN_00410620();
LAB_0087d3c2:
        local_240 = 2;
      }
    }
  }
  FUN_00410430();
  FUN_00409cf0(&local_2b8);
  local_2b8 = (char *)0x0;
  FUN_00409cf0(&local_2b0);
  local_2b0 = (char *)0x0;
  FUN_00409cf0(&local_278);
  local_278 = (char *)0x0;
  FUN_00409cf0(&local_270);
  local_270 = (char *)0x0;
  FUN_00409cf0(&local_248);
  local_248 = (char *)0x0;
  if (local_1d0 != 0) {
    FUN_00410620();
  }
  return;
}



===== 0x78a380  FUN_0078a380  size=1678  callers=3  callees=10 =====

undefined8 FUN_0078a380(longlong param_1)

{
  FARPROC pFVar1;
  undefined8 uVar2;
  bool bVar3;
  undefined4 uVar4;
  undefined1 local_110 [264];
  
  if (*(longlong *)(param_1 + 0x520) == 0) {
    bVar3 = false;
    if (*(char *)(param_1 + 0xd3c) != '\0') {
      FUN_00475a60(local_110,param_1 + 0xd3c,0x103);
      FUN_0041f1c0(local_110,0x103);
      *(undefined1 *)(param_1 + 0xe4a) = 0;
      uVar4 = 0x103;
      uVar2 = FUN_004208c0(local_110,0x5c);
      FUN_00485310(PTR_s_ReplaceIniLocation_00bb98f0,uVar2,&DAT_00c66f68,param_1 + 0xe4a,uVar4);
      if ((*(char *)(param_1 + 0xe4a) == '\0') || (*(char *)(param_1 + 0xe4a) == '*')) {
        FUN_00a5dda0(local_110);
      }
      if (DAT_00d612f0 == '\0') {
        *(undefined8 *)(param_1 + 0x520) = 0;
      }
      else {
        uVar2 = FUN_008d5ad0(local_110);
        *(undefined8 *)(param_1 + 0x520) = uVar2;
      }
      bVar3 = *(longlong *)(param_1 + 0x520) != 0;
      FUN_00a5e1c0();
    }
    if (*(longlong *)(param_1 + 0x520) == 0) {
      uVar2 = 1;
    }
    else {
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsInit_00c66f70);
      *(FARPROC *)(param_1 + 0xf50) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsInitW_00c66f78);
      *(FARPROC *)(param_1 + 0xf58) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsSetCryptCallback_00c66f80);
      *(FARPROC *)(param_1 + 0xf60) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsSetCryptCallbackW_00c66f98);
      *(FARPROC *)(param_1 + 0xf68) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsFindFirst_00c66fb0);
      *(FARPROC *)(param_1 + 0xf70) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsFindFirstW_00c66fc0);
      *(FARPROC *)(param_1 + 0xf78) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsFindNext_00c66fd0);
      *(FARPROC *)(param_1 + 0xf80) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsFindNextW_00c66fe0);
      *(FARPROC *)(param_1 + 0xf88) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsFindClose_00c66ff0);
      *(FARPROC *)(param_1 + 0xf90) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsGetFile_00c67000);
      *(FARPROC *)(param_1 + 0xf98) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsGetFileW_00c67010);
      *(FARPROC *)(param_1 + 4000) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsPutFile_00c67020);
      *(FARPROC *)(param_1 + 0xfa8) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsPutFileW_00c67030);
      *(FARPROC *)(param_1 + 0xfb0) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsDeleteFile_00c67040);
      *(FARPROC *)(param_1 + 0xfb8) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsDeleteFileW_00c67050);
      *(FARPROC *)(param_1 + 0xfc0) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsRemoveDir_00c67060);
      *(FARPROC *)(param_1 + 0xfc8) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsRemoveDirW_00c67070);
      *(FARPROC *)(param_1 + 0xfd0) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsRenMovFile_00c67080);
      *(FARPROC *)(param_1 + 0xfd8) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsRenMovFileW_00c67090);
      *(FARPROC *)(param_1 + 0xfe0) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsMkDir_00c670a0);
      *(FARPROC *)(param_1 + 0xfe8) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsMkDirW_00c670a8);
      *(FARPROC *)(param_1 + 0xff0) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsSetAttr_00c670b8);
      *(FARPROC *)(param_1 + 0xff8) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsSetAttrW_00c670c8);
      *(FARPROC *)(param_1 + 0x1000) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsSetTime_00c670d8);
      *(FARPROC *)(param_1 + 0x1008) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsSetTimeW_00c670e8);
      *(FARPROC *)(param_1 + 0x1010) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsExecuteFile_00c670f8);
      *(FARPROC *)(param_1 + 0x1018) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsExecuteFileW_00c67108);
      *(FARPROC *)(param_1 + 0x1020) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsDisconnect_00c67118);
      *(FARPROC *)(param_1 + 0x1028) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsDisconnectW_00c67128);
      *(FARPROC *)(param_1 + 0x1030) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsStatusInfo_00c67138);
      *(FARPROC *)(param_1 + 0x1038) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsStatusInfoW_00c67148);
      *(FARPROC *)(param_1 + 0x1040) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsExtractCustomIcon_00c67158);
      *(FARPROC *)(param_1 + 0x1048) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsExtractCustomIconW_00c67170);
      *(FARPROC *)(param_1 + 0x1050) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsSetDefaultParams_00c67188);
      *(FARPROC *)(param_1 + 0x1058) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsGetPreviewBitmap_00c671a0);
      *(FARPROC *)(param_1 + 0x1060) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsGetPreviewBitmapW_00c671b8);
      *(FARPROC *)(param_1 + 0x1068) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsLinksToLocalFiles_00c671d0);
      *(FARPROC *)(param_1 + 0x1070) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsGetLocalName_00c671e8);
      *(FARPROC *)(param_1 + 0x1078) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsGetLocalNameW_00c671f8);
      *(FARPROC *)(param_1 + 0x1080) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsGetBackgroundFlags_00c67208);
      *(FARPROC *)(param_1 + 0x1088) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsServerSupportsChecksums_00c67220);
      *(FARPROC *)(param_1 + 0x1090) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsServerSupportsChecksumsW_00c67240);
      *(FARPROC *)(param_1 + 0x1098) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsStartFileChecksum_00c67260);
      *(FARPROC *)(param_1 + 0x10a0) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsStartFileChecksumW_00c67278);
      *(FARPROC *)(param_1 + 0x10a8) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsGetFileChecksumResult_00c67290);
      *(FARPROC *)(param_1 + 0x10b0) = pFVar1;
      pFVar1 = GetProcAddress(*(HMODULE *)(param_1 + 0x520),s_FsGetFileChecksumResultW_00c672a8);
      *(FARPROC *)(param_1 + 0x10b8) = pFVar1;
      if (((((*(longlong *)(param_1 + 0xf50) != 0) && (*(longlong *)(param_1 + 0xf70) != 0)) &&
           (*(longlong *)(param_1 + 0xf80) != 0)) && (*(longlong *)(param_1 + 0xf90) != 0)) ||
         (((bVar3 && (*(longlong *)(param_1 + 0xf58) != 0)) &&
          ((*(longlong *)(param_1 + 0xf78) != 0 &&
           ((*(longlong *)(param_1 + 0xf88) != 0 && (*(longlong *)(param_1 + 0xf90) != 0)))))))) {
        *(bool *)(param_1 + 0xe49) = *(longlong *)(param_1 + 0xf78) != 0;
        FUN_00a23730(param_1);
        uVar2 = 0;
      }
      else {
        FreeLibrary(*(HMODULE *)(param_1 + 0x520));
        *(undefined8 *)(param_1 + 0x520) = 0;
        uVar2 = 2;
      }
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



===== 0xa5ae30  FUN_00a5ae30  size=2288  callers=0  callees=2 =====

void FUN_00a5ae30(longlong *param_1,undefined8 *param_2,byte param_3)

{
  longlong local_40;
  longlong **local_38;
  longlong *local_30;
  
  if (param_3 == 0) {
    FUN_00409cf0(param_2);
    *param_2 = &DAT_00d0acf8;
  }
  else if (param_3 == 1) {
    FUN_00409cf0(param_2);
    *param_2 = &DAT_00d0a9d0;
  }
  else if (param_3 == 2) {
    FUN_00409cf0(param_2);
    *param_2 = &DAT_00d0a9e8;
  }
  else if (param_3 == 3) {
    FUN_00409cf0(param_2);
    *param_2 = &DAT_00d0aa80;
  }
  else if (param_3 == 4) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYOF_00d0abf0;
  }
  else if (param_3 == 5) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYBUT_00d0ac08;
  }
  else if (param_3 == 6) {
    FUN_00409cf0(param_2);
    *param_2 = s_BRANCH_00d0ac60;
  }
  else if (param_3 == 7) {
    FUN_00409cf0(param_2);
    *param_2 = &DAT_00d0ace0;
  }
  else if (param_3 == 8) {
    FUN_00409cf0(param_2);
    *param_2 = s_EXACTLY_00d0ac78;
  }
  else if (param_3 == 9) {
    FUN_00409cf0(param_2);
    *param_2 = s_NOTHING_00d0acb0;
  }
  else if (param_3 == 10) {
    FUN_00409cf0(param_2);
    *param_2 = &DAT_00d0ad88;
  }
  else if (param_3 == 0xb) {
    FUN_00409cf0(param_2);
    *param_2 = &DAT_00d0ada0;
  }
  else if (param_3 == 0xc) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYDIGIT_00d0aaf0;
  }
  else if (param_3 == 0xd) {
    FUN_00409cf0(param_2);
    *param_2 = s_NOTDIGIT_00d0ab10;
  }
  else if (param_3 == 0xe) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYLETTER_00d0aab0;
  }
  else if (param_3 == 0xf) {
    FUN_00409cf0(param_2);
    *param_2 = s_NOTLETTER_00d0aad0;
  }
  else if (param_3 == 0x10) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYSPACE_00d0ab30;
  }
  else if (param_3 == 0x11) {
    FUN_00409cf0(param_2);
    *param_2 = s_NOTSPACE_00d0ab50;
  }
  else if (param_3 == 0x12) {
    FUN_00409cf0(param_2);
    *param_2 = s_BRACES_00d0adb8;
  }
  else if (param_3 == 0x13) {
    FUN_00409cf0(param_2);
    *param_2 = s_COMMENT_00d0acc8;
  }
  else if (param_3 == 0x14) {
    FUN_00409cf0(param_2);
    *param_2 = s_EXACTLY_CI_00d0ac90;
  }
  else if (param_3 == 0x15) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYOF_CI_00d0ac20;
  }
  else if (param_3 == 0x16) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYBUT_CI_00d0ac40;
  }
  else if (param_3 == 0x17) {
    FUN_00409cf0(param_2);
    *param_2 = s_LOOPENTRY_00d0add0;
  }
  else if (param_3 == 0x18) {
    FUN_00409cf0(param_2);
    *param_2 = &DAT_00d0adf0;
  }
  else if (param_3 == 0x19) {
    FUN_00409cf0(param_2);
    *param_2 = &DAT_00d0aa00;
  }
  else if (param_3 == 0x1c) {
    FUN_00409cf0(param_2);
    *param_2 = s_BSUBEXP_00d0ad10;
  }
  else if (param_3 == 0x1d) {
    FUN_00409cf0(param_2);
    *param_2 = s_BSUBEXP_CI_00d0ad28;
  }
  else if (param_3 == 0x1e) {
    FUN_00409cf0(param_2);
    *param_2 = s_STARNG_00d0ae20;
  }
  else if (param_3 == 0x1f) {
    FUN_00409cf0(param_2);
    *param_2 = s_PLUSNG_00d0ae38;
  }
  else if (param_3 == 0x20) {
    FUN_00409cf0(param_2);
    *param_2 = s_BRACESNG_00d0ae50;
  }
  else if (param_3 == 0x21) {
    FUN_00409cf0(param_2);
    *param_2 = s_LOOPNG_00d0ae08;
  }
  else if (param_3 == 0x22) {
    FUN_00409cf0(param_2);
    *param_2 = s_BOLML_00d0aa18;
  }
  else if (param_3 == 0x23) {
    FUN_00409cf0(param_2);
    *param_2 = s_EOLML_00d0aa30;
  }
  else if (param_3 == 0x24) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYML_00d0aa98;
  }
  else if (param_3 == 0x25) {
    FUN_00409cf0(param_2);
    *param_2 = s_BOUND_00d0aa48;
  }
  else if (param_3 == 0x26) {
    FUN_00409cf0(param_2);
    *param_2 = s_NOTBOUND_00d0aa60;
  }
  else if (param_3 == 0x27) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYHORZSEP_00d0ab70;
  }
  else if (param_3 == 0x28) {
    FUN_00409cf0(param_2);
    *param_2 = s_NOTHORZSEP_00d0ab90;
  }
  else if (param_3 == 0x29) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYVERTSEP_00d0abb0;
  }
  else if (param_3 == 0x2a) {
    FUN_00409cf0(param_2);
    *param_2 = s_NOTVERTSEP_00d0abd0;
  }
  else if (param_3 == 0x2b) {
    FUN_00409cf0(param_2);
    *param_2 = s_ANYCATEG_00d0aed0;
  }
  else if (param_3 == 0x2c) {
    FUN_00409cf0(param_2);
    *param_2 = s_NOTCATEG_00d0aef0;
  }
  else if (param_3 == 0x2d) {
    FUN_00409cf0(param_2);
    *param_2 = s_STAR_POSS_00d0ae70;
  }
  else if (param_3 == 0x2e) {
    FUN_00409cf0(param_2);
    *param_2 = s_PLUS_POSS_00d0ae90;
  }
  else if (param_3 == 0x2f) {
    FUN_00409cf0(param_2);
    *param_2 = s_BRACES_POSS_00d0aeb0;
  }
  else if (param_3 == 0x30) {
    FUN_00409cf0(param_2);
    *param_2 = s_RECURSION_00d0af10;
  }
  else {
    if (2 < (byte)(param_3 - 0x30)) {
      if ((byte)(param_3 - 0x33) < 0x59) {
        local_30 = (longlong *)((ulonglong)param_3 - 0x32);
        local_38 = &local_30;
        local_40 = 0x10;
        FUN_0046fb60(param_2,s_OPEN__d__00d0ad48,&local_40,0);
        return;
      }
      if (1 < (byte)(param_3 + 0x75)) {
        if ((byte)(param_3 + 0x73) < 0x59) {
          local_40 = (ulonglong)param_3 - 0x8c;
          local_30 = &local_40;
          local_38 = (longlong **)0x10;
          FUN_0046fb60(param_2,s_CLOSE__d__00d0ad68,&local_38,0);
          return;
        }
        if ((1 < (byte)(param_3 + 0x1b)) && ((byte)(param_3 + 0x19) < 0x19)) {
          local_40 = (ulonglong)param_3 - 0xe6;
          local_30 = &local_40;
          local_38 = (longlong **)0x10;
          FUN_0046fb60(param_2,s_SUBCALL__d__00d0af30,&local_38,0);
          return;
        }
      }
    }
    (**(code **)(*param_1 + 200))(param_1,0x3f3);
  }
  return;
}



===== 0x638bc0  FUN_00638bc0  size=34313  callers=4  callees=250 =====

undefined1 FUN_00638bc0(longlong *param_1,char param_2,char param_3,byte param_4)

{
  longlong *plVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  undefined2 uVar5;
  int iVar6;
  DWORD DVar7;
  BOOL BVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int iVar12;
  undefined8 uVar13;
  HWND pHVar14;
  int *piVar15;
  HWND pHVar16;
  longlong lVar17;
  undefined8 uVar18;
  ulonglong uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  INT_PTR IVar22;
  LRESULT LVar23;
  undefined2 *puVar24;
  int *in_stack_ffffffffffffacd8;
  undefined1 *puVar25;
  short *in_stack_fffffffffffface0;
  ulonglong uVar26;
  ulonglong in_stack_fffffffffffface8;
  undefined8 in_stack_ffffffffffffacf0;
  undefined4 uVar27;
  undefined2 *local_52c8;
  longlong local_52c0;
  undefined1 local_52b8 [72];
  undefined1 local_5270 [24];
  longlong local_5258;
  undefined1 local_5250 [24];
  undefined1 local_5238 [16];
  longlong local_5228;
  undefined1 local_5220 [56];
  undefined1 local_51e8 [8];
  code *local_51e0;
  longlong *local_51d8;
  undefined8 local_51d0;
  undefined1 local_51c8 [16];
  longlong local_51b8;
  longlong local_51b0;
  undefined1 local_51a8 [16];
  longlong local_5198;
  undefined1 local_5190 [8];
  code *local_5188;
  longlong *local_5180;
  undefined8 local_5178;
  undefined1 local_5170 [64];
  longlong local_5130;
  undefined1 local_5128 [8];
  undefined1 local_5120 [16];
  longlong local_5110;
  undefined1 local_5108 [64];
  undefined1 *local_50c8;
  longlong *local_50c0;
  undefined8 local_50b8;
  undefined8 local_50b0;
  undefined8 local_50a8;
  undefined *local_50a0;
  longlong local_5098;
  undefined *local_5090;
  undefined8 local_5088;
  undefined *local_5080;
  undefined8 local_5078;
  undefined8 local_5070;
  longlong local_5068;
  undefined1 local_5060 [80];
  undefined1 local_5010 [24];
  longlong local_4ff8;
  undefined1 local_4ff0 [80];
  undefined1 local_4fa0 [8];
  undefined1 *local_4f98;
  longlong *local_4f90;
  undefined8 local_4f88;
  undefined8 local_4f80;
  longlong local_4f78;
  undefined1 local_4f70 [80];
  undefined1 local_4f20 [24];
  longlong local_4f08;
  undefined1 local_4f00 [80];
  undefined1 local_4eb0 [8];
  code *local_4ea8;
  longlong *local_4ea0;
  undefined8 local_4e98;
  undefined8 local_4e90;
  longlong local_4e88;
  undefined1 local_4e80 [72];
  undefined1 local_4e38 [8];
  undefined1 local_4e30 [24];
  longlong local_4e18;
  undefined1 local_4e10 [40];
  longlong local_4de8;
  undefined1 local_4de0 [24];
  longlong local_4dc8;
  undefined1 local_4dc0 [8];
  code *local_4db8;
  longlong *local_4db0;
  undefined8 local_4da8;
  undefined8 local_4da0;
  longlong local_4d98;
  undefined1 local_4d90 [80];
  undefined1 local_4d40 [24];
  longlong local_4d28;
  undefined1 local_4d20 [80];
  undefined1 local_4cd0 [8];
  code *local_4cc8;
  longlong *local_4cc0;
  longlong *local_4cb8;
  undefined8 local_4cb0;
  undefined8 local_4ca8;
  longlong local_4ca0;
  undefined1 local_4c98 [80];
  undefined1 local_4c48 [24];
  longlong local_4c30;
  undefined1 local_4c28 [16];
  undefined1 local_4c18 [64];
  undefined1 local_4bd8 [8];
  undefined1 *local_4bd0;
  longlong *local_4bc8;
  longlong local_4bc0;
  undefined1 local_4bb8 [80];
  longlong local_4b68;
  longlong local_4b60;
  undefined1 local_4b58 [8];
  longlong local_4b50;
  undefined1 local_4b48 [8];
  undefined1 local_4b40 [40];
  longlong local_4b18;
  undefined1 local_4b10 [24];
  longlong local_4af8;
  undefined8 local_4af0;
  undefined1 *local_4ae8;
  longlong *local_4ae0;
  undefined1 local_4ad8 [72];
  undefined1 local_4a90 [8];
  undefined1 local_4a88 [16];
  longlong local_4a78;
  longlong local_4a70;
  undefined1 local_4a68 [80];
  undefined1 local_4a18 [24];
  HGDIOBJ local_4a00;
  HDC local_49f8;
  int local_49f0 [4];
  longlong local_49e0;
  undefined1 local_49d8;
  char local_49d0;
  short local_49c8 [4];
  char local_49c0;
  char local_49b8;
  char local_49b0;
  char local_49a8;
  char local_49a0;
  char local_4998;
  char local_4990;
  char local_4988;
  char local_4980;
  char local_4978 [8];
  char local_4970;
  char local_4968;
  undefined1 local_4960;
  char local_4958;
  char local_4950;
  char local_4948;
  byte local_4940;
  char local_4938;
  char local_4930;
  char local_4928;
  char local_4920;
  char local_4918 [8];
  DWORD local_4910;
  int local_4908;
  int local_48f8;
  undefined4 local_48f0;
  int local_48e8;
  int local_48e0;
  int local_48d0 [2];
  UINT local_48c8;
  int local_48c0;
  UINT local_48b8;
  int local_48b0;
  int local_48a8;
  int local_48a0;
  int local_4898;
  double local_4890;
  longlong local_4888;
  tagSIZE local_4880;
  undefined *local_4878;
  longlong local_4870;
  int local_4868;
  int local_4860;
  int *local_4858;
  longlong local_4850;
  longlong local_4848;
  HWND local_4840;
  char *local_4838;
  longlong local_4830;
  short *local_4828;
  tagRECT local_4820;
  undefined1 local_4810 [32];
  longlong *local_47f0;
  int local_47e8 [1026];
  CHAR local_37e0 [264];
  char local_36d8 [2328];
  longlong local_2dc0;
  short local_2db8 [1024];
  undefined1 local_25b8 [2048];
  undefined2 local_1db8 [1024];
  short local_15b8 [1024];
  char local_db8 [2048];
  undefined2 *local_5b8;
  longlong local_5b0;
  undefined2 *local_5a8;
  undefined2 *local_5a0;
  undefined1 local_598 [25];
  byte local_57f;
  undefined8 local_566;
  int local_55e;
  uint local_456;
  int local_452;
  undefined1 local_30;
  longlong *local_28;
  byte local_20;
  char local_18;
  char local_10;
  
  local_4878 = (undefined *)0x0;
  local_52c8 = (undefined2 *)0x0;
  local_51d0 = 0;
  local_5178 = 0;
  local_50b8 = 0;
  local_50b0 = 0;
  local_5078 = 0;
  local_5070 = 0;
  local_4f88 = 0;
  local_4f80 = 0;
  local_4e98 = 0;
  local_4e90 = 0;
  local_4da8 = 0;
  local_4da0 = 0;
  local_4cb8 = (longlong *)0x0;
  local_4cb0 = 0;
  local_4ca8 = 0;
  local_28 = param_1;
  local_20 = param_4;
  local_18 = param_3;
  local_10 = param_2;
  uVar13 = FUN_00410030(1,local_4a68,local_4a18);
  local_4a70 = FUN_00412d70(uVar13);
  if (((int)local_4a70 != 0) || (local_30 = 0, (char)local_28[0x78a] != '\0')) goto LAB_0064103c;
  *(undefined1 *)((longlong)local_28 + 0x47b7) = 1;
  local_49a8 = '\x01';
  if (*(char *)((longlong)local_28 + 0x4517) != '\0') {
    pHVar14 = (HWND)FUN_008fce90(local_28);
    KillTimer(pHVar14,2);
    *(undefined1 *)((longlong)local_28 + 0x4517) = 0;
  }
  FUN_0065dd70(local_28,0);
  *(undefined1 *)(local_28 + 0xaff) = 0;
  *(undefined1 *)((longlong)local_28 + 0x5819) = 0;
  *(undefined1 *)((longlong)local_28 + 0x3c12) = 1;
  local_28[0x775] = local_28[0x898];
  local_28[0x776] = local_28[0x898];
  *(undefined1 *)(local_28 + 0x777) = 0;
  ReleaseCapture();
  if (local_28[0x8a5] != 0) {
    FUN_00929860(local_28[0x8a5]);
    local_28[0x8a5] = 0;
  }
  if (local_10 != '\0') {
    local_5a0 = (undefined2 *)FUN_009298e0(local_28[0x56a],9);
    if ((local_5a0 == (undefined2 *)0x0) || (local_5a0[1] == 0)) {
      if (local_5a0 != (undefined2 *)0x0) {
        *local_5a0 = 0;
      }
      FUN_00929690(local_28 + 0x56c,local_28[0x56a],0x3ff);
      local_28[0x56b] = local_28[0x56a];
      local_28[0x56a] = local_28[0x9fb];
    }
    else {
      uVar27 = FUN_00422a70((longlong)
                            (((longlong)local_5a0 - local_28[0x56a]) +
                            ((longlong)local_5a0 - local_28[0x56a] >> 0x3f & 1U)) >> 1,0x3ff);
      FUN_00929690(local_28 + 0x56c,local_28[0x56a],uVar27);
      local_28[0x56b] = local_28[0x56a];
      local_28[0x56a] = (longlong)(local_5a0 + 1);
    }
    FUN_0064bae0(local_28);
  }
  if (local_28[0x9fc] == 0) {
    local_15b8[0] = 0;
  }
  else {
    FUN_00929690(local_15b8,local_28[0x9fc],0x3fe);
    FUN_00422730(local_15b8,0x3ff);
  }
  iVar6 = FUN_00929880(local_28 + 0x56c,&DAT_00c20e0c);
  if ((iVar6 == 0) || (iVar6 = FUN_00929880(local_28 + 0x56c,&DAT_00c20e1c), iVar6 == 0)) {
    local_4980 = '\x01';
  }
  else {
    local_4980 = '\0';
  }
  if (local_4980 == '\0') {
    FUN_00929750(local_15b8,local_28 + 0x56c,0x3ff);
  }
  *(undefined4 *)((longlong)local_28 + 0x19fc) = 8;
  local_48e0 = -1;
  *(undefined1 *)((longlong)local_28 + 0x4569) = 0;
  local_49b8 = *(char *)((longlong)local_28 + 0x3c3a);
  local_49b0 = *(char *)((longlong)local_28 + 0x3c3b);
  if ((local_15b8[1] == 0x3a) && (iVar6 = FUN_00929600(local_15b8), iVar6 < 4)) {
    uVar2 = FUN_0040ca50(local_15b8[0]);
    bVar3 = FUN_00407300(uVar2);
    iVar6 = FUN_004d47b0((ulonglong)bVar3 - 0x41);
    if (iVar6 == 0) goto LAB_0063906e;
    local_28[0x566] = 0;
    local_4970 = '\x01';
  }
  else {
LAB_0063906e:
    if (local_15b8[0] == 0) {
      local_28[0x566] = 0;
      local_4970 = '\x01';
      local_49a8 = '\0';
    }
    else {
      FUN_00422890(local_15b8);
      FUN_004cc900(local_15b8,0x37,local_598);
      if (DAT_00d5b0f0 == (code *)0x0) {
        piVar15 = &DAT_00d6a838;
      }
      else {
        piVar15 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
      }
      if (*piVar15 != 0) {
        uVar13 = FUN_004208f0(local_15b8,0x5c);
        local_4828 = (short *)FUN_00431f90(uVar13,0x23);
        if (local_4828 != (short *)0x0) {
          *local_4828 = 0;
          FUN_004cc900(local_15b8,0x37,local_598);
          if (DAT_00d5b0f0 == (code *)0x0) {
            piVar15 = &DAT_00d6a838;
          }
          else {
            piVar15 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
          }
          if (*piVar15 == 0) {
            uVar13 = FUN_004208f0(local_28 + 0x56c,0x5c);
            local_4828 = (short *)FUN_00431f90(uVar13,0x23);
            if (local_4828 != (short *)0x0) {
              *local_4828 = 0;
              lVar17 = FUN_009297b0(local_4828 + 1);
              local_28[0x8a5] = lVar17;
            }
          }
          else {
            *local_4828 = 0x23;
          }
        }
      }
      if (DAT_00d5b0f0 == (code *)0x0) {
        piVar15 = &DAT_00d6a838;
      }
      else {
        piVar15 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
      }
      if (*piVar15 == 0) {
        FUN_004ccdc0(local_598);
        local_4970 = '\x01';
        if ((local_57f & 0x10) == 0) {
          if ((local_452 == 0) && (-1 < local_55e)) {
            local_28[0x566] = (longlong)local_55e;
          }
          else {
            lVar17 = FUN_00428ef0(local_55e,local_452);
            local_28[0x566] = lVar17;
          }
          if ((local_28[0x566] == 0) && ((local_456 & 0x400) != 0)) {
            local_1db8[0] = 0;
            FUN_004c44e0(local_15b8,local_1db8,0x3ff,0);
            local_5a8 = local_1db8;
            iVar6 = FUN_004312c0(local_5a8,u______00c20e2c,4);
            if ((iVar6 == 0) || (iVar6 = FUN_004312c0(local_5a8,u______00c20e3c,4), iVar6 == 0)) {
              local_5a8 = local_5a8 + 4;
            }
            local_28[0x566] = -1;
            cVar4 = FUN_0041d0b0(local_5a8);
            if (cVar4 != '\0') {
              FUN_004cc900(local_5a8,0x37,local_598);
              if (DAT_00d5b0f0 == (code *)0x0) {
                piVar15 = &DAT_00d6a838;
              }
              else {
                piVar15 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
              }
              if (*piVar15 == 0) {
                FUN_004ccdc0(local_598);
                lVar17 = FUN_00428ef0(local_55e,local_452);
                local_28[0x566] = lVar17;
              }
            }
            if (local_28[0x566] == -1) {
              local_2dc0 = FUN_004cef20(local_15b8,0,0);
              if (DAT_00d5b0f0 == (code *)0x0) {
                piVar15 = &DAT_00d6a838;
              }
              else {
                piVar15 = (int *)(*DAT_00d5b0f0)(DAT_00d6a830);
              }
              if (*piVar15 != 0) {
                local_2dc0 = FUN_004cef20(local_15b8,0x50,0);
              }
              if (local_2dc0 != -1) {
                lVar17 = FUN_004c6fb0(local_2dc0);
                local_28[0x566] = lVar17;
                FUN_004d0010(local_2dc0);
              }
            }
          }
          if ((((((int)local_28[0xb2b] == 0) && (local_28[0xb06] == 0)) &&
               (*(char *)((longlong)local_28 + 0x581a) != '\0')) &&
              ((local_20 != 0 && (*(char *)((longlong)local_28 + 0x3c3e) != '\0')))) &&
             (iVar6 = FUN_00673380(0), 0 < iVar6)) {
            in_stack_fffffffffffface8 = in_stack_fffffffffffface8 & 0xffffffff00000000;
            in_stack_fffffffffffface0 =
                 (short *)CONCAT44((int)((ulonglong)in_stack_fffffffffffface0 >> 0x20),
                                   (uint)((local_456 & 0x4000) != 0));
            in_stack_ffffffffffffacd8 =
                 (int *)CONCAT44((int)((ulonglong)in_stack_ffffffffffffacd8 >> 0x20),
                                 (uint)((local_456 & 0x800) != 0));
            local_4868 = FUN_00673e80(local_15b8,local_28[0x566],local_566,local_57f,
                                      in_stack_ffffffffffffacd8,in_stack_fffffffffffface0,
                                      in_stack_fffffffffffface8);
            if (-1 < local_4868) {
              FUN_00674120(local_4868,(longlong)local_28 + 0x4569,0x103);
              lVar17 = FUN_004758d0((longlong)local_28 + 0x4569,0x2c);
              local_49d0 = lVar17 != 0;
              if (*(char *)((longlong)local_28 + 0x4569) != '\0') {
                local_4838 = (char *)FUN_00425f90((longlong)local_28 + 0x4569,0x2c);
                local_48e8 = local_20 - 2;
                uVar27 = FUN_00637e70(local_4838);
                *(undefined4 *)(local_28 + 0x33d) = uVar27;
                if ((int)local_28[0x33d] < 0) {
                  if (*(char *)((longlong)local_28 + 0x581a) != '\0') {
                    *(undefined4 *)(local_28 + 0x33d) = 4;
                    local_48e0 = FUN_00a32a80((longlong)local_28 + 0x4569);
                  }
                }
                else {
                  local_48e0 = -2;
                }
                local_48f0 = (undefined4)local_28[0x33d];
                local_48f8 = local_48e0;
                if (1 < local_20) {
                  if (local_49d0 == '\0') {
                    if (local_48e0 == -1) {
                      *(undefined4 *)(local_28 + 0x33d) = 4;
                      if (local_48e8 == 4) {
                        local_4838 = &DAT_00c20de8;
                      }
                    }
                    else if (local_48e8 == 4) {
                      *(undefined4 *)(local_28 + 0x33d) = 4;
                      local_48e0 = -1;
                    }
                    else if (local_48e0 == -2) {
                      *(undefined4 *)(local_28 + 0x33d) = 4;
                      local_4838 = &DAT_00c20de8;
                    }
                  }
                  else {
                    local_4950 = '\0';
                    cVar4 = FUN_00637ea0((int)local_28[0x33d],local_48e8,local_48e0,
                                         *(undefined4 *)((longlong)local_28 + 0x3c5c));
                    if (cVar4 == '\0') {
                      while ((local_4838 != (char *)0x0 &&
                             (cVar4 = FUN_00637ea0((int)local_28[0x33d],local_48e8,local_48e0,
                                                   *(undefined4 *)((longlong)local_28 + 0x3c5c)),
                             cVar4 == '\0'))) {
                        local_4950 = -1 < local_48e0;
                        uVar27 = FUN_00637e70(local_4838);
                        *(undefined4 *)(local_28 + 0x33d) = uVar27;
                        if ((int)local_28[0x33d] < 0) {
                          *(undefined4 *)(local_28 + 0x33d) = 4;
                          local_48e0 = FUN_00a32a80(local_4838);
                        }
                        else {
                          local_48e0 = -2;
                        }
                        local_4838 = (char *)FUN_00425f90(0,0x2c);
                      }
                    }
                    else {
                      local_4838 = (char *)FUN_00425f90(0,0x2c);
                    }
                    cVar4 = FUN_00637ea0((int)local_28[0x33d],local_48e8,local_48e0,
                                         *(undefined4 *)((longlong)local_28 + 0x3c5c));
                    if (cVar4 == '\0') {
                      FUN_00674120(local_4868,(longlong)local_28 + 0x4569,0x103);
                      local_4838 = (char *)FUN_00425f90((longlong)local_28 + 0x4569,0x2c);
                      *(undefined4 *)(local_28 + 0x33d) = local_48f0;
                      local_48e0 = local_48f8;
                    }
                    else if (((((int)local_28[0x33d] != 4) || (local_48e8 != 4)) ||
                             (local_48e0 != -2)) ||
                            ((*(int *)((longlong)local_28 + 0x3c5c) < 0 && (local_4950 == '\0')))) {
                      if (local_4838 == (char *)0x0) {
                        FUN_00674120(local_4868,(longlong)local_28 + 0x4569,0x103);
                        local_4838 = (char *)FUN_00425f90((longlong)local_28 + 0x4569,0x2c);
                      }
                      uVar27 = FUN_00637e70(local_4838);
                      *(undefined4 *)(local_28 + 0x33d) = uVar27;
                      if ((int)local_28[0x33d] < 0) {
                        *(undefined4 *)(local_28 + 0x33d) = 4;
                        local_48e0 = FUN_00a32a80(local_4838);
                      }
                      else {
                        local_48e0 = -2;
                      }
                    }
                  }
                }
                local_49b0 = (int)local_28[0x33d] == 4;
                local_49b8 = (int)local_28[0x33d] == 4;
                *(bool *)((longlong)local_28 + 0x3c3c) = (int)local_28[0x33d] == 5;
                *(undefined1 *)(local_28 + 0x787) = 0;
                *(undefined1 *)((longlong)local_28 + 0x3c41) = 0;
                if (local_48e0 < 0) {
                  if ((local_4838 == (char *)0x0) ||
                     (lVar17 = FUN_00475740(local_4838,&DAT_00c20e48), lVar17 != 0)) {
                    *(undefined1 *)((longlong)local_28 + 0x4569) = 0;
                  }
                  else {
                    *(undefined1 *)(local_28 + 0x787) = 1;
                    *(undefined1 *)((longlong)local_28 + 0x3c41) = 1;
                    lVar17 = FUN_00475ef0(&DAT_00c20e50);
                    local_28[0xb06] = lVar17;
                  }
                }
                else {
                  lVar17 = FUN_00475ef0(local_4838);
                  local_28[0xb06] = lVar17;
                }
              }
            }
          }
        }
        else {
          FUN_00422730(local_15b8,0x3ff);
          local_28[0x566] = 0;
        }
        uVar27 = FUN_00426c00(local_28[0x566]);
        uVar27 = FUN_00422a80(8,uVar27);
        *(undefined4 *)((longlong)local_28 + 0x19fc) = uVar27;
      }
      else {
        local_28[0x566] = -1;
        local_4970 = '\0';
      }
    }
  }
  *(undefined1 *)((longlong)local_28 + 0x3c45) = 1;
  if (local_28[0x9f9] != 0) {
    SendMessageA((HWND)local_28[0x9f9],0x808,0,0);
  }
  local_4848 = 0;
  local_4990 = '\0';
  if (local_28[0x8ce] != 0) {
    local_4990 = '\x01';
    local_5b0 = FUN_00b05340(local_28[0x8ce]);
    if ((local_5b0 == 0) || (iVar6 = FUN_00929880(local_15b8,local_5b0), iVar6 != 0)) {
      local_4998 = '\0';
    }
    else {
      local_4998 = '\x01';
    }
    local_4848 = FUN_00b05b90(local_28[0x8ce]);
    FUN_00637ee0(local_28);
    FUN_0040eff0(local_28[0x8ce]);
    local_28[0x8ce] = 0;
    if (local_4848 != 0) {
      local_4910 = GetTickCount();
      while (cVar4 = FUN_00631f40(local_4848), cVar4 != '\0') {
        DVar7 = GetTickCount();
        local_4a78 = (longlong)(int)DVar7 - (longlong)(int)local_4910;
        if (local_4a78 < 0) {
          lVar17 = -local_4a78;
        }
        else {
          lVar17 = local_4a78;
        }
        if (199 < lVar17) break;
        FUN_0047a500(0x32);
      }
    }
    if (local_4998 == '\0') {
      local_4848 = 0;
    }
  }
  local_4840 = (HWND)FUN_008fce90(local_28);
  BVar8 = IsWindow(local_4840);
  if (BVar8 == 0) goto LAB_0064103c;
  local_4958 = '\0';
  local_4918[0] = '\0';
  local_4920 = '\0';
  local_4928 = '\0';
  local_4930 = '\0';
  local_4938 = '\0';
  local_4940 = 0;
  local_4978[0] = '\0';
  if (((int)local_28[0xb2b] != 5) &&
     (((int)local_28[0x33d] == 5 ||
      ((*(char *)((longlong)local_28 + 0x44fa) != '\0' && ((int)local_28[0x33d] == 7)))))) {
    *(undefined4 *)(local_28 + 0x33d) = 1;
  }
  *(undefined4 *)(local_28 + 0xb2b) = 0;
  local_4968 = local_28[0x9f9] != 0;
  FUN_004c8360(local_36d8,local_15b8,0x104);
  if ((((local_10 != '\0') && (*(char *)((longlong)local_28 + 0x581a) == '\0')) &&
      ((int)local_28[0x33d] == 4)) && (local_28[0x9f8] != 0)) {
    *(undefined4 *)(local_28 + 0x33d) = 1;
  }
  local_49c0 = '\0';
  local_2db8[0] = 0;
  if (((((int)local_28[0x33d] != 4) || (local_18 == '\0')) &&
      ((local_49b8 != '\0' || (local_49b0 != '\0')))) && ((short)local_28[0x342] != 0)) {
    FUN_00929640(local_47e8,local_28 + 0x342);
    cVar4 = FUN_0042cd00(local_47e8,local_15b8);
    if (cVar4 != '\0') {
      local_49b8 = '\0';
      local_49b0 = '\0';
      local_49c0 = '\x01';
    }
  }
  if ((((int)local_28[0x33d] != 4) || (local_18 == '\0')) &&
     (((local_49b8 != '\0' || (local_49b0 != '\0')) && ((short)local_28[0x442] != 0)))) {
    FUN_00929640(local_47e8,local_28 + 0x442);
    cVar4 = FUN_0042cd00(local_47e8,local_15b8);
    if (cVar4 != '\0') {
      local_49a8 = '\0';
    }
  }
  if (local_28[0x566] != 0) {
    if ((local_49b8 != '\0') || ((local_49c0 == '\0' && ((int)local_28[0x33d] == 4)))) {
      FUN_00929640(local_47e8,u___bmp___wmf___emf___ico_00c20e5c);
      local_4918[0] = FUN_0042cd00(local_47e8,local_15b8);
      FUN_00929640(local_47e8,u___bmp___jpg___jpeg___png___gif_00c20e94);
      cVar4 = FUN_0042cd00(local_47e8,local_15b8);
      if ((cVar4 == '\0') || (cVar4 = FUN_00b0a230(), cVar4 == '\0')) {
        local_4920 = '\0';
      }
      else {
        local_4920 = '\x01';
      }
      if ((local_4918[0] == '\0') && (local_4920 == '\0')) {
        local_4918[0] = '\0';
      }
      else {
        local_4918[0] = '\x01';
      }
      iVar6 = FUN_004863e0(PTR_s_Lister_00bb78e0,PTR_s_IView_00bb8370,0);
      local_4930 = iVar6 != 0;
      if ((((bool)local_4930) || (local_4918[0] != '\0')) && (0 < local_28[0x566])) {
        if ((local_36d8[0] == '\0') ||
           (cVar4 = FUN_00636e50(local_15b8,local_4918,local_4978), cVar4 == '\0')) {
          local_4928 = '\0';
        }
        else {
          local_4928 = '\x01';
        }
        if (local_4930 == '\0') {
          local_4928 = '\0';
        }
        else if (((local_4928 != '\0') && (local_4918[0] != '\0')) &&
                (cVar4 = FUN_00636bb0(local_15b8), cVar4 != '\0')) {
          local_4918[0] = '\0';
        }
      }
    }
    if (((local_49b0 != '\0') || (local_49b8 != '\0')) ||
       ((local_49c0 == '\0' && ((int)local_28[0x33d] == 4)))) {
      local_4938 = FUN_00636d00(local_15b8);
      if (local_4938 == '\0') {
        FUN_00929640(local_47e8,u___avi___wav___mid___rmi_00c20edc);
        local_4938 = FUN_0042cd00(local_47e8,local_15b8);
      }
      if ((local_4938 == '\0') && (-1 < DAT_00bbb190)) {
        FUN_00929640(local_47e8,u___mp2___mp3___mp4___mkv_00c20f14);
        local_4938 = FUN_0042cd00(local_47e8,local_15b8);
      }
      if ((local_4938 == '\0') && (cVar4 = FUN_0042b680(u___m3u_00c20f4c,local_15b8), cVar4 == '\0')
         ) {
        in_stack_ffffffffffffacd8 =
             (int *)CONCAT44((int)((ulonglong)in_stack_ffffffffffffacd8 >> 0x20),0x103);
        GetProfileStringA(s_mci_extensions_00c20f58,(LPCSTR)0x0,&DAT_00c20de8,local_37e0,0x103);
        local_4838 = local_37e0;
        uVar13 = FUN_004208f0(local_15b8,0x5c);
        local_4830 = FUN_00431f90(uVar13,0x2e);
        if ((local_4830 != 0) &&
           ((iVar6 = FUN_00421e40(local_4830,u__dat_00c20f6c), iVar6 != 0 &&
            (iVar6 = FUN_00421e40(local_4830,u__exe_00c20f7c), iVar6 != 0)))) {
          local_4830 = local_4830 + 2;
          while ((local_4938 == '\0' && (*local_4838 != '\0'))) {
            FUN_00929f00(local_47e8,local_4838,0x3ff);
            iVar6 = FUN_00421e40(local_47e8,local_4830);
            if (iVar6 == 0) {
              local_4938 = '\x01';
            }
            else {
              lVar17 = FUN_00475790(local_4838);
              local_4838 = (char *)(lVar17 + 1);
            }
          }
        }
      }
      if (((local_4938 != '\0') && (DAT_00c209c0 != 0)) &&
         (local_4828 = (short *)FUN_009298e0(DAT_00c209c0,0x7c), local_4828 != (short *)0x0)) {
        do {
          local_4828 = local_4828 + 1;
        } while (*local_4828 == 0x20);
        FUN_00929690(local_47e8,local_4828,0x3ff);
        cVar4 = FUN_0042cd00(local_47e8,local_15b8);
        if (cVar4 != '\0') {
          local_4938 = '\0';
        }
      }
    }
    if (((*(char *)((longlong)local_28 + 0x3c41) != '\0') && (local_4938 == '\0')) &&
       ((local_4918[0] == '\0' && (local_4928 == '\0')))) {
      local_4940 = FUN_00637620(local_15b8);
    }
  }
  if (local_28[0x8ac] != 0) {
    FUN_0040eff0(local_28[0x8ac]);
    local_28[0x8ac] = 0;
    if ((*(char *)((longlong)local_28 + 0x3c42) == '\0') && (DAT_00bbae10 == '\0')) {
      pHVar14 = (HWND)FUN_008fce90(local_28);
      SetFocus(pHVar14);
    }
    (**(code **)(*local_28 + 0x5b8))(local_28);
  }
  if (local_28[0x9fa] == 0) {
    *(undefined4 *)((longlong)local_28 + 0x3c5c) = 0xffffffff;
  }
  else {
    if (((((local_49a8 != '\0') && (local_28[0xb06] == 0)) &&
         ((local_48e0 == -1 || (*(int *)((longlong)local_28 + 0x3c5c) == local_48e0)))) &&
        ((local_49b8 != '\0' || ((local_49c0 == '\0' && ((int)local_28[0x33d] == 4)))))) &&
       (local_18 == '\0')) {
      *(undefined1 *)(local_28 + 0x33c) = 1;
      local_48b0 = FUN_00929600(local_15b8);
      if (local_4980 != '\0') {
        FUN_00929750(local_15b8,&DAT_00c20e1c,0x3ff);
      }
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_00d93d30);
      uVar13 = FUN_00410030(1,&local_4ae0,local_4a90);
      local_4a78 = FUN_00412d70(uVar13);
      uVar11 = (undefined4)((ulonglong)in_stack_ffffffffffffacf0 >> 0x20);
      uVar10 = (undefined4)(in_stack_fffffffffffface8 >> 0x20);
      uVar27 = (undefined4)((ulonglong)in_stack_fffffffffffface0 >> 0x20);
      if ((int)local_4a78 == 0) {
        in_stack_ffffffffffffacd8 = (int *)local_36d8;
        uVar9 = FUN_006308e0(DAT_00c20460,*(undefined1 *)((longlong)local_28 + 0x3c4b),
                             (int)local_28[0x774],0,*(undefined1 *)((longlong)local_28 + 0x3c4d));
        in_stack_fffffffffffface0 = (short *)CONCAT44(uVar27,uVar9);
        in_stack_fffffffffffface8 = CONCAT44(uVar10,*(undefined4 *)((longlong)local_28 + 0x3c5c));
        if (((local_4938 == '\0') && (local_4918[0] == '\0')) && (local_4928 == '\0')) {
          bVar3 = 0;
        }
        else {
          bVar3 = 1;
        }
        in_stack_ffffffffffffacf0 = CONCAT44(uVar11,(uint)bVar3);
        uVar13 = FUN_008fce90(local_28);
        cVar4 = FUN_00a33120(uVar13,local_28[0x9fa],local_15b8,local_28[0x566],
                             in_stack_ffffffffffffacd8,in_stack_fffffffffffface0,
                             in_stack_fffffffffffface8,in_stack_ffffffffffffacf0);
        if (cVar4 != '\0') {
          local_4958 = '\x01';
        }
      }
      FUN_00410430();
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_00d93d30);
      *(undefined1 *)(local_28 + 0x33c) = 0;
      local_15b8[local_48b0] = 0;
      if (local_4a78 != 0) {
        FUN_00410620();
      }
    }
    if (local_4958 == '\0') {
      FUN_00630c20(local_28[0x9fa]);
      FUN_00a33460(local_28[0x9fa],*(undefined4 *)((longlong)local_28 + 0x3c5c));
      local_28[0x9fa] = 0;
      if ((*(char *)((longlong)local_28 + 0x3c42) == '\0') && (DAT_00bbae10 == '\0')) {
        pHVar14 = (HWND)FUN_008fce90(local_28);
        SetFocus(pHVar14);
      }
    }
  }
  uVar27 = (undefined4)(in_stack_fffffffffffface8 >> 0x20);
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffacf0 >> 0x20);
  if ((local_49a8 != '\0') &&
     ((((local_49b8 != '\0' || ((local_49c0 == '\0' && ((int)local_28[0x33d] == 4)))) &&
       (local_4958 == '\0')) &&
      (((local_10 == '\0' || (local_4990 == '\0')) || (local_4938 == '\0')))))) {
    if (local_4848 != 0) {
      local_4910 = GetTickCount();
      while( true ) {
        cVar4 = FUN_00631f40(local_4848);
        uVar27 = (undefined4)(in_stack_fffffffffffface8 >> 0x20);
        uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffacf0 >> 0x20);
        if (cVar4 == '\0') break;
        DVar7 = GetTickCount();
        uVar27 = (undefined4)(in_stack_fffffffffffface8 >> 0x20);
        uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffacf0 >> 0x20);
        local_4a78 = (longlong)(int)DVar7 - (longlong)(int)local_4910;
        if (local_4a78 < 0) {
          lVar17 = -local_4a78;
        }
        else {
          lVar17 = local_4a78;
        }
        if (4999 < lVar17) break;
        FUN_0047a500(0x32);
      }
    }
    *(undefined1 *)(local_28 + 0x8ad) = 0;
    FUN_00645b90(local_28);
    if (local_4970 == '\0') {
      local_28[0x9fa] = 0;
    }
    else {
      *(undefined1 *)(local_28 + 0x33c) = 1;
      local_48b0 = FUN_00929600(local_15b8);
      if (local_4980 != '\0') {
        FUN_00929750(local_15b8,&DAT_00c20e1c,0x3ff);
      }
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_00d93d30);
      uVar13 = FUN_00410030(1,local_4ad8,local_4a88);
      local_4ae0 = (longlong *)FUN_00412d70(uVar13);
      if ((int)local_4ae0 == 0) {
        if (local_4978[0] == '\0') {
          uVar13 = CONCAT44((int)((ulonglong)in_stack_ffffffffffffacd8 >> 0x20),
                            (uint)*(byte *)((longlong)local_28 + 0x3c4d));
          uVar11 = FUN_006308e0(DAT_00c20460,*(undefined1 *)((longlong)local_28 + 0x3c4b),
                                (int)local_28[0x774],local_18,uVar13);
          in_stack_ffffffffffffacd8 = (int *)CONCAT44((int)((ulonglong)uVar13 >> 0x20),uVar11);
          uVar13 = CONCAT44(uVar10,(uint)local_4940);
          lVar17 = local_28[0xb06];
          in_stack_fffffffffffface0 = (short *)((longlong)local_28 + 0x3c5c);
          if (((local_4938 == '\0') && (local_4918[0] == '\0')) &&
             ((local_4928 == '\0' && (local_48e0 < 0)))) {
            bVar3 = 0;
          }
          else {
            bVar3 = 1;
          }
          uVar20 = CONCAT44(uVar27,(uint)bVar3);
          uVar18 = FUN_008fce90(local_28);
          lVar17 = FUN_00a32c10(uVar18,local_15b8,local_28[0x566],local_36d8,
                                in_stack_ffffffffffffacd8,in_stack_fffffffffffface0,uVar20,uVar13,
                                lVar17);
          uVar27 = (undefined4)((ulonglong)uVar20 >> 0x20);
          local_28[0x9fa] = lVar17;
        }
        else {
          local_28[0x9fa] = 0;
        }
      }
      FUN_00410430();
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_00d93d30);
      uVar13 = FUN_00410030(1,local_4b48,&local_4af8);
      local_4b50 = FUN_00412d70(uVar13);
      if ((int)local_4b50 == 0) {
        *(undefined1 *)(local_28 + 0x33c) = 0;
      }
      FUN_00410430();
      if (local_4b50 != 0) {
        FUN_004106a0(0xffffffffffffffff);
        uVar13 = FUN_00410030(1,local_4bb8,&local_4b68);
        local_4bc0 = FUN_00412d70(uVar13);
        FUN_00410430();
        if (local_4bc0 != 0) {
          uVar13 = FUN_00410560();
          FUN_00410730(uVar13);
          FUN_00410620();
        }
        uVar13 = FUN_00410490();
        FUN_00410730(uVar13);
      }
      if (local_4ae0 != (longlong *)0x0) {
        FUN_00410620();
      }
      if (DAT_00cf7920 != '\0') goto LAB_0064103c;
      uVar13 = FUN_00410030(1,local_4ad8,local_4a88);
      local_4bc0 = FUN_00412d70(uVar13);
      if ((int)local_4bc0 == 0) {
        *(undefined1 *)(local_28 + 0x33c) = 0;
        local_15b8[local_48b0] = 0;
      }
      FUN_00410430();
      if (local_4bc0 != 0) {
        FUN_004106a0(0xffffffffffffffff);
        uVar13 = FUN_00410030(1,local_4bb8,&local_4af0);
        local_4af8 = FUN_00412d70(uVar13);
        FUN_00410430();
        if (local_4af8 != 0) {
          uVar13 = FUN_00410560();
          FUN_00410730(uVar13);
          FUN_00410620();
        }
        uVar13 = FUN_00410490();
        FUN_00410730(uVar13);
      }
    }
    local_4958 = local_28[0x9fa] != 0;
  }
  if (local_28[0xb06] != 0) {
    FUN_004760f0(local_28[0xb06]);
    local_28[0xb06] = 0;
  }
  FUN_00929690(local_28 + 0x8f8,local_15b8,0x3ff);
  if (local_4958 != '\0') {
    local_4938 = '\0';
    local_4918[0] = '\0';
    local_4928 = '\0';
    local_4940 = 0;
    *(undefined4 *)(local_28 + 0x33d) = 4;
    FUN_00645b90(local_28);
    *(undefined4 *)(local_28 + 0x77b) = 0xffffffff;
    FUN_008db9a0(local_28[0xfe],&DAT_00c20f98);
    if (DAT_00c205f0 == (longlong *)0x0) {
      DAT_00c205f0 = (longlong *)FUN_008e0f50(0,&DAT_00ca69a0,5,5);
    }
    if ((DAT_00d612f0 == '\0') || (BVar8 = IsWindowUnicode((HWND)local_28[0x9fa]), BVar8 == 0)) {
      piVar15 = (int *)GetWindowLongPtrA((HWND)local_28[0x9fa],-4);
      local_4858 = piVar15;
      if (piVar15 != (int *)0x0) {
        uVar13 = FUN_008fce90(local_28);
        uVar13 = FUN_006309a0(0,&DAT_00c201a8,local_28[0x9fa],uVar13,piVar15);
        (**(code **)(*DAT_00c205f0 + 0x100))(DAT_00c205f0,uVar13);
        SetWindowLongPtrA((HWND)local_28[0x9fa],-4,0x630d20);
        in_stack_ffffffffffffacd8 = piVar15;
      }
    }
    else {
      piVar15 = (int *)GetWindowLongPtrW((HWND)local_28[0x9fa],-4);
      local_4858 = piVar15;
      if (piVar15 != (int *)0x0) {
        uVar13 = FUN_008fce90(local_28);
        uVar13 = FUN_006309a0(0,&DAT_00c201a8,local_28[0x9fa],uVar13,piVar15);
        (**(code **)(*DAT_00c205f0 + 0x100))(DAT_00c205f0,uVar13);
        SetWindowLongPtrW((HWND)local_28[0x9fa],-4,0x630d20);
        in_stack_ffffffffffffacd8 = piVar15;
      }
    }
    cVar4 = FUN_008fe880(local_28);
    if (cVar4 != '\0') {
      pHVar14 = GetFocus();
      pHVar16 = (HWND)FUN_008fce90(local_28);
      if ((pHVar14 == pHVar16) && (DAT_00bbae10 == '\0')) {
        SetFocus((HWND)local_28[0x9fa]);
      }
    }
    (**(code **)(*(longlong *)local_28[0xab] + 0x170))(local_28[0xab],0);
    (**(code **)(*(longlong *)local_28[0xac] + 0x170))(local_28[0xac],0);
    FUN_00650a60(local_28,0,0,0);
    FUN_00650a60(local_28,1,0,0);
  }
  if ((local_4940 == 0) && (local_28[0x9f8] != 0)) {
    pHVar14 = GetFocus();
    pHVar16 = (HWND)FUN_008fce90(local_28[0x9f8]);
    if (pHVar14 == pHVar16) {
      (**(code **)(*local_28 + 0x818))(local_28);
    }
    FUN_0090b2b0(local_28[0x9f8]);
    FUN_0091d6c0(local_28[0x9f8]);
  }
  if (local_28[0x9fa] == 0) {
    *(undefined4 *)((longlong)local_28 + 0x3c5c) = 0xffffffff;
  }
  *(undefined1 *)(local_28 + 0x8ad) = 0;
  if ((int)local_28[0x33d] == 8) {
    if (*(char *)((longlong)local_28 + 0x3c3f) != '\0') {
      cVar4 = FUN_0062fa00(local_15b8,local_25b8,0x3ff);
      uVar10 = (undefined4)((ulonglong)in_stack_fffffffffffface0 >> 0x20);
      if (cVar4 != '\0') {
        *(undefined1 *)(local_28 + 0x78a) = 1;
        FUN_009720f0();
        puVar25 = local_25b8;
        lVar17 = FUN_00af4340(0,s_TPreviewHandlerH_00d32921 + 0xf,local_28,local_15b8,puVar25);
        local_28[0x8ac] = lVar17;
        *(undefined4 *)((longlong)local_28 + 0x3c54) = 0;
        *(undefined4 *)(local_28 + 0x78b) = 0;
        (**(code **)(*(longlong *)local_28[0xab] + 0x170))(local_28[0xab],0);
        uVar18 = CONCAT44(uVar10,0xffffffff);
        uVar19 = (ulonglong)puVar25 & 0xffffffff00000000;
        uVar13 = FUN_008fce90(local_28);
        FUN_00631100(local_28,uVar13,0,0,uVar19,uVar18);
        uVar10 = (undefined4)((ulonglong)uVar18 >> 0x20);
        (**(code **)(*(longlong *)local_28[0xac] + 0x170))(local_28[0xac],0);
        uVar18 = CONCAT44(uVar10,0xffffffff);
        uVar19 = uVar19 & 0xffffffff00000000;
        uVar13 = FUN_008fce90(local_28);
        FUN_00631100(local_28,uVar13,1,0,uVar19,uVar18);
        uVar11 = (undefined4)((ulonglong)uVar18 >> 0x20);
        uVar10 = (undefined4)(uVar19 >> 0x20);
        pHVar14 = (HWND)FUN_008fce90(local_28);
        GetClientRect(pHVar14,&local_4820);
        if (*(longlong **)(DAT_00ba0bf0 + 0x210) == local_28) {
          pHVar14 = (HWND)FUN_008fce90(local_28);
          BVar8 = IsWindowVisible(pHVar14);
          if (BVar8 == 0) {
            pHVar14 = (HWND)FUN_008fce90(local_28);
            ShowWindow(pHVar14,5);
          }
        }
        in_stack_ffffffffffffacd8 = (int *)CONCAT44(uVar10,DAT_00c204f0);
        if ((*(char *)((longlong)local_28 + 0x3c42) == '\0') || ((char)local_28[0xb07] != '\0')) {
          bVar3 = 1;
        }
        else {
          bVar3 = 0;
        }
        in_stack_fffffffffffface0 = (short *)CONCAT44(uVar11,(uint)bVar3);
        uVar13 = FUN_008fce90(local_28);
        cVar4 = FUN_00af4640(local_28[0x8ac],uVar13,&local_4820,DAT_00c20500,
                             in_stack_ffffffffffffacd8,in_stack_fffffffffffface0);
        if (cVar4 == '\0') {
          FUN_0040eff0(local_28[0x8ac]);
          local_28[0x8ac] = 0;
          *(undefined4 *)(local_28 + 0x33d) = 2;
        }
        else {
          local_4918[0] = '\0';
          local_4928 = '\0';
          local_4938 = '\0';
          local_4940 = 0;
          local_4958 = '\x01';
          FUN_00645b90(local_28);
          if (*(char *)((longlong)local_28 + 0x3c42) == '\0') {
            uVar13 = FUN_008fce90(local_28);
            uVar18 = FUN_00af5070(local_28[0x8ac]);
            if ((*(char *)((longlong)local_28 + 0x3c42) == '\0') || ((char)local_28[0xb07] != '\0'))
            {
              uVar2 = 0;
            }
            else {
              uVar2 = 1;
            }
            FUN_00631d60(uVar18,uVar13,uVar2,local_28[0x8ac]);
          }
          (**(code **)(*local_28 + 0x5b8))(local_28);
        }
        *(undefined1 *)(local_28 + 0x78a) = 0;
        goto LAB_0063b05d;
      }
    }
    local_4918[0] = '\x01';
    *(undefined1 *)((longlong)local_28 + 0x3c39) = 0;
  }
LAB_0063b05d:
  if ((local_49b0 == '\0') && ((int)local_28[0x33d] != 4)) {
    local_4938 = '\0';
  }
  if ((((local_4918[0] != '\0') || (local_4928 != '\0')) || (local_4938 != '\0')) ||
     (local_4940 != 0)) {
    if ((local_4918[0] == '\0') || ((int)local_28[0x33d] != 8)) {
      *(undefined4 *)(local_28 + 0x33d) = 4;
    }
    if (((*(longlong *)(local_28[0x106] + 0x3e0) == 0) ||
        (*(longlong *)(*(longlong *)(local_28[0x106] + 0x3e0) + 8) == 0)) || (local_4918[0] == '\0')
       ) {
      local_49a0 = '\0';
    }
    else {
      local_49a0 = '\x01';
    }
    if (local_49a0 != '\0') {
      pHVar14 = (HWND)FUN_008fce90(local_28);
      SendMessageA(pHVar14,0xb,0,0);
    }
    FUN_00938580(local_28[0x106],0);
    (**(code **)(*(longlong *)local_28[0x106] + 0x218))(local_28[0x106],1);
    FUN_009385d0(local_28[0x106],0);
    if (local_49a0 != '\0') {
      pHVar14 = (HWND)FUN_008fce90(local_28);
      SendMessageA(pHVar14,0xb,1,0);
    }
    uVar13 = FUN_00410030(1,local_4ad8,local_4a88);
    local_4bc0 = FUN_00412d70(uVar13);
    uVar10 = (undefined4)((ulonglong)in_stack_fffffffffffface0 >> 0x20);
    if ((int)local_4bc0 == 0) {
      local_4948 = '\0';
      if (local_4940 == 0) {
        if (local_4918[0] != '\0') {
          if (local_49a0 != '\0') {
            pHVar14 = (HWND)FUN_008fce90(local_28);
            SendMessageA(pHVar14,0xb,0,0);
          }
          local_4938 = '\0';
          FUN_0042d5e0(&DAT_00007f02);
          if (*(char *)((longlong)local_28 + 0x3aa) == '\0') {
            FUN_00441580(local_28);
          }
          (**(code **)(*(longlong *)local_28[0xab] + 0x180))(local_28[0xab],1);
          local_4850 = 0;
          uVar13 = FUN_00410030(1,local_4bb8,&local_4af0);
          local_4af8 = FUN_00412d70(uVar13);
          if ((int)local_4af8 == 0) {
            if (local_4920 == '\0') {
              local_4850 = FUN_00637a80(0,&DAT_00c20288,local_15b8,0);
              uVar13 = FUN_00410030(1,&local_4b68,local_4b10);
              local_4b18 = FUN_00412d70(uVar13);
              if ((int)local_4b18 == 0) {
                local_4828 = (short *)FUN_004208f0(local_15b8,0x2e);
                iVar6 = FUN_00421e40(local_4828,&DAT_00c20fa4);
                if (iVar6 == 0) {
                  local_47f0 = (longlong *)(*(code *)PTR_FUN_00ba61c0)(0,&DAT_00ba6048);
                  uVar13 = FUN_00410030(1,local_4c28,local_4bd8);
                  local_4c30 = FUN_00412d70(uVar13);
                  if ((int)local_4c30 == 0) {
                    (**(code **)(*local_47f0 + 0x160))(local_47f0,1);
                    (**(code **)(*local_47f0 + 0x198))(local_47f0,local_4850);
                    (**(code **)(*local_47f0 + 0x160))(local_47f0,1);
                  }
                  FUN_00410430();
                  if (local_4c30 != 0) {
                    FUN_004106a0(0xffffffffffffffff);
                    uVar13 = FUN_00410030(1,local_4c98,local_4c48);
                    local_4ca0 = FUN_00412d70(uVar13);
                    if ((int)local_4ca0 == 0) {
                      FUN_00410430();
                      FUN_00410620();
                    }
                    FUN_00410430();
                    if (local_4ca0 != 0) {
                      uVar13 = FUN_00410560();
                      FUN_00410730(uVar13);
                      FUN_00410620();
                    }
                    uVar13 = FUN_00410490();
                    FUN_00410730(uVar13);
                  }
                  (**(code **)(**(longlong **)(local_28[0x106] + 0x3e0) + 0xe0))
                            (*(undefined8 *)(local_28[0x106] + 0x3e0),local_47f0);
                  *(undefined4 *)(local_28 + 0x33d) = 4;
                  local_4948 = '\x01';
                }
                else if (((int)local_28[0x33d] == 8) && ((char)local_28[0x788] != '\0')) {
                  local_4888 = 0;
                  local_47f0 = (longlong *)(*(code *)PTR_FUN_00ba5b30)(0,s_TBitmaph_00ba59b1 + 7);
                  in_stack_ffffffffffffacd8 = (int *)0x0;
                  uVar10 = FUN_0041c760(DAT_00bbb680);
                  uVar13 = FUN_008fce90(local_28);
                  local_4870 = FUN_006020b0(uVar13,uVar10,&DAT_00d5bfc0,local_15b8,
                                            in_stack_ffffffffffffacd8);
                  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffacd8 >> 0x20);
                  if (local_4870 != 0) {
                    in_stack_fffffffffffface0 = local_49c8;
                    uVar11 = FUN_00905550(local_28);
                    in_stack_ffffffffffffacd8 = (int *)CONCAT44(uVar10,uVar11);
                    uVar10 = FUN_00905580(local_28);
                    uVar13 = FUN_008fce90(local_28);
                    local_4888 = FUN_00627cc0(uVar13,local_4870,1,uVar10,in_stack_ffffffffffffacd8,
                                              in_stack_fffffffffffface0);
                    FUN_00604b40(&local_4870);
                    if (local_4888 != 0) {
                      FUN_00454700(local_47f0,local_4888);
                      (**(code **)(**(longlong **)(local_28[0x106] + 0x3e0) + 0xe0))
                                (*(undefined8 *)(local_28[0x106] + 0x3e0),local_47f0);
                    }
                  }
                  *(undefined4 *)(local_28 + 0x33d) = 4;
                  if (local_4888 != 0) {
                    *(undefined1 *)(local_28 + 0x8ad) = 1;
                    local_4948 = '\x01';
                  }
                }
                else {
                  FUN_00450070(*(undefined8 *)(local_28[0x106] + 0x3e0),local_4850);
                  local_4948 = '\x01';
                }
              }
              FUN_00410430();
              FUN_0040eff0(local_47f0);
              if (local_4850 != 0) {
                FUN_0040eff0(local_4850);
              }
              local_4850 = 0;
              if (local_4b18 != 0) {
                FUN_00410620();
              }
            }
            else {
              cVar4 = FUN_0040ec00(&DAT_00d36f90,
                                   *(undefined8 *)(*(longlong *)(local_28[0x106] + 0x3e0) + 8));
              if (cVar4 == '\0') {
                uVar13 = (*(code *)PTR_FUN_00d37108)(0,&DAT_00d36f90);
                FUN_0044fd10(*(undefined8 *)(local_28[0x106] + 0x3e0),uVar13);
              }
              *(undefined1 *)(*(longlong *)(*(longlong *)(local_28[0x106] + 0x3e0) + 8) + 0x98) =
                   *(undefined1 *)((longlong)local_28 + 0x3c4e);
              uVar13 = FUN_008fce90(local_28);
              *(undefined8 *)(*(longlong *)(*(longlong *)(local_28[0x106] + 0x3e0) + 8) + 0xa0) =
                   uVar13;
              uVar13 = FUN_00410030(1,&local_4b60,local_4b10);
              local_4b68 = FUN_00412d70(uVar13);
              if ((int)local_4b68 == 0) {
                local_4850 = FUN_00637a80(0,&DAT_00c20288,local_15b8,0);
              }
              FUN_00410430();
              if (local_4b68 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_4c28,local_4bd8);
                local_4ca0 = FUN_00412d70(uVar13);
                if ((int)local_4ca0 == 0) {
                  local_4850 = 0;
                }
                FUN_00410430();
                if (local_4ca0 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              (**(code **)(**(longlong **)(*(longlong *)(local_28[0x106] + 0x3e0) + 8) + 0x198))
                        (*(undefined8 *)(*(longlong *)(local_28[0x106] + 0x3e0) + 8),local_4850);
              if (local_4850 != 0) {
                FUN_0040eff0(local_4850);
              }
              local_4850 = 0;
              uVar10 = FUN_00b0b710(*(undefined8 *)(*(longlong *)(local_28[0x106] + 0x3e0) + 8));
              *(undefined4 *)(local_28 + 0x8a3) = uVar10;
              *(undefined4 *)((longlong)local_28 + 0x451c) = 0;
              if (1 < (int)local_28[0x8a3]) {
                local_48c8 = FUN_00b0b840(*(undefined8 *)
                                           (*(longlong *)(local_28[0x106] + 0x3e0) + 8),0);
                if (60000 < (int)local_48c8) {
                  local_48c8 = 60000;
                }
                uVar10 = FUN_004863e0(PTR_s_Lister_00bb78e0,s_GifMinDelay_00c20fb0,0x50);
                uVar10 = FUN_00422a80(0,uVar10);
                *(undefined4 *)(local_28 + 0x8a4) = uVar10;
                if ((int)local_48c8 < (int)local_28[0x8a4]) {
                  local_48c8 = *(UINT *)(local_28 + 0x8a4);
                }
                pHVar14 = (HWND)FUN_008fce90(local_28);
                SetTimer(pHVar14,2,local_48c8,(TIMERPROC)0x0);
                *(undefined1 *)((longlong)local_28 + 0x4517) = 1;
              }
              local_4948 = '\x01';
            }
            local_4928 = '\0';
          }
          FUN_00410430();
          if (local_4af8 != 0) {
            FUN_004106a0(0xffffffffffffffff);
            uVar13 = FUN_00410030(1,&local_4b60,local_4b10);
            local_4b68 = FUN_00412d70(uVar13);
            if ((int)local_4b68 == 0) {
              if (local_4850 != 0) {
                FUN_0040eff0(local_4850);
              }
              if (local_4930 != '\0') {
                local_4928 = '\x01';
              }
            }
            FUN_00410430();
            if (local_4b68 != 0) {
              uVar13 = FUN_00410560();
              FUN_00410730(uVar13);
              FUN_00410620();
            }
            uVar13 = FUN_00410490();
            FUN_00410730(uVar13);
          }
          if (local_4948 != '\0') {
            if (*(char *)(local_28[0xfe] + 0xf8) == '\0') {
              FUN_008dc250(local_28[0xfe],1);
            }
            if ((double)local_28[0xb29] == DAT_00c20d90) {
              lVar17 = FUN_0040a4f0(*(undefined8 *)(local_28[0xfe] + 0x68),s_100_0____00c20fd0);
              if (lVar17 != 0) {
                FUN_008db9a0(local_28[0xfe],s_100_0____00c20fd0);
                FUN_00670010(local_28);
                pHVar14 = (HWND)FUN_008fce90(local_28);
                DrawMenuBar(pHVar14);
              }
            }
            else {
              FUN_0064b660(local_28);
            }
          }
          FUN_0042d5e0(0x7f00);
        }
      }
      else {
        local_4928 = '\0';
        *(undefined4 *)((longlong)local_28 + 0x3c54) = 0;
        *(undefined4 *)(local_28 + 0x78b) = 0;
        (**(code **)(*(longlong *)local_28[0xab] + 0x170))(local_28[0xab],0);
        uVar18 = CONCAT44(uVar10,0xffffffff);
        uVar19 = (ulonglong)in_stack_ffffffffffffacd8 & 0xffffffff00000000;
        uVar13 = FUN_008fce90(local_28);
        FUN_00631100(local_28,uVar13,0,0,uVar19,uVar18);
        uVar10 = (undefined4)((ulonglong)uVar18 >> 0x20);
        (**(code **)(*(longlong *)local_28[0xac] + 0x170))(local_28[0xac],0);
        in_stack_fffffffffffface0 = (short *)CONCAT44(uVar10,0xffffffff);
        in_stack_ffffffffffffacd8 = (int *)(uVar19 & 0xffffffff00000000);
        uVar13 = FUN_008fce90(local_28);
        FUN_00631100(local_28,uVar13,1,0,in_stack_ffffffffffffacd8,in_stack_fffffffffffface0);
        if (local_28[0x9f8] == 0) {
          lVar17 = (*(code *)PTR_FUN_00d32e80)(0,&DAT_00d32cf8,local_28);
          local_28[0x9f8] = lVar17;
        }
        (**(code **)(*(longlong *)local_28[0x9f8] + 0x448))(local_28[0x9f8],local_28);
        FUN_0091d6c0(local_28[0x9f8]);
        iVar6 = (**(code **)(**(longlong **)(local_28[0x9f8] + 0x588) + 0x100))
                          (*(undefined8 *)(local_28[0x9f8] + 0x588));
        if (iVar6 != 0) {
          FUN_0040eff0(local_28[0x9f8]);
          lVar17 = (*(code *)PTR_FUN_00d32e80)(0,&DAT_00d32cf8,local_28);
          local_28[0x9f8] = lVar17;
          (**(code **)(*(longlong *)local_28[0x9f8] + 0x448))(local_28[0x9f8],local_28);
        }
        plVar1 = (longlong *)local_28[0x9f8];
        cVar4 = FUN_004dbbd0();
        if (cVar4 == '\0') {
          (**(code **)(*plVar1 + 0x430))(plVar1,0x80000005);
        }
        else {
          (**(code **)(*plVar1 + 0x430))(plVar1,0xa0a0a0);
        }
        (**(code **)(*plVar1 + 0x208))(plVar1,5);
        FUN_0091d150(plVar1,*(undefined1 *)(local_28[0x102] + 0xfb));
        if (*(char *)(local_28[0x102] + 0xfb) == '\0') {
          FUN_0091cf00(plVar1,3);
        }
        else {
          FUN_0091cf00(plVar1,2);
        }
        (**(code **)(*plVar1 + 0x890))(plVar1,1);
        FUN_0090ab00(plVar1,local_28[0xff]);
        lVar17 = (**(code **)(*plVar1 + 0x480))(plVar1);
        *(undefined1 *)(lVar17 + 0xa4) = 1;
        pHVar14 = (HWND)FUN_008fce90(local_28[0x9f8]);
        SendMessageA(pHVar14,0xd3,1,8);
        FUN_0091d6c0(plVar1);
        (**(code **)(*(longlong *)local_28[0x106] + 0x1d8))(local_28[0x106],0);
        FUN_009080c0(plVar1);
        FUN_00459740(plVar1[0x2a],0);
        if (*(char *)((longlong)local_28 + 0x3c42) != '\0') {
          plVar1[0x93] = (longlong)&LAB_0064e790;
          plVar1[0x94] = (longlong)local_28;
          local_4ae0 = local_28;
          local_4ae8 = &LAB_0064fed0;
          plVar1[0x95] = (longlong)&LAB_0064fed0;
          plVar1[0x96] = (longlong)local_28;
        }
        uVar10 = FUN_0041c990(local_28[0x566]);
        FUN_0091e050(plVar1,uVar10);
        uVar13 = FUN_00410030(1,local_4bb8,&local_4af0);
        local_4af8 = FUN_00412d70(uVar13);
        if ((int)local_4af8 == 0) {
          FUN_00af5e60(local_28[0x9f8],local_15b8);
        }
        FUN_00410430();
        if (local_4af8 != 0) {
          FUN_004106a0(0xffffffffffffffff);
          uVar13 = FUN_00410030(1,&local_4b68,local_4b10);
          local_4b18 = FUN_00412d70(uVar13);
          if ((int)local_4b18 == 0) {
            local_4940 = 0;
            FUN_0090b2b0(local_28[0x9f8]);
          }
          FUN_00410430();
          if (local_4b18 != 0) {
            uVar13 = FUN_00410560();
            FUN_00410730(uVar13);
            FUN_00410620();
          }
          uVar13 = FUN_00410490();
          FUN_00410730(uVar13);
        }
        if (DAT_00d612e0 != '\0') {
          pHVar14 = (HWND)FUN_008fce90(local_28[0x9f8]);
          uVar19 = SendMessageA(pHVar14,0x479,0,0);
          local_48c0 = (int)uVar19;
          if ((uVar19 & 1) != 0) {
            pHVar14 = (HWND)FUN_008fce90(local_28[0x9f8]);
            SendMessageA(pHVar14,0x478,0,(longlong)local_48c0 & 0xfffffffffffffffe);
          }
        }
        pHVar14 = GetFocus();
        pHVar16 = (HWND)FUN_008fce90(local_28);
        if (pHVar14 == pHVar16) {
          pHVar14 = (HWND)FUN_008fce90(local_28[0x9f8]);
          SetFocus(pHVar14);
        }
        local_4948 = '\x01';
        local_4958 = '\x01';
        FUN_00645b90(local_28);
      }
      if (local_4928 == '\0') {
        if (local_4938 != '\0') {
          if (-1 < DAT_00bbb190) {
            if (local_28[0x8e8] != 0) {
              pHVar14 = (HWND)FUN_008fce90(local_28);
              SendMessageA(pHVar14,0xb,0,0);
            }
            *(undefined1 *)(local_28 + 0x78a) = 1;
            local_4948 = '\0';
            local_49f0[0] = 0;
            pHVar14 = (HWND)FUN_008fce90(local_28);
            local_49f8 = GetDC(pHVar14);
            if (local_28[0x773] == 0) {
              lVar17 = FUN_006363b0(local_28);
              local_28[0x773] = lVar17;
            }
            local_4a00 = SelectObject(local_49f8,(HGDIOBJ)local_28[0x773]);
            GetTextExtentPoint32A(local_49f8,&DAT_00c20fe0,2,&local_4880);
            *(LONG *)((longlong)local_28 + 0x467c) = local_4880.cx + 9;
            iVar6 = MulDiv(3,*(int *)((longlong)local_28 + 0x47bc),0x48);
            uVar10 = FUN_00422a70(3,iVar6);
            *(undefined4 *)(local_28 + 0x8d0) = uVar10;
            *(int *)(local_28 + 0x8cf) =
                 (int)local_28[0x8d0] * 3 + *(int *)((longlong)local_28 + 0x467c) * 2;
            GetTextExtentPoint32A(local_49f8,s_00_00_00___00_00_00_00c20fe8,0x13,&local_4880);
            SelectObject(local_49f8,local_4a00);
            pHVar14 = (HWND)FUN_008fce90(local_28);
            ReleaseDC(pHVar14,local_49f8);
            *(LONG *)((longlong)local_28 + 0x3c1c) = local_4880.cx + 1;
            (**(code **)(*(longlong *)local_28[0xab] + 0x170))(local_28[0xab],0);
            (**(code **)(*(longlong *)local_28[0xac] + 0x170))(local_28[0xac],0);
            if (local_28[0x8ce] == 0) {
              if (DAT_00bbb190 < 1) {
LAB_0063c506:
                local_db8[0] = '\0';
                local_db8[1] = '\0';
                local_47e8[0]._0_2_ = 0;
              }
              else if (DAT_00bbb190 == 1) {
                FUN_00929690(local_db8,PTR_u__B98D13E7_55DB_4385_A33D_09FD1BA_00d33ac0,0x3ff);
                FUN_00929690(local_47e8,u__EE30215D_164F_4A92_A4EB_9D4C133_00c21004,0x3ff);
              }
              else {
                if (DAT_00bbb190 != 2) goto LAB_0063c506;
                FUN_00486290(PTR_s_Lister_00bb78e0,PTR_s_PreloadInputFilters64_00bb98d0,
                             PTR_u__B98D13E7_55DB_4385_A33D_09FD1BA_00d33ac0,local_db8,0x3ff);
                FUN_00486290(PTR_s_Lister_00bb78e0,PTR_s_PreloadFilters64_00bb98c0,
                             u__EE30215D_164F_4A92_A4EB_9D4C133_00c21004,local_47e8,0x3ff);
              }
              in_stack_ffffffffffffacd8 = local_47e8;
              uVar13 = FUN_008fce90(local_28);
              lVar17 = FUN_00b04b80(0,&DAT_00d34980,uVar13,local_db8,in_stack_ffffffffffffacd8);
              local_28[0x8ce] = lVar17;
            }
            uVar10 = FUN_00b05300(local_28[0x8ce],local_15b8);
            iVar6 = FUN_0041c100(uVar10);
            if (iVar6 != 0) {
              local_48d0[0] = FUN_006387a0(local_28,local_15b8);
              pHVar14 = (HWND)FUN_008fce90(local_28);
              GetClientRect(pHVar14,&local_4820);
              if ((*(char *)((longlong)local_28 + 0x3c42) != '\0') || (local_28[0xc1] != 0)) {
                local_4820.bottom = local_4820.bottom - (int)local_28[0x8cf];
              }
              in_stack_ffffffffffffacd8 = local_49f0;
              in_stack_fffffffffffface0 = (short *)local_28[0x8ee];
              uVar10 = FUN_006705b0(local_28,(int)local_28[0x8ec]);
              uVar27 = FUN_00b053a0(local_28[0x8ce],(double)local_48d0[0],&local_4820,
                                    local_28 + 0x8eb,in_stack_ffffffffffffacd8,
                                    in_stack_fffffffffffface0,CONCAT44(uVar27,uVar10));
              iVar6 = FUN_0041c100(uVar27);
              if (iVar6 != 0) {
                FUN_00638a40(local_28);
                local_4948 = '\x01';
              }
            }
            if (local_28[0x8e8] != 0) {
              pHVar14 = (HWND)FUN_008fce90(local_28);
              SendMessageA(pHVar14,0xb,1,0);
              pHVar14 = (HWND)FUN_008fce90(local_28);
              InvalidateRect(pHVar14,(RECT *)0x0,0);
            }
            if (local_4948 == '\0') {
              FUN_0040eff0(local_28[0x8ce]);
              local_28[0x8ce] = 0;
              FUN_0090b2b0(local_28[0x106]);
            }
            else if (local_28[0x8e8] == 0) {
              cVar4 = FUN_008fe880(local_28);
              if (cVar4 != '\0') {
                pHVar14 = (HWND)FUN_008fce90(local_28);
                InvalidateRect(pHVar14,(RECT *)0x0,-1);
              }
              if (*(char *)(local_28[0x106] + 0x3aa) != '\0') {
                FUN_0090b2b0(local_28[0x106]);
              }
              (**(code **)(*(longlong *)local_28[0xab] + 0x168))(local_28[0xab],0);
              (**(code **)(*(longlong *)local_28[0xab] + 0x170))(local_28[0xab],0);
              (**(code **)(*(longlong *)local_28[0xab] + 0x180))(local_28[0xab],0);
              (**(code **)(*(longlong *)local_28[0xac] + 0x168))(local_28[0xac],0);
              (**(code **)(*(longlong *)local_28[0xac] + 0x170))(local_28[0xac],0);
              (**(code **)(*(longlong *)local_28[0xac] + 0x180))(local_28[0xac],0);
              FUN_00650a60(local_28,0,0,0xffffffff);
              FUN_00650a60(local_28,1,0,0xffffffff);
              lVar17 = (*(code *)PTR_FUN_00d2a870)(0,&DAT_00d2a6e8,local_28);
              local_28[0x8e8] = lVar17;
              (**(code **)(*(longlong *)local_28[0x8e8] + 0x448))(local_28[0x8e8],local_28);
              plVar1 = (longlong *)local_28[0x8e8];
              *(undefined1 *)(plVar1 + 0xb3) = 1;
              FUN_00909ef0(plVar1,0);
              FUN_0090c0a0(plVar1,0);
              (**(code **)(*plVar1 + 0x430))(plVar1,DAT_00c20540);
              FUN_00459740(plVar1[0x2a],DAT_00c20550);
              local_4bc8 = local_28;
              local_4bd0 = &LAB_006413a0;
              plVar1[0xaf] = (longlong)&LAB_006413a0;
              plVar1[0xb0] = (longlong)local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              lVar17 = (*(code *)PTR_FUN_00c1eb00)(0,&DAT_00c1e978,local_28);
              local_28[0x8e9] = lVar17;
              plVar1 = (longlong *)local_28[0x8e9];
              FUN_0093d740(plVar1,2);
              (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
              plVar1[0xb0] = (longlong)&LAB_00670550;
              plVar1[0xb1] = (longlong)local_28;
              if (*(char *)((longlong)local_28 + 0x3c42) == '\0') {
                plVar1[0x93] = (longlong)&LAB_0064ffd0;
                plVar1[0x94] = (longlong)local_28;
                local_4bd0 = &LAB_0064ffd0;
                plVar1[0x97] = (longlong)&LAB_0064ffd0;
                plVar1[0x98] = (longlong)local_28;
              }
              else {
                plVar1[0x93] = (longlong)&LAB_0064e790;
                plVar1[0x94] = (longlong)local_28;
                plVar1[0x97] = (longlong)&LAB_00650000;
                plVar1[0x98] = (longlong)local_28;
                local_4bd0 = &LAB_0064fed0;
                plVar1[0x95] = (longlong)&LAB_0064fed0;
                plVar1[0x96] = (longlong)local_28;
              }
              local_4bc8 = local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              FUN_0093d420(plVar1,0);
              FUN_00909ef0(plVar1,0xfffffc18);
              FUN_0093d6b0(plVar1,1000);
              FUN_0093d800(plVar1,0x14);
              FUN_0093d780(plVar1,0);
              (**(code **)(*plVar1 + 0x430))(plVar1,DAT_00c20540);
              uVar13 = FUN_00410030(1,local_4b40,&local_4af0);
              local_4bc8 = (longlong *)FUN_00412d70(uVar13);
              if ((int)local_4bc8 == 0) {
                (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
              }
              FUN_00410430();
              if (local_4bc8 != (longlong *)0x0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_4c18,local_4b58);
                local_4b60 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_4b60 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              uVar13 = FUN_00845aa0(0x809);
              uVar18 = FUN_008fce90(local_28[0x8e9]);
              FUN_005fdb80(uVar18,uVar13);
              lVar17 = (*(code *)PTR_FUN_00d00ef8)(0,&DAT_00d00d70,local_28);
              local_28[0x8d1] = lVar17;
              plVar1 = (longlong *)local_28[0x8d1];
              (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
              FUN_00a0f210(plVar1,1);
              FUN_0090a3d0(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_0090a010(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_00909ef0(plVar1,0xfffffc18);
              FUN_00909f80(plVar1,1);
              local_4bc8 = local_28;
              local_4bd0 = &LAB_00659460;
              plVar1[0x39] = (longlong)&LAB_00659460;
              plVar1[0x3a] = (longlong)local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              FUN_0094f570(plVar1,2);
              FUN_0094f5e0(plVar1,4);
              FUN_0094f3b0(plVar1,0xffffffff);
              FUN_00409cf0(&local_4ca8);
              local_4ca8 = 0;
              FUN_00409cf0(&local_4cb0);
              local_4cb0 = 0;
              FUN_004bd940(&local_4cb0,0x82d);
              local_4af0 = local_4cb0;
              local_4ae8 = &DAT_00c21150;
              FUN_00409cf0(&local_4cb8);
              local_4cb8 = (longlong *)0x0;
              FUN_004bd940(&local_4cb8,0x82e);
              local_4ae0 = local_4cb8;
              FUN_00409f80(&local_4ca8,&local_4af0,2);
              (**(code **)(*plVar1 + 0x440))(plVar1,local_4ca8);
              FUN_0090af70(plVar1,1);
              (**(code **)(*plVar1 + 0x438))(plVar1,1);
              uVar13 = FUN_00410030(1,local_4d20,local_4cd0);
              local_4d28 = FUN_00412d70(uVar13);
              if ((int)local_4d28 == 0) {
                (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
              }
              FUN_00410430();
              if (local_4d28 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_4d90,local_4d40);
                local_4d98 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_4d98 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              FUN_00650f30(local_28);
              lVar17 = (*(code *)PTR_FUN_00d00ef8)(0,&DAT_00d00d70,local_28);
              local_28[0x8d7] = lVar17;
              plVar1 = (longlong *)local_28[0x8d7];
              (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
              FUN_00a0f210(plVar1,1);
              FUN_0090a3d0(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_0090a010(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -4);
              FUN_00909ef0(plVar1,0xfffffc18);
              FUN_00909f80(plVar1,1);
              local_4cc0 = local_28;
              local_4cc8 = FUN_006599e0;
              plVar1[0x39] = (longlong)FUN_006599e0;
              plVar1[0x3a] = (longlong)local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              FUN_0094f570(plVar1,2);
              FUN_0094f5e0(plVar1,4);
              FUN_0094f3b0(plVar1,0xffffffff);
              FUN_00409cf0(&local_4da0);
              local_4da0 = 0;
              FUN_00409cf0(&local_4da8);
              local_4da8 = 0;
              FUN_004bd940(&local_4da8,0x82f);
              FUN_00409db0(&local_4da0,local_4da8,&DAT_00c21168);
              (**(code **)(*plVar1 + 0x440))(plVar1,local_4da0);
              FUN_0090af70(plVar1,1);
              (**(code **)(*plVar1 + 0x438))(plVar1,1);
              uVar13 = FUN_00410030(1,local_4e10,local_4dc0);
              local_4e18 = FUN_00412d70(uVar13);
              if ((int)local_4e18 == 0) {
                (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
              }
              FUN_00410430();
              if (local_4e18 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_4e80,local_4e30);
                local_4e88 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_4e88 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              FUN_00650bb0(local_28,local_28[0x8d7],s_MINUSICO_00c21180);
              lVar17 = (*(code *)PTR_FUN_00d00ef8)(0,&DAT_00d00d70,local_28);
              local_28[0x8d8] = lVar17;
              plVar1 = (longlong *)local_28[0x8d8];
              (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
              FUN_00a0f210(plVar1,1);
              FUN_0090a3d0(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_0090a010(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -4);
              (**(code **)(*(longlong *)plVar1[0x2a] + 0x140))(plVar1[0x2a],s_Arial_00c211a0);
              iVar6 = MulDiv(-8,*(int *)((longlong)local_28 + 0x47bc),0x48);
              FUN_00459340(plVar1[0x2a],iVar6);
              FUN_0090c0a0(plVar1,&DAT_00c211b8);
              FUN_00909ef0(plVar1,0xfffffc18);
              FUN_00909f80(plVar1,1);
              local_4db0 = local_28;
              local_4db8 = (code *)&DAT_00659b30;
              plVar1[0x39] = (longlong)&DAT_00659b30;
              plVar1[0x3a] = (longlong)local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              FUN_0094f5e0(plVar1,4);
              FUN_0094f3b0(plVar1,0xffffffff);
              FUN_00409cf0(&local_4e90);
              local_4e90 = 0;
              FUN_004bd940(&local_4e90,0x834);
              (**(code **)(*plVar1 + 0x440))(plVar1,local_4e90);
              FUN_0090af70(plVar1,1);
              (**(code **)(*plVar1 + 0x438))(plVar1,1);
              uVar13 = FUN_00410030(1,&local_4e88,local_4dc0);
              local_4dc8 = FUN_00412d70(uVar13);
              if ((int)local_4dc8 == 0) {
                (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
              }
              FUN_00410430();
              if (local_4dc8 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_4e38,local_4de0);
                local_4de8 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_4de8 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              lVar17 = (*(code *)PTR_FUN_00d00ef8)(0,&DAT_00d00d70,local_28);
              local_28[0x8d9] = lVar17;
              plVar1 = (longlong *)local_28[0x8d9];
              (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
              FUN_00a0f210(plVar1,1);
              FUN_0090a3d0(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_0090a010(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -4);
              FUN_00909ef0(plVar1,0xfffffc18);
              FUN_00909f80(plVar1,1);
              local_4db0 = local_28;
              local_4db8 = FUN_0065a270;
              plVar1[0x39] = (longlong)FUN_0065a270;
              plVar1[0x3a] = (longlong)local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              FUN_0094f570(plVar1,2);
              FUN_0094f5e0(plVar1,4);
              FUN_0094f3b0(plVar1,0xffffffff);
              FUN_00409cf0(&local_4e90);
              local_4e90 = 0;
              FUN_00409cf0(&local_4e98);
              local_4e98 = 0;
              FUN_004bd940(&local_4e98,0x830);
              FUN_00409db0(&local_4e90,local_4e98,s___00c211d0);
              (**(code **)(*plVar1 + 0x440))(plVar1,local_4e90);
              FUN_0090af70(plVar1,1);
              (**(code **)(*plVar1 + 0x438))(plVar1,1);
              uVar13 = FUN_00410030(1,local_4f00,local_4eb0);
              local_4f08 = FUN_00412d70(uVar13);
              if ((int)local_4f08 == 0) {
                (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
              }
              FUN_00410430();
              if (local_4f08 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_4f70,local_4f20);
                local_4f78 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_4f78 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              FUN_00650bb0(local_28,local_28[0x8d9],s_PLUSICO_00c211e8);
              lVar17 = (*(code *)PTR_FUN_00d00ef8)(0,&DAT_00d00d70,local_28);
              local_28[0x8d2] = lVar17;
              plVar1 = (longlong *)local_28[0x8d2];
              (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
              FUN_00a0f210(plVar1,1);
              FUN_0090a3d0(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_0090a010(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_00909ef0(plVar1,0xfffffc18);
              FUN_00909f80(plVar1,1);
              local_4ea0 = local_28;
              local_4ea8 = FUN_006594a0;
              plVar1[0x39] = (longlong)FUN_006594a0;
              plVar1[0x3a] = (longlong)local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              FUN_0094f570(plVar1,2);
              FUN_0094f5e0(plVar1,4);
              FUN_0094f3b0(plVar1,0xffffffff);
              FUN_00409cf0(&local_4f80);
              local_4f80 = 0;
              FUN_00409cf0(&local_4f88);
              local_4f88 = 0;
              FUN_004bd940(&local_4f88,0x831);
              FUN_00409db0(&local_4f80,local_4f88,&DAT_00c21200);
              (**(code **)(*plVar1 + 0x440))(plVar1,local_4f80);
              FUN_0090af70(plVar1,1);
              (**(code **)(*plVar1 + 0x438))(plVar1,1);
              uVar13 = FUN_00410030(1,local_4ff0,local_4fa0);
              local_4ff8 = FUN_00412d70(uVar13);
              if ((int)local_4ff8 == 0) {
                (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
              }
              FUN_00410430();
              if (local_4ff8 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_5060,local_5010);
                local_5068 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_5068 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              FUN_00650bb0(local_28,local_28[0x8d2],s_STEPICO_00c21218);
              local_4908 = -1;
              do {
                local_4908 = local_4908 + 1;
                lVar17 = (*(code *)PTR_FUN_00d00ef8)(0,&DAT_00d00d70,local_28);
                local_28[(longlong)local_4908 + 0x8d3] = lVar17;
                plVar1 = (longlong *)local_28[(longlong)local_4908 + 0x8d3];
                (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
                FUN_00a0f210(plVar1,1);
                FUN_0090a3d0(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
                FUN_0090a010(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
                FUN_00909ef0(plVar1,0xfffffc18);
                FUN_00909f80(plVar1,1);
                plVar1[0x39] = (longlong)&LAB_00659510;
                plVar1[0x3a] = (longlong)local_28;
                local_4f90 = local_28;
                local_4f98 = &LAB_00659590;
                plVar1[0x4b] = (longlong)&LAB_00659590;
                plVar1[0x4c] = (longlong)local_28;
                (**(code **)(*(longlong *)plVar1[0x2a] + 0x140))(plVar1[0x2a],s_Arial_00c211a0);
                iVar6 = MulDiv(-8,*(int *)((longlong)local_28 + 0x47bc),0x48);
                FUN_00459340(plVar1[0x2a],iVar6);
                if (*(int *)((longlong)local_28 + (longlong)local_4908 * 4 + 0x47a0) < 0) {
                  FUN_00409cf0(&local_5070);
                  local_5070 = 0;
                  FUN_0046d660(&local_5070,
                               *(undefined4 *)
                                ((longlong)local_28 + (longlong)local_4908 * 4 + 0x47a0));
                  FUN_0090c0a0(plVar1,local_5070);
                }
                else {
                  FUN_00409cf0(&local_5070);
                  local_5070 = 0;
                  FUN_00409cf0(&local_5078);
                  local_5078 = 0;
                  FUN_0046d660(&local_5078,
                               *(undefined4 *)
                                ((longlong)local_28 + (longlong)local_4908 * 4 + 0x47a0));
                  FUN_00409db0(&local_5070,&DAT_00c21230,local_5078);
                  FUN_0090c0a0(plVar1,local_5070);
                }
                FUN_0094f5e0(plVar1,0);
                FUN_0094f3b0(plVar1,0xffffffff);
                FUN_00409cf0(&local_5078);
                local_5078 = 0;
                FUN_004bd940(&local_5078,0x82c);
                local_50a8 = local_5078;
                local_50a0 = &DAT_00c21248;
                FUN_00409cf0(&local_50b0);
                local_50b0 = 0;
                FUN_0046d660(&local_50b0,
                             *(undefined4 *)((longlong)local_28 + (longlong)local_4908 * 4 + 0x47a0)
                            );
                local_5098 = local_50b0;
                local_5090 = &DAT_00c21248;
                FUN_00409cf0(&local_50b8);
                local_50b8 = 0;
                FUN_004bd940(&local_50b8,0x832);
                local_5088 = local_50b8;
                local_5080 = &DAT_00c21260;
                FUN_00409f80(&local_4878,&local_50a8,5);
                if (-1 < local_4908) {
                  if (local_4908 == 0) {
                    local_5090 = local_4878;
                    FUN_00409cf0(&local_50b8);
                    local_50b8 = 0;
                    FUN_004bd9a0(&local_50b8,0x14a2,u_Control___00c2126c);
                    local_5088 = local_50b8;
                    local_5080 = &DAT_00c21290;
                    FUN_00409f80(&local_4878,&local_5090,2);
                  }
                  else if (local_4908 == 1) {
                    local_5090 = local_4878;
                    FUN_00409cf0(&local_50b8);
                    local_50b8 = 0;
                    FUN_004bd9a0(&local_50b8,0x14a4,u_Shift___00c2129c);
                    local_5088 = local_50b8;
                    local_5080 = &DAT_00c21290;
                    FUN_00409f80(&local_4878,&local_5090,2);
                  }
                  else if (local_4908 == 2) {
                    local_5090 = local_4878;
                    FUN_00409cf0(&local_50b8);
                    local_50b8 = 0;
                    FUN_004bd9a0(&local_50b8,0x14a4,u_Shift___00c2129c);
                    local_5088 = local_50b8;
                    local_5080 = &DAT_00c212c0;
                    FUN_00409f80(&local_4878,&local_5090,2);
                  }
                  else if (local_4908 == 3) {
                    local_5090 = local_4878;
                    FUN_00409cf0(&local_50b8);
                    local_50b8 = 0;
                    FUN_004bd9a0(&local_50b8,0x14a2,u_Control___00c2126c);
                    local_5088 = local_50b8;
                    local_5080 = &DAT_00c212c0;
                    FUN_00409f80(&local_4878,&local_5090,2);
                  }
                }
                (**(code **)(*plVar1 + 0x440))(plVar1,local_4878);
                FUN_0090af70(plVar1,1);
                (**(code **)(*plVar1 + 0x438))(plVar1,1);
                uVar13 = FUN_00410030(1,local_5108,&local_5090);
                local_5098 = FUN_00412d70(uVar13);
                if ((int)local_5098 == 0) {
                  (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
                }
                FUN_00410430();
                if (local_5098 != 0) {
                  FUN_004106a0(0xffffffffffffffff);
                  uVar13 = FUN_00410030(1,local_5170,local_5120);
                  local_50a0 = (undefined *)FUN_00412d70(uVar13);
                  FUN_00410430();
                  if (local_50a0 != (undefined *)0x0) {
                    uVar13 = FUN_00410560();
                    FUN_00410730(uVar13);
                    FUN_00410620();
                  }
                  uVar13 = FUN_00410490();
                  FUN_00410730(uVar13);
                }
              } while (local_4908 < 3);
              FUN_00638950(local_28);
              lVar17 = (*(code *)PTR_FUN_00d00ef8)(0,&DAT_00d00d70,local_28);
              local_28[0x8e7] = lVar17;
              plVar1 = (longlong *)local_28[0x8e7];
              (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
              FUN_00a0f210(plVar1,1);
              FUN_0090a3d0(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_0090a010(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_00909ef0(plVar1,0xfffffc18);
              FUN_00909f80(plVar1,1);
              local_50c0 = local_28;
              local_50c8 = &LAB_0065a400;
              plVar1[0x39] = (longlong)&LAB_0065a400;
              plVar1[0x3a] = (longlong)local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              FUN_0094f570(plVar1,1);
              FUN_0094f5e0(plVar1,4);
              FUN_0094f3b0(plVar1,0xffffffff);
              FUN_00409cf0(&local_5178);
              local_5178 = 0;
              FUN_00409cf0(&local_50b8);
              local_50b8 = 0;
              FUN_004bd940(&local_50b8,0x83a);
              FUN_00409db0(&local_5178,local_50b8,&DAT_00c212d8);
              (**(code **)(*plVar1 + 0x440))(plVar1,local_5178);
              FUN_0090af70(plVar1,1);
              (**(code **)(*plVar1 + 0x438))(plVar1,1);
              uVar13 = FUN_00410030(1,local_5108,local_5170);
              local_5110 = FUN_00412d70(uVar13);
              if ((int)local_5110 == 0) {
                (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
              }
              FUN_00410430();
              if (local_5110 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_51c8,local_5128);
                local_5130 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_5130 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              FUN_00650e70(local_28);
              lVar17 = (*(code *)PTR_FUN_00d00ef8)(0,&DAT_00d00d70,local_28);
              local_28[0x8e6] = lVar17;
              plVar1 = (longlong *)local_28[0x8e6];
              (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
              FUN_00a0f210(plVar1,1);
              FUN_0090a3d0(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_0090a010(plVar1,(longlong)*(int *)((longlong)local_28 + 0x467c) + -2);
              FUN_00909ef0(plVar1,0xfffffc18);
              FUN_00909f80(plVar1,1);
              local_5180 = local_28;
              local_5188 = FUN_0065a6f0;
              plVar1[0x39] = (longlong)FUN_0065a6f0;
              plVar1[0x3a] = (longlong)local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              FUN_0094f570(plVar1,1);
              FUN_0094f5e0(plVar1,4);
              FUN_0094f3b0(plVar1,0xffffffff);
              FUN_00409cf0(&local_5178);
              local_5178 = 0;
              FUN_00409cf0(&local_51d0);
              local_51d0 = 0;
              FUN_004bd940(&local_51d0,0x833);
              FUN_00409db0(&local_5178,local_51d0,&DAT_00c212f0);
              (**(code **)(*plVar1 + 0x440))(plVar1,local_5178);
              FUN_0090af70(plVar1,1);
              (**(code **)(*plVar1 + 0x438))(plVar1,1);
              uVar13 = FUN_00410030(1,local_5220,local_5190);
              local_5198 = FUN_00412d70(uVar13);
              if ((int)local_5198 == 0) {
                (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
              }
              FUN_00410430();
              if (local_5198 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_5270,&local_51b0);
                local_51b8 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_51b8 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              FUN_00650ed0(local_28);
              lVar17 = (*(code *)PTR_FUN_00c1eb00)(0,&DAT_00c1e978,local_28);
              local_28[0x8ea] = lVar17;
              plVar1 = (longlong *)local_28[0x8ea];
              (**(code **)(*plVar1 + 0x448))(plVar1,local_28[0x8e8]);
              local_51d8 = local_28;
              local_51e0 = FUN_006705e0;
              plVar1[0xb0] = (longlong)FUN_006705e0;
              plVar1[0xb1] = (longlong)local_28;
              FUN_0090ab00(plVar1,local_28[0xff]);
              if (*(char *)((longlong)local_28 + 0x3c42) != '\0') {
                plVar1[0x93] = (longlong)&LAB_0064e790;
                plVar1[0x94] = (longlong)local_28;
                plVar1[0x97] = (longlong)&LAB_00650000;
                plVar1[0x98] = (longlong)local_28;
                local_51d8 = local_28;
                local_51e0 = (code *)&LAB_0064fed0;
                plVar1[0x95] = (longlong)&LAB_0064fed0;
                plVar1[0x96] = (longlong)local_28;
              }
              FUN_0093d420(plVar1,0);
              FUN_00909ef0(plVar1,0xfffffc18);
              FUN_0093d6b0(plVar1,100);
              FUN_0093d580(plVar1,(int)local_28[0x8ec]);
              FUN_0093d800(plVar1,5);
              FUN_0093d700(plVar1,10);
              FUN_0093d780(plVar1,0);
              FUN_0093d740(plVar1,1);
              (**(code **)(*plVar1 + 0x430))(plVar1,DAT_00c20540);
              uVar13 = FUN_00410030(1,local_5220,local_5190);
              local_5228 = FUN_00412d70(uVar13);
              if ((int)local_5228 == 0) {
                (**(code **)(*plVar1 + 0x1d8))(plVar1,1);
              }
              FUN_00410430();
              if (local_5228 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,&local_52c0,local_51a8);
                local_51b0 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_51b0 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              uVar13 = FUN_008fce90(local_28[0x8ea]);
              FUN_005fdb80(uVar13,u_Volume_00c212fc);
              FUN_00650f90(local_28);
              uVar13 = FUN_00410030(1,local_5238,local_51e8);
              local_52c0 = FUN_00412d70(uVar13);
              if (((int)local_52c0 == 0) && (local_28[0xc1] != 0)) {
                (**(code **)(*(longlong *)local_28[0x8e8] + 0x1d8))(local_28[0x8e8],1);
              }
              FUN_00410430();
              if (local_52c0 != 0) {
                FUN_004106a0(0xffffffffffffffff);
                uVar13 = FUN_00410030(1,local_52b8,local_5250);
                local_5258 = FUN_00412d70(uVar13);
                FUN_00410430();
                if (local_5258 != 0) {
                  uVar13 = FUN_00410560();
                  FUN_00410730(uVar13);
                  FUN_00410620();
                }
                uVar13 = FUN_00410490();
                FUN_00410730(uVar13);
              }
              *(undefined1 *)(local_28[0xff] + 0xa4) = *(undefined1 *)(local_28[0x8e8] + 0x3aa);
            }
            else if (local_28[0x8e9] != 0) {
              pHVar14 = (HWND)FUN_008fce90(local_28[0x8e9]);
              SendMessageA(pHVar14,0x409,1,0);
            }
            if ((local_28[0x8ce] == 0) || (local_49f0[0] != 0)) {
              if (local_28[0x8e7] != 0) {
                (**(code **)(*(longlong *)local_28[0x8e7] + 0x1d8))(local_28[0x8e7],0);
              }
            }
            else {
              (**(code **)(*(longlong *)local_28[0x8e7] + 0x1d8))(local_28[0x8e7],1);
              local_49e0 = FUN_0040ee40(0,&DAT_00d057b0);
              uVar2 = FUN_0065a3c0(local_28);
              *(undefined1 *)(local_49e0 + 8) = uVar2;
              *(undefined4 *)(local_28 + 0x8a3) = 0;
              cVar4 = FUN_00a3eeb0(local_15b8,&local_49e0);
              if ((cVar4 != '\0') &&
                 (FUN_00929690(local_2db8,*(undefined8 *)(local_49e0 + 0x18),0x3ff),
                 **(short **)(local_49e0 + 0x20) != 0)) {
                FUN_00929750(local_2db8,&DAT_00c21314,0x3ff);
                FUN_00929750(local_2db8,*(undefined8 *)(local_49e0 + 0x20),0x3ff);
              }
              if ((*(longlong *)(local_49e0 + 0x40) == 0) &&
                 (cVar4 = FUN_0065a3c0(local_28), cVar4 != '\0')) {
                FUN_00a3f930(local_15b8,&local_49e0);
              }
              if (*(longlong *)(local_49e0 + 0x40) != 0) {
                FUN_006411f0(local_28,local_49e0);
              }
              FUN_0040eff0(local_49e0);
            }
            if ((int)local_28[0x8a3] != -0x3039) {
              FUN_0090b2b0(local_28[0x106]);
            }
            if ((((int)local_28[0x8a3] == -0x3039) ||
                (*(char *)((longlong)local_28 + 0x3c42) != '\0')) || (local_28[0xc1] == 0)) {
              iVar6 = 0;
            }
            else {
              iVar6 = -1;
            }
            if (iVar6 == 0) {
LAB_0063ebd7:
              if ((int)local_28[0x77f] != (int)local_28[0x77e]) {
                uVar13 = FUN_008fce90(local_28);
                FUN_006307f0(uVar13,(longlong)local_28 + 0x3bec,
                             *(undefined1 *)((longlong)local_28 + 0x3bfd));
                *(int *)(local_28 + 0x77f) = (int)local_28[0x77e];
              }
            }
            else {
              pHVar14 = (HWND)FUN_008fce90(local_28);
              BVar8 = IsZoomed(pHVar14);
              if (((BVar8 != 0) || (local_28[0x8ce] == 0)) || (local_49f0[0] != 0))
              goto LAB_0063ebd7;
              iVar6 = FUN_00905550(local_28);
              if (iVar6 != (int)local_28[0x8cf]) {
                uVar13 = FUN_008fce90(local_28);
                uVar2 = FUN_006307a0(uVar13,(longlong)local_28 + 0x3bec);
                *(undefined1 *)((longlong)local_28 + 0x3bfd) = uVar2;
                *(undefined1 *)((longlong)local_28 + 0x4532) = 1;
                FUN_00907ab0(local_28,(int)local_28[0x8cf]);
                *(undefined1 *)((longlong)local_28 + 0x4532) = 0;
              }
            }
            if (((local_4948 != '\0') && (local_28[0x8e9] != 0)) &&
               (DAT_00c20d90 < (double)local_28[0x8eb])) {
              uVar27 = FUN_00b05980(local_28[0x8ce],local_48d0);
              iVar12 = FUN_0041c100(uVar27);
              iVar6 = local_48d0[0];
              if (((iVar12 != 0) && (0 < local_48d0[0])) && (local_48b0 = 1, 0 < local_48d0[0])) {
                local_48b0 = 0;
                do {
                  local_48b0 = local_48b0 + 1;
                  uVar27 = FUN_00b059e0(local_28[0x8ce],local_48b0,&local_4890);
                  iVar12 = FUN_0041c100(uVar27);
                  if ((iVar12 != 0) && (DAT_00c20d90 < local_4890)) {
                    uVar27 = FUN_0041ca90((local_4890 * DAT_00c20df0) / (double)local_28[0x8eb]);
                    FUN_0093d3e0(local_28[0x8e9],uVar27);
                  }
                } while (local_48b0 < iVar6);
              }
            }
            *(undefined1 *)(local_28 + 0x78a) = 0;
          }
          if (DAT_00bbb190 < 0) {
            FUN_0090b2b0(local_28[0x106]);
            if (DAT_00c204d0 == (HMODULE)0x0) {
              DAT_00c204d0 = (HMODULE)FUN_008d5950(s_MSVFW32_DLL_00c21320);
            }
            if ((DAT_00c204d0 != (HMODULE)0x0) && (local_28[0x9f9] == 0)) {
              uVar13 = FUN_00410030(1,local_5238,local_51e8);
              local_52c0 = FUN_00412d70(uVar13);
              if ((int)local_52c0 == 0) {
                local_4988 = FUN_008d55f0(0);
                DAT_00d70250 = GetProcAddress(DAT_00c204d0,s_MCIWndCreateA_00c21330);
                if (DAT_00d70250 != (FARPROC)0x0) {
                  *(undefined1 *)(local_28 + 0x78a) = 1;
                  (**(code **)(*local_28 + 0x5b8))(local_28);
                  FUN_00446d20(DAT_00ba0bf0);
                  *(undefined4 *)((longlong)local_28 + 0x3c1c) = 0;
                  uVar13 = FUN_008fce90(local_28);
                  uVar2 = FUN_006307a0(uVar13,(longlong)local_28 + 0x3bdc);
                  *(undefined1 *)((longlong)local_28 + 0x3bfc) = uVar2;
                  if (DAT_00bbaf80 != '\0') {
                    FUN_00a1c310(1);
                  }
                  uVar13 = FUN_00419150();
                  uVar18 = FUN_008fce90(local_28);
                  IVar22 = (*DAT_00d70250)(uVar18,uVar13,0xc7f0,0);
                  local_28[0x9f9] = IVar22;
                  if (local_28[0x9f9] != 0) {
                    if (DAT_00c205f0 == (longlong *)0x0) {
                      DAT_00c205f0 = (longlong *)FUN_008e0f50(0,&DAT_00ca69a0,5,5);
                    }
                    if ((DAT_00d612f0 == '\0') ||
                       (BVar8 = IsWindowUnicode((HWND)local_28[0x9f9]), BVar8 == 0)) {
                      piVar15 = (int *)GetWindowLongPtrA((HWND)local_28[0x9f9],-4);
                      local_4858 = piVar15;
                      if (piVar15 != (int *)0x0) {
                        uVar13 = FUN_008fce90(local_28);
                        uVar13 = FUN_006309a0(0,&DAT_00c201a8,local_28[0x9f9],uVar13,piVar15);
                        (**(code **)(*DAT_00c205f0 + 0x100))(DAT_00c205f0,uVar13);
                        SetWindowLongPtrA((HWND)local_28[0x9f9],-4,0x630d20);
                        in_stack_ffffffffffffacd8 = piVar15;
                      }
                    }
                    else {
                      piVar15 = (int *)GetWindowLongPtrW((HWND)local_28[0x9f9],-4);
                      local_4858 = piVar15;
                      if (piVar15 != (int *)0x0) {
                        uVar13 = FUN_008fce90(local_28);
                        uVar13 = FUN_006309a0(0,&DAT_00c201a8,local_28[0x9f9],uVar13,piVar15);
                        (**(code **)(*DAT_00c205f0 + 0x100))(DAT_00c205f0,uVar13);
                        SetWindowLongPtrW((HWND)local_28[0x9f9],-4,0x630d20);
                        in_stack_ffffffffffffacd8 = piVar15;
                      }
                    }
                  }
                  *(undefined1 *)(local_28 + 0x78a) = 0;
                }
              }
              FUN_00410430();
              if (local_4988 != '\0') {
                FUN_008d55f0(1);
              }
              if (local_52c0 != 0) {
                FUN_00410620();
              }
            }
            local_4948 = local_28[0x9f9] != 0;
            if ((bool)local_4948) {
              FUN_008dc250(local_28[0xfe],0);
              local_4968 = '\x01';
              local_4948 = '\0';
              FUN_00929690(local_db8,local_15b8,0x3ff);
              local_4828 = (short *)FUN_00426100(local_db8,0x5c);
              if (DAT_00d612c0 == '\0') {
                if (DAT_00d612f0 == '\0') {
                  local_48a8 = 0x36;
                }
                else {
                  local_48a8 = 0x79;
                }
              }
              else {
                local_48a8 = 0x79;
              }
              while (local_4828 != (short *)0x0) {
                iVar6 = FUN_00929600(local_4828);
                if (local_48a8 < iVar6) {
                  FUN_00929690(local_db8,local_15b8,0x3ff);
                  FUN_004c7d30(local_db8,local_db8);
                  break;
                }
                local_4828 = (short *)FUN_00426100(0,0x5c);
              }
              if (local_4828 == (short *)0x0) {
                FUN_00929690(local_db8,local_15b8,0x3ff);
                if (DAT_00d612f0 == '\0') {
                  local_48a8 = 0x61;
                }
                else {
                  local_48a8 = 0x78;
                }
                iVar6 = FUN_00929600(local_db8);
                if (local_48a8 < iVar6) {
                  FUN_004c7d30(local_db8,local_db8);
                }
              }
              *(undefined1 *)(local_28 + 0x785) = 1;
              uVar13 = FUN_00410030(1,local_5238,local_51e8);
              local_52c0 = FUN_00412d70(uVar13);
              if ((int)local_52c0 == 0) {
                local_4988 = FUN_008d55f0(0);
                if (DAT_00d612f0 == '\0') {
                  local_48b8 = 0x499;
                  FUN_00929fb0(local_37e0,local_db8,0x103);
                  local_4838 = local_37e0;
                }
                else {
                  local_4838 = local_db8;
                  local_48b8 = 0x4fc;
                }
                LVar23 = SendMessageA((HWND)local_28[0x9f9],local_48b8,0,(LPARAM)local_4838);
                if (LVar23 == 0) {
                  SendMessageA((HWND)local_28[0x9f9],0x477,0,0xc20d00);
                  SendMessageA((HWND)local_28[0x9f9],0x483,1000,0);
                  LVar23 = SendMessageA((HWND)local_28[0x9f9],0x478,0x103,(LPARAM)local_37e0);
                  *(int *)((longlong)local_28 + 0x3c24) = (int)LVar23;
                  if (*(int *)((longlong)local_28 + 0x3c24) == 0) {
                    uVar19 = SendMessageA((HWND)local_28[0x9f9],0x468,0,0);
                    local_4860 = (int)uVar19;
                    if (0 < local_4860) {
                      FUN_006377c0(uVar19 & 0xffffffff,local_28 + 0xaff);
                    }
                  }
                  SendMessageA((HWND)local_28[0x9f9],0x807,0x102,0);
                  LVar23 = SendMessageA((HWND)local_28[0x9f9],0x806,0,0);
                  if (LVar23 == 0) {
                    local_4948 = '\x01';
                  }
                }
              }
              FUN_00410430();
              if (local_4988 != '\0') {
                FUN_008d55f0(1);
              }
              if (local_52c0 != 0) {
                FUN_00410620();
              }
            }
          }
          if (DAT_00bbaf80 != '\0') {
            FUN_00a1c310(0);
          }
          local_4958 = local_4948;
        }
      }
      else {
        local_4938 = '\0';
        FUN_0042d5e0(&DAT_00007f02);
        (**(code **)(*(longlong *)local_28[0xab] + 0x180))(local_28[0xab],1);
        uVar10 = 0;
        uVar27 = 0;
        piVar15 = (int *)local_36d8;
        in_stack_fffffffffffface0 = local_15b8;
        in_stack_ffffffffffffacd8 = (int *)((longlong)local_28 + 0x3c51);
        uVar13 = *(undefined8 *)(local_28[0x106] + 0x3e0);
        uVar18 = FUN_0045e0b0(local_28[0xa8]);
        uVar20 = FUN_008fce90(*(undefined8 *)(DAT_00ba0bf0 + 0x210));
        uVar21 = FUN_008fce90(local_28);
        local_4948 = FUN_00635aa0(local_28,uVar21,uVar20,local_28 + 0x78a,in_stack_ffffffffffffacd8,
                                  in_stack_fffffffffffface0,piVar15,uVar13,uVar18,uVar27,uVar10);
        FUN_0042d5e0(0x7f00);
        if (local_4948 != '\0') {
          *(undefined1 *)((longlong)local_28 + 0x5819) = 1;
        }
      }
      if (*(char *)((longlong)local_28 + 0x3c51) != '\0') {
        if (local_49a0 != '\0') {
          pHVar14 = (HWND)FUN_008fce90(local_28);
          SendMessageA(pHVar14,0xb,1,0);
        }
        (**(code **)(*local_28 + 0x5b8))(local_28);
        local_30 = 1;
        FUN_00410430();
        goto LAB_0064103c;
      }
      if (local_4948 != '\0') {
        if ((local_4938 == '\0') && (local_4940 == 0)) {
          uVar27 = FUN_00450d00(*(undefined8 *)(local_28[0x106] + 0x3e0));
          *(undefined4 *)((longlong)local_28 + 0x3c54) = uVar27;
          uVar27 = FUN_00450d50(*(undefined8 *)(local_28[0x106] + 0x3e0));
          *(undefined4 *)(local_28 + 0x78b) = uVar27;
          FUN_00665b10(local_28,1);
          (**(code **)(*(longlong *)local_28[0x106] + 0x1d8))(local_28[0x106],1);
          if (local_49a0 == '\0') {
            pHVar14 = (HWND)FUN_008fce90(local_28);
            InvalidateRect(pHVar14,(RECT *)0x0,-1);
            if ((char)local_28[0x8a6] != '\0') {
              pHVar14 = (HWND)FUN_008fce90(local_28);
              KillTimer(pHVar14,3);
            }
            pHVar14 = (HWND)FUN_008fce90(local_28);
            SetTimer(pHVar14,3,0x32,(TIMERPROC)0x0);
            *(undefined1 *)(local_28 + 0x8a6) = 1;
          }
          local_4958 = '\x01';
        }
        FUN_00645b90(local_28);
      }
    }
    FUN_00410430();
    if (local_4bc0 != 0) {
      FUN_004106a0(0xffffffffffffffff);
      uVar13 = FUN_00410030(1,local_5238,local_51e8);
      local_52c0 = FUN_00412d70(uVar13);
      if ((int)local_52c0 == 0) {
        MessageBeep(0);
      }
      FUN_00410430();
      if (local_52c0 != 0) {
        uVar13 = FUN_00410560();
        FUN_00410730(uVar13);
        FUN_00410620();
      }
      uVar13 = FUN_00410490();
      FUN_00410730(uVar13);
    }
    if (local_49a0 != '\0') {
      pHVar14 = (HWND)FUN_008fce90(local_28);
      SendMessageA(pHVar14,0xb,1,0);
    }
    if (((local_4958 != '\0') && (local_4938 == '\0')) && (local_49a0 != '\0')) {
      local_4820.left = 0;
      local_4820.right = FUN_00905580(local_28);
      local_4820.top = 0;
      local_4820.bottom = FUN_00905550(local_28);
      pHVar14 = (HWND)FUN_008fce90(local_28);
      InvalidateRect(pHVar14,(RECT *)0x0,0);
      local_4820.left = 0;
      local_4820.right = *(int *)(local_28[0x106] + 0x1a8);
      local_4820.top = 0;
      local_4820.bottom = FUN_00905550(local_28);
      if (local_4820.left != local_4820.right) {
        (**(code **)(*(longlong *)local_28[0xa8] + 0x380))(local_28[0xa8],&local_4820);
      }
      iVar6 = *(int *)(local_28[0x106] + 0x1a8);
      local_4820.left = FUN_00450d00(*(undefined8 *)(local_28[0x106] + 0x3e0));
      local_4820.left = iVar6 + local_4820.left;
      local_4820.right = FUN_00905580(local_28);
      local_4820.right = local_4820.right + 1;
      local_4820.top = 0;
      local_4820.bottom = FUN_00905550(local_28);
      local_4820.bottom = local_4820.bottom + 1;
      if (local_4820.left != local_4820.right) {
        (**(code **)(*(longlong *)local_28[0xa8] + 0x380))(local_28[0xa8],&local_4820);
      }
      local_4820.left = 0;
      local_4820.right = FUN_00905580(local_28);
      local_4820.right = local_4820.right + 1;
      local_4820.top = 0;
      local_4820.bottom = *(int *)(local_28[0x106] + 0x380);
      if (local_4820.bottom != 0) {
        (**(code **)(*(longlong *)local_28[0xa8] + 0x380))(local_28[0xa8],&local_4820);
      }
      local_4820.left = 0;
      local_4820.right = FUN_00905580(local_28);
      local_4820.right = local_4820.right + 1;
      local_4820.top = *(int *)(local_28[0x106] + 0x380) + *(int *)(local_28[0x106] + 0x158);
      local_4820.bottom = FUN_00905550(local_28);
      local_4820.bottom = local_4820.bottom + 1;
      if (local_4820.bottom != local_4820.top) {
        (**(code **)(*(longlong *)local_28[0xa8] + 0x380))(local_28[0xa8],&local_4820);
      }
    }
  }
  if ((((local_4938 == '\0') || (local_4958 == '\0')) || (-1 < DAT_00bbb190)) &&
     ((local_4968 != '\0' && (local_28[0x9f9] != 0)))) {
    FUN_00630c20(local_28[0x9f9]);
    SendMessageA((HWND)local_28[0x9f9],0x808,0,0);
    uVar13 = FUN_00410030(1,local_5238,local_51e8);
    local_52c0 = FUN_00412d70(uVar13);
    if ((int)local_52c0 == 0) {
      SendMessageA((HWND)local_28[0x9f9],0x10,0,0);
    }
    FUN_00410430();
    if (local_52c0 != 0) {
      FUN_004106a0(0xffffffffffffffff);
      uVar13 = FUN_00410030(1,local_52b8,local_5250);
      local_5258 = FUN_00412d70(uVar13);
      FUN_00410430();
      if (local_5258 != 0) {
        uVar13 = FUN_00410560();
        FUN_00410730(uVar13);
        FUN_00410620();
      }
      uVar13 = FUN_00410490();
      FUN_00410730(uVar13);
    }
    if ((*(char *)((longlong)local_28 + 0x3c42) == '\0') && (DAT_00bbae10 == '\0')) {
      pHVar14 = (HWND)FUN_008fce90(local_28);
      SetFocus(pHVar14);
    }
    local_28[0x9f9] = 0;
    if (*(char *)((longlong)local_28 + 0x3c42) == '\0') {
      pHVar14 = (HWND)FUN_008fce90(local_28);
      BVar8 = IsWindowVisible(pHVar14);
      if (BVar8 != 0) {
        if ((int)local_28[0x77d] != 0) {
          uVar13 = FUN_008fce90(local_28);
          FUN_006307f0(uVar13,(longlong)local_28 + 0x3bdc,
                       *(undefined1 *)((longlong)local_28 + 0x3bfc));
        }
        FUN_004054d0((longlong)local_28 + 0x3bdc,0x10,0);
      }
    }
  }
  if (((local_4938 == '\0') || (local_4958 == '\0')) && (local_28[0x8e8] != 0)) {
    FUN_0040eff0(local_28[0x8d1]);
    local_28[0x8d1] = 0;
    FUN_0040eff0(local_28[0x8d2]);
    local_28[0x8d2] = 0;
    FUN_0040eff0(local_28[0x8e7]);
    local_28[0x8e7] = 0;
    FUN_0040eff0(local_28[0x8e6]);
    local_28[0x8e6] = 0;
    FUN_0040eff0(local_28[0x8e9]);
    local_28[0x8e9] = 0;
    FUN_0040eff0(local_28[0x8ea]);
    local_28[0x8ea] = 0;
    FUN_0040eff0(local_28[0x8d7]);
    local_28[0x8d7] = 0;
    FUN_0040eff0(local_28[0x8d8]);
    local_28[0x8d8] = 0;
    FUN_0040eff0(local_28[0x8d9]);
    local_28[0x8d9] = 0;
    local_4908 = -1;
    do {
      local_4908 = local_4908 + 1;
      FUN_0040eff0(local_28[(longlong)local_4908 + 0x8d3]);
      local_28[(longlong)local_4908 + 0x8d3] = 0;
    } while (local_4908 < 3);
    FUN_0065a1e0(local_28);
    FUN_0040eff0(local_28[0x8e8]);
    local_28[0x8e8] = 0;
    *(undefined1 *)(local_28[0xff] + 0xa4) = 0;
  }
  if (((local_28[0x8ce] == 0) &&
      (0 < (longlong)(int)local_28[0x77f] - (longlong)(int)local_28[0x77e])) &&
     (*(char *)((longlong)local_28 + 0x3c42) == '\0')) {
    iVar6 = -1;
  }
  else {
    iVar6 = 0;
  }
  if (iVar6 != 0) {
    pHVar14 = (HWND)FUN_008fce90(local_28);
    BVar8 = IsWindowVisible(pHVar14);
    if ((BVar8 != 0) && (local_28[0xc1] != 0)) {
      uVar13 = FUN_008fce90(local_28);
      FUN_006307f0(uVar13,(longlong)local_28 + 0x3bec,*(undefined1 *)((longlong)local_28 + 0x3bfd));
      *(int *)(local_28 + 0x77f) = (int)local_28[0x77e];
    }
  }
  if (local_4958 == '\0') {
    if (local_28[0x106] == 0) goto LAB_0064103c;
    (**(code **)(*(longlong *)local_28[0x106] + 0x1d8))(local_28[0x106],0);
    if ((int)local_28[0x33d] == 4) {
      *(undefined4 *)(local_28 + 0x33d) = 1;
      *(undefined1 *)(local_28 + 0x787) = 1;
      if (*(char *)(local_28[0x102] + 0xfb) == '\0') {
        *(int *)((longlong)local_28 + 0x3b6c) = (int)local_28[0x8ab];
      }
      else {
        uVar27 = FUN_004863e0(PTR_s_Lister_00bb78e0,PTR_s_textwidth_00bb7940,0x51);
        uVar27 = FUN_00422a80(2,uVar27);
        uVar27 = FUN_00422a70(0x400,uVar27);
        *(undefined4 *)((longlong)local_28 + 0x3b6c) = uVar27;
      }
      FUN_00645b90(local_28);
    }
    FUN_00938580(local_28[0x106],0);
    (**(code **)(*local_28 + 0x5b8))(local_28);
    if (*(char *)((longlong)local_28 + 0x47b5) != '\0') {
      FUN_0066a7d0(local_28);
    }
    *(undefined1 *)((longlong)local_28 + 0x47b5) = 1;
    *(undefined2 *)(local_28 + 0x66c) = 0;
    *(undefined1 *)((longlong)local_28 + 0x44fa) = 0;
    FUN_00644590(local_28,0);
    if (*(char *)((longlong)local_28 + 0x3c45) == '\0') goto LAB_0064103c;
    if ((char)local_28[0x787] != '\0') {
      local_4898 = FUN_006456e0(local_28);
      if (local_4898 == 6) {
        *(undefined4 *)(local_28 + 0x33d) = 6;
        if ((char)local_28[0x78f] != '\0') {
          FUN_00644590(local_28,0);
        }
      }
      else if (local_4898 == 7) {
        *(undefined4 *)(local_28 + 0x33d) = 7;
      }
      else if (local_4898 == 2) {
        if ((int)local_28[0x33d] == 1) {
          *(undefined4 *)(local_28 + 0x33d) = 2;
        }
      }
      else if ((int)local_28[0x33d] != 5) {
        *(undefined4 *)(local_28 + 0x33d) = 1;
      }
    }
    if (*(char *)((longlong)local_28 + 0x3c3c) != '\0') {
      local_48a0 = 0;
      if (((*(char *)local_28[0x341] == -1) && (*(char *)(local_28[0x341] + 1) == -2)) ||
         ((*(char *)local_28[0x341] != '\0' &&
          (((*(char *)(local_28[0x341] + 1) == '\0' && (*(char *)(local_28[0x341] + 2) != '\0')) &&
           (*(char *)(local_28[0x341] + 3) == '\0')))))) {
        FUN_00929fb0(local_37e0,local_28[0x341],0x103);
      }
      else if (((*(char *)local_28[0x341] == -2) && (*(char *)(local_28[0x341] + 1) == -1)) ||
              (((*(char *)local_28[0x341] == '\0' &&
                ((*(char *)(local_28[0x341] + 1) != '\0' && (*(char *)(local_28[0x341] + 2) == '\0')
                 ))) && (*(char *)(local_28[0x341] + 3) != '\0')))) {
        FUN_00437ea0(local_28[0x341],0x400);
        FUN_00929fb0(local_37e0,local_28[0x341],0x103);
        FUN_00437ea0(local_28[0x341],0x400);
      }
      else {
        FUN_00475a60(local_37e0,local_28[0x341],0x103);
      }
      uVar13 = FUN_004208f0(local_28 + 0x56c,0x2e);
      iVar6 = FUN_004222f0(uVar13,&DAT_00c21344,3);
      if (iVar6 == 0) {
        local_48a0 = local_48a0 + 1;
      }
      local_48d0[0] = FUN_00406120(local_37e0);
      uVar26 = (ulonglong)in_stack_fffffffffffface0 & 0xffffffff00000000;
      uVar19 = (ulonglong)in_stack_ffffffffffffacd8 & 0xffffffff00000000;
      uVar27 = FUN_00422a70(0x100,local_48d0[0]);
      iVar6 = FUN_00424590(local_37e0,s_<html>_00c21350,uVar27,6,uVar19,uVar26);
      if (iVar6 != 0x7fffffff) {
        local_48a0 = local_48a0 + 1;
      }
      uVar26 = uVar26 & 0xffffffff00000000;
      uVar19 = uVar19 & 0xffffffff00000000;
      uVar27 = FUN_00422a70(0x100,local_48d0[0]);
      iVar6 = FUN_00424590(local_37e0,s_<html_00c21358,uVar27,6,uVar19,uVar26);
      if (iVar6 != 0x7fffffff) {
        local_48a0 = local_48a0 + 1;
      }
      if (local_48a0 < 2) {
        uVar26 = uVar26 & 0xffffffff00000000;
        uVar19 = uVar19 & 0xffffffff00000000;
        uVar27 = FUN_00422a70(0x100,local_48d0[0]);
        iVar6 = FUN_00424590(local_37e0,s_<_doctype_html_00c21360,uVar27,0xe,uVar19,uVar26);
        if (iVar6 != 0x7fffffff) {
          local_48a0 = local_48a0 + 1;
        }
      }
      if (local_48a0 < 2) {
        uVar26 = uVar26 & 0xffffffff00000000;
        uVar19 = uVar19 & 0xffffffff00000000;
        uVar27 = FUN_00422a70(0x100,local_48d0[0]);
        iVar6 = FUN_00424590(local_37e0,s_<head>_00c21370,uVar27,6,uVar19,uVar26);
        if (iVar6 != 0x7fffffff) {
          local_48a0 = local_48a0 + 1;
        }
      }
      if (local_48a0 < 2) {
        uVar26 = uVar26 & 0xffffffff00000000;
        uVar19 = uVar19 & 0xffffffff00000000;
        uVar27 = FUN_00422a70(0x100,local_48d0[0]);
        iVar6 = FUN_00424590(local_37e0,s_<title_00c21378,uVar27,6,uVar19,uVar26);
        if (iVar6 != 0x7fffffff) {
          local_48a0 = local_48a0 + 1;
        }
      }
      if (local_48a0 < 2) {
        uVar26 = uVar26 & 0xffffffff00000000;
        uVar19 = uVar19 & 0xffffffff00000000;
        iVar6 = FUN_00424590(local_37e0,s_<body_00c21380,local_48d0[0],5,uVar19,uVar26);
        if ((iVar6 != 0x7fffffff) ||
           (iVar6 = FUN_00424590(local_28[0x341],s_<body_00c21380,
                                 *(undefined4 *)((longlong)local_28 + 0x2b1c),5,
                                 uVar19 & 0xffffffff00000000,uVar26 & 0xffffffff00000000),
           iVar6 != 0x7fffffff)) {
          local_48a0 = local_48a0 + 1;
        }
      }
      if (1 < local_48a0) {
        if (0 < *(int *)((longlong)local_28 + 0x582c)) {
          local_28[0x898] = 0;
          *(undefined4 *)((longlong)local_28 + 0x582c) = 0;
          local_28[0x567] = 0;
          *(undefined4 *)((longlong)local_28 + 0x5824) = 0;
        }
        *(undefined4 *)(local_28 + 0x33d) = 5;
        FUN_00644590(local_28,0);
      }
    }
    *(undefined4 *)(local_28 + 0x76e) = 0;
    iVar6 = (int)local_28[0x33d];
    if (0 < iVar6) {
      if (iVar6 == 1) {
LAB_006405b4:
        if (*(char *)(local_28[0x102] + 0xfb) == '\0') {
          *(int *)((longlong)local_28 + 0x3b6c) = (int)local_28[0x8ab];
        }
        else {
          uVar27 = FUN_004863e0(PTR_s_Lister_00bb78e0,PTR_s_textwidth_00bb7940,0x51);
          uVar27 = FUN_00422a80(2,uVar27);
          uVar27 = FUN_00422a70(0x400,uVar27);
          *(undefined4 *)((longlong)local_28 + 0x3b6c) = uVar27;
        }
        if (((int)local_28[0x33d] == 6) && ((int)local_28[0x8ab] == 0x400)) {
          uVar27 = FUN_00422a70(0x200,*(undefined4 *)((longlong)local_28 + 0x3b6c));
          *(undefined4 *)((longlong)local_28 + 0x3b6c) = uVar27;
        }
        if (*(char *)((longlong)local_28 + 0x3c39) != '\0') {
          if ((((int)local_28[0x33d] == 1) &&
              ((*(char *)local_28[0x341] != -1 || (*(char *)(local_28[0x341] + 1) != -2)))) &&
             (((*(char *)local_28[0x341] != -2 || (*(char *)(local_28[0x341] + 1) != -1)) &&
              ((((*(char *)local_28[0x341] != -0x11 || (*(char *)(local_28[0x341] + 1) != -0x45)) ||
                (*(char *)(local_28[0x341] + 2) != -0x41)) &&
               (cVar4 = FUN_00432700(local_28[0x341],*(undefined4 *)((longlong)local_28 + 0x2b1c),1)
               , cVar4 == '\0')))))) {
            uVar27 = FUN_006459e0(local_28);
            *(undefined4 *)(local_28 + 0x774) = uVar27;
          }
          else {
            *(undefined4 *)(local_28 + 0x774) = 1;
          }
        }
      }
      else if (iVar6 == 2) {
        uVar27 = FUN_004863e0(PTR_s_Lister_00bb78e0,PTR_s_binwidth_00bb79a0,0x4b);
        uVar27 = FUN_00422a80(2,uVar27);
        uVar27 = FUN_00422a70(0x100,uVar27);
        *(undefined4 *)((longlong)local_28 + 0x3b6c) = uVar27;
      }
      else if (iVar6 == 3) {
        *(undefined4 *)((longlong)local_28 + 0x3b6c) = 0x10;
      }
      else if ((1 < iVar6 + -3) && (iVar6 + -5 < 3)) goto LAB_006405b4;
    }
    FUN_00645b90(local_28);
    FUN_00645f70(local_28);
    iVar6 = (int)local_28[0x774];
    if (0 < iVar6) {
      if (iVar6 == 1) {
        FUN_00646410(local_28,local_28);
      }
      else if (iVar6 == 2) {
        FUN_006465d0(local_28,local_28);
      }
      else if (iVar6 == 3) {
        FUN_00646790(local_28,local_28);
      }
    }
  }
  if ((((int)local_28[0x33d] == 4) && (cVar4 = FUN_00666f30(local_28), cVar4 == '\0')) &&
     (local_28[0x9fa] == 0)) {
    local_4960 = 0;
  }
  else {
    local_4960 = 1;
  }
  FUN_008dbb00(local_28[0xf2],local_4960);
  FUN_008dbb00(local_28[0x10c],local_4960);
  FUN_008dbb00(local_28[0xf3],local_4960);
  FUN_008dbb00(local_28[0xf4],local_4960);
  FUN_008dbb00(local_28[0x109],local_28[0x9f9] == 0);
  FUN_008dbb00(local_28[0x108],(int)local_28[0x33d] == 4);
  FUN_008dbb00(local_28[0x116],(int)local_28[0x33d] == 4);
  FUN_008dbb00(local_28[0x117],(int)local_28[0x33d] == 4);
  FUN_008dbb00(local_28[0xf9],local_4960);
  FUN_008dbb00(local_28[0xfa],local_4960);
  FUN_008dbb00(local_28[0xfb],local_4960);
  FUN_008dbb00(local_28[0x102],local_4960);
  FUN_008dbb00(local_28[0x114],(int)local_28[0x33d] != 4);
  FUN_006703c0(local_28);
  if (local_2db8[0] == 0) {
    FUN_00929f00(local_db8,PTR_s_Lister_00bb78e0,0x3ff);
    if ((char)local_28[0xb07] != '\0') {
      FUN_00929750(local_db8,&DAT_00c2138c,0x3ff);
    }
    if (local_28[0x9fa] == 0) {
      if ((int)local_28[0x33d] == 8) {
        FUN_00929750(local_db8,&DAT_00c213bc,0x3ff);
        uVar13 = FUN_00845aa0(0x817);
        FUN_00929750(local_db8,uVar13,0x3ff);
        FUN_00929750(local_db8,&DAT_00c213cc,0x3ff);
      }
    }
    else {
      FUN_00929750(local_db8,&DAT_00c2139c,0x3ff);
      FUN_00a33f60(*(undefined4 *)((longlong)local_28 + 0x3c5c),local_37e0,0x103);
      FUN_00431a00(local_db8,local_37e0,0x3ff);
      FUN_00929750(local_db8,&DAT_00c213ac,0x3ff);
    }
    FUN_00929750(local_db8,u_____00c213dc,0x3ff);
    local_5b8 = (undefined2 *)FUN_00929720(local_db8);
    if ((local_28[0x9fc] != 0) && (*(short *)local_28[0x9fc] != 0)) {
      FUN_00929750(local_db8,local_28[0x9fc],0x3ff);
      lVar17 = local_28[0x9fc];
      iVar6 = FUN_00929600(local_28[0x9fc]);
      if (*(short *)(lVar17 + -2 + (longlong)iVar6 * 2) != 0x5c) {
        FUN_00929750(local_db8,&DAT_00c213ec,0x3ff);
      }
    }
    FUN_00929750(local_db8,local_28 + 0x56c,0x3ff);
    if (DAT_00bba800 == 1) {
      uVar5 = FUN_00421340(*local_5b8);
      *local_5b8 = uVar5;
    }
    else {
      uVar5 = FUN_00421390(*local_5b8);
      *local_5b8 = uVar5;
    }
    FUN_00929750(local_db8,&DAT_00c213fc,0x3ff);
  }
  else {
    FUN_00929690(local_db8,local_2db8,0x3ff);
  }
  if ((char)local_28[0xaff] != '\0') {
    FUN_00929750(local_db8,&DAT_00c21314,0x3ff);
    FUN_00431a00(local_db8,local_28 + 0xaff,0x3ff);
  }
  uVar13 = FUN_008fce90(local_28);
  FUN_004b4570(uVar13,local_db8);
  if ((*(char *)((longlong)local_28 + 0x3c42) != '\0') && ((char)local_28[0xb07] == '\0')) {
    if (local_2db8[0] == 0) {
      FUN_00929690(local_2db8,local_28 + 0x56c,0x3ff);
      FUN_00422890(local_2db8);
      uVar13 = FUN_004208f0(local_2db8,0x5c);
      FUN_00929690(local_db8,uVar13,0x3ff);
      local_2db8[0] = 0;
      if (*(char *)((longlong)local_28 + 0x5819) == '\0') {
        if ((char)local_28[0xaff] == '\0') {
          if (local_28[0x9fa] == 0) {
            if ((int)local_28[0x33d] == 8) {
              FUN_00929750(local_db8,u___<_00c2140c,0x3ff);
              uVar13 = FUN_00845aa0(0x817);
              FUN_00929750(local_db8,uVar13,0x3ff);
              FUN_00929750(local_db8,&DAT_00c213cc,0x3ff);
            }
          }
          else {
            FUN_00929750(local_db8,&DAT_00c21314,0x3ff);
            FUN_00a33f60(*(undefined4 *)((longlong)local_28 + 0x3c5c),local_37e0,0x103);
            FUN_00431a00(local_db8,local_37e0,0x3ff);
          }
        }
        else {
          FUN_00929750(local_db8,&DAT_00c21314,0x3ff);
          FUN_00431a00(local_db8,local_28 + 0xaff,0x3ff);
        }
      }
      else {
        FUN_00929750(local_db8,&DAT_00c21314,0x3ff);
        FUN_00409cf0(&local_52c8);
        local_52c8 = (undefined2 *)0x0;
        FUN_0066a770(local_28,&local_52c8);
        puVar24 = local_52c8;
        if (local_52c8 == (undefined2 *)0x0) {
          puVar24 = &DAT_00d5bfc0;
        }
        FUN_00431a00(local_db8,puVar24,0x3ff);
      }
    }
    pHVar14 = (HWND)FUN_008fce90(*(undefined8 *)(DAT_00ba0bf0 + 0x210));
    SendMessageA(pHVar14,0x46a,0x75bc371,(LPARAM)local_db8);
  }
  local_49d8 = *(undefined1 *)((longlong)local_28 + 0x4532);
  *(undefined1 *)((longlong)local_28 + 0x4532) = 1;
  FUN_006516b0(local_28,local_4810);
  *(undefined1 *)((longlong)local_28 + 0x4532) = local_49d8;
  *(undefined1 *)((longlong)local_28 + 0x581b) = 0;
  if (DAT_00c20490 == '\0') {
LAB_00640f42:
    uVar2 = 0;
  }
  else {
    pHVar14 = GetFocus();
    pHVar16 = (HWND)FUN_008fce90(local_28);
    if (pHVar14 != pHVar16) goto LAB_00640f42;
    uVar2 = 1;
  }
  FUN_0065dd70(local_28,uVar2);
  if (local_28[0x8a5] != 0) {
    if (((int)local_28[0x33d] == 5) ||
       ((*(char *)((longlong)local_28 + 0x44fa) != '\0' && ((int)local_28[0x33d] == 7)))) {
      FUN_0065b960(local_28,local_28[0x8a5]);
    }
    FUN_00929860(local_28[0x8a5]);
    local_28[0x8a5] = 0;
  }
  if (local_28[0x8e8] != 0) {
    (**(code **)(*(longlong *)local_28[0x8e8] + 0x600))(local_28[0x8e8]);
  }
  if ((local_28[0x8ce] != 0) && (cVar4 = FUN_00b05b50(local_28[0x8ce]), cVar4 != '\0')) {
    pHVar14 = (HWND)FUN_008fce90(local_28);
    MessageBoxA(pHVar14,s_Warning__XySubFilter_not_support_00c21420,s_Warning_00c21418,0x40);
  }
  local_30 = 1;
LAB_0064103c:
  FUN_00410430();
  FUN_00409cf0(&local_52c8);
  local_52c8 = (undefined2 *)0x0;
  FUN_00409cf0(&local_51d0);
  local_51d0 = 0;
  FUN_00409cf0(&local_5178);
  local_5178 = 0;
  FUN_00409cf0(&local_50b8);
  local_50b8 = 0;
  FUN_00409cf0(&local_50b0);
  local_50b0 = 0;
  FUN_00409cf0(&local_5078);
  local_5078 = 0;
  FUN_00409cf0(&local_5070);
  local_5070 = 0;
  FUN_00409cf0(&local_4f88);
  local_4f88 = 0;
  FUN_00409cf0(&local_4f80);
  local_4f80 = 0;
  FUN_00409cf0(&local_4e98);
  local_4e98 = 0;
  FUN_00409cf0(&local_4e90);
  local_4e90 = 0;
  FUN_00409cf0(&local_4da8);
  local_4da8 = 0;
  FUN_00409cf0(&local_4da0);
  local_4da0 = 0;
  FUN_00409cf0(&local_4cb8);
  local_4cb8 = (longlong *)0x0;
  FUN_00409cf0(&local_4cb0);
  local_4cb0 = 0;
  FUN_00409cf0(&local_4ca8);
  local_4ca8 = 0;
  FUN_00409cf0(&local_4878);
  local_4878 = (undefined *)0x0;
  if (local_4a70 != 0) {
    FUN_00410620();
  }
  return local_30;
}



===== 0x527bc0  FUN_00527bc0  size=2525  callers=1  callees=14 =====

void FUN_00527bc0(undefined8 param_1,undefined8 param_2,char *param_3,int param_4)

{
  DWORD DVar1;
  char cVar2;
  BOOL BVar3;
  int iVar4;
  undefined8 uVar5;
  longlong lVar6;
  _OSVERSIONINFOA *p_Var7;
  _OSVERSIONINFOA *p_Var8;
  undefined1 local_4a0 [264];
  undefined1 local_398 [264];
  undefined1 local_290 [264];
  short local_188 [24];
  ulonglong local_158;
  ulonglong local_150;
  ulonglong local_148;
  _OSVERSIONINFOA local_140;
  _OSVERSIONINFOA local_a8;
  short local_14;
  short local_12;
  char local_e;
  
  if (param_3 != (char *)0x0) {
    *param_3 = '\0';
  }
  FUN_005258a0(local_188);
  FUN_004054d0(&local_a8,0x9c,0);
  local_a8.dwOSVersionInfoSize = 0x9c;
  BVar3 = GetVersionExA(&local_a8);
  if (BVar3 == 0) {
    local_140.dwOSVersionInfoSize = 0x94;
    GetVersionExA(&local_140);
    FUN_004054d0(&local_a8,0x9c,0);
    local_e = '\x01';
  }
  else {
    p_Var7 = &local_a8;
    p_Var8 = &local_140;
    for (lVar6 = 0x12; lVar6 != 0; lVar6 = lVar6 + -1) {
      DVar1 = p_Var7->dwMajorVersion;
      p_Var8->dwOSVersionInfoSize = p_Var7->dwOSVersionInfoSize;
      p_Var8->dwMajorVersion = DVar1;
      p_Var7 = (_OSVERSIONINFOA *)&p_Var7->dwMinorVersion;
      p_Var8 = (_OSVERSIONINFOA *)&p_Var8->dwMinorVersion;
    }
    p_Var8->dwOSVersionInfoSize = p_Var7->dwOSVersionInfoSize;
  }
  if (local_140.dwPlatformId == 0) {
    FUN_00475620(local_290,s_Win32s_00be4558);
    FUN_00475620(local_398,&DAT_00be4561);
    goto LAB_00528493;
  }
  if (local_140.dwPlatformId == 1) {
    if ((local_140.dwBuildNumber & 0xffff) < 0x457) {
      FUN_00475620(local_398,&DAT_00be4568);
    }
    else {
      FUN_00475620(local_398,&DAT_00be4570);
    }
    if (local_140.dwMinorVersion == 0) {
      FUN_00475620(local_290,s_Windows_95_00be4578);
    }
    else if (local_140.dwMinorVersion == 10) {
      FUN_00475620(local_290,s_Windows_98_00be4588);
    }
    else if (local_140.dwMinorVersion == 0x5a) {
      FUN_00475620(local_290,s_Windows_ME_00be4598);
    }
    else {
      FUN_00475620(local_290,s_Windows_9x_00be45a8);
    }
    goto LAB_00528493;
  }
  if (local_140.dwPlatformId != 2) goto LAB_00528493;
  if (local_140.dwMajorVersion < 5) {
    FUN_00475620(local_290,s_Windows_NT_00be45b8);
  }
  else {
    if (local_140.dwMajorVersion == 10) {
      if (local_140.dwMinorVersion == 0) {
        if (local_e == '\x01') {
          if ((ushort)local_140.dwBuildNumber < 22000) {
            FUN_00475620(local_290,s_Windows_10_00be45d8);
          }
          else {
            FUN_00475620(local_290,s_Windows_11_00be45c8);
          }
        }
        else {
          FUN_00475620(local_290,s_Windows_Server_10_00be45e8);
        }
        if (param_3 != (char *)0x0) {
          iVar4 = FUN_00482300();
          if (iVar4 < 0x5e7) {
LAB_00527f78:
            cVar2 = FUN_004823e0(param_3,param_4);
            if (cVar2 == '\0') {
              FUN_00427a20(iVar4,param_3);
              if (0x76c < iVar4) {
                if ((longlong)iVar4 % 100 < 7) {
                  FUN_00475d00(param_3,s___Spring_20_00be46b8);
                  FUN_00427a20((longlong)iVar4 / 100,local_4a0);
                  FUN_00475d00(param_3,local_4a0);
                }
                else if ((longlong)iVar4 % 100 < 0xd) {
                  FUN_00475d00(param_3,s___Fall_20_00be46c8);
                  FUN_00427a20((longlong)iVar4 / 100,local_4a0);
                  FUN_00475d00(param_3,local_4a0);
                }
              }
            }
            else if (((*param_3 == '2') && (param_3[2] == 'H')) &&
                    ((param_3[3] == '1' || (param_3[3] == '2')))) {
              if (param_3[3] == '1') {
                FUN_00475d00(param_3,s___Spring_20_00be46b8);
              }
              else {
                FUN_00475d00(param_3,s___Fall_20_00be46c8);
              }
              uVar5 = FUN_00475790(param_3);
              FUN_00475a60(uVar5,param_3,2);
            }
          }
          else if (iVar4 == 0x5e7) {
            FUN_00475620(param_3,s_1511__Nov__2015_00be4600);
          }
          else if (iVar4 == 0x647) {
            FUN_00475620(param_3,s_1607__Anniversary_2016_00be4610);
          }
          else if (iVar4 == 0x6a7) {
            FUN_00475620(param_3,s_1703__Creators_2017_00be4628);
          }
          else if (iVar4 == 0x6ad) {
            FUN_00475620(param_3,s_1709__Fall_Creators_2017_00be4640);
          }
          else if (iVar4 == 0x70b) {
            FUN_00475620(param_3,s_1803__Spring_Creators_2018_00be4660);
          }
          else if (iVar4 == 0x711) {
            FUN_00475620(param_3,s_1809__Fall_2018_00be4680);
          }
          else if (iVar4 == 0x76f) {
            FUN_00475620(param_3,s_1903__Spring_2019_00be4690);
          }
          else {
            if (iVar4 != 0x775) goto LAB_00527f78;
            FUN_00475620(param_3,s_1909__Fall_2019_00be46a8);
          }
        }
      }
      else {
        if (local_e == '\x01') {
          FUN_00475620(local_290,s_Windows_10__00be46d8);
        }
        else {
          FUN_00475620(local_290,s_Windows_Server_10__00be46e8);
        }
        FUN_00427a20(local_140.dwMinorVersion,local_398);
        FUN_00475d00(local_290,local_398);
      }
    }
    else if (local_140.dwMajorVersion < 7) {
      if (local_140.dwMajorVersion == 6) {
        if (local_140.dwMinorVersion == 0) {
          if (local_e == '\x01') {
            FUN_00475620(local_290,s_Windows_Vista_00be4720);
          }
          else {
            FUN_00475620(local_290,s_Windows_Server_2008_00be4730);
          }
        }
        else if (local_140.dwMinorVersion == 1) {
          if (local_e == '\x01') {
            FUN_00475620(local_290,s_Windows_7_00be4748);
          }
          else {
            FUN_00475620(local_290,s_Windows_Server_2008_R2_00be4758);
          }
        }
        else if (local_140.dwMinorVersion == 2) {
          if (local_e == '\x01') {
            FUN_00475620(local_290,s_Windows_8_00be4770);
          }
          else {
            FUN_00475620(local_290,s_Windows_Server_2012_00be4780);
          }
        }
        else if (local_140.dwMinorVersion == 3) {
          if (local_e == '\x01') {
            FUN_00475620(local_290,s_Windows_8_1_00be4798);
          }
          else {
            FUN_00475620(local_290,s_Windows_Server_2012_R2_00be47a8);
          }
        }
        else {
          FUN_00475620(local_290,s_>_Windows_8__6__00be47c0);
          FUN_00427a20(local_140.dwMinorVersion,local_398);
          FUN_00475d00(local_290,local_398);
        }
      }
      else if (local_140.dwMinorVersion == 0) {
        FUN_00475620(local_290,s_Windows_2000_00be4830);
      }
      else if (local_140.dwMinorVersion == 1) {
        FUN_00475620(local_290,s_Windows_XP_00be4820);
      }
      else if (local_140.dwMinorVersion == 2) {
        iVar4 = GetSystemMetrics(0x59);
        if (iVar4 == 0) {
          if ((local_e == '\x01') && (local_188[0] == 9)) {
            FUN_00475620(local_290,s_Windows_XP_Pro_x64_00be47f0);
          }
          else {
            FUN_00475620(local_290,s_Windows_Server_2003_00be4808);
          }
        }
        else {
          FUN_00475620(local_290,s_Windows_Server_2003__R2__00be47d0);
        }
      }
      else {
        FUN_00475620(local_290,s_>_Windows_XP__5__00be4840);
        FUN_00427a20(local_140.dwMinorVersion,local_398);
        FUN_00475d00(local_290,local_398);
      }
    }
    else {
      FUN_00475620(local_290,s_Unknown_Windows__00be4700);
      FUN_00427a20(local_140.dwMajorVersion,local_398);
      FUN_00475d00(local_290,local_398);
      FUN_00475d00(local_290,&DAT_00be4719);
      FUN_00427a20(local_140.dwMinorVersion,local_398);
      FUN_00475d00(local_290,local_398);
    }
    if (local_14 != 0) {
      FUN_00427a20(local_14,local_398);
      FUN_00475d00(local_290,&DAT_00be4858);
      FUN_00475d00(local_290,local_398);
      if (local_12 != 0) {
        FUN_00427a20(local_12,local_398);
        FUN_00475d00(local_290,&DAT_00be4719);
        FUN_00475d00(local_290,local_398);
      }
    }
  }
  FUN_00475620(local_398,&DAT_00be43b1);
LAB_00528493:
  if (DAT_00d61430 == '\0') {
    FUN_00475a60(param_1,local_290,(longlong)param_4);
  }
  else {
    FUN_00475a60(param_1,s_Wine__00be4860,(longlong)param_4);
    FUN_00475d40(param_1,local_290,(longlong)param_4);
  }
  cVar2 = FUN_004824a0(local_290,0x103);
  if (cVar2 != '\0') {
    FUN_00475d40(param_1,&DAT_00be4869,(longlong)param_4);
    FUN_00475d40(param_1,local_290,(longlong)param_4);
  }
  local_140.dwBuildNumber = local_140.dwBuildNumber & 0xffff;
  local_158 = (ulonglong)local_140.dwMajorVersion;
  local_150 = (ulonglong)local_140.dwMinorVersion;
  local_148 = (ulonglong)local_140.dwBuildNumber;
  FUN_00427a10(local_290,s__d__d__Build__d__00be4870,&local_158);
  FUN_00475a60(param_2,local_290,(longlong)param_4);
  return;
}



===== 0xaa9b10  FUN_00aa9b10  size=1836  callers=3  callees=15 =====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00aa9b10(char param_1,char param_2)

{
  UINT UVar1;
  undefined8 uVar2;
  undefined1 *puVar3;
  undefined1 unaff_DIL;
  undefined8 local_190;
  longlong local_188;
  undefined1 local_180 [80];
  undefined1 local_130 [24];
  char local_118;
  CHAR local_110 [264];
  
  local_190 = 0;
  uVar2 = FUN_00410030(1,local_180,local_130);
  local_188 = FUN_00412d70(uVar2);
  if ((int)local_188 == 0) {
    DAT_00d959c0 = 0;
    DAT_00d95a00 = 0;
    unaff_DIL = 0;
    if (DAT_00d25fc0 == '\0') {
      FUN_00409cf0(&local_190);
      local_190 = 0;
      FUN_0041c1e0(&local_190,0);
      FUN_00476000(local_110,local_190,0x103);
      puVar3 = (undefined1 *)FUN_00475960(local_110,0x5c);
      if (puVar3 != (undefined1 *)0x0) {
        *puVar3 = 0;
      }
      SetCurrentDirectoryA(local_110);
      UVar1 = SetErrorMode(0x8001);
      if ((DAT_00d25fd0 == (char *)0x0) || (*DAT_00d25fd0 == '\0')) {
        DAT_00d25fb0 = (HMODULE)0x0;
      }
      else {
        FUN_00475a60(&DAT_00d95a00,DAT_00d25fd0,0x3f);
        DAT_00d25fb0 = (HMODULE)FUN_008d5950(DAT_00d25fd0);
      }
      if (DAT_00d25fb0 == (HMODULE)0x0) {
        if (param_1 == '\0') {
          FUN_00475a60(&DAT_00d95a00,s_wsock32_dll_00d25ff0,0x3f);
          DAT_00d25fb0 = (HMODULE)FUN_008d5950(s_wsock32_dll_00d25ff0);
        }
        else {
          FUN_00475a60(&DAT_00d95a00,s_ws2_32_dll_00d25fe0,0x3f);
          DAT_00d25fb0 = (HMODULE)FUN_008d5950(s_ws2_32_dll_00d25fe0);
        }
      }
      SetErrorMode(UVar1);
      local_118 = '\0';
      if (DAT_00d25fb0 != (HMODULE)0x0) {
        DAT_00d95a40 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_accept_00d26000);
        DAT_00d95a50 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,&DAT_00d26008);
        DAT_00d95a60 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_closesocket_00d26010);
        DAT_00d95a70 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_connect_00d26020);
        DAT_00d95a80 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_getsockname_00d26028);
        DAT_00d95a90 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_htons_00d26038);
        DAT_00d95aa0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_ntohl_00d26040);
        DAT_00d95ab0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_inet_addr_00d26048);
        DAT_00d95ac0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_listen_00d26058);
        DAT_00d95ad0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,&DAT_00d26060);
        DAT_00d95ae0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_select_00d26068);
        DAT_00d95af0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,&DAT_00d26070);
        DAT_00d95b00 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_setsockopt_00d26078);
        DAT_00d95b10 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_shutdown_00d26088);
        DAT_00d95b20 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_socket_00d26098);
        _DAT_00d95b30 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_gethostbyaddr_00d260a0);
        DAT_00d95b40 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_gethostbyname_00d260b0);
        _DAT_00d95b70 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_getservbyname_00d260c0);
        _DAT_00d95b50 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_gethostname_00d260d0);
        DAT_00d95b60 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_getpeername_00d260e0);
        DAT_00d95be0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_WSASetBlockingHook_00d260f0);
        DAT_00d95bd0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_WSAUnhookBlockingHook_00d26108)
        ;
        DAT_00d95ba0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_WSAGetLastError_00d26120);
        DAT_00d95bb0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_WSASetLastError_00d26130);
        DAT_00d95bf0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_WSACancelBlockingCall_00d26140)
        ;
        _DAT_00d95c00 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_ioctlsocket_00d26158);
        DAT_00d95bc0 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_WSAIsBlocking_00d26168);
        DAT_00d95b80 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_WSAStartup_00d26178);
        DAT_00d95b90 = FUN_00aaa240(local_110 + 0x108,DAT_00d25fb0,s_WSACleanup_00d26188);
        if (param_1 == '\0') {
          DAT_00d95c10 = (FARPROC)0x0;
          DAT_00d95c20 = (FARPROC)0x0;
        }
        else {
          DAT_00d95c10 = GetProcAddress(DAT_00d25fb0,s_getaddrinfo_00d26198);
          DAT_00d95c20 = GetProcAddress(DAT_00d25fb0,s_freeaddrinfo_00d261a8);
        }
        DAT_00d25fa0 = (HMODULE)0x0;
        if (((local_118 == '\0') && (DAT_00d95c10 == (FARPROC)0x0)) && (param_2 != '\0')) {
          DAT_00d25fa0 = (HMODULE)0x0;
          UVar1 = SetErrorMode(0x8001);
          if (param_1 == '\0') {
            DAT_00d25fa0 = (HMODULE)FUN_008d5950(s_ws2_32_dll_00d25fe0);
            if (DAT_00d25fa0 != (HMODULE)0x0) {
              DAT_00d95c10 = GetProcAddress(DAT_00d25fa0,s_getaddrinfo_00d26198);
              DAT_00d95c20 = GetProcAddress(DAT_00d25fa0,s_freeaddrinfo_00d261a8);
            }
          }
          if ((DAT_00d95c10 == (FARPROC)0x0) && (param_1 != '\0')) {
            if (DAT_00d25fa0 != (HMODULE)0x0) {
              FreeLibrary(DAT_00d25fa0);
            }
            DAT_00d25fa0 = (HMODULE)FUN_008d5950(s_wship6_dll_00d261b8);
            SetErrorMode(UVar1);
            if (DAT_00d25fa0 != (HMODULE)0x0) {
              DAT_00d95c10 = GetProcAddress(DAT_00d25fa0,s_getaddrinfo_00d26198);
              DAT_00d95c20 = GetProcAddress(DAT_00d25fa0,s_freeaddrinfo_00d261a8);
            }
          }
        }
        if (local_118 == '\0') {
          unaff_DIL = 1;
          DAT_00d25fc0 = '\x01';
        }
        else {
          FreeLibrary(DAT_00d25fb0);
          DAT_00d25fb0 = (HMODULE)0x0;
        }
      }
    }
    else {
      unaff_DIL = 1;
    }
  }
  FUN_00410430();
  FUN_00409cf0(&local_190);
  local_190 = 0;
  if (local_188 != 0) {
    FUN_00410620();
  }
  return unaff_DIL;
}



===== 0x8533d0  FUN_008533d0  size=3039  callers=0  callees=43 =====

void FUN_008533d0(undefined8 param_1,undefined8 *param_2,undefined8 param_3)

{
  char cVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  int iVar4;
  longlong lVar5;
  undefined1 local_468 [32];
  undefined1 local_448 [32];
  undefined1 local_428 [32];
  undefined1 local_408 [32];
  undefined1 local_3e8 [32];
  undefined1 local_3c8 [32];
  undefined1 local_3a8 [32];
  undefined1 local_388 [32];
  undefined1 local_368 [32];
  undefined1 local_348 [32];
  undefined1 local_328 [32];
  undefined1 local_308 [32];
  undefined1 local_2e8 [32];
  undefined1 local_2c8 [32];
  undefined1 local_2a8 [32];
  undefined1 local_288 [32];
  undefined1 local_268 [32];
  longlong local_248;
  undefined1 local_240 [80];
  undefined1 local_1f0 [24];
  undefined1 local_1d8 [40];
  undefined1 local_1b0 [80];
  undefined1 local_160 [24];
  longlong local_148;
  longlong local_140;
  undefined1 local_138 [80];
  undefined1 local_e8 [24];
  longlong local_d0;
  undefined1 local_c8 [32];
  undefined8 *local_a8;
  undefined1 local_a0 [40];
  short *local_78;
  undefined1 local_68 [8];
  undefined8 local_60;
  longlong local_48;
  int local_40;
  int local_38;
  longlong local_30;
  longlong local_28;
  undefined8 local_20;
  undefined8 *local_18;
  undefined8 local_10;
  
  local_20 = param_3;
  local_18 = param_2;
  local_10 = param_1;
  FUN_00411590(local_a0,&DAT_00c8a390);
  FUN_00411590(local_c8,&DAT_00b99c18);
  local_d0 = 0;
  FUN_00411590(local_468,&DAT_00b99c18);
  FUN_00411590(local_448,&DAT_00b99c18);
  FUN_00411590(local_428,&DAT_00b99c18);
  FUN_00411590(local_408,&DAT_00b99c18);
  FUN_00411590(local_3e8,&DAT_00b99c18);
  FUN_00411590(local_3c8,&DAT_00b99c18);
  FUN_00411590(local_3a8,&DAT_00b99c18);
  FUN_00411590(local_388,&DAT_00b99c18);
  FUN_00411590(local_368,&DAT_00b99c18);
  FUN_00411590(local_348,&DAT_00b99c18);
  FUN_00411590(local_328,&DAT_00b99c18);
  FUN_00411590(local_308,&DAT_00b99c18);
  FUN_00411590(local_2e8,&DAT_00b99c18);
  FUN_00411590(local_2c8,&DAT_00b99c18);
  FUN_00411590(local_2a8,&DAT_00b99c18);
  FUN_00411590(local_288,&DAT_00b99c18);
  FUN_00411590(local_268,&DAT_00b99c18);
  FUN_00411590(local_1d8,&DAT_00b99c18);
  uVar3 = FUN_00410030(1,local_138,local_e8);
  local_140 = FUN_00412d70(uVar3);
  if ((int)local_140 == 0) {
    FUN_0084bcb0(local_10);
    local_30 = 0;
    local_40 = FUN_00853330(local_20,&local_30);
    local_38 = local_40;
    if ((local_30 < 2) || (cVar1 = FUN_0084cff0(local_18,local_20), cVar1 != '\0')) {
      local_148 = local_30;
      FUN_0040e640(&local_d0,&DAT_00c8a318,1,&local_148);
      if (SEXT816(local_30 * 8) != SEXT816(local_30) * SEXT816(8)) {
        FUN_00412110();
      }
      FUN_00412e60(&local_48);
      uVar3 = FUN_00410030(1,local_1b0,local_160);
      local_148 = FUN_00412d70(uVar3);
      if ((int)local_148 == 0) {
        local_a8 = local_18;
        lVar5 = local_30 + -1;
        if (SBORROW8(local_30,1)) {
          FUN_00412110();
        }
        local_28 = 0;
        if (-1 < lVar5) {
          local_28 = -1;
          do {
            local_28 = local_28 + 1;
            *(undefined4 *)(local_48 + 4 + local_28 * 8) = 0;
            uVar2 = FUN_0040e420(local_a8);
            *(undefined4 *)(local_48 + local_28 * 8) = uVar2;
            uVar3 = FUN_0040e420(local_a8);
            *(undefined8 *)(local_d0 + local_28 * 8) = uVar3;
            if (0 < *(longlong *)(local_d0 + local_28 * 8)) {
              local_a8 = (undefined8 *)*local_a8;
            }
          } while (local_28 < lVar5);
        }
        FUN_00411650(local_1d8,&DAT_00b99c18);
        FUN_00853010(local_1d8,local_48,local_30,(undefined2)local_38);
        FUN_00410840(local_10,local_1d8);
        FUN_00853250(local_10);
        uVar3 = FUN_00410030(1,local_240,local_1f0);
        local_248 = FUN_00412d70(uVar3);
        if ((int)local_248 == 0) {
          FUN_0084bd20(local_68,&DAT_00c89240,local_30,local_48);
          FUN_0084bfe0(local_a0,&DAT_00c89260,local_18,local_20,local_30,local_d0);
          cVar1 = FUN_0084bf10(local_68);
          if (cVar1 == '\0') {
            do {
              iVar4 = local_38;
              if (local_38 < 2) {
LAB_00853d3a:
                FUN_0084c560(local_c8,iVar4);
              }
              else if (local_38 == 2) {
                FUN_00411650(local_268,&DAT_00b99c18);
                FUN_004109c0(local_268,(int)*local_78);
                FUN_00410840(local_c8,local_268);
              }
              else if (local_38 == 3) {
                FUN_00411650(local_288,&DAT_00b99c18);
                FUN_00410a20(local_288,*(undefined4 *)local_78);
                FUN_00410840(local_c8,local_288);
              }
              else if (local_38 == 4) {
                FUN_00411650(local_2a8,&DAT_00b99c18);
                FUN_00410c20(local_2a8,*(undefined4 *)local_78);
                FUN_00410840(local_c8,local_2a8);
              }
              else if (local_38 == 5) {
                FUN_00411650(local_2c8,&DAT_00b99c18);
                FUN_00410c50(local_2c8,*(undefined8 *)local_78);
                FUN_00410840(local_c8,local_2c8);
              }
              else if (local_38 == 6) {
                FUN_00411650(local_308,&DAT_00b99c18);
                FUN_00410c80(local_308,*(undefined8 *)local_78);
                FUN_00410840(local_c8,local_308);
              }
              else if (local_38 == 7) {
                FUN_00411650(local_2e8,&DAT_00b99c18);
                FUN_00410c50(local_2e8,*(undefined8 *)local_78);
                FUN_00410840(local_c8,local_2e8);
              }
              else if (local_38 == 8) {
                FUN_00411650(local_328,&DAT_00b99c18);
                FUN_00410b40(local_328,*(undefined8 *)local_78);
                FUN_00410840(local_c8,local_328);
              }
              else if (local_38 == 9) {
                FUN_00411650(local_348,&DAT_00b99c18);
                FUN_00410900(local_348,*(undefined8 *)local_78);
                FUN_00410840(local_c8,local_348);
              }
              else if (local_38 == 10) {
                FUN_00411650(local_368,&DAT_00b99c18);
                FUN_00410ce0(local_368,*(undefined4 *)local_78);
                FUN_00410840(local_c8,local_368);
              }
              else if (local_38 == 0xb) {
                FUN_00411650(local_388,&DAT_00b99c18);
                FUN_00410ab0(local_388,(char)*local_78);
                FUN_00410840(local_c8,local_388);
              }
              else if (local_38 == 0xc) {
                FUN_00410840(local_c8,local_78);
              }
              else if (local_38 == 0xd) {
                FUN_00411650(local_3a8,&DAT_00b99c18);
                FUN_004108a0(local_3a8,*(undefined8 *)local_78);
                FUN_00410840(local_c8,local_3a8);
              }
              else if (local_38 == 0x10) {
                FUN_00411650(local_3c8,&DAT_00b99c18);
                FUN_00410960(local_3c8,(int)(char)*local_78);
                FUN_00410840(local_c8,local_3c8);
              }
              else if (local_38 == 0x11) {
                FUN_00411650(local_3e8,&DAT_00b99c18);
                FUN_00410930(local_3e8,(char)*local_78);
                FUN_00410840(local_c8,local_3e8);
              }
              else if (local_38 == 0x12) {
                FUN_00411650(local_408,&DAT_00b99c18);
                FUN_00410990(local_408,*local_78);
                FUN_00410840(local_c8,local_408);
              }
              else if (local_38 == 0x13) {
                FUN_00411650(local_428,&DAT_00b99c18);
                FUN_004109f0(local_428,*(undefined4 *)local_78);
                FUN_00410840(local_c8,local_428);
              }
              else if (local_38 == 0x14) {
                FUN_00411650(local_448,&DAT_00b99c18);
                FUN_00410a80(local_448,*(undefined8 *)local_78);
                FUN_00410840(local_c8,local_448);
              }
              else {
                iVar4 = local_38 + -0x15;
                if (local_38 != 0x15) goto LAB_00853d3a;
                FUN_00411650(local_468,&DAT_00b99c18);
                FUN_00410a50(local_468,*(undefined8 *)local_78);
                FUN_00410840(local_c8,local_468);
              }
              FUN_0084c330(local_a0);
              if (SBORROW8(local_30,1)) {
                FUN_00412110();
              }
              FUN_00411100(local_10,local_c8,local_60);
              cVar1 = FUN_0084bdf0(local_68);
            } while (cVar1 != '\0');
          }
        }
        FUN_00410430();
        FUN_0084bfa0(local_68,0);
        FUN_0084c4b0(local_a0,0);
        FUN_00853280(local_10);
        if (local_248 != 0) {
          FUN_00410620();
        }
      }
      FUN_00410430();
      FUN_00412ef0(local_48);
      if (local_148 != 0) {
        FUN_00410620();
      }
    }
  }
  FUN_00410430();
  FUN_00411650(local_468,&DAT_00b99c18);
  FUN_00411650(local_448,&DAT_00b99c18);
  FUN_00411650(local_428,&DAT_00b99c18);
  FUN_00411650(local_408,&DAT_00b99c18);
  FUN_00411650(local_3e8,&DAT_00b99c18);
  FUN_00411650(local_3c8,&DAT_00b99c18);
  FUN_00411650(local_3a8,&DAT_00b99c18);
  FUN_00411650(local_388,&DAT_00b99c18);
  FUN_00411650(local_368,&DAT_00b99c18);
  FUN_00411650(local_348,&DAT_00b99c18);
  FUN_00411650(local_328,&DAT_00b99c18);
  FUN_00411650(local_308,&DAT_00b99c18);
  FUN_00411650(local_2e8,&DAT_00b99c18);
  FUN_00411650(local_2c8,&DAT_00b99c18);
  FUN_00411650(local_2a8,&DAT_00b99c18);
  FUN_00411650(local_288,&DAT_00b99c18);
  FUN_00411650(local_268,&DAT_00b99c18);
  FUN_00411650(local_1d8,&DAT_00b99c18);
  FUN_00411650(local_a0,&DAT_00c8a390);
  FUN_00411650(local_c8,&DAT_00b99c18);
  FUN_00411650(&local_d0,&DAT_00c8a318);
  if (local_140 != 0) {
    FUN_00410620();
  }
  return;
}



===== 0x409cf0  FUN_00409cf0  size=124  callers=1097  callees=2 =====

void FUN_00409cf0(longlong *param_1)

{
  char cVar1;
  
  if ((((*param_1 != 0) && (-1 < *(longlong *)(*param_1 + -0x10))) &&
      (cVar1 = FUN_004052f0((longlong *)(*param_1 + -0x10)), cVar1 != '\0')) && (*param_1 != 0)) {
    *param_1 = *param_1 + -0x10;
    FUN_00412ef0(*param_1);
    *param_1 = 0;
  }
  return;
}



===== 0x410430  FUN_00410430  size=88  callers=1827  callees=1 =====

void FUN_00410430(void)

{
  longlong *plVar1;
  
  if (DAT_00d5b0f0 == (code *)0x0) {
    plVar1 = &DAT_00d5bff8;
  }
  else {
    plVar1 = (longlong *)(*DAT_00d5b0f0)(DAT_00d5bff0);
  }
  if (*plVar1 == 0) {
    FUN_00412670(0xff);
  }
  else {
    *plVar1 = *(longlong *)(*plVar1 + 8);
  }
  return;
}



===== 0x410030  FUN_00410030  size=114  callers=1827  callees=0 =====

undefined8 FUN_00410030(undefined4 param_1,undefined8 param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  
  if (DAT_00d5b0f0 == (code *)0x0) {
    puVar1 = &DAT_00d5bff8;
  }
  else {
    puVar1 = (undefined8 *)(*DAT_00d5b0f0)(DAT_00d5bff0);
  }
  param_3[1] = *puVar1;
  *puVar1 = param_3;
  *param_3 = param_2;
  *(undefined4 *)(param_3 + 2) = param_1;
  return param_2;
}



===== 0x412d70  FUN_00412d70  size=52  callers=1827  callees=0 =====

undefined8 FUN_00412d70(undefined8 *param_1)

{
  undefined8 unaff_RBX;
  undefined8 unaff_RBP;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  undefined8 unaff_R12;
  undefined8 unaff_R13;
  undefined8 unaff_R14;
  undefined8 unaff_R15;
  undefined8 unaff_retaddr;
  undefined1 local_res8 [32];
  
  *param_1 = unaff_RBX;
  param_1[1] = unaff_RBP;
  param_1[2] = unaff_R12;
  param_1[3] = unaff_R13;
  param_1[4] = unaff_R14;
  param_1[5] = unaff_R15;
  param_1[8] = unaff_RSI;
  param_1[9] = unaff_RDI;
  param_1[6] = local_res8;
  param_1[7] = unaff_retaddr;
  return 0;
}



===== 0x410620  FUN_00410620  size=120  callers=1827  callees=2 =====

void FUN_00410620(void)

{
  undefined8 *puVar1;
  longlong *plVar2;
  
  if (DAT_00d5b0f0 == (code *)0x0) {
    plVar2 = &DAT_00d5bff8;
  }
  else {
    plVar2 = (longlong *)(*DAT_00d5b0f0)(DAT_00d5bff0);
  }
  puVar1 = (undefined8 *)*plVar2;
  if (puVar1 == (undefined8 *)0x0) {
    FUN_004102b0();
  }
  if (DAT_00d5b0f0 == (code *)0x0) {
    plVar2 = &DAT_00d5c008;
  }
  else {
    plVar2 = (longlong *)(*DAT_00d5b0f0)(DAT_00d5c000);
  }
  *(undefined4 *)(*plVar2 + 0x18) = 0;
  FUN_00412db0(*puVar1,1);
  return;
}



===== 0x8fce90  FUN_008fce90  size=42  callers=682  callees=1 =====

undefined8 FUN_008fce90(longlong param_1)

{
  FUN_008ffd40(param_1);
  return *(undefined8 *)(param_1 + 0x518);
}



===== 0x431630  FUN_00431630  size=179  callers=667  callees=3 =====

void FUN_00431630(undefined2 *param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  longlong lVar2;
  
  iVar1 = FUN_004315e0(param_2,param_3);
  lVar2 = (longlong)iVar1 * 2;
  if (SEXT816(lVar2) != SEXT816((longlong)iVar1) * SEXT816(2)) {
    FUN_00412110();
  }
  iVar1 = (int)lVar2 + 2;
  if (SCARRY8(lVar2,2)) {
    FUN_00412110();
  }
  if (param_3 < 1) {
    *param_1 = 0;
  }
  else {
    lVar2 = (longlong)param_3 * 2;
    if (SEXT816(lVar2) != SEXT816((longlong)param_3) * SEXT816(2)) {
      lVar2 = FUN_00412110();
    }
    if (lVar2 < iVar1) {
      if (SEXT816((longlong)param_3 * 2) != SEXT816((longlong)param_3) * SEXT816(2)) {
        FUN_00412110();
      }
      FUN_00404d50(param_2,param_1);
      param_1[param_3] = 0;
    }
    else {
      FUN_00404d50(param_2,param_1,(longlong)iVar1);
    }
  }
  return;
}



===== 0x431920  FUN_00431920  size=99  callers=457  callees=4 =====

undefined8 FUN_00431920(undefined8 param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  undefined8 uVar2;
  
  if (0 < param_3) {
    iVar1 = FUN_00431160(param_1);
    if (SBORROW8((longlong)param_3,(longlong)iVar1)) {
      FUN_00412110();
    }
    uVar2 = FUN_00431a60(param_1);
    FUN_00431630(uVar2,param_2,param_3 - iVar1);
  }
  return param_1;
}



===== 0x845aa0  FUN_00845aa0  size=504  callers=488  callees=3 =====

undefined * FUN_00845aa0(int param_1)

{
  int iVar1;
  longlong lVar2;
  int *piVar3;
  undefined *puVar4;
  uint *puVar5;
  undefined1 local_210 [520];
  
  lVar2 = FUN_008456f0((longlong)param_1,0);
  if (lVar2 == 0) {
    puVar4 = (undefined *)0x0;
  }
  else {
    if (DAT_00d5b0f0 == (code *)0x0) {
      piVar3 = &DAT_00d8c2c8;
    }
    else {
      piVar3 = (int *)(*DAT_00d5b0f0)(DAT_00d8c2c0);
    }
    iVar1 = *piVar3;
    if (DAT_00d5b0f0 == (code *)0x0) {
      piVar3 = &DAT_00d8c2c8;
    }
    else {
      piVar3 = (int *)(*DAT_00d5b0f0)(DAT_00d8c2c0);
    }
    *piVar3 = 1 - iVar1;
    FUN_00430950(DAT_00d00c50,local_210,lVar2,0xff);
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar4 = &DAT_00d8c4e8;
    }
    else {
      puVar4 = (undefined *)(*DAT_00d5b0f0)(DAT_00d8c4e0);
    }
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar5 = &DAT_00d8c2c8;
    }
    else {
      puVar5 = (uint *)(*DAT_00d5b0f0)(DAT_00d8c2c0);
    }
    *(undefined2 *)(puVar4 + (ulonglong)*puVar5 * 0x200) = 0;
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar4 = &DAT_00d8c4e8;
    }
    else {
      puVar4 = (undefined *)(*DAT_00d5b0f0)(DAT_00d8c4e0);
    }
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar5 = &DAT_00d8c2c8;
    }
    else {
      puVar5 = (uint *)(*DAT_00d5b0f0)(DAT_00d8c2c0);
    }
    FUN_009ea060(local_210,puVar4 + (ulonglong)*puVar5 * 0x200);
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar4 = &DAT_00d8c4e8;
    }
    else {
      puVar4 = (undefined *)(*DAT_00d5b0f0)(DAT_00d8c4e0);
    }
    if (DAT_00d5b0f0 == (code *)0x0) {
      puVar5 = &DAT_00d8c2c8;
    }
    else {
      puVar5 = (uint *)(*DAT_00d5b0f0)(DAT_00d8c2c0);
    }
    puVar4 = puVar4 + (ulonglong)*puVar5 * 0x200;
    if (DAT_00d5b0f0 == (code *)0x0) {
      piVar3 = &DAT_00d8c2c8;
    }
    else {
      piVar3 = (int *)(*DAT_00d5b0f0)(DAT_00d8c2c0);
    }
    iVar1 = *piVar3;
    if (DAT_00d5b0f0 == (code *)0x0) {
      piVar3 = &DAT_00d8c2c8;
    }
    else {
      piVar3 = (int *)(*DAT_00d5b0f0)(DAT_00d8c2c0);
    }
    *piVar3 = 1 - iVar1;
  }
  return puVar4;
}



===== 0x929750  FUN_00929750  size=85  callers=294  callees=3 =====

undefined8 FUN_00929750(undefined8 param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  undefined8 uVar2;
  
  iVar1 = FUN_00929600(param_1);
  uVar2 = FUN_00929720(param_1);
  FUN_00929690(uVar2,param_2,param_3 - iVar1);
  return param_1;
}



===== 0x8e11b0  FUN_008e11b0  size=47  callers=549  callees=0 =====

undefined8 FUN_008e11b0(longlong param_1,int param_2)

{
  undefined8 uVar1;
  
  if ((param_2 < 0) || (*(int *)(param_1 + 0x10) <= param_2)) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(undefined8 *)(*(longlong *)(param_1 + 8) + (longlong)param_2 * 8);
  }
  return uVar1;
}



===== 0x929690  FUN_00929690  size=131  callers=471  callees=2 =====

void FUN_00929690(longlong param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  
  iVar1 = FUN_00929600(param_2);
  iVar1 = iVar1 * 2 + 2;
  if ((longlong)param_3 * 2 < (longlong)iVar1) {
    FUN_00404d50(param_2,param_1,(longlong)param_3 << 1);
    *(undefined2 *)(param_1 + (longlong)param_3 * 2) = 0;
  }
  else {
    FUN_00404d50(param_2,param_1,(longlong)iVar1);
  }
  return;
}


