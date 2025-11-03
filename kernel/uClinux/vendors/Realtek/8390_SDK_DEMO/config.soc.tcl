

## NOR SPI flash feature configuration
set nor_spi_num_chips           2
set nor_spi_addr_mode           3
set nor_spi_prefer_divisor      2
set nor_spi_size_per_chip       1M
set nor_spi_prefer_rx_delay0    0
set nor_spi_prefer_rx_delay1    0
set nor_spi_prefer_rx_delay2    0
set nor_spi_prefer_rx_delay3    0

set nor_spi_prefer_rd_cmd       0xeb
set nor_spi_prefer_rd_cmd_io    SIO
set nor_spi_prefer_rd_dummy_c   4
set nor_spi_prefer_rd_addr_io   QIO
set nor_spi_prefer_rd_data_io   QIO

set nor_spi_wr_cmd              0x38
set nor_spi_wr_cmd_io           SIO
set nor_spi_wr_dummy_c          0
set nor_spi_wr_addr_io          QIO
set nor_spi_wr_data_io          QIO
set nor_spi_wr_boundary         256

set nor_spi_erase_cmd           0x20
set nor_spi_erase_unit          4K

set nor_spi_pm_rdsr_cmd         0x05
set nor_spi_pm_wrsr_cmd         0x01
set nor_spi_pm_enbale_bits      0x4040
set nor_spi_pm_status_len       2

set nor_spi_rdbusy_cmd          0x05
set nor_spi_rdbusy_len          0x2
set nor_spi_rdbusy_loc          0
set nor_spi_rdbusy_polling_period   4

set nor_spi_id                  0xc22018

## peripheral information
set peri_baudrate_divisor       0x6c

## dram information
set dram_cas_latency            0x6

## globale information
set global_flash_type           spi_nor
set global_preloader_image      "plr.img"
set global_mac_address          "11:22:33:44:55:66"
set global_plr_version          0x0009
set global_padding_unit         4K
#set global_final_image          "final.img"
set global_loader_image         "loader.img"


##flash layout
set global_flash_layout [subst {
    { follow    bootloader1 "../u-boot/u-boot.pimg" -reserve 128K }
    --runtime
    { 256K      opt1 	      -reserve 64K }
    { follow    kernel1     -reserve 4M }
    { follow    rootfs1     -reserve 4M+512K }
}]

# the unit could be -in_byte, and -in_nor_erase 

