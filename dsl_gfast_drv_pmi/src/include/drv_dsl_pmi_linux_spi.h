#ifndef _DRV_DSL_PMI_LINUX_SPI_H
#define _DRV_DSL_PMI_LINUX_SPI_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   Linux - interface
*/

#ifdef __cplusplus
extern "C"
{
#endif

/* number of supported SPI interfaces */
#define PMI_SPI_MAX_NUM_OF_SPI_IF	1

/* Forward declaration */
struct drv_pmi_spi_dev_s;


/* Basic init of the PMI SPI driver

*/
extern int pmi_drv_spi_init(void);

/* Basic exit of the PMI SPI driver

*/
extern int pmi_drv_spi_exit(void);

/* Request and return the SPI Interface Context

*/
extern int dsl_pmi_spi_if_ctx_get(
	int spi_if_num,
	struct drv_pmi_spi_dev_s **pp_pmi_spi_dev);


/* Read given number of 32 bit words via SPI

*/
extern int pmi_drv_spi_read32(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int src_addr32,
	unsigned int cnt_32,
	unsigned int *p_buf32);

/* Write given number of 32 bit words via SPI

*/
extern int pmi_drv_spi_write32(
	struct drv_pmi_spi_dev_s *p_pmi_spi_dev,
	unsigned int dest_addr32,
	unsigned int cnt_32,
	unsigned int *p_buf32);


/* PMI SPI Interface - control mask set

*/
extern unsigned int pmi_drv_spi_ctrl_set(
	unsigned int spi_ctrl);

/* PMI SPI Interface - control mask get

*/
extern unsigned int pmi_drv_spi_ctrl_get(void);


/* Raw Access: read given number of 32 bit words via SPI

*/
extern int pmi_drv_spi_raw_read32(
	unsigned int spi_if_num,
	unsigned int src_addr32,
	unsigned int cnt_32,
	unsigned int *p_buf32);

/* Raw Access: Write given number of 32 bit words via SPI

*/
extern int pmi_drv_spi_raw_write32(
	unsigned int spi_if_num,
	unsigned int dest_addr32,
	unsigned int cnt_32,
	unsigned int *p_buf32);

#ifdef __cplusplus
}
#endif

#endif   /* _DRV_DSL_PMI_LINUX_SPI_H */

