/*
 * Copyright(c) Realtek Semiconductor Corporation, 2008
 * All rights reserved.
 *
 * Purpose : Related definition of the board probe for U-Boot.
 *
 * Feature : board probe function
 *
 */


/*
 * Include Files
 */
#include <config.h>
#include <rtk_osal.h>
#include <rtk_switch.h>
#include <init.h>
#if 0 /* SENAO Mark 2013/03/14: no sush file for building */
#include <customer/loader/customer_board.c>
#endif

/*
 * Symbol Definition
 */
#define ENV_BOARD_MODEL     "boardmodel"

/*
 * Data Declaration
 */

/*
 * Macro Definition
 */

/*
 * Function Declaration
 */

/* Function Name:
 *      customer_board_probe
 * Description:
 *      Probe the customer board
 * Input:
 *      None
 * Output:
 *      None
 * Return:
 *      0 - Success
 * Note:
 *      None
 */
int customer_board_probe(rtk_switch_model_t **pSwitchModel)
{
    char    *board_model;

    board_model = getenv(ENV_BOARD_MODEL);

#if defined(CONFIG_H3C_1910_48)
    if (board_model && ((0 == strcmp(board_model, "H3C_1910_48"))))
    {   /* H3C_RTL8353M_API_HP */
        gSwitchModel = &h3c_1910_48;
    }
    else
#endif
#if defined(CONFIG_ZYXEL_GS1810_48)
    if (board_model && ((0 == strcmp(board_model, "ZyXEL_GS1810_48"))))
    {
        gSwitchModel = &zyxel_gs1810_48;
    }
    else
#endif
#if defined(CONFIG_ZYXEL_GS1810_48_HP)
    if (board_model && ((0 == strcmp(board_model, "ZyXEL_GS1810_48_HP"))))
    {
        gSwitchModel = &zyxel_gs1810_48_hp;
    }
    else
#endif
#if defined(CONFIG_ZYXEL_GS1810_24)
            if (board_model && ((0 == strcmp(board_model, "ZyXEL_GS1810_24"))))
            {
                gSwitchModel = &zyxel_gs1810_24;
            }
            else
#endif
#if defined(CONFIG_ZYXEL_GS1810_24E)
            if (board_model && ((0 == strcmp(board_model, "ZyXEL_GS1810_24E"))))
            {
                gSwitchModel = &zyxel_gs1810_24E;
            }
            else
#endif
#if defined(CONFIG_ZYXEL_GS1810_24HP)
            if (board_model && ((0 == strcmp(board_model, "ZyXEL_GS1810_24HP"))))
            {
                gSwitchModel = &zyxel_gs1810_24HP;
            }
            else
#endif
#if defined(CONFIG_ZYXEL_GS1810_16)
            if (board_model && ((0 == strcmp(board_model, "ZyXEL_GS1810_16"))))
            {
                gSwitchModel = &zyxel_gs1810_16;
            }
            else
#endif
#if defined(CONFIG_ZYXEL_GS1810_16_FIRST_16PHY)
            if (board_model && ((0 == strcmp(board_model, "zyxel_gs1810_16_FIRST_16PHY"))))
            {
                gSwitchModel = &zyxel_gs1810_16_FIRST_16PHY;
            }
            else
#endif
#if defined(CONFIG_ZYXEL_GS1810_8)
            if (board_model && ((0 == strcmp(board_model, "ZyXEL_GS1810_8"))))
            {
                gSwitchModel = &zyxel_gs1810_8;
            }
            else
#endif
#if defined(CONFIG_ZYXEL_GS1810_8HP)
                if (board_model && ((0 == strcmp(board_model, "ZyXEL_GS1810_8HP"))))
                {
                    gSwitchModel = &zyxel_gs1810_8HP;
                }
                else
#endif
#if defined(CONFIG_GFIRST_16G8FX)
                    if (board_model && ((0 == strcmp(board_model, "Gfirst_16G_8FX"))))
                    {
                        gSwitchModel = &gfirst_16g8fx;
                    }
                    else
#endif
    {   /* Not match customer board */
        (*pSwitchModel) = NULL;
    }

    return 0;
} /* end of customer_board_probe */
