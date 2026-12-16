/**
 * CLOCK Generated Driver Source File
 * @file clock.c
 * @ingroup clockdriver
 * @brief Clock driver API implementation.
 * @version Driver Version 2.0.4
 * @version Package Version 4.3.7
 */
#include <xc.h>
#include "../clock.h"
void CLOCK_Initialize(void)
{
    OSCCON1 = (0 << _OSCCON1_NDIV_POSN) | (6 << _OSCCON1_NOSC_POSN);
    OSCCON3 = (0 << _OSCCON3_SOSCPWR_POSN) | (0 << _OSCCON3_CSWHOLD_POSN);
    OSCEN = (0 << _OSCEN_EXTOEN_POSN) | (0 << _OSCEN_HFOEN_POSN)
          | (0 << _OSCEN_MFOEN_POSN) | (0 << _OSCEN_LFOEN_POSN)
          | (0 << _OSCEN_SOSCEN_POSN) | (0 << _OSCEN_ADOEN_POSN);
    OSCFRQ = (6 << _OSCFRQ_HFFRQ_POSN);
    OSCTUNE = (32 << _OSCTUNE_HFTUN_POSN);
}
/* End of File */
