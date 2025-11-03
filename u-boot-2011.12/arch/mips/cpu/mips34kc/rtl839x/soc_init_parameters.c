#include <soc.h>
#include <config.h>
#include <plr_pll_gen2.h>

pll_gen2_mhz_t pll_mhz = {
	.mode = PLL_MODE_BY_SW,
	.cpu = 700,
	.lx  = 200,
	.mem = 400,
};

const dram_info_t dram_info_in_spare[SOC_NUM_DRAM_SPARE] = {
	{
		#include <DRAM_GEN2_NANYA_NT5CB64M16DP_839x_DEMO_100MHZ.h>
	}, {
		#include <DRAM_GEN2_NANYA_NT5CB64M16DP_839x_DEMO_400MHZ.h>
	}
};

const flash_info_t flash_info_in_spare[SOC_NUM_FLASH_SPARE] = {
	{
		#include <NOR_SPI_F_MXIC_MX25L12845E_QIO.h>
	}, {
		#include <NOR_SPI_F_MXIC_MX25L12835F_QIO.h>
	}
};

const spare_header_t spare_headers_in_flash[] = {
	{
		SST_DRAM,
		SOC_NUM_DRAM_SPARE,
		(void *)dram_info_in_spare
	},
	{
		SST_FLASH,
		SOC_NUM_FLASH_SPARE,
		(void *)flash_info_in_spare
	},
	{
		SST_END,
		0,
		0
	}
};

/* spare_headers comes form plr_spare.c. */
const soc_t soc_in_flash = {
	.header_ver  = SOC_HEADER_VERSION,
	.header_type = (FIHT_NORMAL |
	                ((OTTO_DRAM_GEN) << (FIHT_DRAMCTRL_SHIFT)) |
	                ((OTTO_PLL_GEN)  << (FIHT_PLL_SHIFT)) |
	                (OTTO_NAND_FLASH ? (FIHT_NAND|FIHT_PARALLEL) : 0) |
	                (OTTO_NOR_SPI_FLASH ? (FIHT_NOR|FIHT_SPI) : 0)),

	.spare_headers = (spare_header_p)spare_headers_in_flash,

	.flash_info = {
#if 0    /*SENAO, huse, EGS7252P using 32MB SPI flash*/
		#include <NOR_SPI_F_MXIC_MX25L12845E_QIO.h>
#else
		#include <NOR_SPI_F_MXIC_MX25L25635F_32MB_4BCMD_QIO.h>
#endif
	},

	.layout = {
		.bootloader1_addr = 0x0000b000,
		.bootloader2_addr = 0x00000000,
		.kernel1_addr = 0x00100000,
		.kernel2_addr = 0x00000000,
		.rootfs1_addr = 0x00500000,
		.rootfs2_addr = 0x00000000,
		.env_addr = LOADER_BDINFO_START,
		.env_size = LOADER_BDINFO_SIZE,
		.opt1_addr = 0x00000000,
		.opt2_addr = 0x00000000,
		.opt3_addr = 0x00000000,
		.opt4_addr = 0x00000000,
		.end_addr = 0x00a00000
	},

	.dram_info = {
	#ifndef CONFIG_CUSTOMER_BOARD
		/* Realtek's default parameters of DRAM. */
#if 0    /*SENAO, huse, EGS7252P using 128MB DDR3 ram*/
		#include <DRAM_GEN2_NANYA_NT5CB64M16DP_839x_DEMO_400MHZ.h>
#else
        #include <DRAM_GEN2_NANYA_NT5CB128MHP_839x_400MHZ.h>
#endif
	#else
		/* Customer's parameters of DRAM. */
		#include <DRAM_CUSTOM_MODEL.h>
	#endif
	},

	.peri_info = {
		.baudrate_divisor = 0x0 /*Disable preloader message*/
	},

	.mac_info = {
		.address = {0, 0, 0, 0, 0, 0}
	}
};

u32_t dram_model_select(void) {
	return 0;
}
