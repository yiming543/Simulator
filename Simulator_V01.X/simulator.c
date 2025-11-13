/**
  simulator Generated Driver File

  @Company
    LFA Technology Inc.

  @File Name
    simulator.c

  @Summary
    This is the generated header file for the TMR0 driver using PIC10 / PIC12 /
  PIC16 / PIC18 MCUs

  @Description
    Realy2 ON 60秒，OFF 5秒
    方向 Relay1 ON 350ms,OFF 350ms
    迎賓 Relay1 ON 760ms
    停止 停止方向和迎賓

    Generation Information :
        Product Revision  :  PIC10 / PIC12 / PIC16 / PIC18 MCUs - 1.81.8
        Device            :  PIC16F1936
        Driver Version    :  2.01
    The generated drivers are tested against the following:
        Compiler          :  XC8 2.36 and above
        MPLAB 	          :  MPLAB X 6.00
*/
#include "simulator.h"
#include "mcc_generated_files/pin_manager.h"
#include "mcc_generated_files/tmr1.h"
#include <pic.h>
uint16_t T1ms_cnt = 0;
uint16_t Relay1_T760ms_cnt = 0;
bool fT1ms = 0;
uint8_t TRB;
FLAG_t ORB;
bool fKEY_SW1_PRESS = 0;
bool fKey_disable = 0;
bool fRelay2_ON = 0;

void simulator(void) {
  uint8_t temp = 0;

  // IO debounce 4ms
  if (fT1ms) {
    fT1ms = 0;
    if (SW1 == LOW)
      temp |= BIT0;
    if (SW2 == LOW)
      temp |= BIT1;
    if (SW3 == LOW)
      temp |= BIT2;

    if (temp ^ TRB) {
      TRB = temp;
    } else {
      ORB.byte = temp;
    }
  }

  if (fRelay2_ON == 0) {
    if (T1ms_cnt >= 5000) {
      T1ms_cnt = 0;
      fRelay2_ON = 1;
      RELAY2_EN = 1;
    }
  } else {
    if (T1ms_cnt >= 60000) {
      T1ms_cnt = 0;
      fRelay2_ON = 0;
      RELAY2_EN = 0;
    }
  }

  if (ORB.sw2 == 1) {
    TMR1_StopTimer();
    RELAY1_EN = 0;
  }

  if (fKey_disable == 0) {
    // check key
    if (ORB.sw3 == 1) {
      TMR1_Initialize();
    }

    if (ORB.sw1 == 1 && !fKEY_SW1_PRESS) {
      fKEY_SW1_PRESS = 1;
      TMR1_StopTimer();
      RELAY1_EN = 0;
      fKey_disable = 1;
      Relay1_T760ms_cnt = 760;
      RELAY1_EN = 1;
    } else {
      fKEY_SW1_PRESS = 0;
    }
  }
}

void TMR0_EvenHandler(void) {
  T1ms_cnt++;
  fT1ms = 1;
  if (Relay1_T760ms_cnt > 0)
    Relay1_T760ms_cnt--;
  else {
    if (fKey_disable == 1)
      RELAY1_EN = 0;
    fKey_disable = 0;
  }
}

void TMR1_EvenHandler(void) { Relay1_Toggle(); }

void WarningOff(void) {
  TMR1_StartTimer();
  TMR1_CheckGateValueStatus();
  TMR1_ReadTimer();
  TMR0_WriteTimer(0);
  TMR0_Reload();
  TMR0_ReadTimer();
  PIN_MANAGER_IOC();
  TMR1_StopTimer();
}
