/* QEMU-only board hooks. Semihosting makes LED activity and fatal errors
 * visible in the host terminal without pretending to emulate S32K358 GPIO.
 */
#include <stdint.h>
#include "board.h"

static void semihost_write0(const char *text)
{
    register uint32_t operation __asm("r0") = 0x04U; /* SYS_WRITE0 */
    register const char *argument __asm("r1") = text;
    __asm volatile ("bkpt 0xab"
                    : "+r" (operation)
                    : "r" (argument)
                    : "memory");
}

void board_init(void)
{
    semihost_write0("QEMU MPS2-AN500: FreeRTOS demo starting\n");
}

void board_led_toggle(void)
{
    semihost_write0("[simulated LED toggle]\n");
}

void board_assert_halt(const char *file, unsigned long line)
{
    (void)file;
    (void)line;
    semihost_write0("FATAL: FreeRTOS assertion or runtime hook\n");
    for (;;)
    {
        __asm volatile ("wfi");
    }
}
