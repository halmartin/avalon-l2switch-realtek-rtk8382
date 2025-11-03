/*
 * Copyright(c) Realtek Semiconductor Corporation, 2008
 * All rights reserved.
 *
 * Purpose : RTL83xx SOC and SWCORE commands for U-Boot.
 *
 * Feature : 
 *
 */


/*  
 * Include Files 
 */
#include <rtk_osal.h>
#include <config.h>
#include <common.h>
#include <command.h>
#include <customer/customer_diag.h>
/* SENAO Mark 2013/06/18: support cst command */
#include <rtk/drv/rtl8231/rtl8231_drv.h>

/* 
 * Symbol Definition 
 */

/* 
 * Data Declaration 
 */

/*
 * Macro Definition
 */
#ifndef REG32
#define REG32(reg)   (*(volatile unsigned int *)((unsigned int)reg))
#endif
#ifndef PORTMASK_COUNT
#define PORTMASK_COUNT(port_count)  ((0x1 << (port_count)) - 1)
#endif


/* 
 * Function Declaration 
 */
/* SENAO Mark 2013/06/27: support cpu gpio get/set command */
void rtl8380_gpio_get(uint32 pinNum, uint32 *pData)
{
    uint32 val=0, regBitNum=0;

	if ((pinNum >= 0) && (pinNum <= 7))
	{
		regBitNum = pinNum + 24;
	}
    /*SENAO, huse, open gpio 8~15*/
	else if ((pinNum >= 8) && (pinNum <= 15))
	{
		regBitNum = pinNum + 8;
	}
    /*SENAO, huse, open gpio 16~23*/
    else if ((pinNum >= 16) && (pinNum <= 23))
	{
		regBitNum = pinNum - 8;
	}
	else
	{
		printf("The pinNum (%d) is invalid.\n", pinNum);
	}

	val = REG32(GPIO_PABC_DATA);
	*pData = (val >> regBitNum) & 0x1;
}

/* SENAO Mark 2013/06/27: support cpu gpio get/set command */
void rtl8380_gpio_set(uint32 pinNum, uint32 pData)
{
    uint32 val=0, regBitNum=0;
	
	if ((pinNum >= 0) && (pinNum <= 7))
	{
		regBitNum = pinNum + 24;
	}
    /*SENAO, huse, open gpio 8~15*/
	else if ((pinNum >= 8) && (pinNum <= 15))
	{
		regBitNum = pinNum + 8;
	}
    /*SENAO, huse, open gpio 16~23*/
    else if ((pinNum >= 16) && (pinNum <= 23))
	{
		regBitNum = pinNum - 8;
	}
	else
	{
		printf("The pinNum (%d) is invalid.\n", pinNum);
	}

	val = REG32(GPIO_PABC_DATA);
	if (pData)
	{
		val |= (0x1<<regBitNum);
	}
	else
	{
		val &= (~(0x1<<regBitNum));
	}
	REG32(GPIO_PABC_DATA) = val;
}


/*#if 0*/ /*SENAO: 42339 comment below code, but we have customize here*/
/* Function Name:
 *      do_customer_cmd
 * Description:
 *      Main function of customer commands.
 * Input:
 *      cmdtp, flag, argc, argv handled by the parser
 * Output:
 *      None
 * Return:
 *      [FIXME]
 * Note:
 *      None
 */
//int do_customer_cmd(cmd_tbl_t * cmdtp, int flag, int argc, char * argv[])
int do_customer_cmd(cmd_tbl_t * cmdtp, int flag, int argc, char * const argv[])  //SENAO, huse, parameter type change
{
    unsigned int pinNum;
    unsigned int pinStatus;

    if (argc < 2)
    {
        goto usage;
    }

#if 0 /* SENAO Mark 2013/06/18: support cst command */
    /*HTP test*/
    if (0 == strcmp(argv[1], "fcTest"))
    {
        run_fc_test();
        return 0;
    }
#endif /* SENAO Mark 2013/06/18: support cst command */

    /*get external 8231 pin status*/
    if (strcmp(argv[1], "pinGet") == 0)
    {
        if (argc < 3)
        {
            printf("Usage: cst pinGet <pinNum> \n pinNum: 0~36\n\n");
            return 1;
        }
        else
        {
            pinNum = simple_strtoul(argv[2], NULL, 10);
            
            if ((pinNum < 0) || (pinNum > 36))
            {
                printf("The pinNum (%d) is invalid.\n", pinNum);
                return 1;
            }
            else
            {
#if 0 /* SENAO Mark 2013/06/18: support cst command */
                rtl8231_pin_status_get(pinNum,&pinStatus);
#else /* SENAO Mark 2013/06/18: support cst command */
				rtl8231_pin_data_get(pinNum,&pinStatus);
#endif /* SENAO Mark 2013/06/18: support cst command */
                printf("pin%d:\t%d\n\n",pinNum,pinStatus);
                return 0;
            }
        }
    }

    /*set external 8231 pin status*/
    if (strcmp(argv[1], "pinSet") == 0)
    {
        if (argc < 4)
        {
            printf("Usage: cst pinSet <pinNum> <status> \n pinNum: 0~36, status: 0/1\n\n");
            return 1;
        }
        else
        {
            pinNum = simple_strtoul(argv[2], NULL, 10);
            pinStatus = simple_strtoul(argv[3], NULL, 10);
            
            if ((pinNum < 0) || (pinNum > 36))
            {
                printf("The pinNum (%d) is invalid.\n", pinNum);
                return 1;
            }
            else if((pinStatus < 0) || (pinStatus > 1))
            {
                printf("The status (%d) is invalid.\n", pinStatus);
                return 1;
            }
            else
            {
#if 0 /* SENAO Mark 2013/06/18: support cst command */
                rtl8231_pin_status_set(pinNum,pinStatus);
#else /* SENAO Mark 2013/06/18: support cst command */
				rtl8231_pin_data_set(pinNum,pinStatus);
#endif /* SENAO Mark 2013/06/18: support cst command */
                printf("pin%d:\t%d\n\n",pinNum,pinStatus);
                return 0;
            }
        }
    }

	/* SENAO Mark 2013/06/27: support cpu gpio get/set command */
	///////////////////////////////////////////////////////////////////
    /*get cpu gpio pin status*/
    if (strcmp(argv[1], "gpioGet") == 0)
    {
        if (argc < 3)
        {
            printf("Usage: cst gpioGet <pinNum> \n pinNum: 0~36\n\n");
            return 1;
        }
        else
        {
            pinNum = simple_strtoul(argv[2], NULL, 10);
            
            /*SENAO, huse, open gpio 0~23*/
            if ((pinNum < 0) || (pinNum > 24))
            {
                printf("The pinNum (%d) is invalid.\n", pinNum);
                return 1;
            }
            else
            {				
				rtl8380_gpio_get(pinNum,&pinStatus);
                printf("pin%d:\t%d\n\n",pinNum,pinStatus);
                return 0;
            }
        }
    }

    /*set  cpu gpio pin status*/
    if (strcmp(argv[1], "gpioSet") == 0)
    {
        if (argc < 4)
        {
            printf("Usage: cst gpioSet <pinNum> <status> \n pinNum: 0~36, status: 0/1\n\n");
            return 1;
        }
        else
        {
            pinNum = simple_strtoul(argv[2], NULL, 10);
            pinStatus = simple_strtoul(argv[3], NULL, 10);
            
            /*SENAO, huse, open gpio 0~23*/
            if ((pinNum < 0) || (pinNum > 24))
            {
                printf("The pinNum (%d) is invalid.\n", pinNum);
                return 1;
            }
            else if((pinStatus < 0) || (pinStatus > 1))
            {
                printf("The status (%d) is invalid.\n", pinStatus);
                return 1;
            }
            else
            {

				rtl8380_gpio_set(pinNum,pinStatus);
                printf("pin%d:\t%d\n\n",pinNum,pinStatus);
                return 0;
            }
        }
    }
	///////////////////////////////////////////////////////////////////

usage:
    printf("Usage:\n%s\n", cmdtp->usage);
    return 1;
} /* end of do_customer_cmd */


U_BOOT_CMD(
    cst, 7, 1, do_customer_cmd,
    "cst     - customer commands\n",
    "object action\n"
    "        - SOC commands.\n"
    "cst fcTest\n"
    "        - Excute factory test\n"
    "cst pinGet [pinNum]\n"
    "        - get external 8231 pin status\n"
    "cst pinSet [pinNum] [status]\n"
    "        - set external 8231 pin status\n"
	/* SENAO Mark 2013/06/27: support cpu gpio get/set command */
    "cst gpioGet [pinNum]\n"
    "        - get cpu gpio status\n"
    "cst gpioSet [pinNum] [status]\n"
    "        - set cpu gpio status\n"
);
/*#endif*//*SENAO:remove comment*/

