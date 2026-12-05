void SystemInit(void)
{
#ifdef S32K358_QEMU
    /* QEMU MPS2-AN500 boots this image at address zero. Do not access S32K358
     * watchdog registers, which are not implemented by the simulator. */
    SCB_VTOR = (uint32_t)0x00000000UL;
#else
    /* Keep the vector table pointing at the image in program flash. The
     * boot ROM fetches the initial MSP/PC from flash, but VTOR must be set
     * explicitly so exceptions use our table once we leave the ROM. */
    SCB_VTOR = (uint32_t)0x00400000UL;

    /* Turn the watchdog off before it can reset the application. */
    swt_disable();
#endif

    /* Enable the hardware FPU. */
    fpu_enable();

    /* Publish the reset (FIRC) core clock. Replace with real clock-tree
     * initialisation for accurate SysTick timing at higher frequencies. */
    SystemCoreClock = S32K358_RESET_CORE_HZ;

    __asm volatile ("dsb");
    __asm volatile ("isb");
}
