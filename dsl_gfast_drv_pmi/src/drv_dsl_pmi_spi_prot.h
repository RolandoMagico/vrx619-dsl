#ifndef _DRV_DSL_PMI_SPI_PROT_H
#define _DRV_DSL_PMI_SPI_PROT_H
/****************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright (c) 2016 - 2020 Intel Corporation

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*****************************************************************************/

/** \file
   DSL PMI Driver - SPI Protocol
*/

#ifdef __cplusplus
extern "C"
{
#endif

/** Cmd Size: Half Duplex Send Address + Data32
   - Num of Bytes (SPI command + address + data32) */
#define PMI_SPI_CMD_HALF_DUP_SEND_AD32		9
/** Padding bits for byte alignment */
#define PMI_SPI_CMD_HALF_DUP_SEND_AD32_PAD	0x0

/** Cmd Size: Full Duplex request Data
   - Num of Bytes (SPI command + data32 (dummy)) */
#define PMI_SPI_CMD_FULL_DUP_REQ_D32		5
/** Padding bits for byte alignment */
#define PMI_SPI_CMD_FULL_DUP_REQ_D32_PAD	0x00
/** Data Size: Full Duplex receive - Status + Data32
   SPI sync wr/read: cmd size == recv data size */
#define PMI_SPI_CMD_FULL_DUP_REQ_D32_RECV	PMI_SPI_CMD_FULL_DUP_REQ_D32

/** Cmd Size: Full Duplex request Status
   - Num of Bytes (SPI command) */
#define PMI_SPI_CMD_FULL_DUP_REQ_STATUS	1
/** Padding bits for byte alignment */
#define PMI_SPI_CMD_FULL_DUP_REQ_STATUS_PAD	0x00
/** Data Size - Full Duplex receive Status
   SPI sync wr/read: cmd size == recv data size */
#define PMI_SPI_CMD_FULL_DUP_REQ_STATUS_RECV	PMI_SPI_CMD_FULL_DUP_REQ_STATUS

/** Cmd Size: Full Duplex Send Data (Auto Increment, block write)
   - Num of Bytes (SPI command) */
#define PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32	5
/** Padding bits for byte alignment */
#define PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32_PAD	0x1F
/** Data Size: Full Duplex receive Status (+ dummy Date)
   SPI sync wr/read: cmd size == recv data size */
#define PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32_RECV	PMI_SPI_CMD_FULL_DUP_BLK_SEND_D32


/** SPI Status - operation done */
#define DRV_PMI_SPI_STATUS_CHECK_OP_DONE	0
/** SPI Status - operation abort dedected */
#define DRV_PMI_SPI_STATUS_CHECK_OP_ABORT	1
/** SPI Status - operation busy dedected */
#define DRV_PMI_SPI_STATUS_CHECK_OP_BUSY	2

extern int drv_pmi_spi_cmd_setup_send_rd32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int src_addr32,
	unsigned int *p_recv_data_size);

extern int drv_pmi_spi_cmd_setup_send_wr32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int dest_addr32,
	unsigned int data32,
	unsigned int *p_recv_data_size);

extern int drv_pmi_spi_cmd_setup_recv_data32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int *p_recv_data_size);

extern int drv_pmi_spi_cmd_setup_recv_blk_data32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int *p_recv_data_size);

extern int drv_pmi_spi_cmd_setup_send_blk_data32(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int data32,
	unsigned int *p_recv_data_size);

extern int drv_pmi_spi_cmd_setup_recv_status(
	unsigned char *p_cmd_buf,
	unsigned int buf_len,
	unsigned int *p_recv_data_size);

extern int drv_pmi_spi_status_check(
	unsigned char *p_buf_status,
	unsigned int status_len,
	unsigned int *p_status);

extern int drv_pmi_spi_status_data32_check(
	unsigned char *p_buf_rx,
	unsigned int buf_rx_len,
	unsigned int *p_status,
	unsigned int *p_data32);

extern int drv_pmi_spi_blk_status_data32_check(
	unsigned char *p_buf_rx,
	unsigned int buf_rx_len,
	unsigned int cnt_32,
	unsigned int *p_status,
	unsigned int *p_data32);

extern int drv_pmi_spi_blk_status_check(
	unsigned char *p_buf_rx,
	unsigned int buf_rx_len,
	unsigned int cnt_32,
	unsigned int *p_status);


#ifdef __cplusplus
}
#endif

#endif   /* _DRV_DSL_PMI_SPI_PROT_H */

