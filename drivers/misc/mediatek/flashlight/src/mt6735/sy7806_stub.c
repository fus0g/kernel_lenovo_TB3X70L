/*
 * TB3-X70L: no SY7806 flash driver is bound on this board (stock kernel exports none).
 * strobe_main_sid2_part1.c references these symbols unconditionally, so provide no-op versions
 * when the dummy flashlight is selected (the real ones live in constant_flashlight/leds_strobe.c).
 */
#include <linux/kernel.h>

int m_duty2;
int LED2CloseFlag = 1;

int flashEnable_SY7806_2(void) { return 0; }
int flashDisable_SY7806_2(void) { return 0; }
int setDuty_SY7806_2(int duty) { return 0; }
int init_SY7806(void) { return 0; }
